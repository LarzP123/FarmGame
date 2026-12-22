#ifndef CLIMATE
#define CLIMATE

/*
The picture under the weather map: the country cut open from the Pacific to the Atlantic, with how high and how warm
everything is and where the air goes. Warm wet air climbs the mountains, rains itself out, and comes down dry on the
Plains. That's why the Plains are dry. A dry year is a hot one, so the numbers move with this year's rain.
*/

#define SKYTOP 442
#define SKYBOTTOM 532
#define CUTW 412
#define SEALEVEL 522
#define CUTPOINTS 30
/* how far across and how high */
/* Begin comma spacing override so lots of rows fit on a line */
const int cut_points[CUTPOINTS][2]={
    { 0,-3 }, { 28,-3 }, { 33,3 }, { 41,12 }, { 49,3 }, { 58,3 }, { 67,20 }, { 77,41 }, { 86,20 }, { 95,15 }, { 105,24 }, { 115,14 }, { 126,18 }, { 137,34 }, { 146,22 },
    { 156,40 }, { 164,54 }, { 170,42 }, { 178,57 }, { 187,27 }, { 205,19 }, { 232,11 }, { 262,4 }, { 272,2 }, { 290,7 }, { 322,11 }, { 343,28 }, { 352,20 }, { 372,5 }, { 392,-3 }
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

/* the sky's color. The same steps, but dark enough to read over */
unsigned int sky_color(int temp) {
    if (temp<20) { return COLRGB(10,14,60); }
    if (temp<28) { return COLRGB(14,26,84); }
    if (temp<36) { return COLRGB(18,42,104); }
    if (temp<44) { return COLRGB(22,64,112); }
    if (temp<52) { return COLRGB(26,84,96); }
    if (temp<60) { return COLRGB(66,88,56); }
    return COLRGB(110,78,40);
}

int cut_height(int x) {
    int n,height;
    for (n=1;n<CUTPOINTS&&x>=cut_points[n][0];n++) { }
    if (n==CUTPOINTS) { return cut_points[CUTPOINTS-1][1]; }
    height=cut_points[n-1][1]+(cut_points[n][1]-cut_points[n-1][1])*(x-cut_points[n-1][0])/(cut_points[n][0]-cut_points[n-1][0]);
    if (height>13) { height+=wander(x*3,5,4); } /* mountains are jagged */
    return height;
}

/* how warm the ground would be at sea level, on a line between the places */
int cut_warmth(int x) {
    int n,a,b,at_1,at_2;
    for (n=1;n<CUTPLACES-1&&x>cut_places[n].x;n++) { }
    at_1=cut_places[n-1].x;at_2=cut_places[n].x;x=keep_between(x,at_1,at_2);
    a=cut_places[n-1].temp+warmer(cut_places[n-1].area)+bigger(cut_height(at_1),0)*6/10;
    b=cut_places[n].temp+warmer(cut_places[n].area)+bigger(cut_height(at_2),0)*6/10;
    return a+(b-a)*(x-at_1)/bigger(at_2-at_1,1);
}

/* A curved arrow through some points, 2 wide, with a point on the end. Every stretch is a curve that starts and ends
halfway between the points, so it never has a corner */
void curvy_arrow(const int* xy,int count,unsigned int color) {
    int n,t,x,y,ax,ay,bx,by,last_x=xy[0],last_y=xy[1],back_x=xy[0],back_y=xy[1],k,dx,dy;
    for (n=1;n<count-1;n++) {
        ax=(n==1)?xy[0]:(xy[2*n-2]+xy[2*n])/2;ay=(n==1)?xy[1]:(xy[2*n-1]+xy[2*n+1])/2;
        bx=(n==count-2)?xy[2*n+2]:(xy[2*n]+xy[2*n+2])/2;by=(n==count-2)?xy[2*n+3]:(xy[2*n+1]+xy[2*n+3])/2;
        for (t=1;t<=16;t++) {
            x=((16-t)*(16-t)*ax+2*t*(16-t)*xy[2*n]+t*t*bx+128)/256;
            y=((16-t)*(16-t)*ay+2*t*(16-t)*xy[2*n+1]+t*t*by+128)/256;
            if (t==12) { back_x=x;back_y=y; }
            gfx_line(last_x,last_y,x,y,color);gfx_line(last_x,last_y+1,x,y+1,color);
            last_x=x;last_y=y;
        }
    }
    /* the head points the way the last bit was going */
    dx=last_x-back_x;dy=last_y-back_y;
    k=bigger(root(dx*dx+dy*dy),1);
    dx=dx*8/k;dy=dy*8/k;
    for (t=-4;t<=4;t++) { gfx_line(last_x,last_y,last_x-dx-dy*t/8,last_y-dy+dx*t/8,color); }
}

/* a cloud, with more rain under it the wetter the year */
void draw_cloud(int x,int y,int rain) {
    const unsigned int cloud=COLRGB(200,205,215);
    int n;
    gfx_rect_fill(x-10,y,21,5,cloud);gfx_rect_fill(x-6,y-3,8,3,cloud);gfx_rect_fill(x,y-5,8,5,cloud);
    for (n=0;n<keep_between(rain/20,0,8);n++) { gfx_line(x-9+n*20/8,y+7+(n%2)*3,x-11+n*20/8,y+11+(n%2)*3,COLRGB(120,190,255)); }
}

void temp_label(int x,int y,int temp) {
    char text[8];
    text[0]='\0';text_add_int(text,temp);text_add(text,"F");
    map_label(x-4*(int)my_strlen(text),y,text,temp_color(temp),BLACK);
}

void country_cut() {
    int x,y,h,top,warm,n,left=GRAPHLEFT,area;
    unsigned int color;
    char text[TIPTEXT];
    static const int pacific[]={ 2,494,34,490,62,462,92,452,126,470,160,450,196,448,214,476,240,500 };
    static const int arctic[]={ 226,446,250,452,262,474,282,486,292,506 };
    static const int gulf[]={ 246,516,278,512,306,498,322,468,356,458,388,472,402,498 };
    int path[2*9];
    for (x=0;x<CUTW;x++) {
        h=cut_height(x);warm=cut_warmth(x);top=SEALEVEL-h;
        for (y=SKYTOP;y<SKYBOTTOM;y++) {
            if (y<top) { color=sky_color(warm-(SEALEVEL-y)*6/10); }
            else if (h<0) { color=(y<top+2)?COLRGB(90,160,240):COLRGB(30,70,160); }
            else if (h>13&&x<200) {
                /* rock, with snow on top of the high ones */
                color=(SEALEVEL-y>38&&y<top+9)?WHITE:((x+y)%5==0?COLRGB(100,90,84):COLRGB(134,122,112));
            }
            else if (h>13) { color=(x+y)%4==0?COLRGB(44,92,48):COLRGB(70,124,66); }
            else if (y<top+4) { color=(x>92&&x<140)?COLRGB(205,170,110):(x>=196&&x<250)?COLRGB(200,180,70):COLRGB(60,150,60); }
            else { color=COLRGB(96,66,40); }
            gfx_put_pixel(left+x,y,color);
        }
    }
    gfx_rect_fill(left+271,SEALEVEL-2,4,3,COLRGB(83,173,255)); /* the Mississippi */
    gfx_rect(left-1,SKYTOP-1,CUTW+2,SKYBOTTOM-SKYTOP+2,GRAY);
    draw_cloud(left+66,470,weather.rain[4]);draw_cloud(left+146,456,weather.rain[4]);
    draw_cloud(left+286,462,weather.rain[2]);draw_cloud(left+334,474,weather.rain[1]);
#define CUTARROW(points,colour) for (n=0;n<(int)(sizeof(points)/sizeof(points[0]));n++) { path[n]=points[n]+(n%2?0:left); } curvy_arrow(path,(int)(sizeof(points)/sizeof(points[0]))/2,colour)
    CUTARROW(pacific,ORANGE);CUTARROW(arctic,COLRGB(90,170,255));CUTARROW(gulf,ORANGE);
#undef CUTARROW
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
    static const int westerly[]={ 2,84,26,70,54,86,78,74 };
    static const int dry[]={ 126,92,150,82,172,98,204,92 };
    static const int gulf_air[]={ 232,262,226,236,246,216,238,172,262,150 };
    static const int arctic_air[]={ 196,6,216,24,208,46,222,64 };
    static const int stream[]={ 352,238,346,212,356,180,384,150,408,128 };
    const int* arrows[5];
    int counts[5],n,i,path[10];
    unsigned int colors[5];
    arrows[0]=westerly;counts[0]=4;colors[0]=CYAN;arrows[1]=dry;counts[1]=4;colors[1]=GOLD;
    arrows[2]=gulf_air;counts[2]=5;colors[2]=ORANGE;arrows[3]=arctic_air;counts[3]=4;colors[3]=WHITE;arrows[4]=stream;counts[4]=5;colors[4]=ORANGE;
    for (n=0;n<5;n++) {
        /* a dark one under it so it shows up on every color */
        for (i=0;i<counts[n];i++) { path[2*i]=GRAPHLEFT+arrows[n][2*i]+1;path[2*i+1]=GRAPHTOP+arrows[n][2*i+1]+1; }
        curvy_arrow(path,counts[n],BLACK);
        for (i=0;i<counts[n];i++) { path[2*i]--;path[2*i+1]--; }
        curvy_arrow(path,counts[n],colors[n]);
    }
    add_tip(GRAPHLEFT+2,GRAPHTOP+68,78,20,"Wet Pacific air","It rains on the coast and in the mountains.");
    add_tip(GRAPHLEFT+126,GRAPHTOP+82,80,18,"Dry air","The mountains already took its rain.");
    add_tip(GRAPHLEFT+226,GRAPHTOP+150,34,112,"Warm Gulf air","It brings most of the Midwest's rain.");
    add_tip(GRAPHLEFT+196,GRAPHTOP+4,28,60,"Arctic air","Cold and dry, down from Canada. It makes blizzards in winter and storms in spring.");
    add_tip(GRAPHLEFT+346,GRAPHTOP+126,62,112,"The Gulf Stream","Warm water going up the coast. Ships ride it to Europe.");
    for (n=0;n<MAPTEMPS;n++) { temp_label(GRAPHLEFT+map_temps[n][0],GRAPHTOP+map_temps[n][1],map_temps[n][2]+warmer(map_temps[n][3])); }
}

#endif
