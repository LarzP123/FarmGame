#ifndef CREWSCREEN
#define CREWSCREEN

/*
The Workers screen's charts: how many of the farm's jobs are covered, who covers them, and how many workers are worth paying.
A job is an equal share of a full harvest, so on a farm with 4 jobs each one is worth 25%.
*/

#define CHARTX 480
#define CHARTW 290
#define SLICES 15
#define CREWMORE 3   /* the crew curve goes this many workers past a full crew */

const unsigned int slice_colors[SLICES-1]={
    GOLD,CYAN,GREEN,ORANGE,MAGENTA,COLRGB(120,170,255),YELLOW,OLIVE,RED,WHITE,BROWN,COLRGB(150,255,190),COLRGB(255,170,200)
};

/* what your farms would sell for with everything done and the best crop on each */
int full_harvest_sales(struct game* g) {
    struct farm *f;
    struct crop *c;
    int base=0,n;
    for (f=g->farms;f!=NULL;f=f->next_farm) {
        n=best_crop(&g->items,g->effects,count_farms(g->farms),g->farms,f,g->crops);
        if (n<0) { continue; }
        c=crop_at(g->crops,n);
        if (c!=NULL) { base+=c->price*soil_percent(f,c)/100; }
    }
    return base;
}

/* next harvest if you spent the rest of this season on something: 1 is the tavern and 4 is a day away */
int harvest_after(struct game* g,int evening) {
    int old=house.evening,work;
    house.evening=evening;
    work=forecast_work(&g->items,count_farms(g->farms),g->year+1,0);
    house.evening=old;
    return work;
}

void text_add_signed(char* text,int value) {
    text_add(text,value>0?"+":"");text_add_int(text,value);text_add(text,"%");
}

void add_part(char* text,const char* name,int value) {
    if (value==0) { return; }
    text_add(text,"  ");text_add(text,name);text_add(text," ");text_add_signed(text,value);
}

/* "Jobs covered 50%  Trips -8%  Bonds +2%  = Next harvest 44% of a full one" */
void harvest_parts(struct game* g,char* text) {
    int farms=count_farms(g->farms),year=g->year+(ui_step!=0),needed=hands_a_farm(&g->items)*10*farms;
    int covered=planned_coverage(needed,year,0),sum=covered,part,total;
    text[0]='\0';
    text_add(text,"Jobs ");text_add_int(text,covered);text_add(text,"%");
    part=ui_step==0?labor.bonus:planned_work_bonus()-house.helper*6-law_harvest()-neighbor_help()-tool_help()-wild_harvest()+wild_chores()-mind_harvest()-water_harvest();sum+=part;add_part(text,ui_step==0?"This year":"Trips",part);
    if (ui_step!=0) {
        part=house.helper*6;sum+=part;add_part(text,"Seasonal help",part);
        part=law_harvest();sum+=part;add_part(text,"Town laws",part);
        part=neighbor_help();sum+=part;add_part(text,"Neighbors",part);
        part=tool_help();sum+=part;add_part(text,"Named tools",part);
        part=wild_harvest()-wild_chores();sum+=part;add_part(text,"Wild animals",part);
        part=mind_harvest();sum+=part;add_part(text,"You, inside",part);
        part=water_harvest();sum+=part;add_part(text,"Well water",part);
        part=roster.visit_bonus;sum+=part;add_part(text,"Crop plan",part);
    }
    part=crew_bonds(year);sum+=part;add_part(text,"Bonds",part);
    part=crew_quirks(year,0)+farmer_traits[labor.farmer].work;sum+=part;add_part(text,"Traits",part);
    part=kid_bonus(year);sum+=part;add_part(text,"Schooling",part);
    total=crew_output(covered,year,ui_step==0?labor.bonus:planned_work_bonus()+roster.visit_bonus,labor.hired);
    if (labor.hired&&labor.union_deal) { add_part(text,"Union rules",-1);sum--; }
    if (total>sum) { text_add(text,"  (never under 20%)"); }
    if (total<sum) { text_add(text,"  (125% at most)"); }
    text_add(text,"  =  ");text_add_int(text,total);text_add(text,"%");
}

/* everybody's tenths of a job, you first. The rest is what nobody does. Returns how many there are */
int work_slices(struct game* g,int* tenths,char names[SLICES][24]) {
    int year=g->year+(ui_step!=0),row,count=1;
    struct crew_member m;
    tenths[0]=owner_work(year);copy_string(names[0],"You");
    for (row=0;crew_at(row,g->year,&m)&&count<SLICES-1;row++) {
        tenths[count]=m.away?0:(m.kid?kid_tenths(m.kid,year):hand_tenths(m.hand,year));
        copy_string(names[count],m.name);
        count++;
    }
    return count;
}

/* one box for every job there is. Empty boxes are jobs nobody does */
void capacity_bar(int x,int y,int w,int h,const int* tenths,int count,int needed) {
    int n,at=0,from,to,jobs=needed/10;
    gfx_rect_fill(x,y,w,h,BLACK);
    for (n=0;n<count;n++) {
        from=smaller(at,needed);at+=tenths[n];to=smaller(at,needed);
        if (to>from) { gfx_rect_fill(x+w*from/needed,y,w*to/needed-w*from/needed,h,slice_colors[n]); }
    }
    for (n=0;n<=jobs;n++) { gfx_vline(smaller(x+w*n/jobs,x+w-1),y,y+h-1,n==0||n==jobs?WHITE:GRAY); }
    gfx_hline(x,x+w-1,y,WHITE);gfx_hline(x,x+w-1,y+h-1,WHITE);
}

/* who does the work. The black part is what nobody does */
void work_pie(int y,const int* tenths,char names[SLICES][24],int count,int needed) {
    int values[SLICES],n,total=0,row=0,room;
    unsigned int colors[SLICES];
    char text[60];
    gfx_draw_raw(CHARTX,y,"Who does the work",GOLD);
    for (n=0;n<count;n++) { values[n]=tenths[n];colors[n]=slice_colors[n];total+=tenths[n]; }
    values[count]=bigger(needed-total,0);colors[count]=BLACK;
    gfx_pie(CHARTX+56,y+76,54,values,count+1,colors);
    room=(count>9)?10:13;
    for (n=0;n<=count;n++) {
        if (values[n]<=0) { continue; }
        gfx_rect_fill(CHARTX+122,y+16+row*room,8,8,colors[n]);gfx_rect(CHARTX+122,y+16+row*room,8,8,WHITE);
        text[0]='\0';text_add_tenths(text,values[n]);text_add(text," ");text_add(text,n==count?"nobody":names[n]);
        gfx_draw_raw(CHARTX+136,y+16+row*room,text,n==count?ORANGE:WHITE);
        row++;
    }
    if (total>needed) { gfx_draw_raw(CHARTX+122,y+16+row*room,"No jobs left over",GRAY); }
}

/*
Too few workers and jobs go undone. Too many and you pay people with nothing to do. Every point is what the harvest sells
for with that many workers, less what they get paid.
*/
void crew_curve(struct game* g,int top) {
    int farms=count_farms(g->farms),year=g->year+(ui_step!=0),needed=hands_a_farm(&g->items)*10*farms;
    int base=full_harvest_sales(g),have=labor.hired/10,full,n,i,most=1,low=0,best=0;
    int sales[CREWCAP+CREWMORE+1],pay[CREWCAP+CREWMORE+1],kept[CREWCAP+CREWMORE+1];
    int x_0=CHARTX+34,w=CHARTW-40,h=112,x,last_x=0,y_0=top+30,zero;
    char text[80];
    full=bigger(needed-owner_work(year)-family_tenths(year)+9,0)/10;
    n=keep_between(bigger(full,have)+CREWMORE,4,CREWCAP+CREWMORE);
    for (i=0;i<=n;i++) {
        sales[i]=base*forecast_work(&g->items,farms,year,i*10-labor.hired)/100;
        pay[i]=wage_bill(i*10);kept[i]=sales[i]-pay[i];
        most=bigger(most,bigger(sales[i],pay[i]));low=smaller(low,kept[i]);
        if (kept[i]>kept[best]) { best=i; }
    }
    gfx_draw_raw(CHARTX,top,"How many workers pay off?",GOLD);
    /* green is right, red is too many and blue isn't enough */
    x=x_0+w*best/n;
    gfx_rect_fill(x_0,y_0,x-x_0,h,COLRGB(18,24,60));
    gfx_rect_fill(x,y_0,x_0+w-x,h,COLRGB(60,18,18));
    if (best>1) { gfx_draw_raw(x_0+4,y_0+3,x-x_0>=90?"Not enough":"Few",GRAY); }
    gfx_draw_raw(x_0+w-68,y_0+h-11,"Too many",GRAY);
    zero=y_0+h-h*(0-low)/bigger(most-low,1);
    gfx_hline(x_0,x_0+w,smaller(zero,y_0+h),GRAY);
    gfx_vline(x,y_0,y_0+h,GREEN);
    if (have<=n) { gfx_vline(x_0+w*have/n+1,y_0,y_0+h,WHITE); }
    for (i=0;i<=n;i++) {
        x=x_0+w*i/n;
#define CREWY(v) (y_0+h-h*((v)-low)/bigger(most-low,1))
        if (i>0) {
            gfx_line(last_x,CREWY(sales[i-1]),x,CREWY(sales[i]),CYAN);
            gfx_line(last_x,CREWY(pay[i-1]),x,CREWY(pay[i]),ORANGE);
            gfx_line(last_x,CREWY(kept[i-1]),x,CREWY(kept[i]),GREEN);
        }
        gfx_rect_fill(x-1,CREWY(sales[i])-1,3,3,CYAN);
        gfx_rect_fill(x-1,CREWY(pay[i])-1,3,3,ORANGE);
        gfx_rect_fill(x-2,CREWY(kept[i])-2,5,5,GREEN);
#undef CREWY
        int_to_str(i,text);
        if (n<=10||i%2==0||i==best||i==have) { gfx_draw_raw(x-4,y_0+h+5,text,i==best?GREEN:i==have?WHITE:GRAY); }
        last_x=x;
    }
    text[0]='\0';text_add(text,"$");text_add_int(text,most);gfx_draw_raw(CHARTX-6,y_0,text,GRAY);
    x=gfx_draw_raw(CHARTX,top+13,"Sales",CYAN)+10;x=gfx_draw_raw(x,top+13,"Wages",ORANGE)+10;gfx_draw_raw(x,top+13,"What you keep",GREEN);
    text[0]='\0';text_add(text,"You have ");text_add_int(text,have);text_add(text,". Best is ");text_add_int(text,best);
    if (best!=have) { text_add(text,": ");text_add_money(text,kept[best]-kept[smaller(have,n)]);text_add(text," a year"); }
    gfx_draw_raw(CHARTX,y_0+h+19,text,best==have?GREEN:YELLOW);
    add_tip(CHARTX,top,CHARTW,h+60,"How many workers pay off?",
        "Each worker does one job, until there are no jobs left. Up to the green line another worker brings in more than they cost. Past it you pay people with nothing to do.");
}

/* everything on the right side of the Workers screen */
void gui_crew_charts(struct game* g) {
    int tenths[SLICES],count,needed=hands_a_farm(&g->items)*10*count_farms(g->farms);
    char names[SLICES][24];
    count=work_slices(g,tenths,names);
    work_pie(142,tenths,names,count,needed);
    crew_curve(g,296);
}

#endif
