#ifndef LABORMARKET
#define LABORMARKET
void legend_wrap(int* x,int* y,unsigned int color,const char* name);

/*
Where the going wage comes from. The farms around town want fewer workers the more they cost: that's demand. More people
look for farm work the more it pays: that's supply. There are two supplies, white workers and Black workers, and added
up they make the whole supply. The wage is where that crosses demand.
- Everybody does the same work and wants the same pay, so the two supplies are the same shape. The only difference is
  how many people there are. Most Black workers near here got away from slavery or came north after it ended, and
  labor.black goes up when they do.
- People who are still enslaved aren't in the supply. Nobody pays them or lets them pick. What they're forced to grow
  for nothing undersells the farms here, so the farms here can't pay as much.
- The farms' demand goes up and down with how well the farms around here are doing.
*/

#define SUPPLYPOINTS 12
const int wage_steps[SUPPLYPOINTS]={ 80,120,150,180,210,240,270,300,340,390,450,540 }; /* hundredths of a dollar */

#define GROUPBLACK 0
#define GROUPWHITE 1
#define GROUPALL 2

/* farmhands around town, in tenths of a person */
int work_seekers(struct county* county,int group) {
    int all=county->people[JOBFARMHANDS],black=part_of(all,labor.black,1000);
    return group==GROUPBLACK?black:group==GROUPWHITE?all-black:all;
}

/* how many of a group want farm work at a wage. At the usual wage it's all of them */
int labor_supply(struct county* county,int group,int wage) {
    if (group==GROUPALL) { return labor_supply(county,GROUPBLACK,wage)+labor_supply(county,GROUPWHITE,wage); }
    return part_of(work_seekers(county,group),keep_between(30+70*wage/BASEWAGE,0,170),100);
}

/* how many the farms around here want at a wage */
#define JOBSARIVAL 178 /* tenths of a farmhand every other farm in the county has work for at the usual wage */
int labor_demand(int wage) {
    int farms=(guess_market==NULL)?36:guess_market->rival_total;
    int value=labor.farm_value-smaller(10,slave_regions()*2/3);
    return part_of(part_of(farms*JOBSARIVAL,value,100),BASEWAGE*100/bigger(wage,1),100);
}

/* where the two cross */
int market_wage(struct county* county) {
    int wage=60;
    while (wage<800&&labor_demand(wage)>labor_supply(county,GROUPALL,wage)) { wage+=2; }
    return wage;
}

/* the going wage heads for where the curves cross, but takes a few years to get there */
void going_wage(struct county* county) {
    int doing=keep_between(county->wealth[JOBFARMHANDS]*100/start_wealth[CLASSPOOR],60,190);
    int came=labor.pull[PULLESCAPE]+labor.pull[PULLFREED];
    /* the pulls are tenths of a percent of everybody. In the 1910s a lot of people leave the South for the North */
    if (guess_year>=1916) { came+=10; }
    labor.black=keep_between((labor.black+came)*1000/bigger(1000+pull_total(),500),20,500);
    labor.farm_value=(labor.farm_value*2+doing)/3;
    labor.going=(labor.going*2+market_wage(county))/3;
}

/* ─── the chart ─────────────────────────────────────────────────── */

void supply_line(struct county* county,int group,int most,int top,unsigned int color,int dot) {
    int n,workers[SUPPLYPOINTS];
    for (n=0;n<SUPPLYPOINTS;n++) { workers[n]=(group<0)?labor_demand(wage_steps[n]):labor_supply(county,group,wage_steps[n]); }
    draw_points(workers,wage_steps,SUPPLYPOINTS,most,top,color,dot);
}

int gui_labor_market(struct county* county) {
    const unsigned int black_color=COLRGB(190,120,255);
    int n,x,y,wage=market_wage(county),workers=labor_supply(county,GROUPALL,wage),most,tick,top=600;
    char text[260];
    gfx_draw_string(GRAPHLEFT,GRAPHTOP-15,"Farm workers around here: supply and demand",WHITE);
    gfx_rect(GRAPHLEFT,GRAPHTOP,GRAPHW,GRAPHH,WHITE);
    tick=nice_step((workers*2/10+3)/4);most=tick*4*10;
    for (n=0;n<=4;n++) {
        x=GRAPHLEFT+n*(GRAPHW-1)/4;
        for (y=GRAPHTOP;y<GRAPHTOP+GRAPHH;y+=4) { gfx_put_pixel(x,y,BLUE); }
        int_to_str(n*tick,text);gfx_draw_raw(x-(n==4?8*(int)my_strlen(text):0),GRAPHTOP+GRAPHH+5,text,WHITE);
    }
    gfx_draw_raw(GRAPHLEFT+24,GRAPHTOP+GRAPHH+5,"workers",GRAY);
    for (n=0;n<=top;n+=100) {
        y=graph_y(n,0,top);
        for (x=GRAPHLEFT;x<GRAPHLEFT+GRAPHW;x+=4) { gfx_put_pixel(x,y,BLUE); }
        text[0]='\0';text_add_wage(text,n);gfx_draw_raw(GRAPHLEFT-8-8*(int)my_strlen(text),y-4,text,WHITE);
    }
    supply_line(county,GROUPBLACK,most,top,black_color,3);
    supply_line(county,GROUPWHITE,most,top,CYAN,3);
    supply_line(county,GROUPALL,most,top,WHITE,5);
    supply_line(county,-1,most,top,ORANGE,5);
    /* where they cross, and lines from it to both sides */
    x=curve_x(workers,most);y=graph_y(keep_between(wage,0,top),0,top);
    for (n=GRAPHLEFT+2;n<x;n+=6) { gfx_hline(n,n+2,y,YELLOW); }
    for (n=y;n<GRAPHTOP+GRAPHH-2;n+=6) { gfx_vline(x,n,n+2,YELLOW); }
    gfx_rect_fill(x-4,y-4,9,9,YELLOW);
    text[0]='\0';text_add_wage(text,wage);gfx_draw_raw(x+10,y-12,text,YELLOW);
    y=GRAPHTOP+GRAPHH+20;x=GRAPHLEFT;
    legend_wrap(&x,&y,ORANGE,"Farms want");
    legend_wrap(&x,&y,WHITE,"All workers");
    legend_wrap(&x,&y,CYAN,"White workers");
    legend_wrap(&x,&y,black_color,"Black workers");
    y+=16;
    text[0]='\0';text_add(text,"The curves cross at ");text_add_wage(text,wage);text_add(text,". The going wage is ");text_add_wage(text,labor.going);
    text_add(text," and heads there over a few years. You pay ");text_add_wage(text,pay_rate());text_add(text,".");
    y=gfx_draw_wrapped(GRAPHLEFT,y,52,text,GOLD)+4;
    text[0]='\0';text_add(text,"White workers: ");text_add_int(text,labor_supply(county,GROUPWHITE,wage)/10);
    text_add(text,"   Black workers: ");text_add_int(text,labor_supply(county,GROUPBLACK,wage)/10);
    y=gfx_draw_wrapped(GRAPHLEFT,y,52,text,WHITE)+4;
    if (slave_regions()>0) {
        return gfx_draw_wrapped(GRAPHLEFT,y,52,"Slavery is still legal down south. People there are forced to work for nothing, which undersells farms here and holds wages down. Anyone who gets away and works here is paid like everybody else.",GRAY);
    }
    return gfx_draw_wrapped(GRAPHLEFT,y,52,"More people looking for work push the wage down. Good crop prices push it up, since farms want more workers.",GRAY);
}

#endif
