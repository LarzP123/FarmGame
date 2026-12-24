#ifndef GOODS
#define GOODS

#include "makers.c"

void draw_middle(int x,int y,int wide,const char* text,unsigned int color);

/*
Supply & Demand: the two curves for every good in the game and every machine the makers in town make, and a big grid with
a picture of each one to click. Goods nobody in town has yet still get a page that says why. Machines are made of goods,
so a machine's page links to what it's made of, and those pages link back to the machines.
*/

#define ICONSIZE 10  /* dots across and down in every picture */
#define ICONSCALE 3  /* pixels for every dot in the grid */
#define GRIDCOLS 8
#define GRIDLEFT 300
#define GRIDWIDE 59
#define GRIDHIGH 46
#define CURVEHIGH 156 /* the graph is shorter here, so the grid fits under it */
#define SPOTTOP (GRAPHTOP+CURVEHIGH+40) /* the row of buttons for other parts of the country */
#define SPOTHIGH 18
#define GRIDTOP (SPOTTOP+SPOTHIGH+4)
#define LINKTOP (GRIDTOP+4*GRIDHIGH+2)
#define LINKLEFT 300
#define LINKSTEP 12  /* one line of links to the next */
#define MAKERCOLS 5
#define TRAILYEARS 12 /* past years on the curves graph */

/* every good, then every machine. X is its own color and o is the second one */
const char* icon_rows[THINGCOUNT][ICONSIZE]={
    /* Corn */ { "....o.....","...oXX....","..oXXXX...","..oXXXXo..","..oXXXXo..","..oXXXXo..","...XXXXo..","...oXXo...","....oo....","....o....." },
    /* Beans */ { "..........",".......XX.","......XXX.",".....XXoX.","....XXoX..","...XoXX...","..XoXX....",".XXXX.....",".XX.......",".........." },
    /* Squash */ { "....o.....","....o.....","...XXX....","..XXXXX...","..XXXXX...",".XXXXXXX..","XXXXXXXXX.","XXXXXXXXX.",".XXXXXXX..","..XXXXX..." },
    /* Potatoes */ { "..........","...XXXX...","..XXXXXXX.",".XXoXXXXX.",".XXXXXoXX.",".XXXXXXXX.","..XoXXXXX.","..XXXXXX..","....XXX...",".........." },
    /* Wheat */ { "....X.....","...X.X....","...XXX....","..X.X.X...","..XXXXX...","..X.X.X...","...XXX....","....o.....","....o.....","....o....." },
    /* Tomatoes */ { "...o.o....","....oo....","..XXXXXX..",".XXXXXXXX.",".XXXXXXXX.",".XXXXXXXX.",".XXXXXXXX.","..XXXXXX..","...XXXX...",".........." },
    /* Cotton */ { "..XX..XX..",".XXXXXXXX.",".XXXXXXXX.","..XXXXXX..",".XXXXXXXX.","..XoooXX..","...ooo....","....o.....","....o.....","....o....." },
    /* Peanuts */ { "..XXX.....",".XXoXX....",".XXXXX....","..XXXX....","...XXXX...","....XXXX..","....XXoXX.","....XXXXX.",".....XXX..",".........." },
    /* Pumpkins */ { ".....o....","....o.....",".XX.XX.XX.","XXXXXXXXXX","XXXXXXXXXX","XXXXXXXXXX","XXXXXXXXXX","XXXXXXXXXX",".XX.XX.XX.",".........." },
    /* Tobacco */ { "....X.....","...XXX....","..XXoXX...","..XXoXX...",".XXXoXXX..",".XXXoXXX..",".XXXoXXX..","..XXoXX...","...XoX....","....o....." },
    /* Milk */ { "...XXXX...","...oooo...","...XXXX...","..XXXXXX..",".XXXXXXXX.",".XXXXXXXX.",".XXXXXXXX.",".XXXXXXXX.",".XXXXXXXX.","..oooooo.." },
    /* Fish */ { "..........","..........","...XXXX...",".XXXXXXX.X","XoXXXXXXXX","XXXXXXXXX.",".XXXXXXXXX","...XXXX..X","..........",".........." },
    /* Timber */ { "..........",".XXXXXXXo.",".XXXXXXXo.","..........","XXXXXXXXo.","XXXXXXXXo.","..........",".XXXXXXXo.",".XXXXXXXo.",".........." },
    /* Coal */ { "..........","....XXX...","...XXoXX..","..XXXXXX..",".XXXXXXXX.","XXXoXXXXXX","XXXXXXXoXX",".XXXXXXXX.","..XXXXXX..",".........." },
    /* Iron */ { "..........","..........","..........","...oooooo.","..oooooooX",".XXXXXXXXX",".XXXXXXXXX",".XXXXXXXX.","..........",".........." },
    /* Wool */ { "...XXXX...",".XXXXXXXX.",".XXooXXXX.","XXXXXooXXX","XXooXXXXXX","XXXXooXXXX","XXXXXXooXX",".XXooXXXX.",".XXXXXXXX.","...XXXX..o" },
    /* Flour */ { "...o..o...","....oo....","...XXXX...","..XXXXXX..",".XXXXXXXX.",".XXXXXXXX.",".XXXXXXXX.",".XXXXXXXX.",".XXXXXXXX.","..XXXXXX.." },
    /* Bread */ { "..........","..........","..XXXXXX..",".XXoXXoXX.","XXoXXoXXXX","XXXXXXXXXX","XXXXXXXXXX","XXXXXXXXXX",".XXXXXXXX.",".........." },
    /* Pie */ { "..........","..........",".oooooooo.","oXoXoXoXoo","oooooooooo",".XXXXXXXX.",".XXXXXXXX.","..oooooo..","..........",".........." },
    /* Whiskey */ { "....oo....","....XX....","...XXXX...","..XXXXXX..",".XXXXXXXX.",".XoXoXoXX.",".XXXXXXXX.",".XXXXXXXX.",".XXXXXXXX.","..XXXXXX.." },
    /* Clothes */ { ".XXX..XXX.","XXXXooXXXX","XXXXXXXXXX",".XXXXoXXX.","..XXXXXX..","..XXXoXX..","..XXXXXX..","..XXXoXX..","..XXXXXX..",".........." },
    /* Furniture */ { ".X........",".X........",".X........",".X........",".XooooooX.",".XXXXXXXX.",".X......X.",".X......X.",".X......X.",".........." },
    /* Tools */ { ".XXXXXX...","XXXXXXXX..",".XXXXXX...","...oo.....","...oo.....","...oo.....","...oo.....","...oo.....","...oo.....","...oo....." },
    /* Cigars */ { "..........","..........",".......XX.","......XXX.",".....XXX..","....XXX...","...XXX....","..XXX.....",".oXX......","o........." },
    /* Canned Goods */ { "..XXXXXX..",".XXXXXXXX.",".XXXXXXXX.",".oooooooo.",".oooooooo.",".oooooooo.",".XXXXXXXX.",".XXXXXXXX.","..XXXXXX..",".........." },
    /* Peanut Brittle */ { "..........","..........","XXXXXXXX..","XoXXoXXXX.","XXXoXXXoXX","XoXXXXoXXX",".XXXoXXXXX","..XXXXXXX.","..........",".........." },
    /* Steel */ { "XXXXXXXXXX","XoooooooXX","...XXXX...","...XXXX...","...XoXX...","...XoXX...","...XXXX...","...XXXX...","XXXXXXXXXX","XXXXXXXXXX" },
    /* Seed Drill */ { "..........",".XXXXXXXX.",".XXXXXXXX.","..XXXXXX..","...X..X...","..ooo.ooo.","..o.o.o.o.","..ooo.ooo.","..........",".........." },
    /* Steel Plow */ { "o.........",".o........","..o.......","...o......","....o.....","....XX....","...XXXX...","..XXXXXX..",".XXXXXXX..","XXXXXX...." },
    /* Mechanical Reaper */ { "..XXXXX...",".X.X.X.X..","..XXXXX...","....X.....","..ooooo...",".oo...oo..",".o..X..o..",".oo...oo..","..ooooo...","oooooooooo" },
    /* Steam Tractor */ { ".o........",".o....XXX.","XXXXXXX.X.","XXXXXXXXX.","XXXXXXXXX.",".ooo.oooo.",".o.o.o..o.",".ooo.o..o.",".....oooo.",".........." },
    /* Telegraph */ { "XXXXXXXXXX","..........",".oooooooo.",".o..oo..o.","....oo....","....oo....","....oo....","....oo....","....oo....","...oooo..." }
};
const unsigned int icon_second[THINGCOUNT]={ GREEN,OLIVE,BROWN,BROWN,BROWN,GREEN,BROWN,GOLD,GREEN,BROWN,GRAY,WHITE,GOLD,WHITE,WHITE,GRAY,BROWN,BROWN,GOLD,BROWN,WHITE,GOLD,BROWN,RED,WHITE,GOLD,WHITE,BROWN,BROWN,GRAY,GRAY,BROWN };

/* where the columns of the makers' table start, and what's on top of them */
const int maker_col_x[MAKERCOLS]={ 0,168,216,296,344 };
const char* maker_cols[MAKERCOLS]={ "Maker","Price","Materials","Work","Profit" };

/* where the curves can look: your town, or a spot in trademap.c's places */
#define CURVESPOTS 7
#define SPOTCODE 200                   /* clicking one on the Year Report gives SPOTCODE plus which one */
#define CURVESPOTCODE (VIEWCODE-93)    /* and in the Prices tab, CURVESPOTCODE minus which one */
const char* spot_town() { return watching?"The town":"Your town"; }
const char* curve_spot_names[CURVESPOTS]={ "Your town","Back East","Lakes","Gulf","Plains","West","Europe" };
int curve_spot=0;
#define TARIFFCODE (VIEWCODE-20)       /* the button for who pays the tariff */
int curve_tariff=0;
int gui_place_curves(struct county* county,int thing);
void print_place_curves(struct county* county,int thing);

int curves_listed=0; /* 1 once the terminal has shown the numbers for every good */

int is_machine(int thing) { return thing>=GOODCOUNT; }

const char* thing_name(int thing) {
    if (is_machine(thing)) { return items_table[recipe_table[thing-GOODCOUNT].item].name; }
    return good_table[thing].name;
}

unsigned int thing_color(int thing) {
    if (is_machine(thing)) { return items_table[recipe_table[thing-GOODCOUNT].item].color; }
    return good_table[thing].color;
}

/* goods the town has and machines somebody has invented. The rest get drawn faded */
int thing_here(struct county* county,int thing) {
    if (is_machine(thing)) { return machine_invented(thing-GOODCOUNT,machine_year()); }
    return county->have[thing];
}

/* a picture with its top left corner at x,y. Faded leaves out every other dot */
void draw_icon_as(int thing,int x,int y,int scale,int faded,unsigned int color) {
    int row,col;
    char dot;
    for (row=0;row<ICONSIZE;row++) {
        for (col=0;col<ICONSIZE;col++) {
            dot=icon_rows[thing][row][col];
            if (dot=='.'||(faded&&(row+col)%2==1)) { continue; }
            gfx_rect_fill(x+col*scale,y+row*scale,scale,scale,(dot=='X')?color:icon_second[thing]);
        }
    }
}
void draw_icon(int thing,int x,int y,int scale,int faded) { draw_icon_as(thing,x,y,scale,faded,thing_color(thing)); }

/* what clicking a picture gives: a number on the Year Report, and a view code in the Market tab */
int icon_code(int thing) {
    return (ui_tab==TABHOME)?ICONCODE+thing:CURVEICONCODE-thing;
}

/* ─── drawing the pages ─────────────────────────────────────────── */

/* the box, the dotted lines and the numbers for a curves graph. What goes across has unit of it to a number, like 100
bushels to a load. Returns how much fits across, for curve_x */
int curve_frame(int most,int unit,int top,const char* across) {
    char num_buf[16];
    int tick,value,x,y;
    gfx_rect(GRAPHLEFT,GRAPHTOP,GRAPHW,CURVEHIGH,WHITE);
    /* wide enough that this year sits about in the middle */
    tick=nice_step((most*17/10+unit*4-1)/(unit*4));
    most=tick*unit*4;
    for (value=0;value<=4;value++) {
        x=GRAPHLEFT+value*(GRAPHW-1)/4;
        for (y=GRAPHTOP;y<GRAPHTOP+CURVEHIGH;y+=4) { gfx_put_pixel(x,y,BLUE); }
        int_to_str(value*tick,num_buf);
        gfx_draw_raw(x-((value==4)?8*(int)my_strlen(num_buf):0),GRAPHTOP+CURVEHIGH+5,num_buf,WHITE);
    }
    gfx_draw_string(GRAPHLEFT+GRAPHW/8-16,GRAPHTOP+CURVEHIGH+5,across,GRAY);
    tick=nice_step((top+3)/4);
    for (value=0;value<=top;value+=tick) {
        y=graph_y(value,0,top);
        for (x=GRAPHLEFT;x<GRAPHLEFT+GRAPHW;x+=4) { gfx_put_pixel(x,y,BLUE); }
        num_buf[0]='$';int_to_str(value,num_buf+1);
        gfx_draw_raw(GRAPHLEFT-8-8*(int)my_strlen(num_buf),y-4,num_buf,WHITE);
    }
    return most;
}

/* a dashed line at what a good goes for back east. Merchants ship more in when it costs a lot more here */
void back_east_line(int good,int top) {
    int x,y,price=world_price(good);
    if (price>top) { return; }
    y=graph_y(price,0,top);
    for (x=GRAPHLEFT+1;x<GRAPHLEFT+GRAPHW-1;x+=8) { gfx_hline(x,smaller(x+4,GRAPHLEFT+GRAPHW-2),y,GRAY); }
}

/* what the box over a picture says */
void thing_text(char* text,struct county* county,int thing) {
    text[0]='\0';
    if (is_machine(thing)) {
        if (!thing_here(county,thing)) { text_add(text,"Nobody has invented it yet. ");text_add(text,"The first ones come around ");text_add_int(text,items_table[recipe_table[thing-GOODCOUNT].item].first_year);text_add(text,"."); }
        else if (guess_items!=NULL) { text_add(text,"$");text_add_int(text,machine_price(guess_items,thing-GOODCOUNT));text_add(text," from the best maker. A machine for your farms."); }
        return;
    }
    if (!county->have[thing]) { text_add(text,"Nobody in town has any yet. Back east it goes for $");text_add_int(text,world_price(thing));text_add(text," a load.");return; }
    text_add(text,"$");text_add_int(text,county->price[thing]);text_add(text," a load. Normal is $");text_add_int(text,normal_price(thing));
    text_add(text,", and back east it's $");text_add_int(text,world_price(thing));text_add(text,".");
}

/* every good and every machine, big enough to see. The faded ones aren't in town yet */
void gui_icon_grid(struct county* county,int picked,int code,int step) {
    int thing,x,y,here;
    char text[TIPTEXT];
    for (thing=0;thing<THINGCOUNT;thing++) {
        x=GRIDLEFT+(thing%GRIDCOLS)*GRIDWIDE;
        y=GRIDTOP+(thing/GRIDCOLS)*GRIDHIGH;
        here=thing_here(county,thing);
        add_hitbox(x,y,GRIDWIDE-3,GRIDHIGH-2,code+step*thing);
        gfx_rect_fill(x,y,GRIDWIDE-3,GRIDHIGH-2,(thing==picked)?COLRGB(70,64,20):COLRGB(16,20,44));
        gfx_rect(x,y,GRIDWIDE-3,GRIDHIGH-2,(thing==picked)?YELLOW:NAVY);
        draw_icon(thing,x+(GRIDWIDE-3-ICONSIZE*ICONSCALE)/2,y+2,ICONSCALE,!here);
        draw_middle(x+1,y+34,GRIDWIDE-5,tr(thing_name(thing)),(thing==picked)?YELLOW:here?WHITE:GRAY);
        thing_text(text,county,thing);
        add_tip(x,y,GRIDWIDE-3,GRIDHIGH-2,thing_name(thing),text);
    }
}

/* a little picture and the name, which you can click. amount goes after it when it isn't 0, like "Steel x39".
It goes on the next line when it doesn't fit. Returns the x after it */
int link_item(int x,int* y,int thing,int amount) {
    char num_buf[16];
    int width=ICONSIZE+4+8*(int)my_strlen(tr(thing_name(thing)))+8;
    num_buf[0]='\0';
    if (amount>0) { num_buf[0]='x';int_to_str(amount,num_buf+1);width+=8+8*(int)my_strlen(num_buf); }
    if (x+width>GRAPHLEFT+GRAPHW&&x>LINKLEFT+100) { x=LINKLEFT+16;*y+=LINKSTEP; }
    add_hitbox(x,*y-2,width-8,ICONSIZE+3,icon_code(thing));
    draw_icon(thing,x,*y-1,1,0);
    x=gfx_draw_string(x+ICONSIZE+4,*y,thing_name(thing),thing_color(thing));
    if (amount>0) { x=gfx_draw_raw(x+8,*y,num_buf,GRAY); }
    return x+8;
}

/* what a good is made from and what gets made from it, workshops and machines both. Returns the y under it */
int gui_good_links(int good,int y) {
    const struct job_info *job;
    int n,x=LINKLEFT,found=0;
    for (n=0;n<JOBCOUNT;n++) {
        job=&job_table[n];
        if (job->makes!=good||job->input==NOGOOD) { continue; }
        x=gfx_draw_string(LINKLEFT,y,"Made from:",WHITE)+8;
        x=link_item(x,&y,job->input,0);
        if (job->other!=NOGOOD) { x=gfx_draw_string(x,y,"or",GRAY)+8;x=link_item(x,&y,job->other,0); }
        if (job->input_2!=NOGOOD) { x=gfx_draw_string(x,y,"and",GRAY)+8;link_item(x,&y,job->input_2,0); }
        y+=LINKSTEP;
    }
    for (n=0;n<JOBCOUNT;n++) {
        job=&job_table[n];
        if (job->makes==NOGOOD||(job->input!=good&&job->other!=good&&job->input_2!=good)) { continue; }
        if (!found) { x=gfx_draw_string(LINKLEFT,y,"Goes into:",WHITE)+8;found=1; }
        x=link_item(x,&y,job->makes,0);
    }
    for (n=0;n<RECIPECOUNT;n++) {
        if (recipe_good(n,0)!=good&&recipe_good(n,1)!=good&&recipe_good(n,2)!=good) { continue; }
        if (!found) { x=gfx_draw_string(LINKLEFT,y,"Goes into:",WHITE)+8;found=1; }
        x=link_item(x,&y,GOODCOUNT+n,0);
    }
    return found?y+LINKSTEP:y;
}

/* why the town doesn't have a good, and what it goes for back east */
void missing_text(char* text,struct county* county,int good) {
    const struct job_info *job;
    int n,missing=NOGOOD;
    text[0]='\0';
    if (good_table[good].is_crop) {
        text_add(text,tr("Nobody around here grows"));text_add(text," ");text_add(text,tr(good_table[good].name));
        text_add(text," ");text_add(text,tr("yet."));
    } else {
        for (n=0;n<JOBCOUNT;n++) {
            job=&job_table[n];
            if (job->makes!=good||job->input==NOGOOD) { continue; }
            if (!county->have[job->input]&&(job->other==NOGOOD||!county->have[job->other])) { missing=job->input; }
            else if (job->input_2!=NOGOOD&&!county->have[job->input_2]) { missing=job->input_2; }
        }
        text_add(text,tr("Nobody in town makes"));text_add(text," ");text_add(text,tr(good_table[good].name));text_add(text,".");
        if (missing!=NOGOOD) {
            text_add(text," ");text_add(text,tr("It takes"));text_add(text," ");text_add(text,tr(good_table[missing].name));
            text_add(text,", ");text_add(text,tr("and there isn't any in town."));
        }
    }
    text_add(text," ");text_add(text,tr("Back east it goes for"));text_add(text," $");text_add_int(text,world_price(good));
    text_add(text," ");text_add(text,tr("a load."));
}

/* where supply passes demand, read off the points. The prices go from low to high. -1 if it never does */
int curve_cross(const int* prices,const int* buy,const int* sell,int count) {
    int n,gap,last=0;
    for (n=0;n<count;n++) {
        gap=buy[n]-sell[n];
        if (gap<=0) { return n?prices[n-1]+part_of(prices[n]-prices[n-1],last,bigger(last-gap,1)):prices[0]; }
        last=gap;
    }
    return -1;
}

/* "The tariff adds about $3 a load and shipping adds about $6." The prices are where the curves cross with all of it,
without the tariff, and with free shipping */
void border_text(char* text,int now,int no_tariff,int free_ship) {
    int tariff=now>0&&no_tariff>0?now-no_tariff:0,freight=now>0&&free_ship>0?now-free_ship:0;
    text[0]='\0';
    if (freight<0) { text_add(text,"Shipping makes it hard to sell far away, which keeps it about $");text_add_int(text,-freight);text_add(text," cheaper here. "); }
    if (tariff<=0&&freight<=0) { return; }
    if (tariff>0) { text_add(text,"The tariff adds about $");text_add_int(text,tariff); }
    if (freight>0) { text_add(text,tariff>0?" and shipping adds about $":"Shipping adds about $");text_add_int(text,freight); }
    text_add(text," to the price. Dotted lines: supply without that. ");
}

/* what something from back east costs by the time merchants bother to bring it here: the price there, shipping and tariff */
int landed_price(int good,int tariff) { return world_price(good)*(ship_in_pct+(good_table[good].is_crop?0:tariff))/100; }

/* "Merchants bring it in past $149: $79 back east, $63 shipping and $7 tariff." */
void landed_text(char* text,int good) {
    int east=world_price(good),freight=landed_price(good,0),all=landed_price(good,tariff_pct);
    text[0]='\0';
    text_add(text,"Merchants bring it in past $");text_add_int(text,all);text_add(text,": $");text_add_int(text,east);text_add(text," back east");
    text_add(text,all>freight?", $":" and $");text_add_int(text,freight-east);text_add(text," shipping");
    if (all>freight) { text_add(text," and $");text_add_int(text,all-freight);text_add(text," tariff"); }
    text_add(text,". ");
}

/* the same thing as a bar up the side of the graph, starting from the price back east */
void landed_bar(int good,int top) {
    int prices[3],n,low,high;
    char text[NEWSLEN*3];
    prices[0]=world_price(good);prices[1]=landed_price(good,0);prices[2]=landed_price(good,tariff_pct);
    for (n=0;n<2;n++) {
        if (prices[n]>=top) { return; }
        low=graph_y(prices[n],0,top);high=graph_y(smaller(prices[n+1],top),0,top);
        gfx_rect_fill(GRAPHLEFT+GRAPHW-11,high,9,low-high,n?MAGENTA:GREEN);
    }
    landed_text(text,good);
    add_tip(GRAPHLEFT+GRAPHW-14,GRAPHTOP,14,graph_y(prices[0],0,top)-GRAPHTOP,"Getting it here",text);
}

/* a line with gaps in it, for a supply that isn't real */
void draw_dashes(const int* across,const int* prices,int count,int most,int top,unsigned int color) {
    int n,k,x,y,x_2,y_2,steps;
    for (n=1;n<count;n++) {
        if (across[n]>most&&across[n-1]>most) { continue; }
        x=curve_x(smaller(across[n-1],most),most);y=graph_y(keep_between(prices[n-1],0,top),0,top);
        x_2=curve_x(smaller(across[n],most),most);y_2=graph_y(keep_between(prices[n],0,top),0,top);
        steps=bigger(bigger(abs_val(x_2-x),abs_val(y_2-y))/6,1);
        for (k=0;k<steps;k++) { gfx_rect_fill(x+(x_2-x)*k/steps,y+(y_2-y)*k/steps,2,2,color); }
    }
}

/* a good's page: its demand and supply curves, every price the town tried this year and where it ended up the last
few years. Returns the y under it */
int gui_good_curves(struct county* county,int good) {
    int bushels[CLEARROUNDS+PASTYEARS+1],prices[CLEARROUNDS+PASTYEARS+1],curve_prices[CURVEPOINTS];
    int no_tariff[CURVEPOINTS],free_ship[CURVEPOINTS],local,crop=good_table[good].is_crop;
    char more[NEWSLEN*3];
    int n,count=0,most=1,top=highest_price(good),x,y,ready=county->curves_ready&&county->have[good];
    char num_buf[16],text[NEWSLEN*3];

    if (ready) {
        for (n=0;n<CURVEPOINTS;n++) {
            if (curve_pct[n]==FARMPREMIUM||(curve_pct[n]==100&&!good_table[good].is_crop)) {
                most=bigger(most,bigger(county->curve_sell[good][n],county->curve_buy[good][n]));
            }
        }
        most=bigger(most,county->past_sold[0][good]);
    }
    if (most<250) { most=curve_frame(most,1,top,"bushels"); } else { most=curve_frame(most,100,top,"loads"); }
    back_east_line(good,top);
    landed_bar(good,top);
    if (!ready) {
        if (county->curves_ready) { missing_text(text,county,good); }
        else { text[0]='\0';text_add(text,tr("The curves show up after the next harvest.")); }
        gfx_draw_wrapped(GRAPHLEFT+10,GRAPHTOP+10,50,text,GRAY);
    } else {
        for (n=0;n<CLEARROUNDS;n++) { bushels[n]=county->round_buy[good][n];prices[n]=county->round_price[good][n]; }
        draw_points(bushels,prices,CLEARROUNDS,most,top,GRAY,2);
        for (n=0;n<CURVEPOINTS;n++) { curve_prices[n]=curve_price(good,n); }
        draw_points(county->curve_buy[good],curve_prices,CURVEPOINTS,most,top,CYAN,3);
        /* what there'd be to buy without the tariff, or if shipping it here was free */
        for (n=0;n<CURVEPOINTS;n++) {
            local=county->curve_sell[good][n]-ship_in(good,curve_prices[n],county->curve_buy[good][n]);
            no_tariff[n]=local+ship_in_at(good,curve_prices[n],county->curve_buy[good][n],ship_in_pct,0);
            free_ship[n]=local+ship_in_at(good,curve_prices[n],county->curve_buy[good][n],100,tariff_pct);
        }
        draw_dashes(free_ship,curve_prices,CURVEPOINTS,most,top,GREEN);
        if (!crop&&tariff_pct) { draw_dashes(no_tariff,curve_prices,CURVEPOINTS,most,top,MAGENTA); }
        draw_points(county->curve_sell[good],curve_prices,CURVEPOINTS,most,top,ORANGE,3);
        for (n=smaller(county->past_count,TRAILYEARS)-1;n>=0;n--) {
            if (county->past_price[n][good]<=0) { continue; }
            bushels[count]=county->past_sold[n][good];prices[count]=county->past_price[n][good];count++;
        }
        draw_points(bushels,prices,count,most,top,YELLOW,3);
        if (count>0) {
            x=curve_x(bushels[count-1],most);y=graph_y(keep_between(prices[count-1],0,top),0,top);
            gfx_rect_fill(x-3,y-3,7,7,WHITE);
            num_buf[0]='$';int_to_str(prices[count-1],num_buf+1);
            gfx_draw_raw(x+6,y-12,num_buf,WHITE);
        }
    }

    y=GRAPHTOP+CURVEHIGH+18;
    x=legend_item(GRAPHLEFT,y,CYAN,"Demand");
    x=legend_item(x,y,ORANGE,"Supply");
    x=legend_item(x,y,YELLOW,"Past years");
    legend_item(x,y,GRAY,"Back east");
    y+=12;
    x=legend_item(GRIDLEFT,y,GRAY,"Prices tried");
    x=legend_item(x,y,WHITE,"This year");
    x=legend_item(x,y,GREEN,"Free shipping");
    if (!crop&&tariff_pct) { legend_item(x,y,MAGENTA,"No tariff"); }
    gui_icon_grid(county,curve_good,icon_code(0),(ui_tab==TABHOME)?1:-1);
    y=gui_good_links(good,LINKTOP);
    if (ready) {
        x=curve_cross(curve_prices,county->curve_buy[good],county->curve_sell[good],CURVEPOINTS);
        border_text(more,x,curve_cross(curve_prices,county->curve_buy[good],no_tariff,CURVEPOINTS),curve_cross(curve_prices,county->curve_buy[good],free_ship,CURVEPOINTS));
        landed_text(text,good);text_add(text,more);
        if (county->price[good]*100/world_price(good)<=ship_in_pct+(crop?0:tariff_pct)) { text_add(text,"It's cheaper than that in town, so none comes in."); }
        else if (!more[0]) { text_add(text,"Some of it comes from there now."); }
        if (y<UIHINTY-34) { y=gfx_draw_wrapped(LINKLEFT,y,58,text,GOLD)+3; }
    }
    if (y<UIHINTY-34) { y=gfx_draw_wrapped(LINKLEFT,y,58,give_about(good),GRAY); }
    for (n=0;n<JOBCOUNT;n++) {
        if (job_table[n].makes==good&&county->monopoly[n]&&trust_name(county,n)!=NULL) {
            text[0]='\0';text_add(text,trust_name(county,n));text_add(text," ");text_add(text,tr("makes all of it and"));
            text_add(text," ");text_add(text,tr(trust_of(county,n)->about));text_add(text,".");
            if (y<UIHINTY-22) { y=gfx_draw_wrapped(LINKLEFT,y,58,text,ORANGE); }
        }
    }
    return y;
}

/* "Nobody has invented the Steam Tractor yet. The first ones come around 1868." */
void not_invented_text(char* text,int machine) {
    int item=recipe_table[machine].item;
    text[0]='\0';
    text_add(text,tr("Nobody has invented the"));text_add(text," ");text_add(text,tr(items_table[item].name));text_add(text," ");
    text_add(text,tr("yet."));text_add(text," ");text_add(text,tr("The first ones come around"));text_add(text," ");
    text_add_int(text,items_table[item].first_year);text_add(text,".");
}

/* a machine's page: how many the rival farms would buy at every price, and what every maker charges. A maker makes all it
gets asked for, so its price is a flat line. Returns the y under it */
int gui_machine_curves(struct county* county,int machine) {
    struct items *items=guess_items;
    int wanted[CURVEPOINTS],prices[CURVEPOINTS],col_x[MAKERCOLS];
    int n,most=1,top,farms,price,normal,x,y,materials,work,item=recipe_table[machine].item;
    char num_buf[16],text[NEWSLEN*3];

    if (items==NULL||guess_market==NULL) { return GRAPHTOP+CURVEHIGH+20; }
    farms=guess_market->rival_total;
    normal=machine_normal_price(machine);
    top=normal*3;
    for (n=0;n<MAKERCOUNT;n++) { top=bigger(top,maker_price(items,item,n)*5/4); }
    for (n=0;n<CURVEPOINTS;n++) {
        prices[n]=bigger(normal*curve_pct[n]/100,1);
        wanted[n]=machine_wanted(farms,machine,prices[n]);
        most=bigger(most,wanted[n]);
    }
    most=curve_frame(most,10,top,"machines");
    if (!machine_invented(machine,machine_year())) {
        not_invented_text(text,machine);
        gfx_draw_wrapped(GRAPHLEFT+10,GRAPHTOP+10,50,text,GRAY);
    } else {
        for (n=0;n<MAKERCOUNT;n++) {
            y=graph_y(keep_between(maker_price(items,item,n),0,top),0,top);
            gfx_hline(GRAPHLEFT+1,GRAPHLEFT+GRAPHW-2,y,maker_colors[n]);
        }
        draw_points(wanted,prices,CURVEPOINTS,most,top,CYAN,3);
        price=machine_price(items,machine);
        x=curve_x(machine_wanted(farms,machine,price),most);y=graph_y(keep_between(price,0,top),0,top);
        gfx_rect_fill(x-3,y-3,7,7,WHITE);
        num_buf[0]='$';int_to_str(price,num_buf+1);
        gfx_draw_raw(x+6,y-12,num_buf,WHITE);
    }

    y=GRAPHTOP+CURVEHIGH+18;
    x=legend_item(GRAPHLEFT,y,CYAN,"Demand");
    legend_item(x,y,WHITE,"This year");
    gfx_draw_string(GRAPHLEFT,y+12,"Supply: a line for every maker's price",GRAY);
    gui_icon_grid(county,curve_good,icon_code(0),(ui_tab==TABHOME)?1:-1);
    y=LINKTOP;
    x=gfx_draw_string(LINKLEFT,y,"Made of:",WHITE)+8;
    for (n=0;n<3;n++) {
        if (recipe_good(machine,n)!=NOGOOD) { x=link_item(x,&y,recipe_good(machine,n),recipe_per(machine,n)); }
    }
    y+=LINKSTEP;
    for (n=0;n<MAKERCOLS;n++) { col_x[n]=LINKLEFT+maker_col_x[n];gfx_draw_string(col_x[n],y,maker_cols[n],GRAY); }
    for (n=0;n<MAKERCOUNT;n++) {
        y+=11;
        price=maker_price_parts(items,item,n,&materials,&work);
        gfx_draw_raw(col_x[0],y,maker_name(items,n),maker_colors[n]);
        num_buf[0]='$';int_to_str(price,num_buf+1);gfx_draw_raw(col_x[1],y,num_buf,maker_colors[n]);
        int_to_str(materials/100,num_buf+1);gfx_draw_raw(col_x[2],y,num_buf,maker_colors[n]);
        int_to_str(work/100,num_buf+1);gfx_draw_raw(col_x[3],y,num_buf,maker_colors[n]);
        int_to_str(price-(materials+work)/100,num_buf+1);gfx_draw_raw(col_x[4],y,num_buf,maker_colors[n]);
    }
    return y+14;
}

/* 1 if the code was for one of the places, and then the curves look there */
int curve_spot_pick(int code) {
    if (code==SPOTCODE+CURVESPOTS||code==TARIFFCODE) { curve_tariff=!curve_tariff;curve_spot=0;return 1; }
    if (code>=SPOTCODE&&code<SPOTCODE+CURVESPOTS) { curve_spot=code-SPOTCODE;curve_tariff=0;return 1; }
    if (code<=CURVESPOTCODE&&code>CURVESPOTCODE-CURVESPOTS) { curve_spot=CURVESPOTCODE-code;curve_tariff=0;return 1; }
    return 0;
}

/* a button for every part of the country you can look at */
void gui_curve_spots() {
    const int wide[CURVESPOTS]={ 78,78,46,38,54,38,54 };
    int n,x=GRIDLEFT;
    gfx_rect_fill(GRIDLEFT,SPOTTOP,GRIDCOLS*GRIDWIDE,SPOTHIGH,BLACK);
    for (n=0;n<CURVESPOTS;n++) {
        add_hitbox(x,SPOTTOP,wide[n],SPOTHIGH,(ui_tab==TABHOME)?SPOTCODE+n:CURVESPOTCODE-n);
        gfx_rect_fill(x,SPOTTOP,wide[n],SPOTHIGH,(n==curve_spot&&!curve_tariff)?COLRGB(70,64,20):BLUE);
        gfx_rect(x,SPOTTOP,wide[n],SPOTHIGH,(n==curve_spot&&!curve_tariff)?YELLOW:WHITE);
        gfx_draw_string(x+(wide[n]-8*(int)my_strlen(tr(n?curve_spot_names[n]:spot_town())))/2,SPOTTOP+5,n?curve_spot_names[n]:spot_town(),(n==curve_spot&&!curve_tariff)?YELLOW:WHITE);
        x+=wide[n]+4;
    }
    add_hitbox(x,SPOTTOP,52,SPOTHIGH,(ui_tab==TABHOME)?SPOTCODE+CURVESPOTS:TARIFFCODE);
    gfx_rect_fill(x,SPOTTOP,52,SPOTHIGH,curve_tariff?COLRGB(70,64,20):COLRGB(110,30,80));
    gfx_rect(x,SPOTTOP,52,SPOTHIGH,curve_tariff?YELLOW:WHITE);
    gfx_draw_raw(x+2,SPOTTOP+5,"Tariff",curve_tariff?YELLOW:WHITE);
}

/* ─── graphs with anything on both sides ────────────────────────── */

/* a graph where the numbers across aren't years. The numbers on it can be tenths or hundredths, so per_x of them is 1 */
struct plot { int left,top,wide,high,x_low,x_high,y_low,y_high; };

int plot_x(const struct plot* p,int x) { return p->left+part_of(x-p->x_low,p->wide-1,bigger(p->x_high-p->x_low,1)); }
int plot_y(const struct plot* p,int y) { return p->top+p->high-1-part_of(y-p->y_low,p->high-1,bigger(p->y_high-p->y_low,1)); }
int on_plot(const struct plot* p,int x,int y) { return x>=p->x_low&&x<=p->x_high&&y>=p->y_low&&y<=p->y_high; }

/* a line, or just dots when it isn't real. Whatever goes off the graph gets left out */
void plot_line(const struct plot* p,int x,int y,int x_2,int y_2,unsigned int color,int dots) {
    int n,steps,at_x,at_y,from_x=plot_x(p,x),from_y=plot_y(p,y),to_x=plot_x(p,x_2),to_y=plot_y(p,y_2);
    steps=bigger(bigger(abs_val(to_x-from_x),abs_val(to_y-from_y)),1);
    if (steps>4000) { return; }
    for (n=0;n<=steps;n++) {
        at_x=from_x+(to_x-from_x)*n/steps;at_y=from_y+(to_y-from_y)*n/steps;
        if (at_x<=p->left||at_x>=p->left+p->wide-2||at_y<=p->top||at_y>=p->top+p->high-2||(dots&&n%6>2)) { continue; }
        gfx_rect_fill(at_x,at_y,2,2,color);
    }
}
void plot_dot(const struct plot* p,int x,int y,int size,unsigned int color) {
    if (on_plot(p,x,y)) { gfx_rect_fill(plot_x(p,x)-size/2,plot_y(p,y)-size/2,size,size,color); }
}

/* "$2.5" or "40%" */
void plot_number(char* text,int value,const char* unit,int per) {
    text[0]='\0';
    if (value<0) { text_add(text,"-");value=-value; }
    if (unit[0]=='$') { text_add(text,"$"); }
    text_add_int(text,value/per);
    if (value%per) { text_add(text,".");text_add_int(text,value%per*10/per); }
    if (unit[0]!='$') { text_add(text,unit); }
}

/* the box with numbers up the side and across. It stretches the graph so every line lands on a nice number */
void plot_frame(struct plot* p,const char* unit_x,int per_x,const char* unit_y,int per_y) {
    int tick,value,at,n;
    char text[20];
    tick=nice_step(bigger((p->y_high-p->y_low+3)/4,1));
    p->y_low=p->y_low>=0?p->y_low/tick*tick:-((-p->y_low+tick-1)/tick*tick);
    p->y_high=p->y_low+(p->y_high-p->y_low+tick-1)/tick*tick;
    for (value=p->y_low;value<=p->y_high;value+=tick) {
        at=plot_y(p,value);
        for (n=p->left;n<p->left+p->wide;n+=4) { gfx_put_pixel(n,at,BLUE); }
        plot_number(text,value,unit_y,per_y);gfx_draw_raw(p->left-6-8*(int)my_strlen(text),at-4,text,WHITE);
    }
    tick=nice_step(bigger((p->x_high-p->x_low+3)/4,1));
    p->x_low=p->x_low/tick*tick;
    p->x_high=p->x_low+(p->x_high-p->x_low+tick-1)/tick*tick;
    for (value=p->x_low;value<=p->x_high;value+=tick) {
        at=plot_x(p,value);
        for (n=p->top;n<p->top+p->high;n+=4) { gfx_put_pixel(at,n,BLUE); }
        plot_number(text,value,unit_x,per_x);
        gfx_draw_raw(keep_between(at-4*(int)my_strlen(text),p->left,p->left+p->wide-8*(int)my_strlen(text)),p->top+p->high+5,text,WHITE);
    }
    gfx_rect(p->left,p->top,p->wide,p->high,WHITE);
}

/* ─── who really pays the tariff ────────────────────────────────── */

/* where a good's market in town ends up. price is in tenths of a dollar a load */
struct cleared { int price,buy,local,imports; };

/* what the town would buy (or make itself, with selling) at a price between the points of the curves */
int town_curve(struct county* county,int good,int tenths,int selling) {
    int n,price,last_price=0,amount=0,last=0;
    for (n=0;n<CURVEPOINTS;n++) {
        price=curve_price(good,n)*10;
        amount=county->curve_buy[good][n];
        if (selling) { amount=county->curve_sell[good][n]-ship_in(good,curve_price(good,n),amount); }
        amount=bigger(amount,0);
        if (tenths<=price) { return n&&price>last_price?last+part_of(amount-last,tenths-last_price,price-last_price):amount; }
        last_price=price;last=amount;
    }
    return amount;
}

/* ship_in_at, but with prices in tenths of a dollar */
int bring_in(int good,int tenths,int wanted,int tariff) {
    int over=tenths*100/world_price(good)-(ship_in_pct+(good_table[good].is_crop?0:tariff))*10;
    return over<=0?0:part_of(wanted,smaller(over,1200),2400);
}

/* finds the price where what's made here and what merchants bring is what everybody buys, with any tariff */
void clear_market(struct county* county,int good,int tariff,struct cleared* out) {
    int low=curve_price(good,0)*10,high=curve_price(good,CURVEPOINTS-1)*10,mid;
    while (low<high) {
        mid=(low+high)/2;
        out->buy=town_curve(county,good,mid,0);
        if (town_curve(county,good,mid,1)+bring_in(good,mid,out->buy,tariff)>=out->buy) { high=mid; } else { low=mid+1; }
    }
    out->price=low;
    out->buy=town_curve(county,good,low,0);
    out->local=smaller(town_curve(county,good,low,1),out->buy);
    out->imports=smaller(bring_in(good,low,out->buy,tariff),out->buy-out->local);
}

/* the price on one of the curves where there'd be this many bushels, between low and high */
int price_for(struct county* county,int good,int bushels,int selling,int low,int high) {
    int mid;
    while (low<high) {
        mid=(low+high)/2;
        if (selling?town_curve(county,good,mid,1)>=bushels:town_curve(county,good,mid,0)<=bushels) { high=mid; } else { low=mid+1; }
    }
    return low;
}

void shade_column(const struct plot* p,int x,int low,int high,unsigned int color) {
    int top;
    low=keep_between(low,p->y_low,p->y_high);high=keep_between(high,p->y_low,p->y_high);
    if (high<=low) { return; }
    top=plot_y(p,high);
    gfx_rect_fill(x,top,1,bigger(plot_y(p,low)-top,1),color);
}

int tariff_now();
void trade_solve(int thing,int year); /* these are in trademap.c */
void us_market(int thing,int year,int rate,struct cleared* out);
extern int trade_base;

/* The demand and supply curves up close, colored in by who the tariff takes money from and who gets it. The price without
the tariff and the price with it are both worked out from the curves. When the town doesn't get any of it from back east,
it shows the whole country and what comes in from other ones */
int gui_who_pays(struct county* county,int good) {
    struct plot p;
    struct cleared with,without;
    int n,x,y,q,last_buy=0,last_sell=0,last_price=0,price,duty,rise,theirs,makers=0,wasted=0,buyers,merchants,step,all,here;
    const unsigned int makers_color=COLRGB(40,130,60),buyers_color=COLRGB(190,150,30),theirs_color=COLRGB(140,50,140),wasted_color=COLRGB(170,40,40);
    char text[NEWSLEN*5];
    y=GRAPHTOP+CURVEHIGH+18;
    text[0]='\0';
    here=!is_machine(good)&&county->curves_ready&&county->have[good]&&!good_table[good].is_crop&&tariff_pct;
    if (here) {
        clear_market(county,good,tariff_pct,&with);clear_market(county,good,0,&without);
        duty=part_of(world_price(good)*10,tariff_pct,100); /* the tariff on one load, in tenths of a dollar */
        here=with.imports||without.imports;
    }
    if (!here) {
        trade_solve(good,history_year);
        duty=trade_base*tariff_now()/10;
        us_market(good,history_year,0,&without);us_market(good,history_year,tariff_now(),&with);
        with.price=bigger(with.price,without.price);with.local=smaller(with.local,with.buy);without.local=smaller(without.local,with.local);
        without.buy=bigger(without.buy,with.buy);
    }
    rise=smaller(bigger(with.price-without.price,0),duty);
    if (!here) { with.price=without.price+rise; }
    theirs=with.imports?duty-rise:0;
    p.left=GRAPHLEFT;p.top=GRAPHTOP;p.wide=GRAPHW;p.high=CURVEHIGH;
    p.x_low=0;p.x_high=bigger(without.buy*115/100,20);
    p.y_low=bigger(smaller(without.price,with.price-duty)-duty,0);p.y_high=with.price+bigger(duty,20);
    /* most of it gets made here, so only show the end where they're different */
    if (!here&&with.local>(without.buy-with.local)*4) { p.x_low=with.local-(without.buy-with.local+4)*3;p.x_high=without.buy+(without.buy-with.local)/2+4; }
    p.x_low=bigger(p.x_low,0);
    n=here?p.x_high<250?1:100:4;
    plot_frame(&p,"",n,"$",10);
    gfx_draw_raw(GRAPHLEFT+6,GRAPHTOP+CURVEHIGH-13,here?n==1?"bushels":"loads":is_machine(good)?"out of every 1000":"loads out of every 1000",GRAY);
    if (with.imports||without.imports) {
        for (x=p.left+1;x<plot_x(&p,without.buy);x++) {
            q=p.x_low+part_of(x-p.left,p.x_high-p.x_low,p.wide);
            if (q<without.local) { shade_column(&p,x,without.price,with.price,makers_color); }
            else if (q<with.local) {
                price=here?price_for(county,good,q,1,without.price,with.price):with.price;
                shade_column(&p,x,price,with.price,makers_color);shade_column(&p,x,without.price,price,wasted_color);
            } else if (q<with.local+with.imports) {
                shade_column(&p,x,without.price,with.price,buyers_color);
                if (theirs) { shade_column(&p,x,with.price-duty,without.price,theirs_color); }
            } else if (q>=with.buy) {
                price=here?price_for(county,good,q,0,without.price,with.price):with.price-part_of(rise,q-with.buy,bigger(without.buy-with.buy,1));
                shade_column(&p,x,without.price,price,wasted_color);
            }
        }
    }
    if (here) {
        for (n=0;n<CURVEPOINTS;n++) {
            int buy=county->curve_buy[good][n],sell;
            price=curve_price(good,n)*10;sell=town_curve(county,good,price,1);
            if (n) { plot_line(&p,last_buy,last_price,buy,price,CYAN,0);plot_line(&p,last_sell,last_price,sell,price,ORANGE,0); }
            last_buy=buy;last_sell=sell;last_price=price;
        }
    } else {
        /* demand goes through both spots, and keeps going the same way */
        q=(without.buy-with.buy);n=bigger(rise,1);
        plot_line(&p,with.buy-q*4,with.price+n*4,without.buy+q*4,without.price-n*4,CYAN,0);
        plot_line(&p,with.local,p.y_low,with.local,p.y_high,ORANGE,0);
    }
    plot_line(&p,0,with.price,with.buy,with.price,WHITE,1);plot_line(&p,0,without.price,without.buy,without.price,GRAY,1);
    plot_dot(&p,with.buy,with.price,7,WHITE);plot_dot(&p,without.buy,without.price,7,GRAY);

    /* what every color comes to. A price in tenths for a load of 100 bushels is a tenth of a cent a bushel */
    if (here) {
        step=bigger(rise/10,1);
        for (price=without.price;price<with.price;price+=step) {
            q=town_curve(county,good,price,1);n=smaller(step,with.price-price);
            makers+=part_of(smaller(q,with.local),n,1);
            wasted+=part_of(bigger(with.local-q,0),n,1)+part_of(bigger(town_curve(county,good,price,0)-with.buy,0),n,1);
        }
        makers/=10;wasted/=10;
    } else { makers=with.local*rise/10;wasted=(without.buy-with.buy)*rise/20; }
    buyers=part_of(with.imports,rise,10);merchants=part_of(with.imports,theirs,10);
    x=legend_item(GRAPHLEFT,y,CYAN,"Demand");x=legend_item(x,y,ORANGE,here?"Made here":"Made in the US");
    x=legend_item(x,y,WHITE,"With tariff");legend_item(x,y,GRAY,"Without");
    y+=12;
    x=legend_item(GRIDLEFT,y,GREEN,"Makers");x=legend_item(x,y,GOLD,"Buyers' part");
    x=legend_item(x,y,MAGENTA,"Merchants' part");legend_item(x,y,RED,"Wasted");
    gui_icon_grid(county,curve_good,icon_code(0),(ui_tab==TABHOME)?1:-1);
    y=LINKTOP;
    if (!here) { text_add(text,"All over the US. "); }
    text_add(text,"The tariff puts ");text_add_dollars(text,duty*10);text_add(text,here?" on a load from back east. ":is_machine(good)?" on one from another country. ":" on a load from another country. ");
    if (!with.imports&&!without.imports) { text_add(text,"None comes in anyway, so nobody pays it."); }
    else if (!duty) { text[0]='\0';text_add(text,"There's no tariff now, so nobody pays it."); }
    else if (!with.imports) { text_add(text,"That keeps all of it out, so the government gets nothing and buyers pay ");text_add_dollars(text,rise*10);text_add(text," more."); }
    else {
        n=rise*100/bigger(duty,1);
        text_add(text,"Buyers really pay ");text_add_int(text,n);text_add(text,"% of it. The merchants pay ");text_add_int(text,100-n);text_add(text,"%.");
    }
    y=gfx_draw_wrapped(LINKLEFT,y,58,text,WHITE)+3;
    all=makers+buyers+wasted;
    if (all>0&&duty) {
        text[0]='\0';
        if (here) { text_add(text,"Buyers lose ");text_add_dollars(text,all);text_add(text,": ");text_add_dollars(text,makers);text_add(text," to makers, ");text_add_dollars(text,buyers);text_add(text," to the government and ");text_add_dollars(text,wasted);text_add(text," to nobody."); }
        else {
            n=per_hundred(makers,all);q=per_hundred(buyers,all);
            text_add(text,"Of what buyers lose, ");text_add_int(text,n);text_add(text,"% goes to makers here, ");text_add_int(text,q);text_add(text,"% to the government and ");text_add_int(text,100-n-q);text_add(text,"% to nobody.");
        }
        if (merchants&&here) { text_add(text," The merchants lose ");text_add_dollars(text,merchants);text_add(text,"."); }
        y=gfx_draw_wrapped(LINKLEFT,y,58,text,GOLD);
    }
    return y;
}

#define PRICESBACK 20   /* years on the little price chart */
#define PRICELEFT 66
#define PRICETOP 478
#define PRICEW 204
#define PRICEH 66

/* what a good cost the last 20 years, in town and back east. In 1800 that goes back to before you came */
void gui_past_prices(struct county* county,int good) {
    int n,x,y,ago,count=smaller(county->past_count,PRICESBACK),top=1,line,last_x,last_y,cost;
    char t[40];
    if (is_machine(good)||count<2) { return; }
    for (n=0;n<count;n++) { top=bigger(top,bigger(county->past_price[n][good],county->past_east[n][good])); }
    top=top*11/10+1;
    gfx_rect_fill(PRICELEFT,PRICETOP,PRICEW,PRICEH,BLACK);
    gfx_draw_raw(PRICELEFT,PRICETOP-13,"In town",YELLOW);gfx_draw_raw(PRICELEFT+72,PRICETOP-13,"Back east",GRAY);
    t[0]='$';int_to_str(top,t+1);gfx_draw_raw(PRICELEFT-6-8*(int)my_strlen(t),PRICETOP,t,WHITE);
    gfx_draw_raw(PRICELEFT-22,PRICETOP+PRICEH-8,"$0",WHITE);
    for (n=0;n<count;n++) {
        if (county->past_year[n]%5) { continue; }
        x=PRICELEFT+PRICEW-4-n*(PRICEW-8)/(PRICESBACK-1);
        for (y=PRICETOP+2;y<PRICETOP+PRICEH;y+=4) { gfx_put_pixel(x,y,BLUE); }
        int_to_str(county->past_year[n],t);
        if (x>PRICELEFT+12&&x<PRICELEFT+PRICEW-12) { gfx_draw_raw(x-16,PRICETOP+PRICEH+4,t,WHITE); }
    }
    for (line=0;line<2;line++) {
        for (ago=count-1,last_x=-1,last_y=0;ago>=0;ago--) {
            cost=line?county->past_price[ago][good]:county->past_east[ago][good];
            if (cost<=0) { last_x=-1;continue; }
            x=PRICELEFT+PRICEW-4-ago*(PRICEW-8)/(PRICESBACK-1);y=PRICETOP+PRICEH-2-cost*(PRICEH-4)/top;
            if (last_x>=0) { gfx_line(last_x,last_y,x,y,line?YELLOW:GRAY); }
            gfx_rect_fill(x-1,y-1,3,3,line?YELLOW:GRAY);last_x=x;last_y=y;
        }
    }
    gfx_rect(PRICELEFT,PRICETOP,PRICEW,PRICEH,WHITE);
}

/* the goods page, for whatever good or machine it's on. Returns the y under it */
int gui_curve_graph(struct county* county) {
    int x,y;
    char text[80];
    graph_high=CURVEHIGH;
    draw_icon(curve_good,GRAPHLEFT-50,GRAPHTOP-20,2,0);
    x=gfx_draw_string(GRAPHLEFT-22,GRAPHTOP-15,thing_name(curve_good),thing_color(curve_good));
    x=gfx_draw_string(x+8,GRAPHTOP-15,"supply and demand",WHITE);
    gui_curve_spots();
    if (!watching) { gui_past_prices(county,curve_good); }
    if (curve_tariff) { y=gui_who_pays(county,curve_good);graph_high=GRAPHH;return y; }
    if (curve_spot>0) { y=gui_place_curves(county,curve_good);graph_high=GRAPHH;return y; }
    if (is_machine(curve_good)) { y=gui_machine_curves(county,curve_good-GOODCOUNT); }
    else {
        /* what a farm gets for a crop is the town's price for a whole field of it */
        struct crop *crop=shown_crops;
        for (;crop!=NULL&&!same_text(crop->name,good_table[curve_good].name);crop=crop->next_crop) { }
        if (crop!=NULL&&!watching) { text[0]='\0';text_add(text,"Your farm gets $");text_add_int(text,crop->price);gfx_draw_raw(GRAPHLEFT+GRAPHW-8*(int)my_strlen(text),GRAPHTOP-15,text,GREEN); }
        y=gui_good_curves(county,curve_good);
    }
    graph_high=GRAPHH;
    return y;
}

/* ─── the terminal ──────────────────────────────────────────────── */

/* "Made from: Wheat" and "Goes into: Bread, Pie", the same as the links on the screen */
void print_good_links(int good) {
    const struct job_info *job;
    int n,found=0;
    for (n=0;n<JOBCOUNT;n++) {
        job=&job_table[n];
        if (job->makes!=good||job->input==NOGOOD) { continue; }
        say("Made from:");say(" ");say(good_table[job->input].name);
        if (job->other!=NOGOOD) { say(" ");say("or");say(" ");say(good_table[job->other].name); }
        if (job->input_2!=NOGOOD) { say(" ");say("and");say(" ");say(good_table[job->input_2].name); }
        say("\n");
    }
    for (n=0;n<JOBCOUNT;n++) {
        job=&job_table[n];
        if (job->makes==NOGOOD||(job->input!=good&&job->other!=good&&job->input_2!=good)) { continue; }
        say(found?", ":"Goes into: ");say(good_table[job->makes].name);found=1;
    }
    for (n=0;n<RECIPECOUNT;n++) {
        if (recipe_good(n,0)!=good&&recipe_good(n,1)!=good&&recipe_good(n,2)!=good) { continue; }
        say(found?", ":"Goes into: ");say(thing_name(GOODCOUNT+n));found=1;
    }
    if (found) { say("\n"); }
}

void print_good_table(struct county* county,int good) {
    char text[NEWSLEN*3];
    int point,n;
    say("\n");say(good_table[good].name);say(" supply and demand. \n");
    if (!county->curves_ready) { say("The curves show up after the next harvest.\n");return; }
    if (!county->have[good]) {
        missing_text(text,county,good);print_text(text);say("\n");
        print_good_links(good);
        return;
    }
    print_column("Price",8);print_column("Demand",12);say("Supply\n");
    for (point=CURVEPOINTS-1;point>=0;point--) {
        text[0]='\0';text_add_char(text,'$');text_add_int(text,curve_price(good,point));print_raw_column(text,8);
        loads_text(text,county->curve_buy[good][point],0);print_raw_column(text,12);
        loads_text(text,county->curve_sell[good][point],0);print_text(text);
        say("\n");
    }
    say("How the town found the price:");
    for (n=0;n<CLEARROUNDS;n+=3) { print_text(" $");print_int(county->round_price[good][n]); }
    print_text(" $");print_int(county->price[good]);print_text("\n");
    say("Back east it goes for");print_text(" $");print_int(world_price(good));print_text("\nThe last 20 years:");
    for (n=smaller(county->past_count,PRICESBACK)-1;n>=0;n--) { if (county->past_price[n][good]>0) { print_text(" $");print_int(county->past_price[n][good]); } }
    print_text("\n");
    print_good_links(good);
    say(give_about(good));say("\n");
    for (n=0;n<JOBCOUNT;n++) {
        if (job_table[n].makes==good&&county->monopoly[n]&&trust_name(county,n)!=NULL) {
            print_text(trust_name(county,n));say(" ");say("makes all of it and");say(" ");say(trust_of(county,n)->about);say(".\n");
        }
    }
}

void print_machine_table(int machine) {
    struct items *items=guess_items;
    char text[NEWSLEN*3];
    int point,n,price,materials,work,normal=machine_normal_price(machine),item=recipe_table[machine].item;
    say("\n");say(thing_name(GOODCOUNT+machine));say(" supply and demand. \n");
    if (items==NULL||guess_market==NULL) { return; }
    say("Made of:");
    for (n=0;n<3;n++) {
        if (recipe_good(machine,n)==NOGOOD) { continue; }
        print_text(" ");say(good_table[recipe_good(machine,n)].name);print_text(" x");print_int(recipe_per(machine,n));
    }
    say("\n");
    if (!machine_invented(machine,machine_year())) { not_invented_text(text,machine);print_text(text);say("\n");return; }
    print_column("Price",8);say("Demand\n");
    for (point=CURVEPOINTS-1;point>=0;point--) {
        price=bigger(normal*curve_pct[point]/100,1);
        text[0]='\0';text_add_char(text,'$');text_add_int(text,price);print_raw_column(text,8);
        text[0]='\0';text_add_tenths(text,machine_wanted(guess_market->rival_total,machine,price));print_text(text);
        say("\n");
    }
    for (n=0;n<MAKERCOUNT;n++) {
        price=maker_price_parts(items,item,n,&materials,&work);
        print_text(maker_name(items,n));print_text(" $");print_int(price);print_text(": ");
        say("materials");print_text(" $");print_int(materials/100);print_text(", ");
        say("work");print_text(" $");print_int(work/100);print_text(", ");
        say("profit");print_text(" $");print_int(price-(materials+work)/100);print_text("\n");
    }
}

/* the table for whatever the goods page is on, and the first time, the numbers to type to see any of them */
void print_curve_table(struct county* county) {
    int thing;
    if (curve_spot>0) { print_place_curves(county,curve_good); }
    else if (is_machine(curve_good)) { print_machine_table(curve_good-GOODCOUNT); } else { print_good_table(county,curve_good); }
    if (curves_listed) { return; }
    curves_listed=1;
    say("Type a number to see one:");
    for (thing=0;thing<THINGCOUNT;thing++) {
        print_text((thing==0)?" ":", ");print_int(ICONCODE+thing);print_text(" ");say(thing_name(thing));
    }
    say("\n");
    say("Or a place to see it from:");
    for (thing=0;thing<CURVESPOTS;thing++) { print_text((thing==0)?" ":", ");print_int(SPOTCODE+thing);print_text(" ");say(thing?curve_spot_names[thing]:spot_town()); }
    say("\n");
}

#endif
