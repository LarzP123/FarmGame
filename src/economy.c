#ifndef ECONOMY
#define ECONOMY

extern unsigned long get_rand(void);
extern int print_int(int num);
extern int print_char(char* c);
extern unsigned long my_strlen(const char* s);

#include "gfx.c"
#include "initfarmsetup.c"
#include "effects.c"
#include "thisyear.c"
#include "history.c"

/*
How the market works:
- Everybody in town eats. Every crop has a taste: how many farms worth of it every 1000 townsfolk want each year. That is the demand.
- Rival farmers and your farms grow crops. That is the supply.
- Price = base price * demand / supply. Merchants ship crops in when the price gets above 3x and ship gluts away under 1/5.
- After every harvest rival farmers look at the prices. About half of them switch to whatever paid the best (price squared, so they really chase it).
  They always chase last year's price, so if everybody piles into Corn the Corn price crashes the next year.
- If food gets too expensive folks switch to other crops and people move away. Cheap food makes the town boom.
- The weather changes how much everybody harvests.
- Random events can mess with all of it (see effects.c and events.c).
If you watch the graphs you can see where the rivals are going and plant the other thing.
*/

#define GRAPHYEARS 30
#define GRAPHROWS 11
#define GRAPHLEFT 350
#define GRAPHTOP 84
#define GRAPHW 420
#define GRAPHH 300
#define MAXCROPS 8
#define MAXNEWS 6
#define NEWSLEN 100

#define FIELDPRICE 0
#define FIELDSUPPLY 1
#define FIELDDEMAND 2
#define FIELDRIVALS 3
#define FIELDPOPULATION 4
#define FIELDMONEY 5
#define FIELDFOOD 6

/* One year of the whole town. Kept newest first like the crop years */
struct market_year {
    int year;
    int population;
    int money;
    int food_index;
    int rival_total;
    struct market_year* next_year;
};

struct market {
    int population;
    int growth;      /* townsfolk per 1000 that moved in this year */
    int weather;     /* percent of a normal harvest */
    int next_weather; /* what next year's weather is going to be. Only the Almanac knows */
    int food_index;  /* 100 means food costs what it normally does */
    int rival_total; /* how many farms the rival farmers have */
    int news_count;
    char news[MAXNEWS][NEWSLEN];
    struct market_year* history;
};

const char* news_shortage[]={
    " shortage! Folks are lining up at the general store.",
    " is scarce. The mayor is blaming the weather.",
    " prices soar. Grandma is hiding hers in the cellar.",
    " is so pricey the bank started taking it instead of money.",
    " is gone from every shelf in town. Riots are being considered."
};
const char* news_glut[]={
    " glut! Farmers are feeding it to the pigs.",
    " prices crash. There is a pile of it outside the church.",
    " is everywhere. Kids are throwing it at each other.",
    " is so cheap the general store gives it away with nails.",
    " is worth less than the barrel it comes in."
};
const char* news_rush[]={
    "Rival farmers are rushing to plant ",
    "Word around town is everybody wants to grow ",
    "The seed store sold out of seeds for "
};
const char* news_flee[]={
    "Rival farmers are giving up on ",
    "Nobody at the tavern wants to grow ",
    "The seed store can't give away seeds for "
};

int rand_range(int low,int high) {
    return low+(int)(get_rand()%(unsigned long)(high-low+1));
}

struct market* create_market() {
    struct market *market=(struct market*)mem_alloc(sizeof(struct market));
    market->population=1000;
    market->growth=20;
    market->weather=100;
    market->next_weather=rand_range(85,115);
    market->food_index=100;
    market->rival_total=36;
    market->news_count=0;
    market->history=NULL;
    return market;
}

void add_news(struct market* market,const char* part_1,const char* part_2,const char* part_3) {
    char* line;
    if (market->news_count>=MAXNEWS) { return; }
    line=market->news[market->news_count++];
    /* NEWSLEN is long enough for the longest headline + crop name */
    line[0]='\0';
    text_add(line,part_1);
    text_add(line,part_2);
    text_add(line,part_3);
}

int player_farms_growing(struct farm* farms,int crop_n,struct effect* effects) {
    int count=0;
    while (farms!=NULL) {
        if (farms->current_crop==crop_n&&!effect_active(effects,EFFECTDROUGHT,farms->name)&&!effect_active(effects,EFFECTNOWATER,farms->name)) { count++; }
        farms=farms->next_farm;
    }
    return count;
}

int count_crops(struct crop* crops) {
    int count=0;
    while (crops!=NULL) { count++;crops=crops->next_crop; }
    return count;
}

/* Every crop gets sold. Supply and demand set this year's price */
void market_harvest(struct market* market,struct farm* farms,struct crop* crops,struct effect* effects,int year) {
    struct crop *crop_iter=crops;
    struct crop_year *new_year;
    int crop_n=0,index_acc=0,old_price,rival_supply;

    market->news_count=0;
    market->weather=effect_percent(effects,EFFECTWEATHER,ALLTARGETS,market->next_weather);
    market->next_weather=rand_range(85,115);
    if (market->weather>=110) { add_news(market,"Great growing weather! Everybody harvested extra.","",""); }
    if (market->weather<=90) { add_news(market,"A rough growing season. Harvests came in light.","",""); }

    while (crop_iter!=NULL) {
        old_price=crop_iter->price;

        rival_supply=effect_percent(effects,EFFECTRIVALS,crop_n,crop_iter->rival_farms*(market->weather+rand_range(-10,10))/100);
        if (effect_active(effects,EFFECTBUGS,crop_n)||effect_active(effects,EFFECTBLIGHT,crop_n)) { rival_supply/=2; }
        crop_iter->supply=rival_supply+player_farms_growing(farms,crop_n,effects);
        if (crop_iter->supply<1) { crop_iter->supply=1; }
        crop_iter->demand=effect_percent(effects,EFFECTDEMAND,crop_n,market->population*crop_iter->taste/1000);
        if (crop_iter->demand<1) { crop_iter->demand=1; }

        crop_iter->price=crop_iter->base_price*crop_iter->demand/crop_iter->supply;
        if (crop_iter->price>crop_iter->base_price*3) { crop_iter->price=crop_iter->base_price*3; }
        if (crop_iter->price<crop_iter->base_price/5) { crop_iter->price=crop_iter->base_price/5; }
        if (effect_active(effects,EFFECTCRASH,crop_n)) { crop_iter->price=0; }
        index_acc+=crop_iter->price*100/crop_iter->base_price;

        if (crop_iter->price>=old_price*13/10) { add_news(market,crop_iter->name,news_shortage[rand_range(0,4)],""); }
        if (crop_iter->price<=old_price*7/10) { add_news(market,crop_iter->name,news_glut[rand_range(0,4)],""); }

        new_year=(struct crop_year*)mem_alloc(sizeof(struct crop_year));
        new_year->year=year;
        new_year->price=crop_iter->price;
        new_year->supply=crop_iter->supply;
        new_year->demand=crop_iter->demand;
        new_year->rival_farms=crop_iter->rival_farms;
        new_year->next_year=crop_iter->history;
        crop_iter->history=new_year;

        crop_iter=crop_iter->next_crop;
        crop_n++;
    }
    market->food_index=index_acc/crop_n;
}

/* Rival farmers decide what to plant next year, tastes change, and people move in or out */
void market_plan_next_year(struct market* market,struct crop* crops) {
    struct crop *crop_iter;
    int weight_sum=0,target,old_rivals,old_population=market->population;

    /* more townsfolk means more farmers, and high prices bring in even more */
    target=market->population*36/1000;
    if (market->rival_total<target) { market->rival_total++; }
    if (market->rival_total>target) { market->rival_total--; }
    if (market->food_index>140) {
        market->rival_total+=rand_range(1,3);
        add_news(market,"Food prices are so high new farmers are moving to town.","","");
    }
    if (market->food_index<70&&market->rival_total>10) {
        market->rival_total-=rand_range(1,3);
        add_news(market,"Food prices are so low some rival farmers went bust.","","");
    }

    for (crop_iter=crops;crop_iter!=NULL;crop_iter=crop_iter->next_crop) {
        weight_sum+=crop_iter->price*crop_iter->price/crop_iter->base_price+1;
    }
    for (crop_iter=crops;crop_iter!=NULL;crop_iter=crop_iter->next_crop) {
        old_rivals=crop_iter->rival_farms;
        target=market->rival_total*(crop_iter->price*crop_iter->price/crop_iter->base_price+1)/weight_sum;
        crop_iter->rival_farms=(crop_iter->rival_farms+target)/2+rand_range(-1,1);
        if (crop_iter->rival_farms<1) { crop_iter->rival_farms=1; }
        if (crop_iter->rival_farms>=old_rivals+3) { add_news(market,news_rush[rand_range(0,2)],crop_iter->name,"."); }
        if (crop_iter->rival_farms<=old_rivals-3) { add_news(market,news_flee[rand_range(0,2)],crop_iter->name,"."); }

        /* expensive food makes folks eat something else, cheap food makes them eat more. Sometimes there's just a fad */
        if (crop_iter->price>crop_iter->base_price*3/2&&rand_range(0,1)) { crop_iter->taste--; }
        if (crop_iter->price<crop_iter->base_price*2/3&&rand_range(0,1)) { crop_iter->taste++; }
        if (rand_range(1,12)==1) {
            crop_iter->taste+=rand_range(0,1)?2:-2;
            add_news(market,crop_iter->name,(crop_iter->taste>10)?" is suddenly all the rage in town.":" is suddenly out of style in town.","");
        }
        if (crop_iter->taste<4) { crop_iter->taste=4; }
        if (crop_iter->taste>20) { crop_iter->taste=20; }
    }

    market->growth=rand_range(10,30);
    if (market->food_index>150) { market->growth-=25; add_news(market,"Food is too expensive. Townsfolk are moving away.","",""); }
    if (market->food_index<80) { market->growth+=10; add_news(market,"Food is cheap! The town is booming.","",""); }
    market->population+=market->population*market->growth/1000;
    if (market->population/1000!=old_population/1000) {
        add_news(market,market->population>old_population?"The town grew past another 1000 folks!":"The town shrank below another 1000 folks.","","");
    }
}

void market_record_year(struct market* market,int money,int year) {
    struct market_year *new_year=(struct market_year*)mem_alloc(sizeof(struct market_year));
    new_year->year=year;
    new_year->population=market->population;
    new_year->money=money;
    new_year->food_index=market->food_index;
    new_year->rival_total=market->rival_total;
    new_year->next_year=market->history;
    market->history=new_year;
}

/* Fills out[] oldest to newest with up to GRAPHYEARS years of a crop. Returns how many years */
int crop_history(struct crop* crop,int field,int* out) {
    struct crop_year *year_iter=crop->history;
    int count=0,i;
    while (year_iter!=NULL&&count<GRAPHYEARS) { count++;year_iter=year_iter->next_year; }
    year_iter=crop->history;
    for (i=count-1;i>=0;i--) {
        switch (field) {
            case FIELDPRICE: { out[i]=year_iter->price;break; }
            case FIELDSUPPLY: { out[i]=year_iter->supply;break; }
            case FIELDDEMAND: { out[i]=year_iter->demand;break; }
            default: { out[i]=year_iter->rival_farms;break; }
        }
        year_iter=year_iter->next_year;
    }
    return count;
}

/* Fills values[] with every crop's history, one crop after another. Returns how many years each crop has */
int all_crop_history(struct crop* crops,int field,int* values,int* series_count) {
    int temp[GRAPHYEARS];
    int count=0,i;
    *series_count=0;
    while (crops!=NULL&&*series_count<MAXCROPS) {
        count=crop_history(crops,field,temp);
        for (i=0;i<count;i++) { values[*series_count*count+i]=temp[i]; }
        (*series_count)++;
        crops=crops->next_crop;
    }
    return count;
}

int market_history(struct market* market,int field,int* out) {
    struct market_year *year_iter=market->history;
    int count=0,i;
    while (year_iter!=NULL&&count<GRAPHYEARS) { count++;year_iter=year_iter->next_year; }
    year_iter=market->history;
    for (i=count-1;i>=0;i--) {
        switch (field) {
            case FIELDPOPULATION: { out[i]=year_iter->population;break; }
            case FIELDMONEY: { out[i]=year_iter->money;break; }
            default: { out[i]=year_iter->food_index;break; }
        }
        year_iter=year_iter->next_year;
    }
    return count;
}

int first_graph_year(struct market* market,int count) {
    struct market_year *year_iter=market->history;
    if (year_iter==NULL) { return 0; }
    return year_iter->year-count+1;
}

/* picks a round number to step the graph's labels by so there are about 5 of them */
int nice_tick(int range) {
    int step=1,raw=(range+4)/5;
    if (raw<1) { raw=1; }
    while (step*10<=raw) { step*=10; }
    if (step>=raw) { return step; }
    if (step*2>=raw) { return step*2; }
    if (step>=10&&step*5/2>=raw) { return step*5/2; }
    if (step*5>=raw) { return step*5; }
    return step*10;
}

void graph_range(int* values,int count,int* low,int* high,int* tick) {
    int i,min_val=0,max_val=1;
    for (i=0;i<count;i++) {
        if (values[i]<min_val) { min_val=values[i]; }
        if (values[i]>max_val) { max_val=values[i]; }
    }
    *tick=nice_tick(max_val-min_val);
    *high=(max_val+*tick-1)/(*tick)*(*tick);
    *low=(min_val<0)?-((-min_val+*tick-1)/(*tick)*(*tick)):0;
}

/* ─── terminal graphs ────────────────────────────────────────────── */

void print_padded_int(int num,int width) {
    int str_len=print_int(num);
    while (str_len++<width) say(" ");
}

void print_ascii_graph(int* values,int series_count,int point_count,const char* symbols,int first_year,const char* unit) {
    int low,high,tick,row,i,series,level,str_len;
    char symbol;

    graph_range(values,series_count*point_count,&low,&high,&tick);
    for (row=GRAPHROWS;row>=1;row--) {
        str_len=0;
        if ((row-1)%2==0) {
            str_len=say(unit);
            str_len+=print_int(low+(high-low)*(row-1)/(GRAPHROWS-1)); /* 11 rows means every other row is a tick */
        }
        while (str_len++<8) say(" ");
        say("|");
        for (i=0;i<point_count;i++) {
            symbol=' ';
            for (series=0;series<series_count;series++) {
                level=((values[series*point_count+i]-low)*(GRAPHROWS-1)*2+(high-low))/(2*(high-low))+1;
                if (level==row) { symbol=(symbol==' ')?symbols[series]:'*'; }
            }
            print_char(&symbol);
        }
        say("\n");
    }
    say("        +");
    for (i=0;i<point_count;i++) say("-");
    say("\n         ");
    print_int(first_year);
    for (i=8;i<point_count;i++) say(" ");
    if (point_count>=8) { print_int(first_year+point_count-1); }
    say("\n");
}

void print_ascii_bars(const char* label,int value,int max_val,char symbol) {
    int i,str_len;
    str_len=say(label);
    while (str_len++<10) say(" ");
    for (i=0;i<value*40/max_val;i++) print_char(&symbol);
    say(" ");print_int(value);say("\n");
}

void print_market_graph(struct market* market,struct crop* crops,int graph) {
    int values[MAXCROPS*GRAPHYEARS];
    char symbols[MAXCROPS+1];
    struct crop *crop_iter;
    int series=0,count=0,max_val=1,total=0;

    for (crop_iter=crops;crop_iter!=NULL&&series<MAXCROPS;crop_iter=crop_iter->next_crop) {
        symbols[series]=crop_iter->name[0];
        if (crop_iter->supply>max_val) { max_val=crop_iter->supply; }
        if (crop_iter->demand>max_val) { max_val=crop_iter->demand; }
        total+=crop_iter->rival_farms;
        series++;
    }

    switch (graph) {
        case 2: {
            say("\nCrop Prices (each crop is its first letter, * is more than one)\n");
            count=all_crop_history(crops,FIELDPRICE,values,&series);
            print_ascii_graph(values,series,count,symbols,first_graph_year(market,count),"$");
            break;
        }
        case 3: {
            say("\nSupply (#) vs Demand (=) this year\n");
            for (crop_iter=crops;crop_iter!=NULL;crop_iter=crop_iter->next_crop) {
                print_ascii_bars(crop_iter->name,crop_iter->supply,max_val,'#');
                print_ascii_bars("",crop_iter->demand,max_val,'=');
            }
            break;
        }
        case 4: {
            say("\nRival farms planting next year\n");
            for (crop_iter=crops;crop_iter!=NULL;crop_iter=crop_iter->next_crop) {
                print_ascii_bars(crop_iter->name,crop_iter->rival_farms,total,'@');
            }
            break;
        }
        case 5: {
            say("\nTown Population\n");
            count=market_history(market,FIELDPOPULATION,values);
            print_ascii_graph(values,1,count,"P",first_graph_year(market,count),"");
            break;
        }
        case 6: {
            say("\nYour Money\n");
            count=market_history(market,FIELDMONEY,values);
            print_ascii_graph(values,1,count,"$",first_graph_year(market,count),"$");
            break;
        }
        default: {
            say("\nFood Price Index (100 is normal)\n");
            count=market_history(market,FIELDFOOD,values);
            print_ascii_graph(values,1,count,"F",first_graph_year(market,count),"");
            break;
        }
    }
}

void print_market_report(struct market* market,struct crop* crops,struct effect* effects,int year,int money) {
    struct crop *crop_iter;
    int i,old_price;

    say("\n=== ");say("Year Report");say(" ===\n");
    print_year_summary(year,money);
    say("Town Population: ");print_int(market->population);
    say("  Growth: ");print_int(market->growth/10);say(".");print_int(abs_val(market->growth%10));say("%");
    say("  Harvest: ");print_int(market->weather);say("%");
    say("  Food Prices: ");print_int(market->food_index);say("\n");
    say("Crop      Price  Change  Supply  Demand  Rivals Next Year\n");
    for (crop_iter=crops;crop_iter!=NULL;crop_iter=crop_iter->next_crop) {
        old_price=(crop_iter->history->next_year!=NULL)?crop_iter->history->next_year->price:crop_iter->base_price;
        i=say(crop_iter->name);
        do { say(" "); } while (++i<10); /* always at least one space, even for long names in other languages */
        i=say("$");i+=print_int(crop_iter->price);
        while (i++<7) say(" ");
        i=say((crop_iter->price>=old_price)?"+":"");i+=print_int(crop_iter->price-old_price);
        while (i++<8) say(" ");
        print_padded_int(crop_iter->supply,8);
        print_padded_int(crop_iter->demand,8);
        print_int(crop_iter->rival_farms);say("\n");
    }
    if (market->news_count>0) { say("Headlines:\n"); }
    for (i=0;i<market->news_count;i++) {
        say(" * ");say(market->news[i]);say("\n");
    }
    print_effects(effects,crops);
}

/* ─── GUI graphs ─────────────────────────────────────────────────── */

int graph_y(int value,int low,int high) {
    return GRAPHTOP+GRAPHH-1-(value-low)*(GRAPHH-1)/(high-low);
}

int graph_x(int i,int point_count) {
    return GRAPHLEFT+((point_count>1)?i*(GRAPHW-1)/(point_count-1):0);
}

void gui_graph_frame(int low,int high,int tick,const char* title,const char* unit,int first_year,int point_count) {
    int value,y,x,label_x;
    char num_buf[12];

    gfx_draw_string(GRAPHLEFT,GRAPHTOP-15,title,WHITE);
    gfx_rect(GRAPHLEFT,GRAPHTOP,GRAPHW,GRAPHH,WHITE);
    for (value=low;value<=high;value+=tick) {
        y=graph_y(value,low,high);
        for (x=GRAPHLEFT;x<GRAPHLEFT+GRAPHW;x+=4) { gfx_put_pixel(x,y,BLUE); }
        gfx_hline(GRAPHLEFT-5,GRAPHLEFT,y,WHITE);
        int_to_str(value,num_buf);
        label_x=GRAPHLEFT-8-8*(int)(my_strlen(num_buf)+my_strlen(unit));
        gfx_draw_string(gfx_draw_string(label_x,y-4,unit,WHITE),y-4,num_buf,WHITE);
    }
    if (point_count>0) {
        int_to_str(first_year,num_buf);
        gfx_draw_string(GRAPHLEFT,GRAPHTOP+GRAPHH+5,num_buf,WHITE);
        int_to_str(first_year+point_count-1,num_buf);
        gfx_draw_string(GRAPHLEFT+GRAPHW-32,GRAPHTOP+GRAPHH+5,num_buf,WHITE);
    }
}

void gui_line_graph(int* values,int series_count,int point_count,const unsigned int* colors,const char* title,const char* unit,int first_year) {
    int low,high,tick,series,i,x,y,last_x=0,last_y=0;

    graph_range(values,series_count*point_count,&low,&high,&tick);
    gui_graph_frame(low,high,tick,title,unit,first_year,point_count);
    for (series=0;series<series_count;series++) {
        for (i=0;i<point_count;i++) {
            x=graph_x(i,point_count);
            y=graph_y(values[series*point_count+i],low,high);
            if (i>0) { gfx_line(last_x,last_y,x,y,colors[series]); }
            gfx_rect_fill(x-1,y-1,3,3,colors[series]);
            last_x=x;last_y=y;
        }
    }
}

void gui_crop_legend(struct crop* crops,int y) {
    int x=GRAPHLEFT;
    while (crops!=NULL) {
        gfx_rect_fill(x,y,8,8,crops->color);
        x=gfx_draw_string(x+12,y,crops->name,crops->color)+16;
        crops=crops->next_crop;
    }
}

void gui_supply_demand(struct crop* crops) {
    struct crop *crop_iter;
    int values[MAXCROPS*2];
    int n=0,low,high,tick,group_w,bar_w,x,bar_top;
    char num_buf[12];

    for (crop_iter=crops;crop_iter!=NULL&&n<MAXCROPS;crop_iter=crop_iter->next_crop) {
        values[n*2]=crop_iter->supply;
        values[n*2+1]=crop_iter->demand;
        n++;
    }
    graph_range(values,n*2,&low,&high,&tick);
    gui_graph_frame(low,high,tick,"Supply (hatched) vs Demand (solid) this year","",0,0);
    group_w=GRAPHW/n;
    bar_w=(group_w/2-6>25)?25:group_w/2-6; /* with lots of crops the bars get skinny so they don't run into each other */
    n=0;
    for (crop_iter=crops;crop_iter!=NULL&&n<MAXCROPS;crop_iter=crop_iter->next_crop) {
        x=GRAPHLEFT+n*group_w+group_w/2-bar_w-3;

        bar_top=graph_y(crop_iter->supply,low,high);
        gfx_rect_hatch(x,bar_top,bar_w,GRAPHTOP+GRAPHH-bar_top,crop_iter->color,4);
        gfx_rect(x,bar_top,bar_w,GRAPHTOP+GRAPHH-bar_top,crop_iter->color);
        int_to_str(crop_iter->supply,num_buf);gfx_draw_string(x,bar_top-10,num_buf,WHITE);

        bar_top=graph_y(crop_iter->demand,low,high);
        gfx_rect_fill(x+bar_w+6,bar_top,bar_w,GRAPHTOP+GRAPHH-bar_top,crop_iter->color);
        int_to_str(crop_iter->demand,num_buf);gfx_draw_string(x+bar_w+6,bar_top-10,num_buf,WHITE);

        /* names take turns going on two lines so long ones don't run together */
        gfx_draw_string(x,GRAPHTOP+GRAPHH+5+(n%2)*10,crop_iter->name,crop_iter->color);
        n++;
    }
}

void gui_rival_pie(struct crop* crops) {
    struct crop *crop_iter;
    int values[MAXCROPS];
    unsigned int colors[MAXCROPS];
    int n=0,total=0,y=GRAPHTOP+40,x;
    char num_buf[12];

    for (crop_iter=crops;crop_iter!=NULL&&n<MAXCROPS;crop_iter=crop_iter->next_crop) {
        values[n]=crop_iter->rival_farms;
        colors[n]=crop_iter->color;
        total+=values[n];
        n++;
    }
    gfx_draw_string(GRAPHLEFT,GRAPHTOP-15,"What rival farmers are planting next year",WHITE);
    gfx_pie(GRAPHLEFT+110,GRAPHTOP+GRAPHH/2,110,values,n,colors);
    for (crop_iter=crops;crop_iter!=NULL;crop_iter=crop_iter->next_crop) {
        gfx_rect_fill(GRAPHLEFT+235,y,8,8,crop_iter->color);
        x=gfx_draw_string(GRAPHLEFT+247,y,crop_iter->name,crop_iter->color);
        int_to_str(crop_iter->rival_farms,num_buf);
        x=gfx_draw_string(x+8,y,num_buf,WHITE);
        x=gfx_draw_string(x,y," farms ",WHITE);
        int_to_str(crop_iter->rival_farms*100/total,num_buf);
        gfx_draw_char(gfx_draw_string(x,y,num_buf,WHITE),y,'%',WHITE);
        y+=30;
    }
}

/* the Year Report has these views. This Year is the summary, and the rest are graphs */
#define REPORTVIEWS 8
#define VIEWTHISYEAR 2
const char* report_labels[REPORTVIEWS]={ "Continue","This Year","Crop Prices","Supply/Demand","Rival Plans","Population","Your Money","Food Prices" };

/* headlines and ongoing effects, wrapped to fit. Returns the y under them */
int gui_headlines(struct market* market,struct crop* crops,struct effect* effects,int x,int y,int chars,int max_y) {
    char effect_text[200];
    int n;
    if (market->news_count>0&&y<max_y) { gfx_draw_string(x,y,"Headlines",WHITE);y+=14; }
    for (n=0;n<market->news_count&&y<max_y;n++) {
        y=gfx_draw_wrapped(x+8,y,chars,market->news[n],YELLOW);
    }
    if (effects!=NULL&&y<max_y) { y+=4;gfx_draw_string(x,y,"Ongoing",WHITE);y+=14; }
    for (;effects!=NULL&&y<max_y;effects=effects->next_effect) {
        effect_description(effect_text,effects,crops);
        y=gfx_draw_wrapped(x+8,y,chars,effect_text,CYAN);
    }
    return y;
}

/* one of the graphs, with the headlines under it. view is the same as the Year Report's buttons, 3 and up */
void gui_market_graph(struct market* market,struct crop* crops,struct effect* effects,int view) {
    int values[MAXCROPS*GRAPHYEARS];
    unsigned int colors[MAXCROPS];
    struct crop *crop_iter;
    int n,count=0,series=0;
    unsigned int line_color[1];

    switch (view) {
        case 3: {
            count=all_crop_history(crops,FIELDPRICE,values,&series);
            for (crop_iter=crops,n=0;crop_iter!=NULL&&n<MAXCROPS;crop_iter=crop_iter->next_crop) { colors[n++]=crop_iter->color; }
            gui_line_graph(values,series,count,colors,"Crop Prices","$",first_graph_year(market,count));
            gui_crop_legend(crops,GRAPHTOP+GRAPHH+20);
            break;
        }
        case 4: { gui_supply_demand(crops);break; }
        case 5: { gui_rival_pie(crops);break; }
        case 6: {
            count=market_history(market,FIELDPOPULATION,values);
            line_color[0]=CYAN;
            gui_line_graph(values,1,count,line_color,"Town Population","",first_graph_year(market,count));
            break;
        }
        case 7: {
            count=market_history(market,FIELDMONEY,values);
            line_color[0]=GREEN;
            gui_line_graph(values,1,count,line_color,"Your Money","$",first_graph_year(market,count));
            break;
        }
        default: {
            count=market_history(market,FIELDFOOD,values);
            line_color[0]=RED;
            gui_line_graph(values,1,count,line_color,"Food Price Index (100 is normal)","",first_graph_year(market,count));
            break;
        }
    }
    gui_headlines(market,crops,effects,UILEFT,GRAPHTOP+GRAPHH+40,90,UIHINTY-8);
}

void gui_market_report(struct market* market,struct crop* crops,struct effect* effects,int view,int money) {
    int n,y;

    if (!gfx_present()) { return; }
    ui_screen("Year Report",YELLOW);
    for (n=0;n<REPORTVIEWS;n++) { ui_button(UITOP,n,report_labels[n],NULL,view==n+1); }

    if (view==VIEWTHISYEAR) {
        /* everything that happened this year, then what folks in town are talking about */
        y=gui_year_summary(&this_year,UINOTEX+15,UITOP,UIHINTY-8,57);
        gui_headlines(market,crops,effects,UINOTEX+15,y,57,UIHINTY-8);
        ui_hint("The buttons on the left show graphs of how things have been going.");
        return;
    }
    gui_market_graph(market,crops,effects,view);
}

void market_report_menu(struct market* market,struct crop* crops,struct effect* effects,int money,int year,int* ans) {
    char prompt[300];
    int view=VIEWTHISYEAR;

    print_market_report(market,crops,effects,year,money);
    options_prompt(prompt,report_labels,REPORTVIEWS);
    gui_market_report(market,crops,effects,view,money);
    say(prompt);
    *ans=0;

    while (*ans!=1) {
        ui_wait(ans);
        if (*ans==1) { break; }
        if (*ans>REPORTVIEWS||*ans<0) {
            feedback_update("Num too large.\n");
        } else {
            view=*ans;
            if (view==VIEWTHISYEAR) { print_year_summary(year,money); } else { print_market_graph(market,crops,view-1); }
            free_buttons();
            gui_basic_utils(money,year);
            gui_market_report(market,crops,effects,view,money);
        }
        *ans=0;
        say(prompt);
    }
    free_buttons();
}

#endif
