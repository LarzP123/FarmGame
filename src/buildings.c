#ifndef BUILDINGS
#define BUILDINGS

/* Draws one building in its style, any size. Flat walls, straight roofs. Everything counts up from the middle of the front step */

#define ROOFLOW 0
#define ROOFSTEEP 1
#define ROOFWIDE 2      /* sticks out over a porch */
#define ROOFWINDOWS 3   /* steep sides and a flat top */
#define ROOFFRONT 4     /* the triangle faces the street */
#define ROOFSTEPS 5
#define ROOFLEAN 6      /* long in the back */
#define ROOFFLAT 7
#define ROOFDOME 8
#define ROOFCONE 9
#define WALLPLAIN 0
#define WALLBOARDS 1
#define WALLBEAMS 2
#define WALLPOSTS 3
#define WALLLOGS 4
#define WALLSTONE 5
#define BITPORCH 1
#define BITCHIMNEY 2
#define BITCHIMNEYS 4
#define BITSHUTTERS 8
#define BITCORNERS 16
#define BITCOLUMNS 32
#define BITFLOWERS 64
struct look { int roof,wall,rise,peak;unsigned int color,top,trim;int bits; };
/* Begin comma spacing override so lots of rows fit on a line */
const struct look look_table[LOOKKINDS][LOOKERAS]={
    { { ROOFLEAN,WALLBOARDS,14,12,COLRGB(170,150,120),COLRGB(86,70,58),COLRGB(230,224,206),BITCHIMNEY },
      { ROOFFRONT,WALLBOARDS,16,10,COLRGB(236,236,230),COLRGB(80,84,92),COLRGB(250,250,250),BITCOLUMNS },
      { ROOFSTEEP,WALLBOARDS,16,14,COLRGB(120,150,146),COLRGB(92,60,70),COLRGB(240,226,190),BITCHIMNEY+BITPORCH+BITCORNERS } },
    { { ROOFSTEEP,WALLBEAMS,15,15,COLRGB(236,226,200),COLRGB(150,70,50),COLRGB(84,54,34),BITCHIMNEY },
      { ROOFSTEEP,WALLSTONE,16,13,COLRGB(196,184,152),COLRGB(120,64,50),COLRGB(80,110,80),BITSHUTTERS+BITCHIMNEY },
      { ROOFSTEPS,WALLSTONE,18,12,COLRGB(196,132,84),COLRGB(110,60,48),COLRGB(236,226,200),BITSHUTTERS } },
    { { ROOFLOW,WALLPLAIN,12,8,COLRGB(240,240,234),COLRGB(204,172,92),COLRGB(190,50,40),BITCHIMNEYS },
      { ROOFLOW,WALLSTONE,13,8,COLRGB(160,162,160),COLRGB(84,92,104),COLRGB(40,120,70),BITCHIMNEYS },
      { ROOFLOW,WALLBOARDS,19,6,COLRGB(196,206,190),COLRGB(70,80,76),COLRGB(40,130,70),BITCHIMNEYS } },
    { { ROOFWIDE,WALLPOSTS,12,12,COLRGB(226,214,186),COLRGB(126,96,66),COLRGB(110,76,48),BITPORCH },
      { ROOFWIDE,WALLPLAIN,13,11,COLRGB(240,236,224),COLRGB(106,84,74),COLRGB(70,120,190),BITPORCH+BITSHUTTERS },
      { ROOFWINDOWS,WALLPLAIN,16,11,COLRGB(226,212,190),COLRGB(84,98,124),COLRGB(240,236,224),BITCHIMNEYS } },
    { { ROOFDOME,WALLPLAIN,0,20,COLRGB(158,124,82),COLRGB(110,82,52),COLRGB(80,58,38),0 },
      { ROOFLOW,WALLLOGS,12,8,COLRGB(140,102,66),COLRGB(116,88,58),COLRGB(80,58,38),BITCHIMNEYS },
      { ROOFLOW,WALLLOGS,12,8,COLRGB(150,112,74),COLRGB(90,76,62),COLRGB(40,150,170),BITCHIMNEY } },
    { { ROOFLOW,WALLLOGS,12,8,COLRGB(136,100,66),COLRGB(96,74,54),COLRGB(90,60,40),BITCHIMNEYS },
      { ROOFFRONT,WALLBOARDS,14,10,COLRGB(196,186,166),COLRGB(92,84,78),COLRGB(150,60,50),BITPORCH },
      { ROOFFRONT,WALLBOARDS,15,9,COLRGB(110,186,190),COLRGB(80,80,90),COLRGB(240,200,80),BITPORCH+BITCORNERS } },
    { { ROOFLOW,WALLLOGS,12,9,COLRGB(130,92,60),COLRGB(92,150,70),COLRGB(236,232,220),BITCHIMNEY },
      { ROOFSTEEP,WALLBOARDS,14,12,COLRGB(160,48,42),COLRGB(76,70,70),COLRGB(244,244,240),BITCORNERS+BITCHIMNEY },
      { ROOFSTEEP,WALLBOARDS,16,12,COLRGB(230,196,96),COLRGB(130,62,52),COLRGB(248,248,244),BITCORNERS+BITPORCH } },
    { { ROOFSTEEP,WALLLOGS,11,18,COLRGB(150,106,62),COLRGB(100,78,56),COLRGB(214,176,110),0 },
      { ROOFSTEEP,WALLLOGS,12,18,COLRGB(170,120,66),COLRGB(90,72,58),COLRGB(236,206,130),BITPORCH },
      { ROOFSTEEP,WALLLOGS,13,17,COLRGB(96,140,186),COLRGB(92,70,60),COLRGB(248,244,226),BITSHUTTERS+BITFLOWERS } },
    { { ROOFWIDE,WALLBOARDS,12,8,COLRGB(150,160,124),COLRGB(84,72,62),COLRGB(240,236,220),BITPORCH },
      { ROOFWINDOWS,WALLPLAIN,19,7,COLRGB(214,204,170),COLRGB(84,104,84),COLRGB(248,246,236),BITPORCH },
      { ROOFLOW,WALLBOARDS,17,7,COLRGB(244,244,242),COLRGB(60,70,90),COLRGB(40,90,70),BITSHUTTERS } }
};
/* End comma spacing override */

int pen_x,pen_y,pen_s;
void pen_box(int x,int y,int w,int h,unsigned int color) { gfx_rect_fill(pen_x+x*pen_s,pen_y+y*pen_s,w*pen_s,h*pen_s,color); }
unsigned int tone(unsigned int color,int percent) { return COLRGB((int)((color>>16)&255)*percent/100,(int)((color>>8)&255)*percent/100,(int)(color&255)*percent/100); }
/* a triangle, as wide as w at the bottom and top wide on top */
void pen_roof(int mid,int y,int w,int top,int h,unsigned int color) { int n,wide;for (n=0;n<h;n++) { wide=w-(w-top)*n/bigger(h-1,1);pen_box(mid-wide/2,y-1-n,wide,1,color); } }

void draw_wall(int left,int rise,int w,int wall,unsigned int color,unsigned int trim) {
    int n,k;
    unsigned int dark=tone(color,82);
    pen_box(left,-rise,w,rise,color);
    if (wall==WALLBOARDS) { for (n=3;n<rise;n+=3) { pen_box(left,-n,w,1,tone(color,90)); } }
    if (wall==WALLLOGS) { for (n=1;n<rise;n+=3) { pen_box(left-1,-n-1,w+2,1,dark); } }
    if (wall==WALLPOSTS) { for (n=0;n<w;n+=4) { pen_box(left+n,-rise,1,rise,trim); } }
    if (wall==WALLSTONE) { for (n=1;n<rise;n+=3) { for (k=n%2*3;k<w-2;k+=6) { pen_box(left+k,-n-1,3,1,dark); } } }
    if (wall==WALLBEAMS) {
        for (n=0;n<=4;n++) { pen_box(left+(w-1)*n/4,-rise,1,rise,trim); }
        pen_box(left,-rise,w,1,trim);pen_box(left,-rise/2,w,1,trim);
        for (n=0;n<rise/2;n++) { pen_box(left+n*(w/4)/(rise/2),-rise+n,1,1,trim);pen_box(left+w-1-n*(w/4)/(rise/2),-rise+n,1,1,trim); }
    }
}
/* what hangs over the door of a shop, 9 by 6 */
void draw_shop_sign(int kind,int x,int y) {
    pen_box(x-6,y-1,12,8,plot_table[kind].roof);pen_box(x-5,y,10,6,plot_table[kind].wall);
    switch (kind) {
        case PLOTSMITHY: { pen_box(x-3,y+1,6,2,BLACK);pen_box(x-1,y+3,2,2,BLACK);break; }
        case PLOTBANK: { pen_box(x-2,y+1,4,4,GOLD);break; }
        case PLOTDOCTOR: { pen_box(x-1,y,2,6,RED);pen_box(x-3,y+2,6,2,RED);break; }
        case PLOTSTORE: { pen_box(x-3,y+1,6,4,COLRGB(150,100,50));pen_box(x-3,y+2,6,1,BLACK);break; }
        case PLOTMILL: { pen_box(x-3,y+1,2,4,GOLD);pen_box(x,y+1,2,4,GOLD);break; }
        case PLOTTAVERN: { pen_box(x-2,y+1,4,4,COLRGB(250,210,80));pen_box(x-2,y+1,4,1,WHITE);pen_box(x+2,y+2,1,2,WHITE);break; }
        case PLOTCOFFINS: { pen_box(x-1,y+1,3,4,COLRGB(170,120,80));break; }
        case PLOTPAPER: { pen_box(x-3,y+1,6,4,WHITE);pen_box(x-2,y+2,4,1,BLACK);pen_box(x-2,y+4,3,1,BLACK);break; }
    }
}
/* two boards on a post, since one doesn't fit the words */
void draw_for_sale(int x) {
    int size=bigger(pen_s*2/5,1);
    pen_box(x-1,-14,2,14,COLRGB(110,80,50));
    gfx_rect_fill(pen_x+x*pen_s-18*size,pen_y-24*pen_s,36*size,20*size,WHITE);gfx_rect(pen_x+x*pen_s-18*size,pen_y-24*pen_s,36*size,20*size,RED);
    if (size>1) { gfx_draw_big_string(pen_x+x*pen_s-12*size,pen_y-24*pen_s+2*size,"FOR",size,RED);gfx_draw_big_string(pen_x+x*pen_s-16*size,pen_y-24*pen_s+11*size,"SALE",size,RED);return; }
    gfx_draw_raw(pen_x+x*pen_s-12,pen_y-24*pen_s+2,"FOR",RED);gfx_draw_raw(pen_x+x*pen_s-16,pen_y-24*pen_s+11,"SALE",RED);
}
void draw_cross(int x,int y,unsigned int color) { pen_box(x,y-7,1,7,color);pen_box(x-2,y-5,5,1,color); }
void draw_ashes() { int n;for (n=0;n<8;n++) { pen_box(-18+n*5,-7-(n*7%5),6,7+(n*7%5),n%2?COLRGB(50,46,46):COLRGB(90,84,80)); } }

/* a wheel when it's on the river and sails when it isn't. wide is how far out the wall is */
int river_side(int n);
void draw_mill(const struct building* p,int wide,int top) {
    int n,side=river_side((int)(p-world.plot));
    const unsigned int wood=COLRGB(126,90,56),dark=COLRGB(90,62,40);
    if (side) {
        side=side<0?-wide-5:wide+5;
        for (n=0;n<15;n++) { int w=n<5?5+n*2:n>9?5+(14-n)*2:14;pen_box(side-w/2,-14+n,w,1,wood); }
        pen_box(side-1,-14,2,15,dark);pen_box(side-7,-7,14,2,dark);return;
    }
    for (n=2;n<13;n++) { pen_box(n,top-n,2,2,wood);pen_box(-n-1,top-n,2,2,wood);pen_box(n,top+n-1,2,2,wood);pen_box(-n-1,top+n-1,2,2,wood); }
    pen_box(-1,top-1,3,3,dark);
}

/* a church goes by what they believe and where they're from. The small ones out of logs are the early ones */
void draw_church(const struct building* p) {
    const struct sect *s=p->sect?&world.sect[p->sect-1]:NULL;
    int creed=p->style%10,folk=p->style/10%10,n,w=28,rise=17,early=bigger(p->built,p->redone)<1815;
    unsigned int stone=COLRGB(150,152,150),white=COLRGB(240,240,236),brick=COLRGB(168,74,58),wall,roof=COLRGB(86,86,104);
    if (early||creed==CREEDOWN) {
        /* one room, and the cross is two sticks */
        wall=creed==CREEDOWN?COLRGB(150,60,50):COLRGB(144,104,68);
        draw_wall(-13,14,26,creed==CREEDOWN?WALLBOARDS:WALLLOGS,wall,white);pen_roof(0,-14,30,2,12,COLRGB(90,74,60));
        if (creed!=CREEDREFORMED) { draw_cross(0,-25,creed==CREEDOWN?GOLD:COLRGB(60,40,26)); } else { pen_box(-3,-31,6,6,white); }
        pen_box(-3,-9,6,9,COLRGB(70,44,30));pen_box(-10,-10,4,5,COLRGB(250,220,110));pen_box(6,-10,4,5,COLRGB(250,220,110));
    } else if (creed==CREEDCATHOLIC&&folk==KINDEAST) {
        /* two towers with green onions on */
        wall=brick;draw_wall(-10,20,20,WALLSTONE,wall,white);pen_roof(0,-20,22,2,9,COLRGB(92,120,100));
        for (n=-1;n<=1;n+=2) {
            draw_wall(n*14-4,27,8,WALLSTONE,wall,white);pen_box(n*14-5,-29,10,2,white);pen_box(n*14-4,-33,8,4,COLRGB(80,150,120));pen_box(n*14-5,-32,10,2,COLRGB(80,150,120));
            pen_box(n*14-2,-35,4,2,COLRGB(80,150,120));draw_cross(n*14-1,-35,GOLD);pen_box(n*14-1,-22,2,6,COLRGB(250,220,110));
        }
        pen_box(-3,-17,6,6,COLRGB(250,200,90));pen_box(-3,-9,6,9,COLRGB(60,40,30));
    } else if (creed==CREEDCATHOLIC&&folk==IRISH) {
        draw_wall(-15,17,22,WALLSTONE,stone,white);pen_roof(-4,-17,26,2,13,COLRGB(74,84,96));draw_wall(6,26,9,WALLSTONE,tone(stone,94),white);pen_roof(10,-26,11,1,11,COLRGB(74,84,96));
        draw_cross(10,-36,white);pen_box(9,-42,1,1,white);pen_box(11,-42,1,1,white);pen_box(9,-40,1,1,white);pen_box(11,-40,1,1,white);
        for (n=0;n<3;n++) { pen_box(-13+n*6,-12,2,7,n%2?COLRGB(90,180,110):COLRGB(250,220,110)); }
        pen_box(8,-9,5,9,COLRGB(40,90,60));
    } else if (creed==CREEDCATHOLIC) {
        /* French, or a mission: white, and the little tower sits on the roof */
        wall=folk==GERMAN?COLRGB(214,190,140):white;draw_wall(-14,rise,w,folk==GERMAN?WALLSTONE:WALLPLAIN,wall,white);pen_roof(0,-rise,34,4,14,COLRGB(120,70,60));
        pen_box(-3,-39,6,10,wall);pen_box(-1,-37,2,4,COLRGB(60,60,80));pen_roof(0,-39,10,1,6,COLRGB(120,70,60));draw_cross(0,-44,GOLD);
        pen_box(-2,-24,4,4,COLRGB(110,170,230));pen_box(-3,-10,6,10,COLRGB(90,50,36));for (n=0;n<2;n++) { pen_box(-11+n*18,-12,4,7,COLRGB(250,220,110)); }
    } else if (creed==CREEDLUTHERAN&&folk==KINDNORDIC) {
        /* roofs on roofs on roofs */
        wall=COLRGB(112,72,48);draw_wall(-14,11,w,WALLPOSTS,wall,tone(wall,80));pen_roof(0,-11,34,22,6,COLRGB(66,52,46));pen_box(-8,-23,16,7,wall);pen_roof(0,-22,24,10,7,COLRGB(66,52,46));
        pen_box(-3,-34,6,6,wall);pen_roof(0,-33,12,1,10,COLRGB(66,52,46));draw_cross(0,-42,GOLD);pen_box(-3,-8,6,8,COLRGB(200,60,50));pen_box(-11,-8,4,4,COLRGB(250,220,110));pen_box(7,-8,4,4,COLRGB(250,220,110));
    } else if (creed==CREEDLUTHERAN) {
        /* brick, and one steeple you can see from the next town */
        draw_wall(-14,rise,w,WALLSTONE,brick,white);pen_roof(0,-rise,32,2,10,roof);draw_wall(-5,27,10,WALLSTONE,tone(brick,92),white);pen_box(-6,-28,12,1,white);pen_roof(0,-28,11,1,17,COLRGB(70,110,96));
        draw_cross(0,-44,GOLD);pen_box(-2,-25,5,5,white);pen_box(0,-24,1,2,BLACK);pen_box(0,-23,2,1,BLACK);pen_box(-3,-9,6,9,COLRGB(60,40,30));
        for (n=0;n<2;n++) { pen_box(-12+n*20,-13,4,8,COLRGB(250,220,110)); }
    } else if (creed==CREEDANGLICAN) {
        /* a square tower, in case of knights */
        draw_wall(-16,15,24,WALLSTONE,stone,white);pen_roof(-4,-15,27,6,9,COLRGB(110,70,60));draw_wall(4,29,12,WALLSTONE,tone(stone,94),white);
        for (n=0;n<4;n+=1) { pen_box(4+n*3+(n>1),-32,2,3,tone(stone,94)); }
        pen_box(9,-42,1,10,BLACK);pen_box(10,-42,7,5,WHITE);pen_box(13,-42,1,5,RED);pen_box(10,-40,7,1,RED);
        pen_box(7,-9,6,9,COLRGB(70,44,30));pen_box(8,-24,4,6,COLRGB(110,170,230));for (n=0;n<3;n++) { pen_box(-14+n*6,-11,3,6,COLRGB(110,170,230)); }
    } else if (creed==CREEDBAPTIST) {
        draw_wall(-12,17,24,WALLBOARDS,white,white);pen_roof(0,-17,26,2,10,COLRGB(70,74,92));draw_wall(-17,21,8,WALLBOARDS,white,white);draw_wall(9,26,8,WALLBOARDS,white,white);
        pen_roof(-13,-21,10,1,6,COLRGB(70,74,92));pen_roof(13,-26,10,1,8,COLRGB(70,74,92));draw_cross(13,-33,COLRGB(60,60,70));pen_box(-4,-10,8,10,RED);pen_box(0,-10,1,10,tone(RED,60));
        pen_box(-3,-19,6,5,COLRGB(170,110,220));pen_box(-15,-14,4,6,COLRGB(250,220,110));pen_box(11,-14,4,6,COLRGB(250,220,110));
    } else {
        /* no cross and no color. There was a meeting about the clock */
        draw_wall(-14,18,w,WALLBOARDS,white,white);pen_roof(0,-18,32,2,9,COLRGB(80,84,92));for (n=0;n<4;n++) { pen_box(-13+n*8,-18,2,18,COLRGB(250,250,250));pen_box(-11+n*8,-18,1,18,COLRGB(200,204,206)); }
        pen_box(-5,-35,10,9,white);pen_box(-2,-33,4,4,GRAY);pen_box(-6,-36,12,1,COLRGB(80,84,92));pen_box(-3,-41,6,5,white);pen_roof(0,-41,8,1,3,COLRGB(80,84,92));pen_box(0,-48,1,5,BLACK);pen_box(-2,-47,5,1,GOLD);
        pen_box(-3,-10,6,10,COLRGB(40,60,50));
    }
    if (s==NULL) { pen_box(-5,-7,10,2,COLRGB(130,90,50));pen_box(-5,-4,10,2,COLRGB(130,90,50)); }
}

void draw_town_house(const struct building* p) {
    const struct look *l=&look_table[style_kind(p->style)][style_era(p->style)];
    int kind=p->used-1,n,w=kind==PLOTHOUSE?28:38,rise=l->rise+(kind==PLOTHOUSE?0:4),left=-w/2,roof=l->roof,peak=l->peak,dark=p->closed||!p->owner,light=dark?COLRGB(40,40,50):COLRGB(250,220,110),mid=0;
    unsigned int wall=p->brick&&l->wall!=WALLBEAMS?(style_kind(p->style)==GERMAN?COLRGB(206,176,120):COLRGB(168,74,58)):l->color,trim=look_table[style_trim(p->style)][style_era(p->style)].trim;
    if (style_trim(p->style)==style_kind(p->style)) { trim=l->trim; }
    if (roof==ROOFDOME&&kind!=PLOTHOUSE) { roof=ROOFLOW;rise=14;peak=8; }
    if (roof==ROOFDOME&&home_area()==AREAPLAINS) { roof=ROOFCONE; }
    if (roof==ROOFDOME) {
        for (n=0;n<18;n++) { int wide=30-n*n*22/324;pen_box(-wide/2,-1-n,wide,1,n%5==4?tone(wall,78):wall); }
        for (n=-10;n<=10;n+=5) { pen_box(n,-14,1,14,tone(wall,78)); }
        pen_box(-3,-9,6,9,COLRGB(50,36,26));pen_box(-2,-22,3,3,COLRGB(170,170,170));return;
    }
    if (roof==ROOFCONE) {
        wall=COLRGB(214,190,150);pen_roof(0,0,26,3,30,wall);pen_box(-3,-34,1,5,COLRGB(90,60,40));pen_box(0,-35,1,6,COLRGB(90,60,40));pen_box(2,-34,1,5,COLRGB(90,60,40));
        for (n=-1;n<=1;n++) { pen_box(n*6-1,-6,3,2,RED); }
        pen_box(-2,-9,4,9,COLRGB(50,36,26));return;
    }
    /* shops in English towns put up a big flat front and hope nobody walks around it */
    if (plot_table[kind].shop&&(style_kind(p->style)==KINDENGLISH||style_kind(p->style)==KINDAMERICA)&&p->built>=1840) { roof=ROOFFLAT; }
    if (kind==PLOTCOURT||kind==PLOTBANK) { wall=p->brick?wall:COLRGB(230,226,210);roof=kind==PLOTCOURT?ROOFFRONT:ROOFFLAT; }
    draw_wall(left,rise,w,p->brick&&l->wall!=WALLBEAMS?WALLSTONE:kind==PLOTCOURT||kind==PLOTBANK?WALLPLAIN:l->wall,wall,l->wall==WALLBEAMS||l->wall==WALLPOSTS?l->trim:trim);
    if (roof==ROOFSTEEP||roof==ROOFLOW) { pen_roof(0,-rise,w+4,roof==ROOFLOW?w-8:2,peak,l->top); }
    if (roof==ROOFWIDE) { pen_roof(0,-rise+2,w+10,w-12,peak,l->top); }
    if (roof==ROOFLEAN) { mid=-4;for (n=0;n<peak;n++) { pen_box(left-2+n*(w/2-3)/peak,-rise-1-n,w+4-n*(w/2-3)/peak-n*(w/2+3)/peak,1,l->top); } }
    if (roof==ROOFWINDOWS) {
        pen_roof(0,-rise,w+4,w-6,peak,l->top);pen_box(-w/2+2,-rise-peak-1,w-4,1,tone(l->top,70));
        for (n=-1;n<=1;n+=2) { pen_box(n*8-2,-rise-peak+2,5,peak-4,trim);pen_box(n*8-1,-rise-peak+3,3,peak-6,light); }
    }
    if (roof==ROOFFRONT) { pen_roof(0,-rise,w+4,2,peak,l->top);pen_roof(0,-rise,w-2,2,peak-2,tone(wall,94)); }
    if (roof==ROOFSTEPS) { for (n=0;n<4;n++) { pen_box(left+n*4,-rise-3-n*3,w-n*8,3,n%2?tone(wall,94):wall);pen_box(left+n*4,-rise-3-n*3,w-n*8,1,trim); } }
    if (roof==ROOFFLAT) { pen_box(left-1,-rise-8,w+2,8,wall);pen_box(left-2,-rise-9,w+4,2,trim); }
    if (l->bits&BITCHIMNEY&&roof!=ROOFFLAT) { pen_box(mid-2,-rise-peak-3,4,6,COLRGB(120,70,60)); }
    if (l->bits&BITCHIMNEYS&&roof!=ROOFFLAT) { pen_box(left+1,-rise-peak-1,3,5,COLRGB(110,104,100));pen_box(-left-4,-rise-peak-1,3,5,COLRGB(110,104,100)); }
    if (l->bits&BITCORNERS) { pen_box(left,-rise,1,rise,trim);pen_box(-left-1,-rise,1,rise,trim); }
    /* windows, one floor or two */
    for (n=rise>=17?0:1;n<2;n++) {
        int k,top=n?-10:-rise+2;
        for (k=-1;k<=1;k+=2) {
            int at=k*(w/2-6)-2;
            if (l->bits&BITSHUTTERS) { pen_box(at-2,top,8,5,trim); }
            pen_box(at,top,4,5,light);if (dark) { pen_box(at-1,top+1,6,1,COLRGB(130,90,50));pen_box(at-1,top+3,6,1,COLRGB(130,90,50)); }
            if (l->bits&BITFLOWERS) { pen_box(at-1,top+5,2,1,RED);pen_box(at+2,top+5,2,1,GOLD); }
        }
    }
    pen_box(-3,-9,6,9,tone(trim,62));pen_box(1,-5,1,1,GOLD);
    if (l->bits&BITPORCH||(kind==PLOTTAVERN&&!(l->bits&BITCOLUMNS))) { pen_box(left-3,-12,w+6,2,roof==ROOFWIDE?l->top:tone(trim,90));for (n=0;n<4;n++) { pen_box(left-2+n*(w+2)/3,-10,1,10,trim); } }
    if (l->bits&BITCOLUMNS||kind==PLOTCOURT||kind==PLOTBANK) { for (n=0;n<4;n++) { pen_box(left+1+n*(w-4)/3,-rise,2,rise,COLRGB(250,250,246)); } }
    if (kind==PLOTCOURT) { pen_box(-4,-rise-peak-6,8,8,COLRGB(236,232,216));pen_roof(0,-rise-peak-6,10,1,5,COLRGB(90,130,110));pen_box(0,-rise-peak-17,1,6,BLACK);pen_box(1,-rise-peak-17,6,3,coin==COINPOUNDS?RED:COLRGB(60,90,190)); }
    if (kind==PLOTSCHOOL) { pen_box(-4,-rise-peak-5,8,6,trim);pen_box(-1,-rise-peak-4,3,3,GOLD);pen_roof(0,-rise-peak-5,10,1,4,l->top); }
    if (kind==PLOTJAIL) { for (n=0;n<3;n++) { pen_box(left+4+n*2,-10,1,5,BLACK);pen_box(-left-8+n*2,-10,1,5,BLACK); } }
    if (kind==PLOTSMITHY&&!dark) { pen_box(-left-7,-rise-peak-4,4,12,COLRGB(70,70,76));pen_box(-left-6,-rise-peak-8,4,3,COLRGB(170,170,170)); }
    if (kind==PLOTMILL) { draw_mill(p,w/2,-rise-peak-2); }
    if (plot_table[kind].shop||kind==PLOTBANK) { draw_shop_sign(kind,0,roof==ROOFFLAT?-rise-6:-rise+1); }
    if (p->shape<40) { pen_box(left+5,-rise-4,5,3,COLRGB(50,56,50));pen_box(-left-8,-4,4,4,COLRGB(50,50,50)); }
    if (p->closed) { draw_for_sale(0); }
}

/* from across town: a wall, a roof, a door, and the one thing that tells you what it is */
void draw_plain_church(const struct building* p) {
    int creed=p->style%10,folk=p->style/10%10,n;
    unsigned int wall=COLRGB(240,240,236),roof=COLRGB(86,86,104),cross=GOLD;
    if (bigger(p->built,p->redone)<1815||creed==CREEDOWN) {
        pen_box(-12,-13,24,13,creed==CREEDOWN?COLRGB(150,60,50):COLRGB(144,104,68));pen_roof(0,-13,28,2,11,COLRGB(90,74,60));
        pen_box(-3,-8,6,8,COLRGB(70,44,30));if (creed!=CREEDREFORMED) { draw_cross(0,-23,creed==CREEDOWN?GOLD:COLRGB(60,40,26)); } return;
    }
    if (creed==CREEDCATHOLIC) { wall=folk==KINDEAST?COLRGB(168,74,58):folk==IRISH?COLRGB(150,152,150):folk==GERMAN?COLRGB(214,190,140):wall;roof=folk==KINDEAST?COLRGB(80,150,120):folk==IRISH?roof:COLRGB(120,70,60); }
    if (creed==CREEDLUTHERAN) { wall=folk==KINDNORDIC?COLRGB(112,72,48):COLRGB(168,74,58);roof=folk==KINDNORDIC?COLRGB(66,52,46):COLRGB(70,110,96); }
    if (creed==CREEDANGLICAN) { wall=COLRGB(150,152,150);roof=COLRGB(110,70,60); }
    pen_box(-13,-15,26,15,wall);pen_roof(0,-15,30,4,9,roof);
    if (creed==CREEDCATHOLIC&&folk==KINDEAST) { for (n=-1;n<=1;n+=2) { pen_box(n*13-4,-26,8,26,wall);pen_box(n*13-4,-31,8,5,roof);draw_cross(n*13-1,-31,cross); } }
    else if (creed==CREEDANGLICAN) { pen_box(4,-28,11,28,wall);pen_box(4,-31,3,3,wall);pen_box(12,-31,3,3,wall); }
    else if (creed==CREEDREFORMED) { pen_box(-4,-34,8,14,wall);pen_roof(0,-34,10,1,4,roof); }
    else { pen_box(-4,-28,8,28,wall);pen_roof(0,-28,10,1,creed==CREEDLUTHERAN?12:7,roof);draw_cross(0,creed==CREEDLUTHERAN?-39:-34,cross); }
    pen_box(-3,-8,6,8,COLRGB(70,44,30));
}
void draw_plain_house(const struct building* p) {
    const struct look *l=&look_table[style_kind(p->style)][style_era(p->style)];
    int kind=p->used-1,n,w=kind==PLOTHOUSE?26:36,rise=kind==PLOTHOUSE?12:16,peak=smaller(l->peak,12),roof=l->roof;
    unsigned int wall=p->brick&&l->wall!=WALLBEAMS?(style_kind(p->style)==GERMAN?COLRGB(206,176,120):COLRGB(168,74,58)):l->color;
    if (roof==ROOFDOME&&kind==PLOTHOUSE) {
        if (home_area()==AREAPLAINS) { pen_roof(0,0,24,2,28,COLRGB(214,190,150)); } else { pen_roof(0,0,28,14,16,l->color); }
        pen_box(-2,-8,5,8,COLRGB(50,36,26));return;
    }
    if (kind==PLOTCOURT||kind==PLOTBANK) { wall=p->brick?wall:COLRGB(230,226,210); }
    pen_box(-w/2,-rise,w,rise,wall);
    if (kind==PLOTBANK) { pen_box(-w/2-1,-rise-7,w+2,7,tone(wall,86)); }
    else if (roof==ROOFSTEPS) { for (n=0;n<3;n++) { pen_box(-w/2+n*5,-rise-4-n*4,w-n*10,4,wall); } }
    else { pen_roof(0,-rise,w+(roof==ROOFWIDE?8:4),roof==ROOFWINDOWS||roof==ROOFLOW||roof==ROOFWIDE?w-10:2,roof==ROOFSTEEP?peak:smaller(peak,9),l->top); }
    pen_box(-3,-8,6,8,tone(l->trim,60));
    if (kind==PLOTHOUSE) { for (n=-1;n<=1;n+=2) { pen_box(n*8-2,-8,4,4,p->closed||!p->owner?COLRGB(40,40,50):COLRGB(250,220,110)); } }
    if (kind==PLOTCOURT) { pen_box(0,-rise-20,1,12,BLACK);pen_box(1,-rise-20,8,5,coin==COINPOUNDS?RED:COLRGB(60,90,190)); }
    if (kind==PLOTSCHOOL) { pen_box(-4,-rise-14,8,7,wall);pen_box(-1,-rise-12,3,3,GOLD); }
    if (kind==PLOTMILL) { draw_mill(p,w/2,-rise-12); }
    if (plot_table[kind].shop) { draw_shop_sign(kind,0,-rise+1); }
    if (p->closed) { draw_for_sale(0); }
}

void draw_worksite(const struct building* p);
/* x is the middle and y is the ground. s is how big. In the town they're plain, and up close they've got everything */
void draw_building(int x,int y,int s,const struct building* p) {
    pen_x=x;pen_y=y;pen_s=s;
    if (p->used-1==PLOTASHES) { draw_ashes(); } else if (p->used-1>PLOTASHES) { draw_worksite(p); } else if (s==1&&p->used-1==PLOTCHURCH) { draw_plain_church(p); } else if (s==1) { draw_plain_house(p); } else if (p->used-1==PLOTCHURCH) { draw_church(p); } else { draw_town_house(p); }
}

#endif
