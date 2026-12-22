#ifndef GOODS
#define GOODS

#include "makers.c"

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
#define GRIDNAME 7   /* letters of the name that fit under a picture */
#define CURVEHIGH 156 /* the graph is shorter here, so the grid fits under it */
#define GRIDTOP (GRAPHTOP+CURVEHIGH+42)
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
void draw_icon(int thing,int x,int y,int scale,int faded) {
    int row,col;
    char dot;
    for (row=0;row<ICONSIZE;row++) {
        for (col=0;col<ICONSIZE;col++) {
            dot=icon_rows[thing][row][col];
            if (dot=='.'||(faded&&(row+col)%2==1)) { continue; }
            gfx_rect_fill(x+col*scale,y+row*scale,scale,scale,(dot=='X')?thing_color(thing):icon_second[thing]);
        }
    }
}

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
        draw_cut(x+(GRIDWIDE-3-8*smaller((int)my_strlen(tr(thing_name(thing))),GRIDNAME))/2,y+34,thing_name(thing),GRIDNAME,(thing==picked)?YELLOW:here?WHITE:GRAY);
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

/* a good's page: its demand and supply curves, every price the town tried this year and where it ended up the last
few years. Returns the y under it */
int gui_good_curves(struct county* county,int good) {
    int bushels[CLEARROUNDS+PASTYEARS+1],prices[CLEARROUNDS+PASTYEARS+1],curve_prices[CURVEPOINTS];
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
    if (!ready) {
        if (county->curves_ready) { missing_text(text,county,good); }
        else { text[0]='\0';text_add(text,tr("The curves show up after the next harvest.")); }
        gfx_draw_wrapped(GRAPHLEFT+10,GRAPHTOP+10,50,text,GRAY);
    } else {
        for (n=0;n<CLEARROUNDS;n++) { bushels[n]=county->round_buy[good][n];prices[n]=county->round_price[good][n]; }
        draw_points(bushels,prices,CLEARROUNDS,most,top,GRAY,2);
        for (n=0;n<CURVEPOINTS;n++) { curve_prices[n]=curve_price(good,n); }
        draw_points(county->curve_buy[good],curve_prices,CURVEPOINTS,most,top,CYAN,3);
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
    x=legend_item(GRAPHLEFT,y,GRAY,"Prices the town tried");
    legend_item(x,y,WHITE,"This year");
    gui_icon_grid(county,curve_good,icon_code(0),(ui_tab==TABHOME)?1:-1);
    y=gui_good_links(good,LINKTOP);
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

/* the goods page, for whatever good or machine it's on. Returns the y under it */
int gui_curve_graph(struct county* county) {
    int x,y;
    char text[80];
    graph_high=CURVEHIGH;
    draw_icon(curve_good,GRAPHLEFT-50,GRAPHTOP-20,2,0);
    x=gfx_draw_string(GRAPHLEFT-22,GRAPHTOP-15,thing_name(curve_good),thing_color(curve_good));
    x=gfx_draw_string(x+8,GRAPHTOP-15,"supply and demand",WHITE);
    if (is_machine(curve_good)) { y=gui_machine_curves(county,curve_good-GOODCOUNT); }
    else {
        /* what a farm gets for a crop is the town's price for a whole field of it */
        struct crop *crop=shown_crops;
        for (;crop!=NULL&&!same_text(crop->name,good_table[curve_good].name);crop=crop->next_crop) { }
        if (crop!=NULL) { text[0]='\0';text_add(text,"Your farm gets $");text_add_int(text,crop->price);gfx_draw_raw(GRAPHLEFT+GRAPHW-8*(int)my_strlen(text),GRAPHTOP-15,text,GREEN); }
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
    say("Back east it goes for");print_text(" $");print_int(world_price(good));print_text("\n");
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
    if (is_machine(curve_good)) { print_machine_table(curve_good-GOODCOUNT); } else { print_good_table(county,curve_good); }
    if (curves_listed) { return; }
    curves_listed=1;
    say("Type a number to see one:");
    for (thing=0;thing<THINGCOUNT;thing++) {
        print_text((thing==0)?" ":", ");print_int(ICONCODE+thing);print_text(" ");say(thing_name(thing));
    }
    say("\n");
}

#endif
