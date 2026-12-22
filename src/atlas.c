#ifndef ATLAS
#define ATLAS

/*
Who lives where, the cities, and the small islands.
- A settlement is an oval on the map that belongs to a group. It starts at one size, grows, and can shrink again later.
  The first one in the list that covers a spot wins, so French Louisiana comes before everything around it.
- Everywhere else is Indian land until the frontier gets there, and then it's British.
- Cities are circles. A bigger circle is more people. The numbers go by the real count every 30 years or so.
*/

#define GRPINDIAN 0
#define GRPGERMAN 1
#define GRPFRENCH 2
#define GRPSPANISH 3
#define GRPMORMON 4
#define GRPBRITISH 5
#define GRPIRISH 6
#define GRPAFRICAN 7
#define GRPNORDIC 8
#define GRPCHINESE 9
#define GROUPS 10
const unsigned int groups[GROUPS]={
    GOLD,BROWN,CYAN,ORANGE,MAGENTA,COLRGB(210,45,45),COLRGB(120,235,90),BLACK,COLRGB(170,190,255),YELLOW
};
const char* group_names[GROUPS]={ "Indian","German","French","Spanish","Mormon","British","Irish","African","Nordic","Chinese" };

struct settlement {
    int group;
    int x,y,wide,high;       /* the middle, and how far it goes each way */
    int start,grown;         /* the years it starts and stops growing */
    int size_1,size_2;       /* how big it is then, in percent */
    int fade,gone,size_3;    /* the years it starts and stops shrinking, and how big it is after that. fade 0 is never */
};

const struct settlement settlements[]={
    /* French: Louisiana, the posts up the river, and Quebec */
    { GRPFRENCH,247,218,25,13,1700,1800,60,100,1890,1920,80 },
    { GRPFRENCH,236,208,13,9,1720,1800,60,100,1840,1870,0 },
    { GRPFRENCH,252,149,11,10,1764,1800,70,100,1825,1850,0 },
    { GRPFRENCH,258,165,7,11,1700,1800,80,100,1815,1842,0 },
    { GRPFRENCH,257,181,6,10,1700,1800,80,100,1815,1842,0 },
    { GRPFRENCH,252,197,6,11,1700,1800,80,100,1815,1842,0 },
    { GRPFRENCH,273,146,6,5,1732,1800,80,100,1815,1835,0 },
    { GRPFRENCH,300,106,7,7,1701,1800,80,100,1820,1840,0 },
    { GRPFRENCH,262,92,7,7,1745,1800,80,100,1825,1845,0 },
    { GRPFRENCH,365,48,38,26,1700,1800,80,100,0,0,0 },
    { GRPFRENCH,375,66,9,9,1850,1900,30,100,0,0,0 },
    /* African: the plantation country, from the Chesapeake around to east Texas, but not Louisiana */
    { GRPAFRICAN,345,152,9,11,1700,1800,60,100,0,0,0 },
    { GRPAFRICAN,343,168,11,8,1720,1810,50,100,0,0,0 },
    { GRPAFRICAN,332,189,12,9,1700,1800,70,100,0,0,0 },
    { GRPAFRICAN,322,199,10,8,1750,1820,50,100,0,0,0 },
    { GRPAFRICAN,306,199,14,6,1795,1835,20,100,0,0,0 },
    { GRPAFRICAN,287,204,13,6,1812,1845,15,100,0,0,0 },
    { GRPAFRICAN,269,199,9,7,1812,1850,15,100,0,0,0 },
    { GRPAFRICAN,254,197,5,8,1795,1840,30,100,0,0,0 },
    { GRPAFRICAN,253,185,8,10,1825,1870,15,100,0,0,0 },
    { GRPAFRICAN,316,214,10,4,1825,1850,20,100,0,0,0 },
    { GRPAFRICAN,221,211,9,10,1830,1865,15,100,0,0,0 },
    /* Mormons, in Utah and wherever a second party went */
    { GRPMORMON,103,128,17,24,1847,1880,20,100,0,0,0 },
    /* Spanish: New Mexico, south Texas, the California missions and Florida */
    { GRPSPANISH,139,178,13,20,1700,1800,80,100,0,0,0 },
    { GRPSPANISH,186,246,14,13,1750,1800,70,100,0,0,0 },
    { GRPSPANISH,190,232,8,6,1720,1800,80,100,1840,1870,0 },
    { GRPSPANISH,97,206,10,9,1750,1800,60,90,0,0,0 },
    { GRPSPANISH,29,143,6,12,1770,1800,50,100,1848,1870,0 },
    { GRPSPANISH,45,170,12,10,1770,1800,60,100,1870,1895,40 },
    { GRPSPANISH,330,220,6,8,1700,1800,80,90,1819,1830,0 },
    /* Germans: Pennsylvania first, then the Ohio valley, the lakes, Missouri and Texas */
    { GRPGERMAN,346,119,11,8,1700,1800,60,100,0,0,0 },
    { GRPGERMAN,296,134,11,11,1815,1850,15,100,0,0,0 },
    { GRPGERMAN,263,101,12,13,1838,1865,15,100,0,0,0 },
    { GRPGERMAN,238,146,14,7,1834,1860,15,100,0,0,0 },
    { GRPGERMAN,246,121,16,10,1845,1875,15,100,0,0,0 },
    { GRPGERMAN,189,227,8,6,1844,1865,30,100,0,0,0 },
    { GRPGERMAN,198,122,17,11,1868,1890,15,100,0,0,0 },
    { GRPGERMAN,176,74,13,9,1875,1895,20,100,0,0,0 },
    /* Irish: the cities the ships went to, and the canals and railroads they dug */
    { GRPIRISH,378,94,10,8,1820,1855,20,100,0,0,0 },
    { GRPIRISH,363,108,6,8,1820,1855,20,100,0,0,0 },
    { GRPIRISH,345,97,16,5,1822,1855,20,100,0,0,0 },
    { GRPIRISH,270,118,7,6,1838,1860,30,100,0,0,0 },
    { GRPIRISH,113,72,6,6,1880,1895,30,100,0,0,0 },
    /* Swedes and Norwegians */
    { GRPNORDIC,226,84,18,16,1850,1885,10,100,0,0,0 },
    { GRPNORDIC,197,72,11,15,1870,1895,20,100,0,0,0 },
    { GRPCHINESE,29,130,8,7,1850,1870,30,100,1882,1915,50 },
    /* nations that kept some of their land after the frontier went by */
    { GRPINDIAN,207,177,18,10,1700,1800,100,100,1889,1910,60 },
    { GRPINDIAN,112,170,14,11,1700,1800,100,100,0,0,0 },
    { GRPINDIAN,172,92,16,9,1700,1800,150,150,1868,1890,80 },
    { GRPINDIAN,108,62,10,7,1700,1800,150,150,1880,1900,80 },
    { GRPINDIAN,292,190,20,12,1700,1800,120,110,1815,1839,0 },
    { GRPINDIAN,268,194,15,16,1700,1800,120,110,1815,1835,0 },
    { GRPINDIAN,337,240,16,26,1700,1800,100,100,1819,1845,20 },
    /* the far west fills in from the ocean */
    { GRPBRITISH,41,66,11,18,1842,1870,20,130,0,0,0 },
    { GRPBRITISH,37,125,17,40,1848,1875,20,120,0,0,0 },
    { GRPBRITISH,50,165,18,18,1868,1900,20,130,0,0,0 },
    { GRPBRITISH,147,137,10,13,1858,1880,20,120,0,0,0 },
    { GRPBRITISH,214,218,24,18,1822,1850,15,110,0,0,0 }
};
#define SETTLEMENTS ((int)(sizeof(settlements)/sizeof(settlements[0])))

/* how big a settlement is in a year, in percent */
int settlement_size(const struct settlement* s,int year) {
    int size;
    if (year<s->start) { return 0; }
    if (year>=s->grown) { size=s->size_2; }
    else { size=s->size_1+(s->size_2-s->size_1)*(year-s->start)/bigger(s->grown-s->start,1); }
    if (s->fade&&year>s->fade) { size+=(s->size_3-size)*(smaller(year,s->gone)-s->fade)/bigger(s->gone-s->fade,1); }
    return size;
}

/* up and down and up again, so the edges wander like real ones */
int wander(int at,int length,int most) {
    at=(at%(2*length)+2*length)%(2*length);
    return most*(at<length?at:2*length-at)/length-most/2;
}

int settlement_sizes[SETTLEMENTS]; /* worked out once a map */
void settle(int year) {
    int n;
    for (n=0;n<SETTLEMENTS;n++) { settlement_sizes[n]=settlement_size(&settlements[n],year); }
}

/* the group that lives at a spot on the map */
int group_at(int x,int y,int year) {
    int n,dx,dy,size,u,v,frontier;
    u=x+wander(y,7,4)+wander(y+3,17,5);v=y+wander(x,6,4)+wander(x+5,19,5);
    for (n=0;n<SETTLEMENTS;n++) {
        const struct settlement *s=&settlements[n];
        size=settlement_sizes[n];
        if (size<=0) { continue; }
        dx=(u-s->x)*100/s->wide;dy=(v-s->y)*100/s->high;
        if (dx*dx+dy*dy<=size*size) { return s->group; }
    }
    if (year>=1846&&nation.settlement_route==ROUTEWISCONSIN&&abs_val(u-245)+abs_val(v-100)<smaller(15,4+(year-1846)/3)) { return GRPMORMON; }
    if (year>=1846&&nation.settlement_route==ROUTEMEXICO&&abs_val(u-148)+abs_val(v-259)<smaller(18,5+(year-1846)/3)) { return GRPMORMON; }
    /* the plains fill in with French farmers if France or Louisiana kept them */
    if (french_land(REGIA)&&abs_val(u-215)+abs_val(v-150)<smaller(58,10+(year-1800)/2)) { return GRPFRENCH; }
    if (v>=211&&u<196) { return GRPSPANISH; }
    if (v>=232&&u<222) { return GRPSPANISH; }
    if (y>=270&&x>=300) { return GRPSPANISH; } /* Cuba */
    /* the frontier goes down the Ohio River first, and up north last */
    frontier=302-(year-1800)*2;
    if (v>138&&v<176) { frontier-=16; }
    if (v<118) { frontier+=keep_between((118-v)/3,0,14); }
    if (v<66) { frontier+=60; }
    frontier=bigger(frontier,70);
    return (u<frontier)?GRPINDIAN:GRPBRITISH;
}

/* ─── cities ────────────────────────────────────────────────────── */

#define CITYYEARS 5
#define CITIES 39
#define CITYNAMES 11 /* names on the map at once, so they don't pile up */
const int city_years[CITYYEARS]={ 1800,1830,1860,1890,1920 };
struct city { const char* name;int x,y,people[CITYYEARS]; }; /* thousands of people */
/* Begin comma spacing override so lots of rows fit on a line */
const struct city cities[CITIES]={
    { "New York",364,112, { 60,240,1170,2500,5620 } },
    { "Philadelphia",358,121, { 62,160,565,1050,1820 } },
    { "Boston",380,92, { 25,61,178,450,750 } },
    { "Baltimore",349,129, { 27,81,212,434,734 } },
    { "Charleston",336,193, { 19,30,41,55,68 } },
    { "New Orleans",260,228, { 8,46,169,242,387 } },
    { "Cincinnati",294,140, { 1,25,161,297,401 } },
    { "Louisville",286,149, { 0,10,68,161,235 } },
    { "St. Louis",254,148, { 1,6,161,452,773 } },
    { "Chicago",270,116, { 0,0,112,1100,2700 } },
    { "Detroit",301,108, { 1,2,46,206,994 } },
    { "Cleveland",311,115, { 0,1,43,261,797 } },
    { "Pittsburgh",324,123, { 2,15,78,344,588 } },
    { "Buffalo",328,99, { 0,9,81,256,507 } },
    { "Milwaukee",267,106, { 0,0,45,204,457 } },
    { "Minneapolis",231,90, { 0,0,6,298,615 } },
    { "Kansas City",223,144, { 0,0,4,171,425 } },
    { "Omaha",213,124, { 0,0,2,140,192 } },
    { "Denver",150,136, { 0,0,5,107,256 } },
    { "San Francisco",24,131, { 0,0,57,299,507 } },
    { "Los Angeles",46,172, { 0,1,4,50,577 } },
    { "Seattle",50,43, { 0,0,0,43,315 } },
    { "Portland",43,61, { 0,0,3,46,258 } },
    { "Salt Lake City",103,120, { 0,0,8,45,118 } },
    { "Atlanta",301,189, { 0,0,10,66,200 } },
    { "Memphis",257,180, { 0,1,23,64,162 } },
    { "Richmond",347,146, { 6,16,38,81,172 } },
    { "Savannah",328,201, { 5,7,22,43,83 } },
    { "Mobile",276,220, { 0,3,29,31,61 } },
    { "San Antonio",193,234, { 2,2,8,38,161 } },
    { "Houston",218,231, { 0,0,5,28,138 } },
    { "Santa Fe",139,172, { 5,5,5,6,7 } },
    { "Montreal",357,68, { 9,27,90,217,618 } },
    { "Quebec",368,53, { 8,20,51,63,95 } },
    { "Toronto",323,93, { 0,3,45,181,522 } },
    { "Havana",330,284, { 51,94,196,200,364 } },
    { "Washington",347,133, { 8,19,61,189,438 } },
    { "Nashville",281,169, { 0,6,17,76,118 } },
    { "Birmingham",283,193, { 0,0,0,26,179 } }
};
/* End comma spacing override */
int map_cities=1; /* 1 when the maps show the cities */

/* thousands of people in a city in a year, on a line between the years it was counted */
int city_people(const struct city* city,int year) {
    int n;
    if (year<=city_years[0]) { return city->people[0]; }
    for (n=1;n<CITYYEARS;n++) {
        if (year<=city_years[n]) {
            return city->people[n-1]+(city->people[n]-city->people[n-1])*(year-city_years[n-1])/(city_years[n]-city_years[n-1]);
        }
    }
    return city->people[CITYYEARS-1];
}

int root(int value) {
    int n=0;
    while ((n+1)*(n+1)<=value) { n++; }
    return n;
}

int city_radius(int people) { return keep_between(1+root(people)/6,2,12); }

/* a name with a dark edge, so it can be read over any color */
void map_label(int x,int y,const char* text,unsigned int color,unsigned int edge) {
    gfx_draw_raw(x-1,y,text,edge);gfx_draw_raw(x+1,y,text,edge);
    gfx_draw_raw(x,y-1,text,edge);gfx_draw_raw(x,y+1,text,edge);
    gfx_draw_raw(x,y,text,color);
}

void draw_cities(int year) {
    int order[CITIES],box[CITYNAMES][4],n,i,swap,x,y,r,people,named=0,width,left,try,clear;
    char text[80];
    for (n=0;n<CITIES;n++) {
        order[n]=n;
        for (i=n;i>0&&city_people(&cities[order[i-1]],year)<city_people(&cities[order[i]],year);i--) { swap=order[i];order[i]=order[i-1];order[i-1]=swap; }
    }
    for (n=0;n<CITIES;n++) {
        const struct city *city=&cities[order[n]];
        people=city_people(city,year);
        if (people<=0) { continue; }
        r=city_radius(people);x=GRAPHLEFT+city->x;y=GRAPHTOP+city->y;
        for (i=-r;i<=r;i++) { width=root(r*r-i*i);gfx_hline(x-width,x+width,y+i,WHITE); }
        gfx_circle(x,y,r,BLACK);gfx_circle(x,y,r+1,WHITE);
        text[0]='\0';text_add(text,"About ");text_add_int(text,people);text_add(text,",000 people in ");text_add_int(text,year);text_add(text,".");
        add_tip(x-r-3,y-r-3,2*r+7,2*r+7,city->name,text);
    }
    /* the names go on last, biggest city first, wherever there's room */
    for (n=0;n<CITIES&&named<CITYNAMES;n++) {
        const struct city *city=&cities[order[n]];
        people=city_people(city,year);
        if (people<=0) { break; }
        r=city_radius(people);width=8*(int)my_strlen(city->name);
        for (try=0;try<2;try++) {
            left=try?city->x-r-4-width:city->x+r+4;
            if (left<2||left+width>MAPW-2) { continue; }
            clear=1;
            for (i=0;i<named;i++) {
                if (left<box[i][2]+4&&left+width+4>box[i][0]&&city->y-5<box[i][3]&&city->y+5>box[i][1]) { clear=0; }
            }
            if (!clear) { continue; }
            box[named][0]=left;box[named][1]=city->y-5;box[named][2]=left+width;box[named][3]=city->y+5;named++;
            map_label(GRAPHLEFT+left,GRAPHTOP+city->y-4,city->name,WHITE,BLACK);
            break;
        }
    }
}

/* ─── the ocean ─────────────────────────────────────────────────── */

/* small islands in map pixels, in coastline order. -1 ends one */
const int island_points[]={
    /* the Bahamas: Grand Bahama, Abaco, Andros, New Providence, Eleuthera, Exuma, Long Island and Inagua */
    357,244,362,244,364,246,358,247,-1,
    366,241,370,244,371,250,369,248,368,244,-1,
    363,259,367,261,369,266,370,271,366,270,364,265,-1,
    371,259,374,259,374,261,371,261,-1,
    375,253,377,254,379,259,381,262,379,261,376,257,-1,
    377,264,380,267,382,270,379,268,-1,
    384,262,386,264,389,268,386,266,-1,
    396,279,401,277,403,280,398,282,-1,
    /* the Florida Keys */
    333,270,336,269,336,271,333,272,-1,338,268,341,266,342,268,339,269,-1,343,264,345,262,346,264,344,265,-1,
    /* Vancouver Island, and the Channel Islands off California */
    24,6,28,8,34,18,40,26,45,33,42,34,36,30,29,20,25,13,-1,
    32,169,35,168,36,171,33,171,-1,41,177,45,177,45,180,42,179,-1,
    /* Guadalupe, off Baja California */
    33,215,36,216,36,220,34,220,-1,
    /* Nantucket and Martha's Vineyard */
    388,99,391,99,391,101,388,101,-1,383,100,386,99,386,101,383,102,-1
};

/* the British islands stay British, the Keys are Florida's and the rest go with the coast next door */
void draw_islands(int layer) {
    int first=0,n,i,j,count,total=(int)(sizeof(island_points)/sizeof(island_points[0])),number=0;
    unsigned int fill;
    for (n=0;n<total;n++) {
        if (island_points[n]!=-1) { continue; }
        count=(n-first)/2;
        fill=LANDGREEN;
        if (layer==2) { fill=groups[number<8?GRPAFRICAN:number==13?GRPSPANISH:group_at(island_points[first],island_points[first+1],overlay_year)]; }
        overlay=(layer==1||layer==3)?layer:0;
        map_polygon(island_points+first,NULL,count,fill,0);
        overlay=0;
        for (i=0;i<count;i++) {
            j=(i+1)%count;
            map_line(island_points[first+i*2],island_points[first+i*2+1],island_points[first+j*2],island_points[first+j*2+1],1,0,0,layer==2?WHITE:COASTGREEN);
        }
        first=n+1;number++;
    }
    add_tip(GRAPHLEFT+352,GRAPHTOP+238,56,46,"The Bahamas","British islands on the way to Cuba. Wreckers live off the ships that hit the reefs, and smugglers love a war.");
    gfx_draw_raw(GRAPHLEFT+353,GRAPHTOP+228,"Bahamas",GOLD);
}

/* a ship under sail, or a steamer once there are steamers */
void draw_ship(int x,int y,int steam) {
    x+=GRAPHLEFT;y+=GRAPHTOP;
    gfx_hline(x-5,x+5,y,WHITE);gfx_hline(x-4,x+4,y+1,BROWN);gfx_hline(x-3,x+3,y+2,BROWN);
    if (steam) { gfx_rect_fill(x-3,y-2,7,2,WHITE);gfx_rect_fill(x-1,y-6,3,4,RED);gfx_rect_fill(x-4,y-8,3,2,GRAY);gfx_rect_fill(x-7,y-10,3,2,GRAY);return; }
    gfx_vline(x,y-9,y-1,BROWN);
    gfx_line(x-1,y-8,x-5,y-2,WHITE);gfx_hline(x-5,x-1,y-2,WHITE);gfx_line(x+1,y-8,x+4,y-2,WHITE);gfx_hline(x+1,x+4,y-2,WHITE);
}

void draw_whale(int x,int y) {
    x+=GRAPHLEFT;y+=GRAPHTOP;
    gfx_rect_fill(x-5,y,9,3,GRAY);gfx_hline(x-4,x+2,y-1,GRAY);gfx_line(x+4,y+1,x+7,y-2,GRAY);gfx_line(x+7,y-2,x+9,y-1,GRAY);
    gfx_vline(x-3,y-5,y-2,CYAN);gfx_put_pixel(x-4,y-5,CYAN);gfx_put_pixel(x-2,y-5,CYAN);
    add_tip(x-7,y-7,18,12,"A whale","Whale oil lights the lamps until kerosene gets cheap.");
}

void draw_ocean(int year,int layer) {
    const unsigned int sea=COLRGB(95,125,205);
    draw_islands(layer);
    if (layer!=1) {
        gfx_draw_raw(GRAPHLEFT+4,GRAPHTOP+196,"Pacific",sea);gfx_draw_raw(GRAPHLEFT+4,GRAPHTOP+206,"Ocean",sea);
        gfx_draw_raw(GRAPHLEFT+350,GRAPHTOP+206,"Atlantic",sea);gfx_draw_raw(GRAPHLEFT+350,GRAPHTOP+216,"Ocean",sea);
        gfx_draw_raw(GRAPHLEFT+238,GRAPHTOP+248,"Gulf of",sea);gfx_draw_raw(GRAPHLEFT+238,GRAPHTOP+258,"Mexico",sea);
        draw_ship(12,150,year>=1850);draw_ship(399,150,year>=1838);draw_ship(306,258,year>=1845);draw_ship(380,190,year>=1870);
        if (year<1900) { draw_whale(14,240);draw_whale(405,118); }
    }
}

#endif
