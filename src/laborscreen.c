#ifndef LABORSCREEN
#define LABORSCREEN

#include "nationscreen.c"

/*
The Workers screens. The Town menu has a Workers button, and so do the tabs.
- Crew: how many hands the farms need, who's doing the work, what you pay, morale, and why hands came to town or left.
- Family: your kids, how old they are, what they're like and what they do.
- Wages: the going wage and what you pay over the years, and how many hands worked your farms.
Pay Less and Pay More change what you pay. Your wife opens the page about her.
*/

#define WORKERSVIEWS 3
#define WORKERSCREW 1
#define WORKERSFAMILY 2
#define WORKERSWAGES 3
#define WORKERSPAYLESS 4
#define WORKERSPAYMORE 5
#define WORKERSKIDS 6
#define WORKERSSCHOOL 7
#define WORKERSOPTIONS 8
#define CREWLINES 30

const char* workers_labels[WORKERSOPTIONS]={ "Back","Crew","Family","Wages","Pay Less","Pay More","Your wife","School & work" };

const char* kid_where[KIDPLACES]={
    "At the mill","Down the road","Out west","In California","In the army","At sea","On the railroad",
    "Teaching school","Pie shop","With the circus","Back east","On a riverboat","At the car factory","At a tavern"
};

/* "2.5" for 25 tenths of a hand */
void text_add_hands(char* text,int tenths) {
    text_add_tenths(text,tenths);text_add(text," ");text_add(text,tr((tenths==10)?"worker":"workers"));
}

/* dollars and cents at town prices from hundredths at 1800 prices */
void text_add_wage(char* text,int hundredths) {
    int cents=town_dollars(hundredths);
    text_add(text,"$");text_add_int(text,cents/100);text_add(text,".");
    if (cents%100<10) { text_add(text,"0"); }
    text_add_int(text,cents%100);
}

const char* mood_word() {
    if (labor.morale>=75) { return "Happy"; }
    if (labor.morale>=50) { return "Fine"; }
    if (labor.morale>=35) { return "Grumbling"; }
    return "Fed up";
}

unsigned int mood_color() {
    if (labor.morale>=75) { return GREEN; }
    if (labor.morale>=50) { return WHITE; }
    if (labor.morale>=35) { return YELLOW; }
    return RED;
}

/* one line of the Crew screen, the same in the terminal and the window. Returns 0 past the last line */
int crew_line(struct game* game,int line,char* text,unsigned int* color) {
    int farms=count_farms(game->farms),jobs=hands_a_farm(&game->items),year=game->year+(ui_step!=0);
    int short_by=crew_shortage(farms,jobs,year),row=0,n;
    text[0]='\0';*color=WHITE;
    if (line==row++) {
        text_add_int(text,farms*jobs);text_add(text," jobs in all, ");text_add_int(text,jobs);text_add(text," per farm. You cover ");text_add_tenths(text,owner_work(year));
        return 1;
    }
    if (line==row++) {
        text_add(text,"The reaper and tractor each save one job per farm.");
        *color=GRAY;
        return 1;
    }
    if (line==row++) {
        text_add(text,"Your family covers ");text_add_tenths(text,family_tenths(year));text_add(text," jobs. Hired workers cover ");
        text_add_int(text,hired_hands());text_add(text,". Payroll $");text_add_int(text,wage_bill(labor.hired));text_add(text,".");
        return 1;
    }
    if (line==row++) {
        if (short_by>0) {
            text_add_tenths(text,short_by);text_add(text," jobs have nobody doing them");
            text_add(text,crew_space()?". See Workers to plan your crew.":". Crew full. Try machinery.");*color=YELLOW;
        } else { text_add(text,"All jobs covered.");*color=GREEN; }
        return 1;
    }
    if (line==row++) {
        if (labor.quit>0) { text_add_hands(text,labor.quit);text_add(text," ");text_add(text,tr("walked off this year."));*color=RED; }
        else if (labor.drafted>0) { text_add_hands(text,labor.drafted);text_add(text," ");text_add(text,tr("away in the army."));*color=RED; }
        return 1;
    }
    if (line==row++) {
        text_add(text,tr("The going wage is"));text_add(text," ");text_add_wage(text,labor.going);text_add(text," ");
        text_add(text,tr("a worker. You pay"));text_add(text," ");text_add_wage(text,pay_rate());
        text_add(text," (");text_add_int(text,pay_steps[labor.pay]);text_add(text,"%).");
        return 1;
    }
    if (line==row++) {
        int work=forecast_work(&game->items,farms,year,0);
        text_add(text,"About ");text_add_int(text,work);text_add(text,"% of the work gets done.");
        if (crew_bonds(year)>0) { text_add(text," Good friends add ");text_add_int(text,crew_bonds(year));text_add(text,"% of it."); }
        *color=work>=100?GREEN:YELLOW;
        return 1;
    }
    if (line==row++) {
        if (!labor.hired) { text_add(text,"No workers on duty.");return 1; }
        text_add(text,tr("Morale"));text_add(text," ");text_add_int(text,labor.morale);text_add(text,": ");text_add(text,tr(mood_word()));
        *color=mood_color();
        return 1;
    }
    if (line==row++) {
        text_add(text,tr("You are"));text_add(text," ");text_add(text,tr(farmer_traits[labor.farmer].name));text_add(text,". ");
        text_add(text,tr(farmer_traits[labor.farmer].about));
        *color=CYAN;
        return 1;
    }
    if (line==row++) {
        if (labor.bunkhouse) { text_add(text,tr("The workers have a bunkhouse."));text_add(text," "); }
        if (labor.union_deal) { text_add(text,tr("They work ten-hour days."));text_add(text," "); }
        if (labor.helped>0) {
            text_add(text,tr("You helped"));text_add(text," ");text_add_int(text,labor.helped);text_add(text," ");
            text_add(text,tr("people on their way to freedom."));
        }
        return 1;
    }
    if (line==row++) { text_add(text,tr("Slavery is against the law here. Everyone who works here gets paid."));return 1; }
    if (line==row++) {
        if (nation.happened[THINGFREEDOM]&&!south_abroad()) { text_add(text,tr("Slavery is over in the country.")); }
        else if (slave_regions()>0) {
            text_add(text,tr("Slavery is legal in"));text_add(text," ");text_add_int(text,slave_regions());text_add(text," ");
            text_add(text,tr((slavery_next_door())?"states, right across the river in Kentucky and Virginia too.":"states."));
        }
        *color=GRAY;
        return 1;
    }
    if (line==row++) {
        if (slave_regions()>0&&!nation.happened[THINGFREEDOM]) {
            text_add(text,tr(nation.happened[THINGIMPORTS]?"Since Congress banned bringing in enslaved people from abroad, slavery spreads more slowly and fewer families leave the slave states.":"Planters can still bring in enslaved people from abroad, so slavery keeps spreading and more families leave the slave states."));
        }
        if (fugitive_act()) { text_add(text," ");text_add(text,tr("Under the Fugitive Slave Act, helping anyone escape can get you fined.")); }
        *color=GRAY;
        return 1;
    }
    if (line==row++) { return 1; }
    if (line==row++) { text_add(text,tr("Workers who came to town or left this year:"));return 1; }
    for (n=0;n<LABORPULLS;n++) {
        if (labor.pull[n]==0) { continue; }
        if (line==row++) {
            text_add(text,(labor.pull[n]>0)?"+":"-");text_add_tenths(text,abs_val(labor.pull[n]));text_add(text,"% ");
            text_add(text,tr(pull_names[n]));
            *color=(labor.pull[n]>0)?GREEN:RED;
            return 1;
        }
    }
    if (line==row++) {
        text_add(text,tr("More workers in town means lower wages, and more rival farms."));
        *color=GRAY;
        return 1;
    }
    return 0;
}

/* what a kid's doing, for the Family screen */
void kid_doing(const struct kid* kid,int year,char* text) {
    int work=kid_tenths(kid,year);
    text[0]='\0';
    if (kid->status==KIDWAR) { text_add(text,"Away at war");return; }
    if (kid->status==KIDCOLLEGE) { text_add(text,tr("Away at college"));return; }
    if (kid->status==KIDGONE) { text_add(text,tr(kid_where[kid->place]));text_add(text,", ");text_add_int(text,kid->left);return; }
    if (kid_age(kid,year)<14) {
        text_add(text,kid->farm_age?"Own plan":"Family");
        text_add(text,"   Farm at ");text_add_int(text,farm_age(kid));
    } else {
        text_add_tenths(text,work);text_add(text," jobs");
        if (kid->college) { text_add(text,", ");text_add(text,tr("college")); }
    }
}

const char* family_about="School & work sets the family plan. Choose a child in Workers to set a different age. Early chores start at 5. Four school years improve work later.";

void family_line(char* text) {
    text[0]='\0';
    if (house.bond) {
        text_add(text,house.married?spouse_role():"Courting");text_add(text," ");text_add(text,local_name(house.partner));text_add(text,". ");
    }
    if (house.married&&family_chance(history_year)) { text_add_int(text,family_chance(history_year));text_add(text,"% chance of a baby this year. "); }
    text_add(text,"Family plan - farm at ");text_add_int(text,labor.farm_age);text_add(text,". ");
    text_add(text,tr("Food and clothes cost $"));text_add_int(text,family_cost());text_add(text," ");text_add(text,tr("a year."));
    if (labor.baby_due) { text_add(text," ");text_add(text,tr("A baby is on the way!")); }
}

/* ─── terminal ──────────────────────────────────────────────────── */

void print_workers_crew(struct game* game) {
    char text[300];
    unsigned int color;
    int line;
    for (line=0;line<CREWLINES&&crew_line(game,line,text,&color);line++) {
        if (text[0]!='\0') { print_text(text);say("\n"); }
    }
}

void print_workers_family(struct game* game) {
    char text[300];
    int n,str_len;
    const struct kid *kid;
    family_line(text);print_text(text);say("\n");
    if (labor.kid_count==0) { say("No kids yet.\n"); }
    for (n=0;n<labor.kid_count;n++) {
        kid=&labor.kids[n];
        str_len=print_text(kid_names[kid->name]);
        while (str_len++<12) { say(" "); }
        str_len=print_int(kid_age(kid,game->year));
        while (str_len++<4) { say(" "); }
        str_len=say(kid_traits[kid->trait].name);
        while (str_len++<14) { say(" "); }
        kid_doing(kid,game->year,text);print_text(text);say("\n");
    }
}

void print_workers_wages(struct game* game) {
    char text[100];
    int year,index;
    say("Year  Going   You pay  Crew  Morale\n");
    for (year=bigger(1800,game->year-9);year<=game->year;year++) {
        index=year-1800;
        if (index<0||index>=LABORYEARS||labor.past_going[index]==0) { continue; }
        text[0]='\0';
        text_add_int(text,year);text_add(text,"  ");text_add_wage(text,labor.past_going[index]);text_add(text,"   ");
        text_add_wage(text,labor.past_paid[index]);text_add(text,"    ");text_add_tenths(text,labor.past_crew[index]);
        text_add(text,"   ");text_add_int(text,labor.past_morale[index]);
        print_text(text);say("\n");
    }
}

void print_workers_view(struct game* game,int view) {
    switch (view) {
        case WORKERSFAMILY: { print_workers_family(game);break; }
        case WORKERSWAGES: { print_workers_wages(game);break; }
        default: { print_workers_crew(game);break; }
    }
}

/* ─── GUI ───────────────────────────────────────────────────────── */

/* who does the farm's jobs, in one bar */
void crew_bar(struct game* game,int y) {
    const char* names[4]={ "You","Kids","Hired","Nobody" };
    const unsigned int colors[4]={ GOLD,MAGENTA,GREEN,COLRGB(90,30,30) };
    int year=game->year+(ui_step!=0),need=bigger(hands_a_farm(&game->items)*count_farms(game->farms)*10,1),part[4],n,x=TABLEX,wide,left=need;
    char t[60];
    part[0]=owner_work(year);part[1]=family_tenths(year);part[2]=crew_tenths(year);
    for (n=0;n<3;n++) { part[n]=smaller(part[n],left);left-=part[n]; }
    part[3]=left;
    left=100;
    gfx_draw_raw(TABLEX,y,"Who does the work",GOLD);y+=16;
    for (n=0;n<4;n++) { wide=part[n]*470/need;gfx_rect_fill(x,y,wide,20,colors[n]);x+=wide; }
    gfx_rect(TABLEX,y,470,20,WHITE);y+=28;
    for (n=0,x=TABLEX;n<4;n++) {
        copy_string(t,names[n]);text_add(t," ");text_add_int(t,n==3?left:part[n]*100/need);text_add(t,"%");left-=part[n]*100/need;
        gfx_rect_fill(x,y,8,8,colors[n]);x=gfx_draw_raw(x+12,y,t,WHITE)+18;
    }
}

/* a regular kid on a plan, to see what one does */
void plan_kid(struct kid* kid,int plan) {
    mem_set(kid,0,sizeof(*kid));
    kid->status=KIDHOME;kid->trait=TRAITCLEVER;kid->farm_age=plan;kid->person.mood=60;
    kid->person.hidden[0]=7<<HIDTHUMB;
    kid->person.gene[0]=(1<<GENEMUSCLE)|(1<<GENEWITS)|(1<<GENEHARDY)|(1<<GENELONG);
}

#define PLANFIRST 5
#define PLANLAST 18
#define PLANS 5
/* what a kid does at every age on your plan, and what every plan comes to. Returns the y under it */
int gui_school_plans(int y) {
    const int plans[PLANS]={ 14,12,10,8,5 };
    const char* names[PLANS]={ "School through 13","Farm from 12","Farm from 10","Farm from 8","Farm from 5" };
    struct kid kid;
    int n,age,work,x,high=88,bar,school,sum,now=labor.farm_age;
    char t[60];
    gfx_draw_raw(TABLEX,y,"What one kid gets done, by age",GOLD);
    x=legend_item(TABLEX+256,y,CYAN,"In school");legend_item(x,y,GREEN,"On the farm");
    y+=16;
    gfx_rect(TABLEX+36,y,434,high,WHITE);
    for (n=0;n<=2;n++) {
        t[0]='\0';text_add_tenths(t,n*5);gfx_draw_raw(TABLEX+4,y+high-8-n*(high-10)/2,t,WHITE);
        for (x=TABLEX+38;x<TABLEX+468;x+=4) { gfx_put_pixel(x,y+high-2-n*(high-10)/2,BLUE); }
    }
    plan_kid(&kid,now);
    for (age=PLANFIRST;age<=PLANLAST;age++) {
        kid.born=kid.person.born=history_year-age;
        work=kid_tenths(&kid,history_year);bar=work*(high-10)/10;
        x=TABLEX+42+(age-PLANFIRST)*30;
        gfx_rect_fill(x,y+high-1-bar,22,bar,kid_in_school(&kid,history_year)?CYAN:GREEN);
        int_to_str(age,t);gfx_draw_raw(x+(age<10?7:3),y+high+5,t,WHITE);
    }
    y+=high+24;
    gfx_draw_raw(TABLEX,y,"Plan",GRAY);gfx_draw_raw(TABLEX+152,y,"School",GRAY);gfx_draw_raw(TABLEX+224,y,"Jobs, 5 to 15",GRAY);gfx_draw_raw(TABLEX+344,y,"Once they're 13",GRAY);
    y+=15;
    for (n=0;n<PLANS;n++) {
        plan_kid(&kid,plans[n]);school=0;sum=0;
        for (age=PLANFIRST;age<16;age++) {
            kid.born=kid.person.born=history_year-age;
            school+=kid_in_school(&kid,history_year);sum+=kid_tenths(&kid,history_year);
        }
        if (plans[n]==now) { gfx_rect_fill(TABLEX-3,y-3,476,14,COLRGB(20,70,30)); }
        gfx_draw_raw(TABLEX,y,names[n],plans[n]==now?GREEN:WHITE);
        t[0]='\0';text_add_int(t,school);text_add(t," years");gfx_draw_raw(TABLEX+152,y,t,WHITE);
        t[0]='\0';text_add_tenths(t,sum);gfx_draw_raw(TABLEX+224,y,t,WHITE);
        t[0]='\0';school=(school>=4)+(school>=8);
        if (school) { text_add(t,"+");text_add_int(t,school);text_add(t,"% harvest"); } else { text_add(t,"-"); }
        gfx_draw_raw(TABLEX+344,y,t,school?GREEN:GRAY);
        y+=15;
    }
    t[0]='\0';text_add(t,"Food and clothes for one kid cost about $");text_add_int(t,bigger(town_dollars(labor.farmer==FARMERTHRIFTY?KIDCOST*3/4:KIDCOST)/100,1));text_add(t," a year.");
    gfx_draw_raw(TABLEX,y+5,t,GRAY);
    return y+20;
}

void gui_workers_crew(struct game* game) {
    char text[300];
    unsigned int color;
    int line,y=GRAPHTOP-15;
    gfx_draw_string(TABLEX,y,"Your crew",WHITE);
    y+=18;
    for (line=0;line<CREWLINES&&crew_line(game,line,text,&color);line++) {
        if (text[0]=='\0') { y+=6;continue; }
        y=gfx_draw_wrapped(TABLEX,y,59,text,color)+2;
        if (y>SCREENH-60) { break; }
    }
    if (y<UIHINTY-84) { crew_bar(game,y+12); }
}

void gui_workers_family(struct game* game) {
    char text[300];
    int n,y=GRAPHTOP-15;
    const struct kid *kid;
    gfx_draw_string(TABLEX,y,"Your family",WHITE);
    y+=18;
    family_line(text);
    y=gfx_draw_wrapped(TABLEX,y,59,text,WHITE)+8;
    if (labor.kid_count==0) { gfx_draw_string(TABLEX,y,"No kids yet.",GRAY);y+=TABLEROW; }
    for (n=0;n<labor.kid_count;n++) {
        kid=&labor.kids[n];
        gfx_draw_raw(TABLEX,y,kid_names[kid->name],(kid->status==KIDHOME)?WHITE:GRAY);
        text[0]='\0';text_add_int(text,kid_age(kid,game->year));
        gfx_draw_raw(TABLEX+96,y,text,WHITE);
        gui_cut(TABLEX+128,y,kid_traits[kid->trait].name,13,CYAN);
        kid_doing(kid,game->year,text);
        gui_cut(TABLEX+240,y,text,31,(kid->status==KIDHOME)?GREEN:GRAY);
        y+=TABLEROW+2;
    }
    y+=8;
    for (n=0;n<labor.kid_count;n++) {
        kid=&labor.kids[n];
        if (kid->status!=KIDHOME) { continue; }
        text[0]='\0';text_add(text,kid_names[kid->name]);text_add(text,": ");text_add(text,tr(kid_traits[kid->trait].about));
        y=gfx_draw_wrapped(TABLEX,y,59,text,GRAY)+2;
        if (y>SCREENH-140) { break; }
    }
    y=gfx_draw_wrapped(TABLEX,y+4,59,family_about,GRAY)+12;
    if (y<UIHINTY-236) { gui_school_plans(y); }
}

/* a line on the wages graph. Old saves have no workers before they were loaded, so it starts at the first year there's a record */
void workers_series(const int* values,int count,int first,int top,unsigned int color) {
    int i,x,y,last_x=0,last_y=0;
    for (i=first;i<count;i++) {
        x=graph_x(i,count);
        y=graph_y(keep_between(values[i],0,top),0,bigger(top,1));
        if (i>first) { gfx_line(last_x,last_y,x,y,color); }
        if (count-first<=40||i==count-1) { gfx_rect_fill(x-1,y-1,3,3,color); }
        last_x=x;last_y=y;
    }
}

void gui_workers_wages(struct game* game) {
    int count=nation_points(game->year),i,highest=300,low,high,tick,top=10,x,y,first=0;
    while (first<count&&labor.past_going[first]==0) { first++; }
    for (i=first;i<count;i++) {
        highest=bigger(highest,bigger(labor.past_going[i],labor.past_paid[i]));
        top=bigger(top,labor.past_crew[i]);
    }
    nice_range(0,highest,&low,&high,&tick);
    gui_graph_frame(low,high,tick,"Wages and your crew","",1800,count);
    top=right_axis(bigger((high-low)/bigger(tick,1),1),top,WHITE,1);
    workers_series(labor.past_going,count,first,high,YELLOW);
    workers_series(labor.past_paid,count,first,high,GREEN);
    workers_series(labor.past_crew,count,first,top,WHITE);
    workers_series(labor.past_family,count,first,top,MAGENTA);
    y=GRAPHTOP+GRAPHH+20;
    x=GRAPHLEFT;
    legend_wrap(&x,&y,YELLOW,"Going wage");
    legend_wrap(&x,&y,GREEN,"What you pay");
    legend_wrap(&x,&y,WHITE,"Workers on duty");
    legend_wrap(&x,&y,MAGENTA,"Your family");
    y+=14;
    gui_bank_note(y,"Wages go by the cents a year on the left, with price changes taken out. Workers go by the numbers on the right.",GRAY);
}

void gui_workers_view(struct game* game,int view) {
    switch (view) {
        case WORKERSFAMILY: { gui_workers_family(game);break; }
        case WORKERSWAGES: { gui_workers_wages(game);break; }
        default: { gui_workers_crew(game);break; }
    }
}

/* the crew in a few numbers, under the buttons */
void gui_workers_numbers(struct game* game,int y) {
    char text[100];
    int year=game->year+(ui_step!=0),jobs=hands_a_farm(&game->items)*count_farms(game->farms);
    int covered=owner_work(year)+family_tenths(year)+crew_tenths(year);
    text[0]='\0';text_add(text,"Jobs ");text_add_tenths(text,smaller(covered,jobs*10));
    text_add(text,"/");text_add_int(text,jobs);
    gfx_draw_raw(UILEFT,y,text,covered>=jobs*10?WHITE:YELLOW);y+=14;
    text[0]='\0';text_add(text,tr("Pay"));text_add(text," ");text_add_int(text,pay_steps[labor.pay]);text_add(text,"% ");
    text_add(text,tr("of going"));
    gfx_draw_raw(UILEFT,y,text,WHITE);y+=14;
    text[0]='\0';text_add(text,tr("Morale"));text_add(text," ");text_add_int(text,labor.morale);
    gfx_draw_raw(UILEFT,y,labor.hired?text:"No paid workers on duty",labor.hired?mood_color():WHITE);y+=14;
    if (house.married) { text[0]='\0';text_add(text,"Baby chance ");text_add_int(text,family_chance(year));text_add(text,"%");gfx_draw_raw(UILEFT,y,text,WHITE);y+=14; }
    text[0]='\0';text_add(text,"Family plan - farm at ");text_add_int(text,labor.farm_age);
    gfx_draw_raw(UILEFT,y,text,WHITE);
}

void gui_workers(struct game* game,int view) {
    int n;
    if (!gfx_ready()) { return; }
    ui_screen("Pay & school",GREEN);
    for (n=0;n<WORKERSOPTIONS;n++) { ui_button(UITOP,n,workers_labels[n],NULL,view==n); }
    gui_workers_view(game,view);
    gui_workers_numbers(game,UITOP+WORKERSOPTIONS*UIROW+8);
    ui_hint("School & work sets the family plan. Open Workers at the Farmhouse to set one child's plan.");
}

/* what pressing one of the change buttons did, in the terminal */
void say_workers_change(int pick) {
    char text[100];
    text[0]='\0';
    if (pick==WORKERSPAYLESS||pick==WORKERSPAYMORE) {
        text_add(text,tr("You'll pay"));text_add(text," ");text_add_int(text,pay_steps[labor.pay]);text_add(text,"% ");
        text_add(text,tr("of the going wage."));
    }
    print_text(text);say("\n");
    history_add(GREEN,text);
}

/* Both menus use the same choices. Preview each plan with the current
   machinery and crew, then restore the existing setting before waiting. */
int choose_school_plan(struct game* g,struct kid* kid,int* ans,char* result) {
    const int ages[]={ 14,12,10,8,5,0 };
    const char* options[]={ "Back","School through 13","Farm from age 12","Farm from age 10","Farm from age 8","No school, farm from 5","Use family plan" };
    const char* notes[7]={ "Keep the current plan." };
    char detail[6][110],text[600];
    int n,pick,year=g->year+1,farms=count_farms(g->farms),count=kid?6:5;
    int *setting=kid?&kid->farm_age:&labor.farm_age,old=*setting;
    text[0]='\0';
    if (kid) {
        text_add(text,kid_names[kid->name]);text_add(text,"   Age next year ");text_add_int(text,kid_age(kid,year));
        text_add(text,"   School years completed ");text_add_int(text,kid->school);
        text_add(text,"\nThis choice only affects ");text_add(text,kid_names[kid->name]);text_add(text,". It doesn't use your visit.");
    } else {
        text_add(text,"Family plan for children at home and future children. Individual plans in Workers take priority.");
    }
    text_add(text,"\n\nSchool starts at 6. Pupils can help part-time from 8. On the farm, ages 5 to 7 do light chores.");
    text_add(text,"\nSwitch back to school any time before 14. Four school years improve work from age 13. Eight years add another point.");
    text_add(text,"\n\nNext harvest with each plan");
    for (n=0;n<count;n++) {
        char *t=detail[n];
        *setting=ages[n];t[0]='\0';
        if (kid) {
            text_add(t,kid_in_school(kid,year)?"School  ":!kid_tenths(kid,year)?"At home ":kid_age(kid,year)<8?"Chores  ":"Farm    ");
            text_add_tenths(t,kid_tenths(kid,year));text_add(t," jobs");
        } else {
            text_add(t,"Your family covers ");text_add_tenths(t,family_tenths(year));text_add(t," jobs");
        }
        text_add(t,"    Work ");text_add_int(t,forecast_work(&g->items,farms,year,0));text_add(t,"%");
        if (!ages[n]) { text_add(t,"   Farm at ");text_add_int(t,labor.farm_age); }
        if (*setting==old) { text_add(t,"   Current"); }
        notes[n+1]=t;
    }
    *setting=old;
    pick=menu_screen("School & work",text,options,notes,count+1,ans);
    if (pick==1||ages[pick-2]==old) { return 0; }
    *setting=ages[pick-2];
    result[0]='\0';text_add(result,kid?kid_names[kid->name]:"Family plan");text_add(result,"   ");
    text_add(result,options[pick-1]);text_add(result,"   Work ");
    text_add_int(result,forecast_work(&g->items,farms,year,0));text_add(result,"% next harvest.");
    return 1;
}

/* the Workers screen, from the Town menu. You stay until you pick Back */
void household_detail(struct game* g,int* ans);
void workers_menu(struct game* game,int* ans) {
    char prompt[300],result[100];
    int view=WORKERSCREW,pick;

    say("\n=== ");say("Pay & school");say(" ===\n");
    print_workers_view(game,view);
    options_prompt(prompt,workers_labels,WORKERSOPTIONS);
    gui_workers(game,view);
    say(prompt);
    *ans=0;
    while (*ans!=1) {
        ui_wait(ans);
        if (*ans==1) { break; }
        if (*ans<1||*ans>WORKERSOPTIONS) {
            feedback_update("Num too large.\n");
        } else {
            pick=*ans-1;
            if (pick<=WORKERSVIEWS) { view=pick; }
            if (pick==WORKERSPAYLESS&&labor.pay>0) { labor.pay--; }
            if (pick==WORKERSPAYMORE&&labor.pay<PAYSTEPS-1) { labor.pay++; }
            if (pick==WORKERSKIDS&&!house.bond) {
                feedback_update("You aren't married. Meet someone in Town first.\n");*ans=0;continue;
            }
            if (pick==WORKERSKIDS) { free_buttons();household_detail(game,ans);view=WORKERSFAMILY; }
            if (pick==WORKERSSCHOOL) {
                free_buttons();
                if (choose_school_plan(game,NULL,ans,result)) {
                    history_add(GREEN,result);say(result);say("\n");copy_string(town_note,result);
                }
                view=WORKERSFAMILY;
            } else if (pick>WORKERSVIEWS&&pick!=WORKERSKIDS) { say_workers_change(pick); }
            print_workers_view(game,view);
            free_buttons();
            gui_basic_utils(game->money,game->year);
            gui_workers(game,view);
        }
        *ans=0;
        say(prompt);
    }
    free_buttons();
}

#endif
