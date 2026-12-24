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

int parts_little=0,parts_lumped=0; /* parts this small go together when the line gets too long */
void add_part(char* text,const char* name,int value) {
    if (value==0) { return; }
    if (abs_val(value)<=parts_little) { parts_lumped+=value;return; }
    text_add(text,"  ");text_add(text,name);text_add(text," ");text_add_signed(text,value);
}

/* "Jobs covered 50%  Trips -8%  Bonds +2%  = Next harvest 44% of a full one" */
void harvest_line(struct game* g,char* text) {
    int farms=count_farms(g->farms),year=g->year+(ui_step!=0),needed=hands_a_farm(&g->items)*10*(ui_step==0?bigger(1,farms_planted(g->farms)):smaller(farms,farms_you_can_plant(&g->items,year)));
    int covered=crew_made(needed,year,0),sum=covered,part,total;
    text[0]='\0';
    text_add(text,"Crew ");text_add_int(text,covered);text_add(text,"%");
    part=ui_step==0?labor.bonus:planned_work_bonus()-house.helper*6-law_harvest()-neighbor_help()-tool_help()-wild_harvest()+wild_chores()-mind_harvest()-water_harvest();sum+=part;add_part(text,ui_step==0?"This year":"Days you were away",part);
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
    if (parts_lumped) { text_add(text,"  Little things ");text_add_signed(text,parts_lumped); }
    if (total>sum) { text_add(text,"  (never under 20%)"); }
    if (total<sum) { text_add(text,"  (125% at most)"); }
    text_add(text,"  =  ");text_add_int(text,total);text_add(text,"%");
}

#define PARTSWIDE 74
void harvest_parts(struct game* g,char* text) {
    for (parts_little=0;parts_little<9;parts_little++) {
        parts_lumped=0;harvest_line(g,text);
        if (my_strlen(text)<=PARTSWIDE) { break; }
    }
    parts_little=0;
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
    if (life.roomers&&count<SLICES-1) { tenths[count]=parent_tenths(year);copy_string(names[count++],life.roomers==3?"Parents":life.roomers==1?"Father":"Mother"); }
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
What it costs to grow one farm's worth of harvest, by how much you grow. All of it comes from the same curve the harvest
does (crew_curve_made), what you pay and what the farms cost. The first workers make each other faster, so the next bit
gets cheaper. After that everybody gets in the way, and it gets expensive in a hurry. It pays to hire until the red line
is over the price. Your family's work counts as if you paid for it.
*/
#define COSTSTEPS 90
#define COSTFROM 90      /* where the curves start, out of 1000 of the work there is */
#define COSTMC 0
#define COSTATC 1
#define COSTAVC 2
#define COSTAFC 3
int cost_at(int curve,int work,int wages,int fixed) {
    int made=bigger(crew_curve_made(work),1),avc,afc;
    if (curve==COSTMC) { return wages*10/bigger(crew_curve_next(work)/10,1)*10; }
    avc=wages/made*work+wages%made*work/made;
    afc=fixed/made*1000+fixed%made*1000/made;
    return curve==COSTAVC?avc:curve==COSTAFC?afc:avc+afc;
}
void crew_curve(struct game* g,int top) {
    const char* names[4]={ "MC","ATC","AVC","AFC" };
    const unsigned int colors[4]={ RED,COLRGB(90,150,255),GREEN,ORANGE };
    int farms=count_farms(g->farms),year=g->year+(ui_step!=0),needed=hands_a_farm(&g->items)*10*farms;
    int base=full_harvest_sales(g),have=labor.hired/10,n,i,k,best=0,most=-1000000,kept=0,now=0,price,wages,fixed,work,high,x,y,last_x,last_y,low;
    int name_y=1000,x_0=CHARTX+30,w=CHARTW-60,h=112,y_0=top+36;
    char text[90];
    /* the best number of workers, one at a time, the way the harvest works it out */
    n=keep_between(needed/10+2,4,CREWCAP+CREWMORE);
    for (i=0;i<=n;i++) {
        k=smaller(farms,farms_with_crew(&g->items,year,i*10-labor.hired));
        kept=base*k/farms*forecast_work(&g->items,farms,year,i*10-labor.hired)/100-wage_bill(i*10);
        if (kept>most) { most=kept;best=i; }
        if (i==have) { now=kept; }
    }
    /* cents for one farm's harvest */
    price=base*100/farms;wages=town_dollars(hands_a_farm(&g->items)*pay_rate());
    fixed=bigger(farm_overhead(g->effects,farms)+town_dollars(farms*HANDSAFARM*BASEWAGE)/100,0)*100/farms;
    low=cost_at(COSTATC,COSTFROM,wages,fixed);
    for (i=COSTFROM;i<1250;i+=10) { low=smaller(low,cost_at(COSTATC,i,wages,fixed)); }
    high=bigger(bigger(low*5/2,price*5/4),100);
#define COSTX(v) (x_0+w*crew_curve_made(v)/1160)
#define COSTY(v) (y_0+h-h*((v)/10)/bigger(high/10,1))
    gfx_draw_raw(CHARTX,top,"What the next bit costs to grow",GOLD);
    for (i=1;i<4;i++) { gfx_hline(x_0,x_0+w,y_0+h*i/4,NAVY); }
    gfx_vline(x_0,y_0,y_0+h,WHITE);gfx_hline(x_0,x_0+w,y_0+h,WHITE);
    /* what a farm's harvest sells for */
    y=COSTY(price);
    if (price>0) { gfx_hline(x_0,x_0+w,y,YELLOW);gfx_draw_raw(x_0+w*6/10,y-10,"Price",YELLOW); }
    for (k=3;k>=0;k--) {
        last_x=-1;last_y=0;
        for (i=0;i<=COSTSTEPS;i++) {
            work=COSTFROM+(CREWMOST-20-COSTFROM)*i/COSTSTEPS;
            low=cost_at(k,work,wages,fixed);
            if (low>high) { if (last_x>=0) { gfx_line(last_x,last_y,smaller(last_x+2,x_0+w),y_0,colors[k]);break; } continue; }
            x=COSTX(work);y=COSTY(low);
            if (last_x>=0&&(k!=COSTAFC||i%4<2)) { gfx_line(last_x,last_y,x,y,colors[k]); }
            last_x=x;last_y=y;
        }
        /* names that would land on each other move up */
        if (last_x>=0&&k!=COSTMC) { if (last_y-3>name_y-9) { last_y=name_y-6; } name_y=keep_between(last_y-3,y_0,y_0+h-8); }
        if (last_x>=0) { gfx_draw_raw(k==COSTMC?smaller(last_x-22,x_0+w-20):x_0+w+4,k==COSTMC?y_0+2:keep_between(last_y-3,y_0,y_0+h-8),names[k],colors[k]); }
    }
    /* where the red line crosses the bottoms of the other two */
    for (k=COSTATC;k<=COSTAVC;k++) {
        for (work=COSTFROM,i=COSTFROM;i<CREWMOST-20;i+=5) { if (cost_at(k,i,wages,fixed)<cost_at(k,work,wages,fixed)) { work=i; } }
        gfx_rect_fill(COSTX(work)-2,COSTY(cost_at(k,work,wages,fixed))-2,5,5,WHITE);
    }
    /* you're here */
    x=COSTX(work_there_is(year,0)*1000/bigger(needed,1));
    for (i=y_0;i<y_0+h;i+=6) { gfx_vline(x,i,i+2,WHITE); }
    gfx_draw_raw(keep_between(x-12,x_0+2,x_0+w-24),y_0-10,"You",WHITE);
    for (i=0;i<=100;i+=50) { text[0]='\0';text_add_int(text,i);text_add(text,"%");gfx_draw_raw(x_0+w*i*10/1160-(i?12:4),y_0+h+5,text,GRAY); }
    text[0]='\0';text_add(text,"$");text_add_int(text,high/100);gfx_draw_raw(CHARTX-6,y_0,text,GRAY);
    if (price>0) { text[0]='\0';text_add(text,"$");text_add_int(text,price/100);y=COSTY(price)-3;gfx_draw_raw(CHARTX-6,y<y_0+10?y_0+10:y,text,YELLOW); }
    gfx_draw_raw(CHARTX,top+12,"Cost of one farm's harvest",GRAY);
    text[0]='\0';text_add(text,"You have ");text_add_int(text,have);text_add(text,". Best is ");text_add_int(text,best);
    if (best!=have&&have<=n&&most>now) { text_add(text,": ");text_add_money(text,most-now);text_add(text," a year"); }
    gfx_draw_raw(CHARTX,y_0+h+19,text,best==have?GREEN:YELLOW);
    add_tip(CHARTX,top,CHARTW,h+60,"What the next bit costs to grow",
        "Left to right is how much you grow. MC is what a little more costs, ATC everything, AVC the workers and AFC the land, for each farm's harvest. Hiring pays until MC is over the price.");
#undef COSTX
#undef COSTY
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
