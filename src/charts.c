#ifndef CHARTS
#define CHARTS

/*
The report pages that need more than one line on a graph: where people work and where they're from, what you're worth,
what's making food expensive, what every crop would pay on every farm, and the wars on a timeline.
*/

#define CHARTYEARSBACK 30
int graph_tenths=0; /* 1 when the numbers on small_graph are tenths, like 45 for 4.5 */
/* every fifth year gets its number under it, or every tenth, twentieth or fiftieth when there's no room */
int year_fits(int year,int count,int wide) {
    int gap=wide*5/bigger(count-1,1);
    return year%(gap>=40?5:gap>=20?10:gap>=10?20:50)==0;
}
/* a graph of any size with a line for every series. The left has $0, the middle and the top on it */
void small_graph(int left,int top,int wide,int high,const int* values,int series,int count,const unsigned int* colors,int first_year,const char* unit,int least) {
    int n,s,x,y,most=least+1,last_x=0,last_y=0,step;
    char t[20];
    for (n=0;n<series*count;n++) { most=bigger(most,values[n]);least=smaller(least,values[n]); }
    step=nice_step(bigger((most-least+1)/2,1));most=least+step*2;
    gfx_rect(left,top,wide,high,WHITE);
    for (n=0;n<3;n++) {
        y=top+high-2-n*(high-4)/2;
        for (x=left;x<left+wide;x+=4) { gfx_put_pixel(x,y,BLUE); }
        t[0]='\0';if (least+n*step<0) { text_add(t,"-"); } text_add(t,unit);if (graph_tenths) { text_add_tenths(t,abs_val(least+n*step)); } else { text_add_int(t,abs_val(least+n*step)); }
        gfx_draw_raw(left-6-8*(int)my_strlen(t),y-4,t,WHITE);
    }
    for (n=0;n<count;n++) {
        if ((first_year+n)%(count>20?10:5)) { continue; }
        x=left+4+n*(wide-8)/bigger(count-1,1);
        for (y=top+2;y<top+high;y+=4) { gfx_put_pixel(x,y,BLUE); }
        int_to_str(first_year+n,t);if (x>left+12&&x<left+wide-12&&year_fits(first_year+n,count,wide-8)) { gfx_draw_raw(x-16,top+high+4,t,WHITE); }
    }
    for (s=0;s<series;s++) {
        for (n=0;n<count;n++) {
            x=left+4+n*(wide-8)/bigger(count-1,1);
            y=top+high-2-part_of(values[s*count+n]-least,high-4,most-least);
            if (n>0) { gfx_line(last_x,last_y,x,y,colors[s]); }
            gfx_rect_fill(x-1,y-1,3,3,colors[s]);last_x=x;last_y=y;
        }
    }
}

/* ─── population ────────────────────────────────────────────────── */

#define PIEJOBS 7

void gui_population(struct market* market) {
    struct county *county=&market->county;
    int values[MAXCROPS*GRAPHYEARS],order[JOBCOUNT],slices[PIEJOBS+1],n,m,swap,count,x,y,total=0,left,people;
    const unsigned int colors[PIEJOBS+1]={ YELLOW,CYAN,GREEN,ORANGE,MAGENTA,WHITE,RED,GRAY };
    unsigned int line[1];
    char t[160];
    line[0]=CYAN;
    count=market_history(market,FIELDPOPULATION,values);
    t[0]='\0';text_add(t,"Town population: ");text_add_int(t,market->population);
    if (count>10) { text_add(t,". Ten years ago: ");text_add_int(t,values[count-11]); }
    gfx_draw_raw(TABLEX,GRAPHTOP-15,t,WHITE);
    small_graph(GRAPHLEFT,GRAPHTOP,GRAPHW,120,values,1,count,line,first_graph_year(market,count),"",0);
    for (n=0;n<JOBCOUNT;n++) { order[n]=n;total+=county->people[n]; }
    for (n=0;n<JOBCOUNT;n++) { for (m=n+1;m<JOBCOUNT;m++) { if (county->people[order[m]]>county->people[order[n]]) { swap=order[n];order[n]=order[m];order[m]=swap; } } }
    for (n=0,left=total;n<PIEJOBS;n++) { slices[n]=county->people[order[n]];left-=slices[n]; }
    slices[PIEJOBS]=bigger(left,0);
    y=GRAPHTOP+146;
    gfx_draw_raw(TABLEX,y,"What people do",GOLD);gfx_draw_raw(556,y,"People",GRAY);gfx_draw_raw(620,y,"Moved",GRAY);gfx_draw_raw(684,y,"Pay",GRAY);
    gfx_pie(TABLEX+52,y+70,50,slices,PIEJOBS+1,colors);
    for (n=0;n<=PIEJOBS;n++) {
        m=y+16+n*14;
        gfx_rect_fill(412,m,8,8,colors[n]);
        gfx_draw_raw(426,m,n==PIEJOBS?"Everybody else":job_table[order[n]].name,colors[n]);
        people=slices[n]/10;t[0]='\0';text_add_int(t,people);gfx_draw_raw(556,m,t,WHITE);
        if (n==PIEJOBS) { continue; }
        x=county->moved[order[n]]/10;t[0]='\0';if (x>0) { text_add(t,"+"); } text_add_int(t,x);
        gfx_draw_raw(620,m,x?t:"-",x>0?GREEN:x<0?RED:GRAY);
        x=county->pay[order[n]];t[0]='\0';text_add_int(t,x);text_add(t,x>=100?"% good":"%");
        gfx_draw_raw(684,m,t,x>=100?GREEN:x<60?RED:WHITE);
    }
    gfx_draw_raw(412,y+132,"Pay is out of every $100 it costs to live.",GRAY);
    y+=160;
    gfx_draw_raw(TABLEX,y,"Where their families are from",GOLD);
    for (n=0,x=TABLEX;n<KINDS;n++) {
        m=peoples.share[n]*474/1000;
        gfx_rect_fill(x,y+14,m,18,kind_colors[n]);x+=m;
    }
    for (n=0,m=0,x=TABLEX,y+=40;n<KINDS;n++) {
        if (peoples.share[n]<10) { continue; }
        gfx_rect_fill(x,y,8,8,kind_colors[n]);
        t[0]='\0';text_add(t,kind_names[n]);text_add(t," ");text_add_int(t,peoples.share[n]/10);text_add(t,"%");gfx_draw_raw(x+12,y,t,WHITE);
        if (++m%2) { x+=240; } else { x=TABLEX;y+=14; }
    }
    y+=(m%2)?20:6;
    t[0]='\0';text_add(t,market->growth>=0?"The town grew by ":"The town shrank by ");text_add_tenths(t,abs_val(market->growth));
    text_add(t,"% this year. Cheap food and good pay bring people in. Food past 150% of normal drives them out.");
    gfx_draw_wrapped(TABLEX,y,59,t,market->growth>=0?GREEN:ORANGE);
}

/* ─── your money ────────────────────────────────────────────────── */

/* right after the harvest. play_game puts the costs in again once the planting money's spent */
void money_record(struct game* game) {
    int parts[WORTHPARTS],index=keep_between(game->year-1800,0,GAMEYEARS-1);
    money_past.in[index]=this_year.income;money_past.out[index]=this_year.expenses;money_past.worth[index]=worth_parts(game,parts);
}

void gui_your_money(struct market* market) {
    int values[2*CHARTYEARSBACK],cash[MAXCROPS*GRAPHYEARS],parts[WORTHPARTS]={ 0,0,0,0,0 },n,x,y,high,count,all,first,last,most=1,total=0,good_years=0,wide;
    unsigned int line[2];
    char t[160];
    last=(market->history!=NULL)?market->history->year-1800:0; /* this year's isn't in until the harvest is */
    line[0]=GOLD;line[1]=GREEN;
    if (tab_game!=NULL) { total=worth_parts(tab_game,parts); }
    all=market_history(market,FIELDMONEY,cash);
    count=smaller(all,CHARTYEARSBACK);
    first=bigger(last-count+1,0);
    if (count<1) { gfx_draw_raw(GRAPHLEFT,GRAPHTOP,"Nothing yet. Come back after your first harvest.",GRAY);return; }
    for (n=0;n<count;n++) { values[n]=money_past.worth[smaller(first+n,GAMEYEARS-1)];values[count+n]=cash[all-count+n]; }
    x=legend_item(GRAPHLEFT,GRAPHTOP-15,GOLD,"What you're worth");legend_item(x,GRAPHTOP-15,GREEN,"Cash");
    small_graph(GRAPHLEFT,GRAPHTOP,GRAPHW,120,values,2,count,line,1800+first,"$",0);
    /* what came in and what went out, side by side */
    y=GRAPHTOP+158;high=76;
    x=legend_item(GRAPHLEFT,y-14,GREEN,"Income");legend_item(x,y-14,RED,"Costs");
    for (n=0;n<count;n++) { most=bigger(most,bigger(money_past.in[first+n],money_past.out[first+n]));good_years+=money_past.in[first+n]>money_past.out[first+n]; }
    gfx_rect(GRAPHLEFT,y,GRAPHW,high,WHITE);
    t[0]='\0';text_add(t,"$");text_add_int(t,most);gfx_draw_raw(GRAPHLEFT-6-8*(int)my_strlen(t),y,t,WHITE);
    gfx_draw_raw(GRAPHLEFT-22,y+high-8,"$0",WHITE);
    wide=smaller((GRAPHW-8)/count,30);
    for (n=0;n<count;n++) {
        x=GRAPHLEFT+4+n*(GRAPHW-8)/count;
        all=part_of(money_past.in[first+n],high-4,most);gfx_rect_fill(x,y+high-1-all,wide/2-1,all,GREEN);
        all=part_of(money_past.out[first+n],high-4,most);gfx_rect_fill(x+wide/2,y+high-1-all,wide/2-1,all,RED);
        if (year_fits(1800+first+n,count,GRAPHW-8)&&x>GRAPHLEFT+12) { int_to_str(1800+first+n,t);gfx_draw_raw(x-10,y+high+4,t,WHITE); }
    }
    y+=high+28;
    t[0]='\0';text_add(t,"You're worth $");text_add_int(t,total);gfx_draw_raw(TABLEX,y,t,GOLD);y+=16;
    for (n=0,most=1;n<WORTHPARTS;n++) { most=bigger(most,abs_val(parts[n])); }
    for (n=0;n<WORTHPARTS;n++) {
        gfx_draw_raw(TABLEX,y,worth_names[n],parts[n]?WHITE:GRAY);
        t[0]='\0';text_add_money(t,parts[n]);gfx_draw_raw(TABLEX+190,y,t,parts[n]<0?RED:parts[n]?WHITE:GRAY);
        gfx_rect_fill(TABLEX+260,y,part_of(abs_val(parts[n]),210,most),9,parts[n]<0?RED:worth_colors[n]);
        y+=16;
    }
    t[0]='\0';text_add(t,"You made more than you spent in ");text_add_int(t,good_years);text_add(t," of the last ");text_add_int(t,count);text_add(t,count==1?" year.":" years.");
    gfx_draw_wrapped(TABLEX,y+6,59,t,GRAY);
}

/* ─── food prices ───────────────────────────────────────────────── */

void gui_food_prices(struct market* market,struct crop* crops) {
    int values[MAXCROPS*GRAPHYEARS],count,n,y,pct,good,x,have,want;
    unsigned int line[1];
    struct crop *crop;
    char t[200];
    line[0]=RED;
    count=market_history(market,FIELDFOOD,values);
    t[0]='\0';text_add(t,"Food costs ");text_add_int(t,market->food_index);text_add(t,"% of normal");
    gfx_draw_raw(TABLEX,GRAPHTOP-15,t,market->food_index>140?RED:market->food_index<80?CYAN:WHITE);
    small_graph(GRAPHLEFT,GRAPHTOP,GRAPHW,130,values,1,count,line,first_graph_year(market,count),"",0);
    y=GRAPHTOP+160;
    gfx_draw_raw(TABLEX,y,"Which crops",GOLD);gfx_draw_raw(412,y,"Price next to normal",GRAY);gfx_draw_raw(620,y,"Grown / wanted",GRAY);
    y+=18;
    for (crop=crops,n=0;crop!=NULL&&n<MAXCROPS;crop=crop->next_crop,n++) {
        good=good_for_crop(crop);if (good==NOGOOD) { continue; }
        pct=crop->price*100/bigger(normal_price(good),1);
        gfx_draw_raw(TABLEX,y,crop->name,crop->color);
        gfx_rect_fill(412,y-1,150,10,NAVY);x=smaller(pct,200)*3/4;
        gfx_rect_fill(412,y-1,x,10,pct>120?RED:pct<80?CYAN:GREEN);
        gfx_vline(487,y-3,y+10,WHITE);
        t[0]='\0';text_add_int(t,pct);text_add(t,"%");gfx_draw_raw(570,y,t,WHITE);
        have=market->county.made[good];want=market->county.wanted[good];
        t[0]='\0';text_add_tenths(t,have/10);text_add(t," / ");text_add_tenths(t,want/10);
        gfx_draw_raw(620,y,t,have<want?ORANGE:GRAY);
        y+=17;
    }
    y+=8;
    t[0]='\0';
    text_add(t,market->food_index>140?"Food is dear, so rivals are plowing new land and people are moving out. Good time to grow it, bad time to feed a crew.":
        market->food_index<80?"Food is cheap, so people are moving in and some rivals are giving up. Hold crops back in the barn if you can.":
        "Food is about where it should be. Past 150% people start moving out. Under 80% more of them move in.");
    y=gfx_draw_wrapped(TABLEX,y,59,t,WHITE)+6;
    gfx_draw_wrapped(TABLEX,y,59,"The white mark is the normal price. Orange means the town wanted more than got grown. In loads.",GRAY);
}

/* ─── every crop on every farm ──────────────────────────────────── */

void gui_farm_choices(struct game* game,int y) {
    struct farm *farm;
    struct crop *crop;
    int n,x,row,best,pay[MAXCROPS],count=count_farms(game->farms),wide;
    char t[40];
    if (y+46+count*16>UIHINTY-20||watching||game->year>=game->last_year) { return; }
    for (crop=game->crops,n=0;crop!=NULL&&n<MAXCROPS;crop=crop->next_crop) { n++; }
    wide=smaller(690/bigger(n,1),84);
    gfx_draw_raw(UILEFT,y,"What every crop would pay on every farm next year",GOLD);y+=18;
    gfx_draw_raw(UILEFT,y,"Farm",GRAY);
    for (crop=game->crops,n=0;crop!=NULL&&n<MAXCROPS;crop=crop->next_crop,n++) { draw_cut(UILEFT+50+n*wide,y,crop->name,wide/8-1,crop->color); }
    y+=16;
    for (farm=game->farms;farm!=NULL;farm=farm->next_farm) {
        best=-1;
        for (crop=game->crops,n=0;crop!=NULL&&n<MAXCROPS;crop=crop->next_crop,n++) {
            pay[n]=can_plant(&game->items,game->effects,farm,crop,n)?crop_estimate(&game->items,game->effects,count,farm,farm,crop,n):-1;
            if (pay[n]>=0&&(best<0||pay[n]>pay[best])) { best=n; }
        }
        t[0]='\0';text_add_char(t,farm->name);gfx_draw_raw(UILEFT+8,y,t,WHITE);
        for (row=0;row<n;row++) {
            x=UILEFT+50+row*wide;
            if (row==best) { gfx_rect_fill(x-4,y-3,wide-6,14,COLRGB(20,70,30)); }
            t[0]='\0';text_add(t,"$");text_add_int(t,pay[row]);
            gfx_draw_raw(x,y,pay[row]<0?"no":t,pay[row]<0?GRAY:row==best?GREEN:WHITE);
        }
        y+=16;
    }
    gfx_draw_wrapped(UILEFT,y+8,90,"Green is the best one for that farm. \"no\" means its soil is out of what the crop needs, or bugs are waiting for it. If you plant the same thing everywhere, the price drops.",GRAY);
}

/* ─── wars on a timeline ────────────────────────────────────────── */

/* the tension line with a red stripe for every year of a war */
void gui_war_timeline(int y,int year) {
    int n,x,x_2,count=keep_between(year-1800+1,1,NATIONYEARS),high=86,wide=440,left=TABLEX+30,values[NATIONYEARS];
    unsigned int line[1];
    if (y+high+48>UIHINTY-14||count<2) { return; }
    gfx_draw_raw(TABLEX,y,"How tense the country was",GOLD);
    gfx_rect_fill(TABLEX+230,y,8,8,COLRGB(110,20,20));gfx_draw_raw(TABLEX+242,y,"War years",WHITE);
    y+=16;
    for (n=0;n<nation.conflict_count;n++) {
        x=left+4+(nation.conflict_start[n]-1800)*(wide-8)/(count-1);
        x_2=left+4+((nation.conflict_end[n]?nation.conflict_end[n]:year)-1800)*(wide-8)/(count-1);
        gfx_rect_fill(keep_between(x,left,left+wide-3),y,bigger(keep_between(x_2,left,left+wide-1)-x,2),high,COLRGB(110,20,20));
    }
    for (n=0;n<count;n++) { values[n]=nation.past_tension[n]; }
    line[0]=YELLOW;
    small_graph(left,y,wide,high,values,1,count,line,1800,"",0);
}

#endif
