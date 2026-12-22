#ifndef CLIMATE
#define CLIMATE

/*
The picture under the weather map: the country cut open from the Pacific to the Atlantic, with how high and how warm
everything is. Air rains itself out going over the mountains and comes down dry on the Plains. A dry year is a hot one,
so the numbers move with this year's rain.
*/

#define SKYTOP 442
#define SKYBOTTOM 532
#define CUTW 412
#define SEALEVEL 522
#define CUTPOINTS 13
#define CUTROCK 17    /* anything this high is bare rock */
/* how far across and how high */
/* Begin comma spacing override so lots of rows fit on a line */
const int cut_points[CUTPOINTS][2]={
    { 0,-3 }, { 30,-3 }, { 42,5 }, { 58,5 }, { 82,40 }, { 100,14 }, { 134,14 }, { 171,56 }, { 204,16 }, { 262,4 }, { 312,6 }, { 345,26 }, { 380,-3 }
};
/* End comma spacing override */
#define CUTPLACES 10
struct cut_place { const char* name;int x;int area;int temp;const char* about; };
const struct cut_place cut_places[CUTPLACES]={
    { "Pacific",14,4,56,"The sea hardly changes, so the coast is mild all year." },
    { "Valley",54,4,62,"California's Central Valley. Warm and flat, with all its water coming down from the mountains." },
    { "Sierra",82,4,38,"The Sierra Nevada. Snow here is next summer's water in the valley." },
    { "Desert",122,4,52,"The Great Basin. The mountains on both sides take the rain." },
    { "Rockies",171,4,30,"The top of the country. Air cools about 4 degrees for every 1000 feet it climbs." },
    { "Plains",222,3,53,"The mountains wring the air out before it gets here, so the Plains are dry." },
    { "Prairie",264,2,54,"Wet air from the Gulf meets cold air from Canada here. That's where the storms and the good corn come from." },
    { "Ohio",306,2,53,"Plenty of rain and a long summer." },
    { "Hills",345,1,46,"The Appalachians. Low and green, and a few degrees cooler." },
    { "Atlantic",386,1,57,"The Gulf Stream brings warm water up the coast." }
};

/* degrees warmer than usual this year. Dry years are hot ones, and El Nino makes for a mild winter up north */
int warmer(int area) {
    int hot=(100-weather.rain[area])/8;
    if (weather.enso>=ENSOON&&area!=AREADEEP) { hot+=2; }
    if (weather.enso<=-ENSOON) { hot-=1; }
    return keep_between(hot,-6,9);
}

unsigned int temp_color(int temp) {
    if (temp<36) { return COLRGB(150,190,255); }
    if (temp<48) { return CYAN; }
    if (temp<56) { return WHITE; }
    if (temp<66) { return YELLOW; }
    if (temp<74) { return ORANGE; }
    return COLRGB(255,90,70);
}

int cut_height(int x) {
    int n,height;
    for (n=1;n<CUTPOINTS&&x>=cut_points[n][0];n++) { }
    if (n==CUTPOINTS) { return cut_points[CUTPOINTS-1][1]; }
    height=cut_points[n-1][1]+(cut_points[n][1]-cut_points[n-1][1])*(x-cut_points[n-1][0])/(cut_points[n][0]-cut_points[n-1][0]);
    return height;
}

/* straight lines through some points, 2 wide, with a point on the end */
void line_arrow(const int* xy,int count,unsigned int color) {
    int n,t,k,x=xy[2*count-2],y=xy[2*count-1],dx=x-xy[2*count-4],dy=y-xy[2*count-3];
    for (n=1;n<count;n++) {
        gfx_line(xy[2*n-2],xy[2*n-1],xy[2*n],xy[2*n+1],color);
        gfx_line(xy[2*n-2],xy[2*n-1]+1,xy[2*n],xy[2*n+1]+1,color);
    }
    /* the head points the way the last line was going */
    k=bigger(root(dx*dx+dy*dy),1);
    dx=dx*8/k;dy=dy*8/k;
    for (t=-4;t<=4;t++) { gfx_line(x,y,x-dx-dy*t/8,y-dy+dx*t/8,color); }
}

void temp_label(int x,int y,int temp) {
    char text[8];
    text[0]='\0';text_add_int(text,temp);text_add(text,"F");
    map_label(x-4*(int)my_strlen(text),y,text,temp_color(temp),BLACK);
}

void country_cut() {
    int x,h,n,left=GRAPHLEFT,area;
    char text[TIPTEXT];
    gfx_rect_fill(left,SKYTOP,CUTW,SKYBOTTOM-SKYTOP,NAVY);
    for (x=0;x<CUTW;x++) {
        h=cut_height(x);
        gfx_vline(left+x,SEALEVEL-h,SKYBOTTOM-1,h<0?BLUE:h>=CUTROCK&&x<240?GRAY:LANDGREEN);
    }
    gfx_rect(left-1,SKYTOP-1,CUTW+2,SKYBOTTOM-SKYTOP+2,GRAY);
    for (n=0;n<CUTPLACES;n++) {
        area=cut_places[n].area;x=cut_places[n].x;
        h=cut_height(x);
        temp_label(left+x,keep_between(SEALEVEL-h-12,SKYTOP+2,SKYBOTTOM-12),cut_places[n].temp+warmer(area));
        /* every other name goes a row down so they fit */
        gfx_draw_raw(left+keep_between(x-4*(int)my_strlen(cut_places[n].name),0,CUTW-8*(int)my_strlen(cut_places[n].name)),SKYBOTTOM+4+(n%2)*10,cut_places[n].name,WHITE);
        text[0]='\0';text_add(text,cut_places[n].about);text_add(text," This year ");text_add_int(text,cut_places[n].temp+warmer(area));
        text_add(text,"F, usually ");text_add_int(text,cut_places[n].temp);text_add(text,"F. Rain ");text_add_int(text,weather.rain[area]);text_add(text,"% of normal.");
        add_tip(left+x-18,SKYTOP,36,SKYBOTTOM-SKYTOP+22,cut_places[n].name,text);
    }
}

/* a few temperatures on the big map too: where, how warm in a normal year, and the weather area it goes with */
#define MAPTEMPS 19
/* Begin comma spacing override so lots of rows fit on a line */
const int map_temps[MAPTEMPS][4]={
    { 52,50,51,4 }, { 24,120,57,4 }, { 58,176,64,4 }, { 76,112,49,4 }, { 122,78,40,4 }, { 112,150,50,4 }, { 90,196,71,4 }, { 152,118,46,4 },
    { 180,62,41,3 }, { 186,112,49,3 }, { 190,168,59,3 }, { 196,216,68,3 }, { 238,82,43,2 }, { 252,128,52,2 }, { 252,204,66,7 }, { 308,178,61,7 },
    { 336,228,73,7 }, { 338,110,49,1 }, { 376,78,45,0 }
};
/* End comma spacing override */
void map_climate() {
    static const int westerly[]={ 2,82,78,74 };
    static const int dry[]={ 126,94,204,92 };
    static const int gulf_air[]={ 232,262,262,150 };
    static const int arctic_air[]={ 196,6,222,64 };
    static const int stream[]={ 352,238,360,176,408,128 };
    const int* arrows[5];
    int counts[5],n,i,path[6];
    unsigned int colors[5];
    arrows[0]=westerly;counts[0]=2;colors[0]=CYAN;arrows[1]=dry;counts[1]=2;colors[1]=GOLD;
    arrows[2]=gulf_air;counts[2]=2;colors[2]=ORANGE;arrows[3]=arctic_air;counts[3]=2;colors[3]=WHITE;arrows[4]=stream;counts[4]=3;colors[4]=ORANGE;
    for (n=0;n<5;n++) {
        /* a dark one under it so it shows up on every color */
        for (i=0;i<counts[n];i++) { path[2*i]=GRAPHLEFT+arrows[n][2*i]+1;path[2*i+1]=GRAPHTOP+arrows[n][2*i+1]+1; }
        line_arrow(path,counts[n],BLACK);
        for (i=0;i<counts[n];i++) { path[2*i]--;path[2*i+1]--; }
        line_arrow(path,counts[n],colors[n]);
    }
    add_tip(GRAPHLEFT+2,GRAPHTOP+68,78,20,"Wet Pacific air","It rains on the coast and in the mountains.");
    add_tip(GRAPHLEFT+126,GRAPHTOP+82,80,18,"Dry air","The mountains already took its rain.");
    add_tip(GRAPHLEFT+226,GRAPHTOP+150,34,112,"Warm Gulf air","It brings most of the Midwest's rain.");
    add_tip(GRAPHLEFT+196,GRAPHTOP+4,28,60,"Arctic air","Cold and dry, down from Canada. It makes blizzards in winter and storms in spring.");
    add_tip(GRAPHLEFT+346,GRAPHTOP+126,62,112,"The Gulf Stream","Warm water going up the coast. Ships ride it to Europe.");
    for (n=0;n<MAPTEMPS;n++) { temp_label(GRAPHLEFT+map_temps[n][0],GRAPHTOP+map_temps[n][1],map_temps[n][2]+warmer(map_temps[n][3])); }
}

#endif
