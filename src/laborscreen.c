#ifndef LABORSCREEN
#define LABORSCREEN

#include "nationscreen.c"

/*
The Workers screens. The Town menu has a Workers button, and so do the tabs.
- Crew: how many hands the farms need, who's doing the work, what you pay, morale, and why hands came to town or left.
- Family: your kids, how old they are, what they're like and what they do.
- Wages: the going wage and what you pay over the years, and how many hands worked your farms.
Pay Less and Pay More change what you pay. More Kids? and School? switch those on and off.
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

const char* workers_labels[WORKERSOPTIONS]={ "Back","Crew","Family","Wages","Pay Less","Pay More","More Kids?","School?" };

const char* kid_where[KIDPLACES]={
    "At the mill","Down the road","Out west","In California","In the army","At sea","On the railroad",
    "Teaching school","Pie shop","With the circus","Back east","On a riverboat","At the car factory"
};

/* "2.5" for 25 tenths of a hand */
void text_add_hands(char* text,int tenths) {
    text_add_tenths(text,tenths);text_add(text," ");text_add(text,tr((tenths==10)?"hand":"hands"));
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
    int farms=count_farms(game->farms),needed=crew_needed(farms),family=family_tenths(game->year);
    int short_by=bigger(labor.wanted-labor.hired-labor.quit,0),row=0,n;
    text[0]='\0';*color=WHITE;
    if (line==row++) {
        text_add(text,tr("Every farm needs"));text_add(text," ");text_add_int(text,labor.per_farm);text_add(text," ");
        text_add(text,tr("hands, so your farms need"));text_add(text," ");text_add_hands(text,needed);text_add(text,".");
        return 1;
    }
    if (line==row++) {
        if (labor.per_farm<HANDSAFARM) { text_add(text,tr("Your machines do some of the work.")); }
        else { text_add(text,tr("A Reaper or a Steam Tractor would do a hand's work on every farm.")); }
        *color=GRAY;
        return 1;
    }
    if (line==row++) { text_add(text,tr("Your family works like"));text_add(text," ");text_add_hands(text,family);text_add(text,".");return 1; }
    if (line==row++) {
        text_add(text,tr("You hired"));text_add(text," ");text_add_hands(text,labor.hired);text_add(text,".");
        if (short_by>0) { text_add(text," ");text_add_hands(text,short_by);text_add(text," ");text_add(text,tr("more couldn't be found."));*color=YELLOW; }
        return 1;
    }
    if (line==row++) {
        if (labor.quit>0) { text_add_hands(text,labor.quit);text_add(text," ");text_add(text,tr("walked off this year."));*color=RED; }
        else if (labor.drafted>0) { text_add_hands(text,labor.drafted);text_add(text," ");text_add(text,tr("away in the army."));*color=RED; }
        return 1;
    }
    if (line==row++) {
        text_add(text,tr("The going wage is"));text_add(text," ");text_add_wage(text,labor.going);text_add(text," ");
        text_add(text,tr("a hand. You pay"));text_add(text," ");text_add_wage(text,pay_rate());
        text_add(text," (");text_add_int(text,pay_steps[labor.pay]);text_add(text,"%).");
        return 1;
    }
    if (line==row++) {
        text_add(text,tr("Your farms get"));text_add(text," ");text_add_int(text,labor.work);text_add(text,"% ");
        text_add(text,tr("of a full crew's work."));
        *color=(labor.work>=100)?GREEN:YELLOW;
        return 1;
    }
    if (line==row++) {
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
        if (labor.bunkhouse) { text_add(text,tr("The hands have a bunkhouse."));text_add(text," "); }
        if (labor.union_deal) { text_add(text,tr("They work ten-hour days."));text_add(text," "); }
        if (labor.helped>0) {
            text_add(text,tr("You helped"));text_add(text," ");text_add_int(text,labor.helped);text_add(text," ");
            text_add(text,tr("people on their way to freedom."));
        }
        return 1;
    }
    if (line==row++) { text_add(text,tr("Slavery is against the law in Ohio. Everyone who works here gets paid."));return 1; }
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
    if (line==row++) { text_add(text,tr("Hands who came to town or left this year:"));return 1; }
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
        text_add(text,tr("More hands in town means lower wages, and more rival farms."));
        *color=GRAY;
        return 1;
    }
    return 0;
}

/* what a kid's doing, for the Family screen */
void kid_doing(const struct kid* kid,int year,char* text) {
    int work=kid_tenths(kid,year);
    text[0]='\0';
    if (kid->status==KIDCOLLEGE) { text_add(text,tr("Away at college"));return; }
    if (kid->status==KIDGONE) { text_add(text,tr(kid_where[kid->place]));text_add(text,", ");text_add_int(text,kid->left);return; }
    if (work==0) { text_add(text,tr((kid_age(kid,year)<6)?"Too little to help":"Learning to help"));return; }
    text_add(text,tr("Works like"));text_add(text," ");text_add_hands(text,work);
    if (kid_in_school(kid,year)) { text_add(text,", ");text_add(text,tr("at school")); }
    if (kid->college) { text_add(text,", ");text_add(text,tr("college")); }
}

const char* family_about="Kids eat and need clothes from the day they're born. They help from 8 and work like a full hand from 16, then most grow up and leave. School takes young kids out of the fields part of the year, but the ones who go do better when they grow up.";

void family_line(char* text) {
    text[0]='\0';
    text_add(text,tr("More kids"));text_add(text,": ");text_add(text,tr(labor.more_kids?"yes":"no"));text_add(text,". ");
    text_add(text,tr("School"));text_add(text,": ");text_add(text,tr(labor.school?"yes":"no"));text_add(text,". ");
    text_add(text,tr("Food and clothes cost $"));text_add_int(text,family_cost());text_add(text," ");text_add(text,tr("a year."));
    if (labor.baby_due) { text_add(text," ");text_add(text,tr("A baby is on the way!")); }
    if (labor.school_law) { text_add(text," ");text_add(text,tr("Young kids have to go to school now.")); }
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

void gui_workers_crew(struct game* game) {
    char text[300];
    unsigned int color;
    int line,y=GRAPHTOP-15;
    gfx_draw_string(TABLEX,y,"Your crew",WHITE);
    y+=18;
    for (line=0;line<CREWLINES&&crew_line(game,line,text,&color);line++) {
        if (text[0]=='\0') { y+=6;continue; }
        y=gfx_draw_wrapped(TABLEX,y,61,text,color)+2;
        if (y>SCREENH-60) { break; }
    }
}

void gui_workers_family(struct game* game) {
    char text[300];
    int n,y=GRAPHTOP-15;
    const struct kid *kid;
    gfx_draw_string(TABLEX,y,"Your family",WHITE);
    y+=18;
    family_line(text);
    y=gfx_draw_wrapped(TABLEX,y,61,text,WHITE)+8;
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
        y=gfx_draw_wrapped(TABLEX,y,61,text,GRAY)+2;
        if (y>SCREENH-140) { break; }
    }
    gui_bank_note(y+6,family_about,GRAY);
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
    legend_wrap(&x,&y,WHITE,"Hands working");
    legend_wrap(&x,&y,MAGENTA,"Your family");
    y+=14;
    gui_bank_note(y,"Wages go by the cents a year on the left, at 1800 prices. Hands go by the numbers on the right.",GRAY);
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
    text[0]='\0';text_add(text,tr("Crew"));text_add(text," ");text_add_tenths(text,family_tenths(game->year)+labor.hired);
    text_add(text,"/");text_add_tenths(text,crew_needed(count_farms(game->farms)));
    gfx_draw_raw(UILEFT,y,text,(labor.work>=100)?WHITE:YELLOW);y+=14;
    text[0]='\0';text_add(text,tr("Pay"));text_add(text," ");text_add_int(text,pay_steps[labor.pay]);text_add(text,"% ");
    text_add(text,tr("of going"));
    gfx_draw_raw(UILEFT,y,text,WHITE);y+=14;
    text[0]='\0';text_add(text,tr("Morale"));text_add(text," ");text_add_int(text,labor.morale);
    gfx_draw_raw(UILEFT,y,text,mood_color());y+=14;
    text[0]='\0';text_add(text,tr("More kids"));text_add(text,": ");text_add(text,tr(labor.more_kids?"yes":"no"));
    gfx_draw_raw(UILEFT,y,text,WHITE);y+=14;
    text[0]='\0';text_add(text,tr("School"));text_add(text,": ");text_add(text,tr(labor.school?"yes":"no"));
    gfx_draw_raw(UILEFT,y,text,WHITE);
}

void gui_workers(struct game* game,int view) {
    int n;
    if (!gfx_present()) { return; }
    ui_screen("Workers",GREEN);
    for (n=0;n<WORKERSOPTIONS;n++) { ui_button(UITOP,n,workers_labels[n],NULL,view==n); }
    gui_workers_view(game,view);
    gui_workers_numbers(game,UITOP+WORKERSOPTIONS*UIROW+8);
    ui_hint("Pay more and the hands work harder and stay. Pay less and they get fed up.");
}

/* what pressing one of the change buttons did, in the terminal */
void say_workers_change(int pick) {
    char text[100];
    text[0]='\0';
    if (pick==WORKERSPAYLESS||pick==WORKERSPAYMORE) {
        text_add(text,tr("You'll pay"));text_add(text," ");text_add_int(text,pay_steps[labor.pay]);text_add(text,"% ");
        text_add(text,tr("of the going wage."));
    }
    if (pick==WORKERSKIDS) { text_add(text,tr("More kids"));text_add(text,": ");text_add(text,tr(labor.more_kids?"yes":"no")); }
    if (pick==WORKERSSCHOOL) { text_add(text,tr("School"));text_add(text,": ");text_add(text,tr(labor.school?"yes":"no")); }
    print_text(text);say("\n");
    history_add(GREEN,text);
}

/* the Workers screen, from the Town menu. You stay until you pick Back */
void workers_menu(struct game* game,int* ans) {
    char prompt[300];
    int view=WORKERSCREW,pick;

    say("\n=== ");say("Workers");say(" ===\n");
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
            if (pick==WORKERSKIDS) { labor.more_kids=!labor.more_kids; }
            if (pick==WORKERSSCHOOL) { labor.school=!labor.school; }
            if (pick>WORKERSVIEWS) { say_workers_change(pick); }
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
