#ifndef NATIONSCREEN
#define NATIONSCREEN

#include "usmap.c"
void print_issues(int year);

/*
The Nation screens: the country your farm is in. The Town menu has a Nation button, and so do the tabs.
- Map: the real shape of the country and every state there is by 1912, with lines only where countries meet and where
  the states end. Indian land is darker, stripes mean slavery is legal there, and a red line means there's fighting.
- Tension: how angry the North and the South are, and how many free and slave states there are.
- Wars: every war so far, newest first, and how it came out.
- Taxes: the tariff, what wars did to prices back east, and the federal tax on every farm.
- Weather: the same map, colored by this year's rain, with who has what around the edges.
- Rain: the rain here and on the Plains every year, with the El Nino and La Nina years along the bottom.
- State Lines shows or hides the lines between the states on both maps. They're off to start.
*/

#define NATIONVIEWS 6
#define NATIONWEATHER 1
#define NATIONMAP 2
#define NATIONTENSION 3
#define NATIONWARS 4
#define NATIONTAXES 5
#define NATIONRAIN 6
#define NATIONSTATELINES (NATIONVIEWS+1) /* not a view: it shows or hides the lines between the states */
#define NATIONGOODS (NATIONVIEWS+2)      /* supply and demand on the map */
#define NATIONOPTIONS (NATIONVIEWS+3)
#define MAPCOLS 11
#define MAPROWS 8
#define WARROWS 26
#define WARNAMELEN 27   /* letters that fit between the years and how it came out */
#define WAROUTLEN 25    /* and from there to the edge of the screen */

const char* nation_labels[NATIONOPTIONS]={ "Back","Weather","Map","Public issues","Politics & wars","Taxes","Culture","State Lines","Supply & demand" };
const char* nation_abouts[NATIONOPTIONS]={
    "Back to town",
    "Every state and territory, and who has it",
    "The North, the South and slavery",
    "Every war so far",
    "The tariff, war prices and federal taxes",
    "This year's rain all over the country",
    "The rain every year, and El Nino",
    "Show or hide the lines between the states"
};
int map_state_lines=0; /* 1 when the maps show where every state ends, not just the countries */
const unsigned int owner_colors[OWNERS]={ BLUE,MAGENTA,ORANGE,OLIVE,CYAN,RED,GOLD,GRAY,YELLOW,GREEN,BROWN,WHITE,CYAN,GOLD,RED };

/* ─── words ─────────────────────────────────────────────────────── */

/* how many years the country has numbers for, from 1800 */
int nation_points(int year) {
    return keep_between(year-1800+1,1,NATIONYEARS);
}

/* how a war came out, the way the list says it */
const char* outcome_text(int slot) {
    int kind=nation.conflict_kind[slot],out=nation.conflict_out[slot];
    if (nation.conflict_end[slot]==0) { return "Still going"; }
    if (out==OUTDRAW) { return "Nobody won"; }
    if (out==OUTDETROIT) { return "Britain kept Michigan"; }
    if (out==OUTOREGON) { return "The US got Oregon"; }
    if (out==OUTPEACE) { return "The South left"; }
    if (kind==CWOUNDED) { return "A massacre"; }
    if (kind==CCIVIL) { return (out==OUTWON)?"The Union won":"The South won"; }
    if (kind==CNORTHWAR) { return (out==OUTWON)?"They came back":"They stayed gone"; }
    if (conflict_table[kind].kind==CONFLICTNATIVE) { return (out==OUTWON)?"Forced off their land":"Kept their land"; }
    return (out==OUTWON)?"The US won":"The US lost";
}

/* "1812-1815", "1861-" while it's going */
void war_years(char* text,int slot) {
    text[0]='\0';
    text_add_int(text,nation.conflict_start[slot]);
    if (nation.conflict_end[slot]==0) { text_add(text,"-");return; }
    if (nation.conflict_end[slot]!=nation.conflict_start[slot]) { text_add(text,"-");text_add_int(text,nation.conflict_end[slot]); }
}

/* "24 states: 14 free and 10 slave. 3 territories. 1 war going." */
void states_line(char* text) {
    int wars=wars_going();
    text[0]='\0';
    text_add_int(text,states_paying());text_add(text," ");text_add(text,tr("states"));text_add(text,": ");
    text_add_int(text,count_states(0));text_add(text," ");text_add(text,tr("free and"));text_add(text," ");
    text_add_int(text,count_states(1));text_add(text," ");text_add(text,tr("slave"));text_add(text,". ");
    text_add_int(text,count_frontier());text_add(text," ");text_add(text,tr("territories and Indian lands"));text_add(text,". ");
    text_add_int(text,wars);text_add(text," ");text_add(text,tr((wars==1)?"war going":"wars going"));text_add(text,".");
}

/* "Tension is 35 out of 100." and what happens next */
void tension_line(char* text) {
    text[0]='\0';
    text_add(text,tr("Tension is"));text_add(text," ");text_add_int(text,nation.tension);text_add(text," ");text_add(text,tr("out of 100."));
    text_add(text," ");
    if (nation.split==SPLITWAR||nation.split==SPLITPEACE) { text_add(text,tr("The South left the Union."));return; }
    if (nation.split==SPLITNORTH) { text_add(text,"The ");text_add(text,owner_name(OWNERNORTH));text_add(text," left the Union.");return; }
    if (nation.happened[THINGFREEDOM]) { text_add(text,tr("Slavery is over in the US."));return; }
    if (nation.tension>=80) { text_add(text,tr("The South could leave the Union any year now."));return; }
    if (nation.tension>=50) { text_add(text,tr("Congress can hardly agree on anything."));return; }
    text_add(text,tr("Things are calm for now."));
}

/* "Every farm pays $1.2 in federal taxes this year. The tariff is 25%." */
void tax_line(char* text) {
    text[0]='\0';
    text_add(text,tr(home_foreign()?"Every farm in the US pays US$":"Every farm pays $"));text_add_tenths(text,town_dollars(nation.tax));text_add(text," ");
    text_add(text,tr("in federal taxes this year."));text_add(text," ");
    if (town_dollars(nation.tax)!=nation.tax) {
        text_add(text,tr("With price changes taken out that's $"));text_add_tenths(text,nation.tax);text_add(text,". ");
    }
    text_add(text,tr("The tariff is"));text_add(text," ");text_add_int(text,nation.tariff);text_add(text,"%.");
    if (nation.war_extra>0) {
        text_add(text," ");text_add(text,tr("Wars have prices back east up"));text_add(text," ");
        text_add_int(text,nation.war_extra/10);text_add(text,"%.");
    }
}

const char* tension_about="Tension goes up when slave states and free states come in unevenly, when there's new land in the West to fight over, and around elections. Compromises bring it down.";
const char* taxes_about="The country splits what it spends over all its states, so more states means less for each farm. Wars and the debt they leave make it more. The higher the tariff, the pricier things have to get before merchants ship them in from back east.";
const char* wars_about="Wars push prices back east up, and they take years to come back down. Farm workers leave to fight, and the armies buy food.";

/* ─── terminal ──────────────────────────────────────────────────── */

int region_at(int col,int row) {
    int n;
    for (n=0;n<REGIONS;n++) { if (region_table[n].col==col&&region_table[n].row==row) { return n; } }
    return NOREGION;
}

/* a letter grid: OH# is a state, IN+ a territory, WI. Indian land, lowercase isn't in the US */
void print_nation_map() {
    char line[120],text[300];
    int row,col,region,look,owner,n,any;
    say("# state, + territory, . Indian land, s slavery legal, ! fighting, * your farm. Lowercase isn't in the US.\n");
    for (row=0;row<MAPROWS;row++) {
        line[0]='\0';
        for (col=0;col<MAPCOLS;col++) {
            region=region_at(col,row);
            if (region==NOREGION) { text_add(line,"      ");continue; }
            look=(nation.part_of[region]!=NOREGION)?nation.part_of[region]:region;
            text[0]=region_table[region].abbr[0];text[1]=region_table[region].abbr[1];
            if (nation.owner[look]!=OWNERUS) { text[0]=(char)(text[0]-'A'+'a');text[1]=(char)(text[1]-'A'+'a'); }
            text[2]=(nation.status[look]==STATUSSTATE)?'#':((nation.status[look]==STATUSTERRITORY)?'+':'.');
            text[3]=(nation.slave[look]&&nation.status[look]!=STATUSNATIVE)?'s':' ';
            text[4]=nation.fighting[region]?'!':((region==home_region())?'*':' ');
            text[5]=' ';text[6]='\0';
            text_add(line,text);
        }
        text_add(line,"\n");
        print_text(line);
    }
    for (owner=1;owner<OWNERS;owner++) {
        text[0]='\0';any=0;
        text_add(text,tr(owner_name(owner)));text_add(text,":");
        for (n=0;n<REGIONS;n++) {
            if (nation.owner[n]==owner&&nation.part_of[n]==NOREGION) { text_add(text," ");text_add(text,region_table[n].abbr);any=1; }
        }
        if (any) { text_add(text,"\n");print_text(text); }
    }
    states_line(text);print_text(text);say("\n");
}

void print_nation_tension(int year) {
    char text[300];
    int n,count=nation_points(year);
    tension_line(text);print_text(text);say("\n");
    for (n=bigger(count-10,0);n<count;n++) {
        text[0]='\0';text_add_int(text,1800+n);text_add(text,": ");
        text_add(text,tr("tension"));text_add(text," ");text_add_int(text,nation.past_tension[n]);text_add(text,", ");
        text_add_int(text,nation.past_free[n]);text_add(text," ");text_add(text,tr("free"));text_add(text,", ");
        text_add_int(text,nation.past_slave[n]);text_add(text," ");text_add(text,tr("slave"));text_add(text,"\n");
        print_text(text);
    }
    say(tension_about);say("\n");
}

void print_nation_wars() {
    char text[300];
    int n;
    if (nation.conflict_count==0) { say("No wars yet.\n");return; }
    for (n=nation.conflict_count-1;n>=0;n--) {
        war_years(text,n);text_add(text,"  ");text_add(text,tr(conflict_title(n)));
        text_add(text,": ");text_add(text,tr(outcome_text(n)));text_add(text,"\n");
        print_text(text);
    }
    say(wars_about);say("\n");
}

void print_nation_taxes(int year) {
    char text[300];
    int n,count=nation_points(year);
    tax_line(text);print_text(text);say("\n");
    for (n=bigger(count-10,0);n<count;n++) {
        text[0]='\0';text_add_int(text,1800+n);text_add(text,": ");
        text_add(text,tr("tariff"));text_add(text," ");text_add_int(text,nation.past_tariff[n]);text_add(text,"%, ");
        text_add(text,tr("war prices"));text_add(text," +");text_add_int(text,nation.past_war[n]/10);text_add(text,"%, ");
        text_add(text,tr("tax"));text_add(text," $");text_add_tenths(text,nation.past_tax[n]);text_add(text,"\n");
        print_text(text);
    }
    say(taxes_about);say("\n");
}

/* ─── weather ───────────────────────────────────────────────────── */

/* what this year's rain is like in one part of the country */
const char* rain_word(int area) {
    int rain=weather.rain[area];
    if (area==AREAPLAINS&&weather.dust>0) { return "Dust storms"; }
    if (rain<DROUGHTRAIN) { return "Drought"; }
    if (rain<92) { return "Dry"; }
    if (rain<=108) { return "Normal"; }
    if (rain<=FLOODRAIN) { return "Wet"; }
    return "Flood";
}

const char* rain_words[]={ "Dust storms","Drought","Dry","Normal","Wet","Flood" };
const unsigned int rain_colors[]={ BROWN,ORANGE,YELLOW,GREEN,CYAN,BLUE };

unsigned int rain_color(int area) {
    int n;
    for (n=0;n<5&&!same_text(rain_words[n],rain_word(area));n++) { }
    return rain_colors[n];
}

void weather_line(char* text,int year) {
    text[0]='\0';
    text_add_int(text,year);text_add(text,": ");
    if (weather.enso>=ENSOON) { text_add(text,tr("El Nino. The Pacific is warm.")); }
    else if (weather.enso<=-ENSOON) { text_add(text,tr("La Nina. The Pacific is cold.")); }
    else { text_add(text,tr("The Pacific is about normal.")); }
    text_add(text," ");text_add(text,tr("Rain here"));text_add(text,": ");text_add_int(text,weather.rain[home_area()]);text_add(text,"%. ");
    text_add(text,tr("The Plains"));text_add(text,": ");text_add_int(text,weather.rain[AREAPLAINS]);text_add(text,"%, ");
    text_add_int(text,weather.plowed);text_add(text,"% ");text_add(text,tr("plowed up"));text_add(text,".");
    if (weather.dust>0) { text_add(text," ");text_add(text,tr("Dust storms!")); }
}

const char* weather_short="The numbers are percent of a usual year's rain. La Nina dries out the Plains, and that makes Wheat dear back east.";
const char* weather_about="The rain is percent of a usual year. El Nino brings rain to the South, the West and the Plains. La Nina dries out the Plains, and a dry Plains year makes Wheat dear back east. Plowed-up Plains blow away in a long drought.";

void print_nation_weather(int year) {
    char text[300];
    int area;
    weather_line(text,year);print_text(text);say("\n");
    for (area=0;area<AREAS;area++) {
        text[0]='\0';
        text_add(text,tr(area_names[area]));text_add(text,": ");text_add_int(text,weather.rain[area]);text_add(text,"% ");
        text_add(text,tr(rain_word(area)));text_add(text,"\n");
        print_text(text);
    }
}

/* the last 12 years of rain */
void print_nation_rain(int year) {
    char text[120];
    int index,first=bigger(year-1800-11,0);
    say("Year  Here  Plains  Pacific\n");
    for (index=first;index<=year-1800&&index<GAMEYEARS;index++) {
        if (weather.past_home[index]==0) { continue; }
        text[0]='\0';
        text_add_int(text,1800+index);text_add(text,"  ");
        text_add_int(text,weather.past_home[index]);text_add(text,"%  ");
        text_add_int(text,weather.past_plains[index]);text_add(text,"%    ");
        text_add(text,tr((weather.past_enso[index]>=ENSOON)?"El Nino":((weather.past_enso[index]<=-ENSOON)?"La Nina":"normal")));
        if (weather.past_dust[index]>0) { text_add(text,", ");text_add(text,tr("Dust storms")); }
        text_add(text,"\n");
        print_text(text);
    }
}

void print_trade_map(int year);
void print_nation_view(int view,int year) {
    switch (view) {
        case NATIONGOODS: { print_trade_map(year);break; }
        case NATIONMAP: { print_nation_map();break; }
        case NATIONWEATHER: { print_nation_weather(year);break; }
        case NATIONRAIN: { say("Settlement patterns are shown on the map.\n");break; }
        case NATIONTENSION: { print_nation_tension(year);print_issues(year);break; }
        case NATIONWARS: { print_nation_wars();break; }
        default: { print_nation_taxes(year);break; }
    }
}

/* ─── GUI ───────────────────────────────────────────────────────── */

/* one legend item, on the next line if it would go off the screen */
void legend_wrap(int* x,int* y,unsigned int color,const char* label) {
    if (*x+12+8*(int)my_strlen(tr(label))+16>SCREENW-8) { *x=GRAPHLEFT;*y+=14; }
    *x=legend_item(*x,*y,color,label);
}

/* text cut to fit a column */
void gui_cut(int x,int y,const char* text,int most,unsigned int color) {
    char cut[60];
    int n;
    text=tr(text);
    for (n=0;text[n]!='\0'&&n<most&&n<59;n++) { cut[n]=text[n]; }
    cut[n]='\0';
    gfx_draw_raw(x,y,cut,color);
}

int light_color(unsigned int color) {
    return color==CYAN||color==YELLOW||color==GOLD||color==GREEN||color==ORANGE||color==GRAY||color==OLIVE;
}

/* ─── the map ───────────────────────────────────────────────────── */

/*
The map is one piece of green land on the sea, drawn from the shapes in usmap.c. There are no lines between the regions
unless something's different on each side:
- a black line where one country meets another, so new lines show up when a part of the country breaks off,
- a dashed line where the states end and the territories and Indian land start.
Indian land is a darker green, slave land has stripes, and a red line goes around the fighting.
*/

#define LANDGREEN COLRGB(70,150,60)
#define WILDGREEN COLRGB(40,100,45)
#define SLAVEGREEN COLRGB(25,70,30)
#define COASTGREEN COLRGB(25,65,30)
#define STATEGREEN COLRGB(45,110,45)
#define NODATA COLRGB(48,48,48)
#define BORDERWIDTH 1  /* how thick the line between two countries is */
#define MAPCUTS 128    /* the most times one row of pixels can go in and out of a shape */
#define MAPLINE 11     /* the most letters on one line of a name on the map */

/* a/b rounded down, for b above 0 */
int floor_div(int a,int b) {
    return (a>=0)?a/b:-((-a+b-1)/b);
}

int map_x(int point) { return map_xy[point*2]; }
int map_y(int point) { return map_xy[point*2+1]; }

/* one pixel, if it's on the map. Canada and Mexico go on past the edge */
void map_pixel(int x,int y,unsigned int color) {
    if (x>=0&&y>=0&&x<MAPW&&y<MAPH) { gfx_put_pixel(GRAPHLEFT+x,GRAPHTOP+y,color); }
}

/* fills a piece of land one row of pixels at a time. A pixel gets filled when its middle is inside, the same way for
every piece, so two pieces that share a border never leave a gap or overlap */
int overlay=0,overlay_year;
/* Interpolate regional readings between map centers. Compute a coarse grid
   once per draw instead of scanning the entire country for every pixel. */
#define RAINCOLS (MAPW/8+2)
#define RAINROWS (MAPH/8+2)
int rainfall_grid[RAINCOLS][RAINROWS];
void rainfall_surface(void) {
    int x,y,i,dx,dy,w,sum,weights;
    for(x=0;x<RAINCOLS;x++) { for(y=0;y<RAINROWS;y++) {
        sum=weights=0;
        for(i=0;i<REGIONS;i++) {
            dx=x*8-map_spots[2*i];dy=y*8-map_spots[2*i+1];
            w=100000/(80+dx*dx+dy*dy);
            sum+=w*weather.rain[region_table[i].section];weights+=w;
        }
        rainfall_grid[x][y]=sum/bigger(1,weights);
    } }
}
void map_polygon(const int* xy,const int* ring,int count,unsigned int color,int striped);
int map_line(int x_0,int y_0,int x_1,int y_1,int width,int dash,int step,unsigned int color);
#include "atlas.c"
#include "climate.c"
unsigned int trade_overlay(int x,int y);
unsigned int map_overlay(int x,int y) {
    int u=x+wander(y,31,14)+wander(y+x,9,6);
    int year=overlay_year,zone,i=x/8,j=y/8,a=x%8,b=y%8;
    if (overlay==2) {
        return groups[group_at(x,y,year)];
    }
    if (overlay==3) { return trade_overlay(x,y); }
    zone=((rainfall_grid[i][j]*(8-a)+rainfall_grid[i+1][j]*a)*(8-b)+
          (rainfall_grid[i][j+1]*(8-a)+rainfall_grid[i+1][j+1]*a)*b)/64;
    zone+=keep_between(19-abs_val(u-70),0,19)-keep_between(24-abs_val(u-123),0,24);
    return rain_colors[zone<55?0:zone<75?1:zone<90?2:zone<115?3:zone<135?4:5];
}
/* Land from the mainland tables uses an index ring. Small islands can
   supply their projected coordinates directly, in coastline order. */
void map_polygon(const int* xy,const int* ring,int count,unsigned int color,int striped) {
    int top=MAPH,bottom=0,n,next,cut[MAPCUTS],cuts,i,j,x,y,x_0,y_0,x_1,y_1,swap,left,right;
    for (n=0;n<count;n++) {
        y=xy[2*(ring?ring[n]:n)+1];top=smaller(top,y);bottom=bigger(bottom,y);
    }
    for (y=bigger(top,0);y<smaller(bottom,MAPH);y++) {
        cuts=0;
        for (n=0;n<count&&cuts<MAPCUTS;n++) {
            next=(n+1)%count;
            i=2*(ring?ring[n]:n);j=2*(ring?ring[next]:next);
            x_0=xy[i];y_0=xy[i+1];x_1=xy[j];y_1=xy[j+1];
            if (y_0>y_1) { swap=x_0;x_0=x_1;x_1=swap;swap=y_0;y_0=y_1;y_1=swap; }
            if (y<y_0||y>=y_1) { continue; }
            /* the first pixel whose middle is right of where this side crosses the middle of the row */
            cut[cuts++]=x_0+floor_div((x_1-x_0)*(2*(y-y_0)+1)+(y_1-y_0)-1,2*(y_1-y_0));
        }
        for (i=1;i<cuts;i++) { for (j=i;j>0&&cut[j-1]>cut[j];j--) { swap=cut[j];cut[j]=cut[j-1];cut[j-1]=swap; } }
        for (i=0;i+1<cuts;i+=2) {
            left=bigger(cut[i],0);right=smaller(cut[i+1],MAPW);
            if (overlay) { for(x=left;x<right;x++) { gfx_put_pixel(GRAPHLEFT+x,GRAPHTOP+y,map_overlay(x,y)); } }
            else if (right>left) { gfx_rect_fill(GRAPHLEFT+left,GRAPHTOP+y,right-left,1,color); }
            if (striped) { for (x=left;x<right;x++) { if ((x+y)%6==0) { gfx_put_pixel(GRAPHLEFT+x,GRAPHTOP+y,SLAVEGREEN); } } }
        }
    }
}

/* a straight line from point to point. dash is 0 for a whole line or how long the dashes are, and step keeps counting
along a chain so the dashes don't start over at every point. A line 2 wide gets a second line next to it */
int map_line(int x_0,int y_0,int x_1,int y_1,int width,int dash,int step,unsigned int color) {
    int delta_x=abs_val(x_1-x_0),delta_y=-abs_val(y_1-y_0);
    int step_x=(x_0<x_1)?1:-1,step_y=(y_0<y_1)?1:-1;
    int err=delta_x+delta_y,err_2,steep=delta_x<-delta_y;
    while (1) {
        if (dash==0||(step/dash)%2==0) {
            map_pixel(x_0,y_0,color);
            if (width>1) { map_pixel(x_0+(steep?1:0),y_0+(steep?0:1),color); }
        }
        if (x_0==x_1&&y_0==y_1) { break; }
        step++;
        err_2=2*err;
        if (err_2>=delta_y) { err+=delta_y;x_0+=step_x; }
        if (err_2<=delta_x) { err+=delta_x;y_0+=step_y; }
    }
    return step;
}

void map_chain_line(const struct map_chain* chain,int width,int dash,unsigned int color) {
    int n,step=0;
    const int* points=map_chain_points+chain->first;
    for (n=0;n+1<chain->count;n++) {
        step=map_line(map_x(points[n]),map_y(points[n]),map_x(points[n+1]),map_y(points[n+1]),width,dash,step,color);
    }
}

int map_look(int region) {
    return (nation.part_of[region]!=NOREGION)?nation.part_of[region]:region;
}

#define QUEBECOWNER OWNERS  /* not one of politics.c's owners: Quebec on its own */
#define MAPOWNERS (OWNERS+1)
#define MAPNORTHOREGON -6
#define MAPCSAMEXICO -7
#define MAPUSMEXICO -8
int piece_province(int piece);

/* the region a piece of land is in. The Upper Peninsula, the Eastern Shore, Utah's corner and west Texas can end up in the
state next door, south Texas and the desert south of the Gila in Mexico, and Baja California in the US */
int piece_square(int piece) {
    if (piece<0) { return MAPSEA; }
    if (nation.happened[THINGTAMAULIPAS]&&piece_province(piece)==MAPTAMAULIPAS) { return MAPCSAMEXICO; }
    if (nation.happened[THINGMONTERREY]&&(piece_province(piece)==14||piece_province(piece)==15)) { return MAPCSAMEXICO; }
    if (map_pieces[piece].square==MAPMEXICO&&piece_province(piece)>=0&&(nation.happened[THINGNORTHMEXICO]>>piece_province(piece)&1)) { return MAPUSMEXICO; }
    /* The visible Pacific slope of British Columbia lies within the northern claim. */
    if (nation.happened[THINGOREGONNORTH]&&map_pieces[piece].square==MAPCANADA&&map_pieces[piece].province==1) { return MAPNORTHOREGON; }
    if (piece==MAPUPPIECE) { return nation.up_to; }
    if (piece==MAPSHOREPIECE) { return nation.shore_to; }
    if (piece==MAPNUECESPIECE&&nation.nueces) { return MAPMEXICO; }
    if ((piece==MAPGILAAZPIECE||piece==MAPGILANMPIECE)&&nation.gila_mexico) { return MAPMEXICO; }
    if (piece==MAPNOTCHPIECE&&nation.notch_to==REGUT) { return REGUT; }
    if ((piece==MAPWESTTEXASPIECE&&(nation.texas_cut&1))||(piece==MAPPANHANDLEPIECE&&(nation.texas_cut&2))) { return REGNM; }
    if ((piece==MAPBAJAPIECE||piece==MAPBAJASURPIECE)&&nation.baja) { return REGSO; } /* South California, which is mostly part of California */
    return map_pieces[piece].square;
}

/* which province of Canada or state of Mexico a piece of land is, or -1 for the US. South Texas and the desert south of
the Gila go to the Mexican state next door when they're Mexico's */
int piece_province(int piece) {
    if (piece<0||((piece==MAPBAJAPIECE||piece==MAPBAJASURPIECE)&&nation.baja)) { return -1; }
    if (piece==MAPNUECESPIECE) { return nation.nueces?MAPTAMAULIPAS:-1; }
    if (piece==MAPGILAAZPIECE) { return nation.gila_mexico?MAPSONORA:-1; }
    if (piece==MAPGILANMPIECE) { return nation.gila_mexico?MAPCHIHUAHUA:-1; }
    return map_pieces[piece].province;
}

/* the place a piece of land is in, to know where to draw the inner lines: its state, or its province */
int piece_place(int piece) {
    if (piece<0) { return -1; }
    if (piece_province(piece)>=0) { return REGIONS+piece_province(piece); }
    return map_look(piece_square(piece));
}

/* the color of this year's rain on a piece of land. Nobody keeps the rain in Canada and Mexico, so they get the rain of
the part of the US next door */
unsigned int piece_rain_color(int piece) {
    if (piece_province(piece)>=0) { return rain_color(province_areas[piece_province(piece)]); }
    return (piece_square(piece)>=0)?rain_color(region_table[piece_square(piece)].section):NODATA;
}

int map_owner(int square,int year) {
    if (square==MAPCSAMEXICO) { return OWNERSOUTH; }
    if (square==MAPNORTHOREGON) { return OWNERUS; }
    if (square==MAPUSMEXICO) { return nation.owner[REGTX]==OWNERSOUTH&&(nation.happened[THINGNORTHMEXICO]&MEXTAMAULIPAS)?OWNERSOUTH:OWNERUS; }
    if (square==MAPCANADA||square==MAPMARITIMES) {
        return american_canada()?OWNERUS:(nation.canada==CANADAFREE?OWNERCANADA:OWNERBRITAIN);
    }
    if (square==MAPQUEBEC) {
        if (nation.happened[THINGQUEBEC]) { return QUEBECOWNER; }
        return map_owner(MAPCANADA,year);
    }
    if (square==MAPMEXICO) { return (year>=1821)?OWNERMEXICO:OWNERSPAIN; }
    if (square==MAPSEA) { return -1; }
    return nation.owner[map_look(square)];
}

int map_state(int square) {
    return square>=0&&nation.status[map_look(square)]==STATUSSTATE;
}

int map_fighting(int square) {
    return square>=0&&nation.fighting[square];
}

/* the coast and the lines between the states first, then where the states end, then the countries, then the fighting */
void map_lines(int year) {
    int n,pass,side_1,side_2;
    const struct map_chain* chain;
    for (pass=0;pass<4;pass++) {
        for (n=0;n<MAPCHAINS;n++) {
            chain=&map_chains[n];side_1=piece_square(chain->piece_1);side_2=piece_square(chain->piece_2);
            /* the Upper Peninsula, say, in Wisconsin */
            if (side_1==side_2&&piece_province(chain->piece_1)==piece_province(chain->piece_2)) { continue; }
            if (pass==0&&side_2==MAPSEA) { map_chain_line(chain,1,0,COASTGREEN); }
            /* the lines between the states, and the provinces of Canada and the states of Mexico, whoever has them */
            if (pass==0&&map_state_lines&&side_2!=MAPSEA&&piece_place(chain->piece_1)!=piece_place(chain->piece_2)) { map_chain_line(chain,1,0,STATEGREEN); }
            if (side_2==MAPSEA||map_owner(side_1,year)!=map_owner(side_2,year)) {
                if (pass==2&&side_2!=MAPSEA) { map_chain_line(chain,BORDERWIDTH,0,BLACK); }
            }
            else if (pass==1&&side_1>=0&&side_2>=0&&map_state(side_1)!=map_state(side_2)) { map_chain_line(chain,1,3,BLACK); }
            if (pass==3&&map_fighting(side_1)!=map_fighting(side_2)) { map_chain_line(chain,2,0,RED); }
        }
    }
}

/* a name on the map, centered on a spot, a few words to a line so long names stay near their land */
void map_words(int x_mid,int y_mid,const char* text,unsigned int color) {
    char lines[5][40];
    int count=1,length=0,n=0,word,line,y,lengths[5];
    lines[0][0]='\0';lengths[0]=0;
    while (text[n]!='\0') {
        while (text[n]==' ') { n++; }
        for (word=0;text[n+word]!='\0'&&text[n+word]!=' ';word++) { }
        if (word==0) { break; }
        if (length>0&&length+1+word>MAPLINE&&count<5) { count++;length=0;lines[count-1][0]='\0';lengths[count-1]=0; }
        if (length>0&&length<38) { lines[count-1][length++]=' '; }
        while (word>0) { if (length<39) { lines[count-1][length++]=text[n]; } n++;word--; }
        lines[count-1][length]='\0';lengths[count-1]=length;
    }
    y=keep_between(y_mid-count*5,2,MAPH-count*10-2);
    for (line=0;line<count;line++) {
        int x,top;
        length=lengths[line];
        x=GRAPHLEFT+keep_between(x_mid-length*4,2,MAPW-length*8-2);
        top=GRAPHTOP+y+line*10+1;
        /* Separate the lettering from rivers without hiding the whole area. */
        gfx_draw_raw(x-1,top,lines[line],LANDGREEN);
        gfx_draw_raw(x+1,top,lines[line],LANDGREEN);
        gfx_draw_raw(x,top-1,lines[line],LANDGREEN);
        gfx_draw_raw(x,top+1,lines[line],LANDGREEN);
        gfx_draw_raw(x,top,lines[line],color);
    }
}

/* where to write an owner's name: the middle of the region of theirs closest to the middle of all of it, not counting
your farm's. Canada gets its own spot, and so does Mexico if nothing else is theirs */
int map_owner_spot(int owner,int year,int* x,int* y) {
    int n,sum=0,sum_x=0,sum_y=0,best=-1,far,mid_x,mid_y;
    if (owner==QUEBECOWNER) { *x=QUEBECSPOTX;*y=QUEBECSPOTY;return 1; }
    if (owner==OWNERAFRICA) { *x=270;*y=204;return 1; }
    if (owner==OWNERLOUISIANA&&nation.owner[REGIA]!=OWNERLOUISIANA) { *x=240;*y=225;return 1; }
    if (owner==OWNERSOUTH&&nation.owner[REGMS]==OWNERAFRICA) {
        *x=nation.owner[REGGA]==OWNERSOUTH?320:220;*y=179;return 1;
    }
    if ((owner==OWNERBRITAIN||owner==OWNERCANADA)&&map_owner(MAPCANADA,year)==owner) { *x=CANADASPOTX;*y=CANADASPOTY;return 1; }
    for (n=0;n<REGIONS;n++) {
        if (map_owner(n,year)!=owner) { continue; }
        sum+=map_areas[n];sum_x+=map_spots[n*2]*map_areas[n];sum_y+=map_spots[n*2+1]*map_areas[n];
    }
    if (sum==0) {
        if (owner!=map_owner(MAPMEXICO,year)) { return 0; }
        *x=nation.happened[THINGNORTHMEXICO]?168:MEXICOSPOTX;*y=nation.happened[THINGNORTHMEXICO]?292:MEXICOSPOTY;return 1;
    }
    mid_x=sum_x/sum;mid_y=sum_y/sum;
    for (n=0;n<REGIONS;n++) {
        if (map_owner(n,year)!=owner||n==home_region()) { continue; }
        far=abs_val(map_spots[n*2]-mid_x)+abs_val(map_spots[n*2+1]-mid_y);
        if (best<0||far<best) { best=far;*x=map_spots[n*2];*y=map_spots[n*2+1]; }
    }
    return best>=0;
}

/* the Oregon Country wasn't a country, just land both Britain and the US said was theirs */
const char* map_owner_name(int owner) {
    if (owner==OWNERFRANCE&&nation.happened[THINGLOUISIANA]==1) { return "French Louisiana"; }
    if (owner==OWNERBRITAIN) { return "British North America"; }
    if (owner==OWNEROREGON) { return french_land(REGIA)?"Oregon Country":"Claimed by Britain and the US"; }
    if (owner==QUEBECOWNER) { return "Quebec"; }
    return owner_name(owner);
}

/* rain is 1 for the weather map, which shows this year's rain instead of what's settled */
/* Simplified paths in the same projection as map_xy. Shared endpoints
   keep tributaries joined and follow the existing river borders. */
#define RIVERBLUE COLRGB(83,173,255)
#define RIVERBANK COLRGB(15,61,144)
void map_rivers(void) {
    /* Begin comma spacing override so lots of rows fit on a line */
    static const short paths[][2]={
        /* Mississippi */
        { 218,67 }, { 223,65 }, { 229,69 }, { 225,74 }, { 225,80 }, { 232,85 }, { 234,92 },
        { 240,96 }, { 245,103 }, { 249,112 }, { 253,118 }, { 250,122 }, { 248,126 }, { 245,132 },
        { 245,136 }, { 248,140 }, { 253,145 }, { 254,148 }, { 257,154 }, { 260,160 }, { 263,162 },
        { 261,167 }, { 260,172 }, { 258,176 }, { 257,180 }, { 256,181 }, { 254,186 }, { 251,192 },
        { 250,197 }, { 250,200 }, { 252,207 }, { 249,214 }, { 247,219 }, { 253,219 }, { 255,224 },
        { 260,227 }, { 264,226 }, { 266,229 }, { 269,235 }, { -1,0 },
        /* Missouri */
        { 105,78 }, { 108,73 }, { 107,69 }, { 114,66 }, { 117,60 }, { 126,59 }, { 133,63 },
        { 144,62 }, { 151,58 }, { 161,60 }, { 170,59 }, { 177,62 }, { 181,71 }, { 180,76 },
        { 184,82 }, { 182,89 }, { 186,94 }, { 185,101 }, { 194,104 }, { 200,108 }, { 204,110 },
        { 210,113 }, { 212,118 }, { 213,125 }, { 215,131 }, { 218,136 }, { 219,140 }, { 223,144 },
        { 231,142 }, { 236,146 }, { 241,148 }, { 246,145 }, { 253,145 }, { -1,0 },
        /* Ohio, Allegheny and Monongahela */
        { 332,109 }, { 328,111 }, { 329,116 }, { 325,121 }, { 320,121 }, { 320,127 }, { 319,131 },
        { 315,134 }, { 314,138 }, { 311,140 }, { 309,144 }, { 305,142 }, { 300,143 }, { 297,142 },
        { 294,140 }, { 292,140 }, { 289,144 }, { 286,149 }, { 285,151 }, { 280,152 }, { 274,152 },
        { 270,154 }, { 268,159 }, { 267,161 }, { 263,162 }, { -1,0 },
        { 325,121 }, { 326,126 }, { 323,130 }, { -1,0 },
        /* Illinois, Wabash and Tennessee */
        { 268,116 }, { 264,121 }, { 259,122 }, { 258,128 }, { 254,133 }, { 253,138 }, { 250,142 }, { -1,0 },
        { 288,121 }, { 283,125 }, { 277,126 }, { 273,131 }, { 275,139 }, { 273,146 }, { 270,151 }, { 270,154 }, { -1,0 },
        { 313,163 }, { 308,166 }, { 303,168 }, { 299,175 }, { 293,181 }, { 282,182 }, { 276,180 },
        { 273,175 }, { 275,169 }, { 272,163 }, { 268,159 }, { -1,0 },
        /* Platte, Kansas, Arkansas and Red */
        { 141,107 }, { 149,110 }, { 154,116 }, { 166,119 }, { 178,124 }, { 189,125 }, { 198,121 }, { 212,118 }, { -1,0 },
        { 145,131 }, { 159,128 }, { 166,119 }, { -1,0 },
        { 175,139 }, { 188,142 }, { 197,139 }, { 206,143 }, { 214,142 }, { 223,144 }, { -1,0 },
        { 135,137 }, { 135,147 }, { 144,149 }, { 154,148 }, { 166,152 }, { 180,150 }, { 189,155 },
        { 192,161 }, { 198,165 }, { 205,169 }, { 212,169 }, { 218,175 }, { 225,179 }, { 232,180 },
        { 238,185 }, { 243,184 }, { 251,192 }, { -1,0 },
        { 159,174 }, { 172,178 }, { 183,186 }, { 188,189 }, { 194,191 }, { 202,192 }, { 209,194 },
        { 219,193 }, { 225,195 }, { 230,201 }, { 236,205 }, { 241,214 }, { 247,219 }, { -1,0 },
        /* Columbia and Snake */
        { 95,6 }, { 87,16 }, { 82,27 }, { 76,37 }, { 69,42 }, { 64,40 }, { 62,46 }, { 65,52 },
        { 70,56 }, { 67,63 }, { 63,62 }, { 54,63 }, { 44,61 }, { 43,55 }, { 36,52 }, { -1,0 },
        { 109,89 }, { 106,92 }, { 101,97 }, { 94,96 }, { 86,91 }, { 80,88 }, { 75,83 }, { 75,79 },
        { 78,75 }, { 81,71 }, { 80,66 }, { 75,62 }, { 67,63 }, { -1,0 },
        /* Colorado and Green */
        { 144,129 }, { 139,134 }, { 131,133 }, { 121,137 }, { 114,140 }, { 108,147 }, { 109,152 },
        { 104,158 }, { 100,162 }, { 94,160 }, { 88,164 }, { 81,160 }, { 75,160 }, { 75,167 },
        { 74,169 }, { 76,176 }, { 71,184 }, { 69,190 }, { 70,195 }, { -1,0 },
        { 119,98 }, { 116,109 }, { 118,119 }, { 113,125 }, { 115,131 }, { 114,140 }, { -1,0 },
        /* Rio Grande */
        { 132,151 }, { 138,154 }, { 138,165 }, { 135,172 }, { 132,178 }, { 130,187 }, { 133,195 },
        { 130,206 }, { 133,212 }, { 139,217 }, { 146,216 }, { 151,208 }, { 154,214 }, { 159,215 },
        { 163,218 }, { 167,221 }, { 170,231 }, { 174,234 }, { 179,233 }, { 183,237 }, { 189,241 },
        { 195,243 }, { 198,248 }, { 204,249 }, { -1,0 },
        /* Hudson and St Lawrence */
        { 356,83 }, { 360,87 }, { 359,94 }, { 362,100 }, { 361,106 }, { 364,112 }, { -1,0 },
        { 342,84 }, { 344,82 }, { 347,78 }, { 350,74 }, { 357,70 }, { 360,64 }, { 366,62 },
        { 371,53 }, { 381,45 }, { 387,38 }, { 398,33 }, { -1,0 },
        /* Sacramento and San Joaquin */
        { 34,104 }, { 33,112 }, { 36,119 }, { 35,128 }, { 31,135 }, { 25,139 }, { -1,0 },
        { 47,153 }, { 41,147 }, { 35,145 }, { 31,135 }
    };
    /* End comma spacing override */
    int i,pass;
    for(pass=0;pass<2;pass++) {
        for(i=1;i<(int)(sizeof(paths)/sizeof(paths[0]));i++) {
            if(paths[i-1][0]<0||paths[i][0]<0) { continue; }
            map_line(paths[i-1][0],paths[i-1][1],paths[i][0],paths[i][1],
                     pass?1:2,0,0,pass?RIVERBLUE:RIVERBANK);
        }
    }
}
void river_key(int x,int y) {
    gfx_rect_fill(x,y+3,16,4,RIVERBANK);
    gfx_rect_fill(x,y+3,16,2,RIVERBLUE);
    gfx_draw_raw(x+21,y+1,"Rivers",WHITE);
}

void draw_cuba(int layer) {
    /* Simplified from https://github.com/johan/world.geo.json/blob/master/countries/CUB.geo.json
       Projected at mainland scale, aligned to the Florida coastline. */
    static const int cuba[]={
        332,285,340,284,346,283,355,285,359,288,367,285,371,287,380,291,
        386,294,389,293,395,294,394,296,401,295,409,297,408,300,402,302,
        397,304,390,305,377,308,382,302,378,300,372,301,369,299,366,294,
        361,295,352,294,349,293,337,293,334,292,337,289,328,290,322,295,
        319,296,318,299,313,300,309,300,314,296,315,293,319,290,323,288,
        330,286
    };
    int i,j,count=(int)(sizeof(cuba)/sizeof(cuba[0])/2);
    unsigned int fill=layer==2?groups[3]:LANDGREEN;
    overlay=(layer==1||layer==3)?layer:0;
    map_polygon(cuba,NULL,count,fill,0);
    overlay=0;
    for(i=0;i<count;i++) {
        j=(i+1)%count;
        map_line(cuba[i*2],cuba[i*2+1],cuba[j*2],cuba[j*2+1],1,0,0,COASTGREEN);
    }
    gfx_rect_fill(GRAPHLEFT+327,GRAPHTOP+296,4,3,layer==1?rain_color(SECDEEP):layer==3?trade_overlay(329,297):fill);
    if (layer) { gfx_draw_raw(GRAPHLEFT+274,GRAPHTOP+294,"Cuba",GOLD); }
    else {
        const char* names[]={ "Cuba (Spain)","Free Cuba","Cuba (US)","Cuba (CSA)" };
        const char* name=names[nation.cuba];
        gfx_draw_raw(GRAPHLEFT+308-8*(int)my_strlen(name),GRAPHTOP+294,name,GOLD);
    }
}

void mountain_ranges(void) {
    /* The Rockies, the Cascades, the Sierra and the Appalachians */
    /* Begin comma spacing override so lots of rows fit on a line */
    static const int peaks[][2]={
        { 92,44 }, { 84,58 }, { 99,54 }, { 94,72 }, { 108,75 }, { 114,85 }, { 122,96 }, { 110,100 }, { 131,116 }, { 124,134 },
        { 135,139 }, { 128,152 }, { 141,161 }, { 52,46 }, { 47,69 }, { 44,82 }, { 40,98 }, { 44,112 }, { 52,136 }, { 57,148 },
        { 362,86 }, { 352,100 }, { 345,111 }, { 332,130 }, { 324,140 }, { 311,159 }, { 299,177 }
    };
    /* End comma spacing override */
    int i,j;
    for (i=0;i<(int)(sizeof(peaks)/sizeof(peaks[0]));i++) {
        for (j=0;j<9;j++) { gfx_hline(GRAPHLEFT+peaks[i][0]-j*2/3,GRAPHLEFT+peaks[i][0]+j*2/3,GRAPHTOP+peaks[i][1]-9+j,GRAY); }
    }
}

/* where you are, in a little box so nothing on the map hides it. In a Just Watch game it's the town you're watching */
void town_pin(int down) {
    const int north[6]={ 322,98,208,38,157,30 }; /* Ontario, Manitoba and Saskatchewan, down where the farms are */
    int spot=(home_pick-USHOMES)*2,x=GRAPHLEFT+(home_canada()?north[spot]:map_spots[home_region()*2]);
    int y=GRAPHTOP+down+(home_canada()?north[spot+1]:map_spots[home_region()*2+1]);
    gfx_rect_fill(x-6,y-6,12,12,BLACK);gfx_rect(x-6,y-6,12,12,GOLD);
    gfx_draw_raw(x-4,y-4,"*",GOLD);
}

void map_draw(int year,int rain) {
    int n,square;
    unsigned int color;
    overlay=rain;overlay_year=year;
    if (rain==1) { rainfall_surface(); }
    if (rain==2) { settle(year); }
    gfx_rect_fill(GRAPHLEFT,GRAPHTOP,MAPW,MAPH,NAVY);
    for (n=0;n<MAPPIECES;n++) {
        square=piece_square(n);
        if (rain) { color=piece_rain_color(n); }
        else { color=(square>=0&&nation.status[map_look(square)]==STATUSNATIVE)?WILDGREEN:LANDGREEN; }
        map_polygon(map_xy,map_ring+map_pieces[n].first,map_pieces[n].count,color,
            !rain&&square>=0&&nation.slave[map_look(square)]&&nation.status[map_look(square)]!=STATUSNATIVE);
    }
    if (rain) { map_lines(year); }
    overlay=0;
    if(rain!=2) { mountain_ranges(); }
    map_rivers();
    if (!rain) { map_lines(year); }
    draw_cuba(rain);
    draw_ocean(year,rain);
    if (rain==1) { map_climate(); }
    if (rain==2) { draw_cities(year); }
    if (rain!=3) { town_pin(rain==1?-17:0); }
}

/* the samples under the map */
int map_key_line(int x,int y,int kind,const char* label) {
    if (kind==0) { gfx_rect_fill(x-1,y,16,10,LANDGREEN);gfx_rect_fill(x-1,y+4,16,BORDERWIDTH+1,BLACK); }
    else if (kind==1) { gfx_rect_fill(x-1,y,16,10,LANDGREEN);gfx_rect_fill(x,y+5,3,1,BLACK);gfx_rect_fill(x+6,y+5,3,1,BLACK);gfx_rect_fill(x+12,y+5,3,1,BLACK); }
    else { gfx_rect(x,y,14,10,RED);gfx_rect(x+1,y+1,12,8,RED); }
    return gfx_draw_string(x+18,y+1,label,GRAY)+14;
}

int map_key_box(int x,int y,unsigned int color,int stripes,const char* label) {
    int i,j;
    gfx_rect_fill(x,y,14,10,color);
    if (stripes) { for (j=0;j<10;j++) { for (i=0;i<14;i++) { if ((i+j)%6==0) { gfx_put_pixel(x+i,y+j,SLAVEGREEN); } } } }
    return gfx_draw_string(x+18,y+1,label,GRAY)+14;
}

#include "trademap.c"

int gui_nation_map(int year) {
    int n,x,y,shown[MAPOWNERS];
    char text[300];
    gfx_draw_string(GRAPHLEFT,GRAPHTOP-15,"The country, and who has what",WHITE);
    map_draw(year,0);
    /* every country's name on its land */
    for (n=0;n<MAPOWNERS;n++) { shown[n]=0; }
    for (n=0;n<REGIONS;n++) { shown[nation.owner[n]]=1; }
    shown[map_owner(MAPCANADA,year)]=1;shown[map_owner(MAPQUEBEC,year)]=1;shown[map_owner(MAPMEXICO,year)]=1;
    for (n=0;n<MAPOWNERS;n++) {
        if (shown[n]&&map_owner_spot(n,year,&x,&y)) { map_words(x,y,tr(map_owner_name(n)),BLACK); }
    }
    y=GRAPHTOP+MAPH+6;
    x=map_key_line(GRAPHLEFT,y,0,"Country border");
    map_key_line(x,y,1,"Territories");
    y+=14;
    x=map_key_box(GRAPHLEFT,y,LANDGREEN,0,"Settled");
    x=map_key_box(x,y,WILDGREEN,0,"Indian land");
    map_key_box(x,y,LANDGREEN,1,"Slavery is legal");
    y+=14;
    x=map_key_line(GRAPHLEFT,y,2,"Fighting");
    gfx_draw_string(x,y+1,watching?"* The town":"* Your farm",GOLD);
    river_key(GRAPHLEFT+323,y);
    y+=18;
    states_line(text);
    y=gfx_draw_wrapped(GRAPHLEFT,y,52,text,WHITE);
    text[0]='\0';
    if (nation.owner[REGLA]==OWNERFRANCE&&nation.happened[THINGLOUISIANA]==1) { text_add(text,"Louisiana remains French. "); }
    if (nation.owner[REGLA]==OWNERLOUISIANA) { text_add(text,nation.owner[REGIA]==OWNERLOUISIANA?"Louisiana holds the plains. ":"Louisiana holds the delta. "); }
    if (nation.happened[THINGOREGONNORTH]&&!american_canada()) { text_add(text,"Oregon reaches 54 deg 40' N. "); }
    if (nation.owner[REGMI]==OWNERBRITAIN) { text_add(text,"Britain holds Michigan. "); }
    if (nation.owner[REGWA]==OWNERBRITAIN) { text_add(text,"Britain holds Washington and Idaho. "); }
    if (nation.happened[THINGMONTERREY]) { text_add(text,"CSA holds northeast Mexico. "); }
    else if (nation.happened[THINGTAMAULIPAS]) { text_add(text,"CSA holds Tamaulipas. "); }
    if (nation.happened[THINGNORTHMEXICO]) { text_add(text,"Mexico lost some of its north. "); }
    else if (nation.nueces) { text_add(text,"Texas ends at the Nueces. "); }
    if (nation.baja) { text_add(text,"Baja belongs to California. "); }
    if (nation.split==SPLITPEACE&&count_owned(OWNERSOUTH)) { text_add(text,"The South left peacefully. "); }
    return text[0]?gfx_draw_wrapped(GRAPHLEFT,y+4,52,text,GOLD):y;
}

/* this year's rain over the same map, with the country lines on top */
void demographics(int year) {
    int n,x,y;
    gfx_draw_raw(GRAPHLEFT,69,"Culture",GOLD);map_draw(year,2);
    river_key(GRAPHLEFT+338,68);
    for(n=0;n<GROUPS;n++) {
        x=GRAPHLEFT+84*(n%5);y=405+(n/5)*18;
        map_key_box(x,y,groups[n],0,group_names[n]);gfx_rect(x,y,14,10,n==GRPAFRICAN?WHITE:groups[n]);
    }
    n=gfx_draw_wrapped(GRAPHLEFT,446,51,"Colors show who most of the people around there are. Families mix, and nobody counted everyone.",WHITE);
    gfx_draw_wrapped(GRAPHLEFT,n+4,51,"White circles are cities. A bigger circle is more people. Hover over one for its name. The star is where you are.",GRAY);
}
int gui_nation_weather(int year) {
    int x=GRAPHLEFT,y=401,n;
    char t[120];
    gfx_draw_raw(x,68,"Rain, wind and temperature",GOLD);map_draw(year,1);
    river_key(x+338,68);
    for(n=0;n<6;n++) { legend_wrap(&x,&y,rain_colors[n],rain_words[n]); }
    x=GRAPHLEFT;
    copy_string(t,"West to east  ");
    if (watching) { text_add(t,"* The town. Rain there ");text_add_int(t,weather.rain[home_area()]);text_add(t,"%"); }
    else { text_add(t,"Rain here ");text_add_int(t,weather.rain[home_area()]);text_add(t,"%  Farm A soil ");text_add_int(t,wetness[0]);text_add(t,"%"); }
    gfx_draw_raw(x,429,t,GOLD);
    country_cut();
    return 556;
}

/* a rain line that skips the years from before the game kept track */
void rain_series(const int* values,int count,unsigned int color) {
    int i,x,y,drawn=0,last_x=0,last_y=0;
    for (i=0;i<count;i++) {
        if (values[i]<=0) { drawn=0;continue; }
        x=graph_x(i,count);
        y=graph_y(keep_between(values[i],0,200),0,200);
        if (drawn) { gfx_line(last_x,last_y,x,y,color); }
        if (count<=40||i==count-1) { gfx_rect_fill(x-1,y-1,3,3,color); }
        last_x=x;last_y=y;drawn=1;
    }
}

int gui_nation_rain(int year) {
    int count=nation_points(year),i,x,y,w=bigger(GRAPHW/bigger(count,1),1),dust=0;
    unsigned int color;
    char text[300];
    gui_graph_frame(0,200,50,"Rain every year, in percent of a usual year","",1800,count);
    /* El Nino and La Nina years along the bottom, dust storm years along the top */
    for (i=0;i<count&&i<GAMEYEARS;i++) {
        x=keep_between(graph_x(i,count)-w/2,GRAPHLEFT+1,GRAPHLEFT+GRAPHW-1-w);
        color=BLACK;
        if (weather.past_enso[i]>=ENSOON) { color=ORANGE; }
        if (weather.past_enso[i]<=-ENSOON) { color=CYAN; }
        if (color!=BLACK&&weather.past_home[i]>0) { gfx_rect_fill(x,GRAPHTOP+GRAPHH-9,w,7,color); }
        if (weather.past_dust[i]>0) { gfx_rect_fill(x,GRAPHTOP+2,w,7,BROWN);dust=1; }
    }
    rain_series(weather.past_plains,count,YELLOW);
    rain_series(weather.past_home,count,GREEN);
    y=GRAPHTOP+GRAPHH+20;
    x=GRAPHLEFT;
    legend_wrap(&x,&y,GREEN,"Rain here");
    legend_wrap(&x,&y,YELLOW,"Rain on the Plains");
    legend_wrap(&x,&y,ORANGE,"El Nino");
    legend_wrap(&x,&y,CYAN,"La Nina");
    if (dust) { legend_wrap(&x,&y,BROWN,"Dust storms"); }
    y+=16;
    weather_line(text,year);
    return gfx_draw_wrapped(GRAPHLEFT,y,52,text,WHITE);
}

/* a line across the graph, one point a year. scale_top is what the top of the graph stands for */
void nation_series(const int* values,int count,int divide,int scale_top,unsigned int color) {
    int i,x,y,last_x=0,last_y=0;
    for (i=0;i<count;i++) {
        x=graph_x(i,count);
        y=graph_y(keep_between(values[i]/divide,0,scale_top),0,bigger(scale_top,1));
        if (i>0) { gfx_line(last_x,last_y,x,y,color); }
        if (count<=40||i==count-1) { gfx_rect_fill(x-1,y-1,3,3,color); }
        last_x=x;last_y=y;
    }
}

/* numbers up the right side for a second line, a nice step for every line across */
int right_axis(int steps,int top,unsigned int color,int dollars) {
    int n,y,tick=nice_step(bigger((top+steps-1)/steps,1));
    char text[20];
    /* tenths only fit up to 9.9, so past that it goes by whole dollars */
    if (dollars&&tick*steps>=100) { tick=(tick+9)/10*10; }
    for (n=0;n<=steps;n++) {
        y=GRAPHTOP+GRAPHH-1-n*(GRAPHH-1)/steps;
        gfx_hline(GRAPHLEFT+GRAPHW-1,GRAPHLEFT+GRAPHW+4,y,color);
        text[0]='\0';
        /* there's only room for 3 letters before the edge of the screen */
        if (dollars&&tick%10!=0) { text_add_tenths(text,n*tick); } else { text_add_int(text,dollars?n*tick/10:n*tick); }
        gfx_draw_raw(GRAPHLEFT+GRAPHW+6,y-4,text,color);
    }
    return tick*steps;
}

#include "issues.c"

int gui_nation_taxes(int year) {
    int count=nation_points(year),i,highest=50,low,high,tick,top,x,y,war_pct[NATIONYEARS];
    char text[300];
    for (i=0;i<count;i++) {
        war_pct[i]=nation.past_war[i]/10;
        highest=bigger(highest,bigger(war_pct[i],nation.past_tariff[i]));
    }
    nice_range(0,highest,&low,&high,&tick);
    gui_graph_frame(low,high,tick,"The tariff, war prices and federal taxes","",1800,count);
    top=0;
    for (i=0;i<count;i++) { top=bigger(top,nation.past_tax[i]); }
    top=right_axis(bigger((high-low)/bigger(tick,1),1),bigger(top,10),GOLD,1);
    nation_series(nation.past_tax,count,1,top,GOLD);
    nation_series(nation.past_tariff,count,1,high,CYAN);
    nation_series(war_pct,count,1,high,ORANGE);
    y=GRAPHTOP+GRAPHH+20;
    x=GRAPHLEFT;
    legend_wrap(&x,&y,CYAN,"Tariff");
    legend_wrap(&x,&y,ORANGE,"War prices back east");
    legend_wrap(&x,&y,GOLD,"Tax a farm");
    y+=14;
    y=gui_bank_note(y,"The tariff and war prices go by the percent on the left. Taxes go by the US dollars on the right, with price changes taken out.",GRAY)+4;
    tax_line(text);
    y=gfx_draw_wrapped(GRAPHLEFT,y,52,text,WHITE)+4;
    return gui_bank_note(y,taxes_about,GRAY);
}

void gui_war_timeline(int y,int year); /* in charts.c */
int gui_nation_wars() {
    int n,row=0,y=GRAPHTOP;
    unsigned int color;
    char text[40];
    gfx_draw_string(TABLEX,GRAPHTOP-15,"Politics and conflicts",WHITE);
    gfx_draw_raw(TABLEX,y,nation.owner[REGLA]==OWNERFRANCE?"Louisiana under French rule":
        nation.owner[REGLA]!=OWNERLOUISIANA?"Louisiana Purchase completed":
        nation.owner[REGIA]==OWNERLOUISIANA?"Republic of Louisiana from Gulf to plains":"Independent Louisiana on the lower Mississippi",GOLD);y+=16;
    gfx_draw_raw(TABLEX,y,nation.owner[REGUT]==OWNERDESERET?"Deseret declared independence":nation.owner[REGUT]==OWNERUS?"Utah under US rule":"Utah outside the Union",GOLD);y+=20;
    if (nation.conflict_count==0) { return gfx_draw_wrapped(TABLEX,y,61,"No wars yet.",GRAY); }
    for (n=nation.conflict_count-1;n>=0&&row<WARROWS-3;n--) {
        color=(nation.conflict_end[n]==0)?RED:WHITE;
        war_years(text,n);
        gfx_draw_raw(TABLEX,y,text,color);
        gui_cut(TABLEX+80,y,conflict_title(n),WARNAMELEN,color);
        gui_cut(TABLEX+80+8*WARNAMELEN+8,y,outcome_text(n),WAROUTLEN,(nation.conflict_end[n]==0)?RED:GRAY);
        y+=TABLEROW;row++;
    }
    y=gfx_draw_wrapped(TABLEX,y+8,61,wars_about,GRAY);
    gui_war_timeline(y+12,history_year);
    return y;
}

void gui_nation_view(int view,int year) {
    switch (view) {
        case NATIONMAP: { gui_nation_map(year);break; }
        case NATIONWEATHER: { gui_nation_weather(year);break; }
        case NATIONRAIN: { demographics(year);break; }
        case NATIONTENSION: { gui_issues(year);break; }
        case NATIONWARS: { gui_nation_wars();break; }
        case NATIONGOODS: { gui_trade_map(year);break; }
        default: { gui_nation_taxes(year);break; }
    }
}

/* the country in a few numbers, under the buttons */
void gui_nation_numbers(int y) {
    char text[100];
    text[0]='\0';text_add_int(text,states_paying());text_add(text," ");text_add(text,tr("states"));
    gfx_draw_raw(UILEFT,y,text,WHITE);y+=14;
    text[0]='\0';text_add(text,"North and South: ");text_add(text,count_owned(OWNERSOUTH)||count_owned(OWNERNORTH)?"two countries now":nation.tension<25?"getting along":nation.tension<50?"arguing":nation.tension<75?"yelling":"about to fight");
    gfx_draw_raw(UILEFT,y,text,(nation.tension>=80)?RED:WHITE);y+=14;
    text[0]='\0';text_add(text,tr("Tariff"));text_add(text," ");text_add_int(text,nation.tariff);text_add(text,"%");
    gfx_draw_raw(UILEFT,y,text,WHITE);y+=14;
    text[0]='\0';text_add(text,"Tax a year per farm $");text_add_tenths(text,town_dollars(home_tax(history_year)));text_add(text,"0");
    gfx_draw_raw(UILEFT,y,text,WHITE);y+=14;
    text[0]='\0';if (wars_going()) { text_add_int(text,wars_going()); } else { text_add(text,"No"); } text_add(text," ");text_add(text,tr((wars_going()==1)?"war going":"wars going"));
    gfx_draw_raw(UILEFT,y,text,(wars_going()>0)?RED:WHITE);
}

void gui_nation(int view,int year) {
    int n;
    if (!gfx_ready()) { return; }
    ui_screen("Nation",CYAN);
    for (n=0;n<NATIONOPTIONS;n++) { ui_button(UITOP,n,nation_labels[n],NULL,view==n||(n==NATIONSTATELINES&&map_state_lines)); }
    gui_nation_view(view,year);
    gui_nation_numbers(UITOP+NATIONOPTIONS*UIROW+8);
    ui_hint(view==NATIONGOODS?"Click a picture to see who makes it. Hover over a bar for the numbers.":view==NATIONWEATHER?"The temperatures are only there to look at. Rain and wet dirt are what grow your crops.":"Wars, new states and laws change prices, trade and taxes.");
}

/* the Nation, from the Town menu. You stay until you pick Back */
void nation_menu(struct game* game,int* ans) {
    char prompt[300];
    int view=NATIONWEATHER;

    say("\n=== ");say("Nation");say(" ===\n");
    print_nation_view(view,game->year);
    options_prompt(prompt,nation_labels,NATIONOPTIONS);
    gui_nation(view,game->year);
    say(prompt);
    *ans=0;
    while (*ans!=1) {
        ui_wait(ans);
        if (*ans==1) { break; }
        if (*ans>=ICONCODE&&*ans<ICONCODE+THINGCOUNT) { map_good=*ans-ICONCODE;*ans=NATIONGOODS+1; }
        if (*ans<1||*ans>NATIONOPTIONS) {
            feedback_update("Num too large.\n");
        } else {
            if (*ans-1==NATIONSTATELINES) {
                /* the lines go on both maps, so show the map if you're looking at something else */
                map_state_lines=!map_state_lines;
                say(tr(map_state_lines?"The maps show every state and province now.":"The maps show just the countries now."));say("\n");
                if (view!=NATIONWEATHER) { view=NATIONMAP; }
            } else {
                view=*ans-1;
            }
            print_nation_view(view,game->year);
            free_buttons();
            gui_basic_utils(game->money,game->year);
            gui_nation(view,game->year);
        }
        *ans=0;
        say(prompt);
    }
    free_buttons();
}

#endif
