#ifndef NATIONSCREEN
#define NATIONSCREEN

#include "exchangescreen.c"

/*
The Nation screens: the country your farm is in. The Town menu has a Nation button, and so do the tabs.
- Map: a square for every state there is by 1912, roughly where it is. The color is who has it. Filled in is a state,
  an outline is a territory, and dots are Native land the US claims. Stripes mean slavery is legal there, and a red
  border means there's fighting.
- Tension: how angry the North and the South are, and how many free and slave states there are.
- Wars: every war so far, newest first, and how it came out.
- Taxes: the tariff, what wars did to prices back east, and the federal tax on every farm.
- Weather: the same map, colored by this year's rain, with who has what around the edges.
- Rain: the rain here and on the Plains every year, with the El Nino and La Nina years along the bottom.
*/

#define NATIONVIEWS 6
#define NATIONMAP 1
#define NATIONTENSION 2
#define NATIONWARS 3
#define NATIONTAXES 4
#define NATIONWEATHER 5
#define NATIONRAIN 6
#define NATIONOPTIONS (NATIONVIEWS+1)
#define CELLW 38 /* a square of the map */
#define CELLH 36
#define MAPCOLS 11
#define MAPROWS 8
#define WARROWS 26
#define WARNAMELEN 27   /* letters that fit between the years and how it came out */
#define WAROUTLEN 25    /* and from there to the edge of the screen */

const char* nation_labels[NATIONOPTIONS]={ "Back","Map","Tension","Wars","Taxes","Weather","Rain" };
const char* nation_abouts[NATIONOPTIONS]={
    "Back to town",
    "Every state and territory, and who has it",
    "The North, the South and slavery",
    "Every war so far",
    "The tariff, war prices and federal taxes",
    "This year's rain all over the country",
    "The rain every year, and El Nino"
};
const unsigned int owner_colors[OWNERS]={ BLUE,MAGENTA,ORANGE,OLIVE,CYAN,RED,GOLD,GRAY,YELLOW,GREEN,BROWN };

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
    if (kind==CNORTHWAR) { return (out==OUTWON)?"New England came back":"New England left"; }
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
    text_add_int(text,count_frontier());text_add(text," ");text_add(text,tr("territories and Native lands"));text_add(text,". ");
    text_add_int(text,wars);text_add(text," ");text_add(text,tr((wars==1)?"war going":"wars going"));text_add(text,".");
}

/* "Tension is 35 out of 100." and what happens next */
void tension_line(char* text) {
    text[0]='\0';
    text_add(text,tr("Tension is"));text_add(text," ");text_add_int(text,nation.tension);text_add(text," ");text_add(text,tr("out of 100."));
    text_add(text," ");
    if (nation.split==SPLITWAR||nation.split==SPLITPEACE) { text_add(text,tr("The South left the Union."));return; }
    if (nation.split==SPLITNORTH) { text_add(text,tr("New England left the Union."));return; }
    if (nation.happened[THINGFREEDOM]) { text_add(text,tr("Slavery is over in the US."));return; }
    if (nation.tension>=80) { text_add(text,tr("The South could leave the Union any year now."));return; }
    if (nation.tension>=50) { text_add(text,tr("Congress can hardly agree on anything."));return; }
    text_add(text,tr("Things are calm for now."));
}

/* "Every farm pays $1.2 in federal taxes this year. The tariff is 25%." */
void tax_line(char* text) {
    text[0]='\0';
    text_add(text,tr("Every farm pays $"));text_add_tenths(text,town_dollars(nation.tax));text_add(text," ");
    text_add(text,tr("in federal taxes this year."));text_add(text," ");
    if (town_dollars(nation.tax)!=nation.tax) {
        text_add(text,tr("At 1800 prices that's $"));text_add_tenths(text,nation.tax);text_add(text,". ");
    }
    text_add(text,tr("The tariff is"));text_add(text," ");text_add_int(text,nation.tariff);text_add(text,"%.");
    if (nation.war_extra>0) {
        text_add(text," ");text_add(text,tr("Wars have prices back east up"));text_add(text," ");
        text_add_int(text,nation.war_extra/10);text_add(text,"%.");
    }
}

const char* tension_about="Tension goes up when slave states and free states come in unevenly, when there's new land in the West to fight over, and around elections. Compromises bring it down.";
const char* taxes_about="The country splits what it spends over all its states, so more states means less for each farm. Wars and the debt they leave make it more. The higher the tariff, the pricier things have to get before merchants ship them in from back east.";
const char* wars_about="Wars push prices back east up, and they take years to come back down. Farm hands leave to fight, and the armies buy food.";

/* ─── terminal ──────────────────────────────────────────────────── */

int region_at(int col,int row) {
    int n;
    for (n=0;n<REGIONS;n++) { if (region_table[n].col==col&&region_table[n].row==row) { return n; } }
    return NOREGION;
}

/* a letter grid: OH# is a state, IN+ a territory, WI. Native land, lowercase isn't in the US */
void print_nation_map() {
    char line[120],text[300];
    int row,col,region,look,owner,n,any;
    say("# state, + territory, . Native land, s slavery legal, ! fighting, * your farm. Lowercase isn't in the US.\n");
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
            text[4]=nation.fighting[region]?'!':((region==REGOH)?'*':' ');
            text[5]=' ';text[6]='\0';
            text_add(line,text);
        }
        text_add(line,"\n");
        print_text(line);
    }
    for (owner=1;owner<OWNERS;owner++) {
        text[0]='\0';any=0;
        text_add(text,tr(owner_names[owner]));text_add(text,":");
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
        war_years(text,n);text_add(text,"  ");text_add(text,tr(conflict_table[nation.conflict_kind[n]].name));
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
    text_add(text," ");text_add(text,tr("Rain here"));text_add(text,": ");text_add_int(text,weather.rain[AREAHOME]);text_add(text,"%. ");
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

void print_nation_view(int view,int year) {
    switch (view) {
        case NATIONMAP: { print_nation_map();break; }
        case NATIONWEATHER: { print_nation_weather(year);break; }
        case NATIONRAIN: { print_nation_rain(year);break; }
        case NATIONTENSION: { print_nation_tension(year);break; }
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
The map is one big piece of green land on the sea. Every region is a square of it, but there are no lines between them
unless something's different on each side:
- a thick black line where one country ends and another starts, so new lines show up when a part of the country breaks off,
- a dashed line where the states end and the territories and Native land start.
Native land is a darker green, slave land has stripes, and a red line goes around the fighting.
*/

#define MAPSEA -1
#define MAPCANADA -2
#define MAPMEXICO -3
#define LANDGREEN COLRGB(70,150,60)
#define WILDGREEN COLRGB(40,100,45)
#define SLAVEGREEN COLRGB(25,70,30)
#define NODATA COLRGB(48,48,48)

/* what's in every square: a region, Canada, Mexico or the sea. The empty squares in the north are the Great Lakes */
void map_grid(int grid[MAPROWS][MAPCOLS]) {
    int row,col,n;
    for (row=0;row<MAPROWS;row++) { for (col=0;col<MAPCOLS;col++) { grid[row][col]=MAPSEA; } }
    for (col=0;col<10;col++) { grid[0][col]=MAPCANADA; }
    for (col=0;col<5;col++) { grid[1][col]=MAPCANADA; }
    for (row=6;row<MAPROWS;row++) { for (col=0;col<3;col++) { grid[row][col]=MAPMEXICO; } }
    for (n=0;n<REGIONS;n++) { grid[region_table[n].row][region_table[n].col]=n; }
}

/* a region that's still part of a state, like Maine, goes with that state */
int map_look(int region) {
    return (nation.part_of[region]!=NOREGION)?nation.part_of[region]:region;
}

int map_owner(int square,int year) {
    if (square==MAPCANADA) { return OWNERBRITAIN; }
    if (square==MAPMEXICO) { return (year>=1821)?OWNERMEXICO:OWNERSPAIN; }
    return nation.owner[map_look(square)];
}

int map_state(int square) {
    return square>=0&&nation.status[map_look(square)]==STATUSSTATE;
}

int map_fighting(int square) {
    return square>=0&&nation.fighting[square];
}

int map_x(int col) { return GRAPHLEFT+col*CELLW; }
int map_y(int row) { return GRAPHTOP+row*CELLH; }

/* stripes that line up from one square to the next */
void map_stripes(int x,int y,unsigned int color) {
    int i,j;
    for (j=0;j<CELLH;j++) {
        for (i=0;i<CELLW;i++) { if ((x+i+y+j)%6==0) { gfx_put_pixel(x+i,y+j,color); } }
    }
}

void dashed_line(int x_0,int y_0,int x_1,int y_1,unsigned int color) {
    int n,count=bigger(abs_val(x_1-x_0),abs_val(y_1-y_0));
    for (n=0;n<=count;n++) {
        if ((n/4)%2==0) { gfx_put_pixel(x_0+(x_1-x_0)*n/bigger(count,1),y_0+(y_1-y_0)*n/bigger(count,1),color); }
    }
}

/* the line between two squares next to each other. right is 1 for the square to the right, 0 for the one below */
void map_edge(int col,int row,int right,int kind,unsigned int color) {
    int x=map_x(col+right),y=map_y(row+1-right),n;
    if (kind==0) {
        for (n=-1;n<=1;n++) {
            if (right) { gfx_line(x+n,map_y(row),x+n,map_y(row+1),color); } else { gfx_line(map_x(col),y+n,map_x(col+1),y+n,color); }
        }
    } else if (kind==1) {
        if (right) { dashed_line(x,map_y(row),x,map_y(row+1),color); } else { dashed_line(map_x(col),y,map_x(col+1),y,color); }
    } else {
        for (n=-1;n<=0;n++) {
            if (right) { gfx_line(x+n,map_y(row),x+n,map_y(row+1),color); } else { gfx_line(map_x(col),y+n,map_x(col+1),y+n,color); }
        }
    }
}

/* every line on the map: countries, where the states end, and the fighting */
void map_lines(int grid[MAPROWS][MAPCOLS],int year) {
    int row,col,side,here,next,next_col,next_row;
    for (row=0;row<MAPROWS;row++) {
        for (col=0;col<MAPCOLS;col++) {
            here=grid[row][col];
            for (side=0;side<2;side++) {
                next_col=col+side;next_row=row+1-side;
                if (next_col>=MAPCOLS||next_row>=MAPROWS) { continue; }
                next=grid[next_row][next_col];
                if (here!=MAPSEA&&next!=MAPSEA) {
                    if (map_owner(here,year)!=map_owner(next,year)) { map_edge(col,row,side,0,BLACK); }
                    else if (here>=0&&next>=0&&map_state(here)!=map_state(next)) { map_edge(col,row,side,1,BLACK); }
                }
                if (map_fighting(here)!=map_fighting(next)) { map_edge(col,row,side,2,RED); }
            }
        }
    }
    /* fighting on the edge of the map */
    for (row=0;row<MAPROWS;row++) {
        for (col=0;col<MAPCOLS;col++) {
            if (!map_fighting(grid[row][col])) { continue; }
            if (row==0) { gfx_line(map_x(col),map_y(0),map_x(col+1),map_y(0),RED); }
            if (col==0) { gfx_line(map_x(0),map_y(row),map_x(0),map_y(row+1),RED); }
            if (col==MAPCOLS-1) { gfx_line(map_x(MAPCOLS)-1,map_y(row),map_x(MAPCOLS)-1,map_y(row+1),RED); }
        }
    }
}

/* text in the middle of a square, one word to a line, so long names stay near their land */
void map_words(int col,int row,const char* text,unsigned int color) {
    char word[40];
    int n=0,lines=1,length,line=0,x_mid=map_x(col)+CELLW/2,y_mid=map_y(row)+CELLH/2;
    for (n=0;text[n]!='\0';n++) { if (text[n]==' ') { lines++; } }
    n=0;
    while (text[n]!='\0') {
        length=0;
        while (text[n]!='\0'&&text[n]!=' '&&length<39) { word[length++]=text[n++]; }
        word[length]='\0';
        if (text[n]==' ') { n++; }
        gfx_draw_raw(keep_between(x_mid-length*4,map_x(0)+2,map_x(MAPCOLS)-length*8-2),y_mid-lines*5+line*10+1,word,color);
        line++;
    }
}

/* the square of an owner closest to the middle of all its land, not counting your farm's */
int map_middle(int grid[MAPROWS][MAPCOLS],int owner,int year,int* best_col,int* best_row) {
    int row,col,count=0,sum_col=0,sum_row=0,best=-1,far;
    for (row=0;row<MAPROWS;row++) {
        for (col=0;col<MAPCOLS;col++) {
            if (grid[row][col]==MAPSEA||map_owner(grid[row][col],year)!=owner) { continue; }
            count++;sum_col+=col*10;sum_row+=row*10;
        }
    }
    if (count==0) { return 0; }
    for (row=0;row<MAPROWS;row++) {
        for (col=0;col<MAPCOLS;col++) {
            if (grid[row][col]==MAPSEA||grid[row][col]==REGOH||map_owner(grid[row][col],year)!=owner) { continue; }
            far=abs_val(col*10-sum_col/count)+abs_val(row*10-sum_row/count);
            if (best<0||far<best) { best=far;*best_col=col;*best_row=row; }
        }
    }
    return best>=0;
}

const char* map_owner_name(int owner) {
    return (owner==OWNERBRITAIN)?"British North America":owner_names[owner];
}

/* rain is 1 for the weather map, which shows this year's rain instead of what's settled */
void map_draw(int grid[MAPROWS][MAPCOLS],int year,int rain) {
    int row,col,square;
    unsigned int color;
    gfx_rect_fill(GRAPHLEFT,GRAPHTOP,MAPCOLS*CELLW,MAPROWS*CELLH,NAVY);
    for (row=0;row<MAPROWS;row++) {
        for (col=0;col<MAPCOLS;col++) {
            square=grid[row][col];
            if (square==MAPSEA) { continue; }
            if (rain) { color=(square>=0)?rain_color(region_table[square].section):NODATA; }
            else { color=(square>=0&&nation.status[map_look(square)]==STATUSNATIVE)?WILDGREEN:LANDGREEN; }
            gfx_rect_fill(map_x(col),map_y(row),CELLW,CELLH,color);
            if (!rain&&square>=0&&nation.slave[map_look(square)]&&nation.status[map_look(square)]!=STATUSNATIVE) {
                map_stripes(map_x(col),map_y(row),SLAVEGREEN);
            }
        }
    }
    map_lines(grid,year);
    col=region_table[REGOH].col;row=region_table[REGOH].row;
    gfx_draw_raw(map_x(col)+CELLW/2-4,map_y(row)+CELLH/2-4,"*",rain?BLACK:GOLD);
}

/* the samples under the map */
int map_key_line(int x,int y,int kind,const char* label) {
    if (kind==0) { gfx_rect_fill(x,y+3,14,3,BLACK);gfx_rect(x-1,y+2,16,5,GRAY); }
    else if (kind==1) { gfx_rect_fill(x-1,y,16,10,LANDGREEN);dashed_line(x,y+5,x+14,y+5,BLACK); }
    else { gfx_rect(x,y,14,10,RED);gfx_rect(x+1,y+1,12,8,RED); }
    return gfx_draw_string(x+18,y+1,label,GRAY)+14;
}

int map_key_box(int x,int y,unsigned int color,int stripes,const char* label) {
    int i,j;
    gfx_rect_fill(x,y,14,10,color);
    if (stripes) { for (j=0;j<10;j++) { for (i=0;i<14;i++) { if ((i+j)%6==0) { gfx_put_pixel(x+i,y+j,SLAVEGREEN); } } } }
    return gfx_draw_string(x+18,y+1,label,GRAY)+14;
}

int gui_nation_map(int year) {
    int grid[MAPROWS][MAPCOLS],n,x,y,col=0,row=0,shown[OWNERS];
    char text[300];
    gfx_draw_string(GRAPHLEFT,GRAPHTOP-15,"The country, and who has what",WHITE);
    map_grid(grid);
    map_draw(grid,year,0);
    /* every country's name on its land */
    for (n=0;n<OWNERS;n++) { shown[n]=0; }
    for (n=0;n<REGIONS;n++) { shown[nation.owner[n]]=1; }
    shown[OWNERBRITAIN]=1;shown[(year>=1821)?OWNERMEXICO:OWNERSPAIN]=1;
    for (n=0;n<OWNERS;n++) {
        if (shown[n]&&map_middle(grid,n,year,&col,&row)) { map_words(col,row,tr(map_owner_name(n)),BLACK); }
    }
    y=GRAPHTOP+MAPROWS*CELLH+6;
    x=map_key_line(GRAPHLEFT,y,0,"Country border");
    map_key_line(x,y,1,"Where the states end");
    y+=14;
    x=map_key_box(GRAPHLEFT,y,LANDGREEN,0,"Settled");
    x=map_key_box(x,y,WILDGREEN,0,"Native land");
    map_key_box(x,y,LANDGREEN,1,"Slavery is legal");
    y+=14;
    x=map_key_line(GRAPHLEFT,y,2,"Fighting");
    gfx_draw_string(x,y+1,"* Your farm",GOLD);
    y+=18;
    states_line(text);
    return gfx_draw_wrapped(GRAPHLEFT,y,52,text,WHITE);
}

/* this year's rain over the same map, with the country lines on top */
int gui_nation_weather(int year) {
    int grid[MAPROWS][MAPCOLS],n,x,y,col,row,area,count,sum_col,sum_row,best,far,best_col=0,best_row=0;
    unsigned int color;
    char text[300];
    gfx_draw_string(GRAPHLEFT,GRAPHTOP-15,"The weather this year, and who has what",WHITE);
    map_grid(grid);
    map_draw(grid,year,1);
    /* every area's rain in the middle of it */
    for (area=0;area<AREAS;area++) {
        count=0;sum_col=0;sum_row=0;best=-1;
        for (n=0;n<REGIONS;n++) {
            if (region_table[n].section==area) { count++;sum_col+=region_table[n].col*10;sum_row+=region_table[n].row*10; }
        }
        if (count==0) { continue; }
        for (n=0;n<REGIONS;n++) {
            if (region_table[n].section!=area||n==REGOH) { continue; }
            far=abs_val(region_table[n].col*10-sum_col/count)+abs_val(region_table[n].row*10-sum_row/count);
            if (best<0||far<best) { best=far;best_col=region_table[n].col;best_row=region_table[n].row; }
        }
        color=rain_color(area);
        text[0]='\0';text_add_int(text,weather.rain[area]);
        map_words(best_col,best_row,text,light_color(color)?BLACK:WHITE);
    }
    /* Canada and Mexico, which nobody keeps the rain for */
    col=0;row=0;
    if (map_middle(grid,OWNERBRITAIN,year,&col,&row)&&grid[row][col]==MAPCANADA) { map_words(col,row,tr(map_owner_name(OWNERBRITAIN)),GRAY); }
    n=(year>=1821)?OWNERMEXICO:OWNERSPAIN;
    if (map_middle(grid,n,year,&col,&row)&&grid[row][col]==MAPMEXICO) { map_words(col,row,tr(owner_names[n]),GRAY); }
    x=GRAPHLEFT;y=GRAPHTOP+MAPROWS*CELLH+6;
    for (n=0;n<6;n++) { legend_wrap(&x,&y,rain_colors[n],rain_words[n]); }
    y+=14;
    x=map_key_line(GRAPHLEFT,y,0,"Country border");
    map_key_line(x,y,1,"Where the states end");
    y+=14;
    x=map_key_line(GRAPHLEFT,y,2,"Fighting");
    gfx_draw_string(x,y+1,"* Your farm",GOLD);
    y+=18;
    weather_line(text,year);
    y=gfx_draw_wrapped(GRAPHLEFT,y,52,text,WHITE)+4;
    return gfx_draw_wrapped(GRAPHLEFT,y,52,tr(weather_short),GRAY);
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

int gui_nation_tension(int year) {
    int count=nation_points(year),i,most=10,top,x,y;
    char text[300];
    gui_graph_frame(0,100,20,"Tension between the North and the South","",1800,count);
    for (i=0;i<count;i++) { most=bigger(most,bigger(nation.past_free[i],nation.past_slave[i])); }
    top=right_axis(5,most,WHITE,0);
    nation_series(nation.past_free,count,1,top,GREEN);
    nation_series(nation.past_slave,count,1,top,RED);
    nation_series(nation.past_tension,count,1,100,YELLOW);
    y=GRAPHTOP+GRAPHH+20;
    x=GRAPHLEFT;
    legend_wrap(&x,&y,YELLOW,"Tension");
    legend_wrap(&x,&y,GREEN,"Free states");
    legend_wrap(&x,&y,RED,"Slave states");
    y+=14;
    gfx_draw_string(GRAPHLEFT,y,"States go by the numbers on the right.",GRAY);
    y+=16;
    tension_line(text);
    y=gfx_draw_wrapped(GRAPHLEFT,y,52,text,WHITE)+4;
    return gui_bank_note(y,tension_about,GRAY);
}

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
    y=gui_bank_note(y,"The tariff and war prices go by the percent on the left. Taxes go by the dollars on the right, at 1800 prices.",GRAY)+4;
    tax_line(text);
    y=gfx_draw_wrapped(GRAPHLEFT,y,52,text,WHITE)+4;
    return gui_bank_note(y,taxes_about,GRAY);
}

int gui_nation_wars() {
    int n,row=0,y=GRAPHTOP;
    unsigned int color;
    char text[40];
    gfx_draw_string(TABLEX,GRAPHTOP-15,"Every war so far, newest first",WHITE);
    if (nation.conflict_count==0) { return gfx_draw_wrapped(TABLEX,y,61,"No wars yet.",GRAY); }
    for (n=nation.conflict_count-1;n>=0&&row<WARROWS;n--) {
        color=(nation.conflict_end[n]==0)?RED:WHITE;
        war_years(text,n);
        gfx_draw_raw(TABLEX,y,text,color);
        gui_cut(TABLEX+80,y,conflict_table[nation.conflict_kind[n]].name,WARNAMELEN,color);
        gui_cut(TABLEX+80+8*WARNAMELEN+8,y,outcome_text(n),WAROUTLEN,(nation.conflict_end[n]==0)?RED:GRAY);
        y+=TABLEROW;row++;
    }
    return gfx_draw_wrapped(TABLEX,y+8,61,wars_about,GRAY);
}

void gui_nation_view(int view,int year) {
    switch (view) {
        case NATIONMAP: { gui_nation_map(year);break; }
        case NATIONWEATHER: { gui_nation_weather(year);break; }
        case NATIONRAIN: { gui_nation_rain(year);break; }
        case NATIONTENSION: { gui_nation_tension(year);break; }
        case NATIONWARS: { gui_nation_wars();break; }
        default: { gui_nation_taxes(year);break; }
    }
}

/* the country in a few numbers, under the buttons */
void gui_nation_numbers(int y) {
    char text[100];
    text[0]='\0';text_add_int(text,states_paying());text_add(text," ");text_add(text,tr("states"));
    gfx_draw_raw(UILEFT,y,text,WHITE);y+=14;
    text[0]='\0';text_add(text,tr("Tension"));text_add(text," ");text_add_int(text,nation.tension);
    gfx_draw_raw(UILEFT,y,text,(nation.tension>=80)?RED:WHITE);y+=14;
    text[0]='\0';text_add(text,tr("Tariff"));text_add(text," ");text_add_int(text,nation.tariff);text_add(text,"%");
    gfx_draw_raw(UILEFT,y,text,WHITE);y+=14;
    text[0]='\0';text_add(text,tr("Tax a farm"));text_add(text," $");text_add_tenths(text,town_dollars(nation.tax));
    gfx_draw_raw(UILEFT,y,text,WHITE);y+=14;
    text[0]='\0';text_add_int(text,wars_going());text_add(text," ");text_add(text,tr((wars_going()==1)?"war going":"wars going"));
    gfx_draw_raw(UILEFT,y,text,(wars_going()>0)?RED:WHITE);
}

void gui_nation(int view,int year) {
    int n;
    if (!gfx_present()) { return; }
    ui_screen("Nation",CYAN);
    for (n=0;n<NATIONOPTIONS;n++) { ui_button(UITOP,n,nation_labels[n],NULL,view==n); }
    gui_nation_view(view,year);
    gui_nation_numbers(UITOP+NATIONOPTIONS*UIROW+8);
    ui_hint("Congress, the wars and the states all change what your crops sell for and what your farms cost to run.");
}

/* the Nation, from the Town menu. You stay until you pick Back */
void nation_menu(struct game* game,int* ans) {
    char prompt[300];
    int view=NATIONMAP;

    say("\n=== ");say("Nation");say(" ===\n");
    print_nation_view(view,game->year);
    options_prompt(prompt,nation_labels,NATIONOPTIONS);
    gui_nation(view,game->year);
    say(prompt);
    *ans=0;
    while (*ans!=1) {
        ui_wait(ans);
        if (*ans==1) { break; }
        if (*ans<1||*ans>NATIONOPTIONS) {
            feedback_update("Num too large.\n");
        } else {
            view=*ans-1;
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
