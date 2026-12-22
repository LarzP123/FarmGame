#ifndef ISSUES
#define ISSUES

/*
What the country argues about. Every issue has how much people care, and how many want each side.
The caring comes from what's going on: slavery goes by the tension between North and South, taxes by the tax, war by who's
mad at who. Every share is the percent of people who'd name it first, so they add up to 100.
*/

#define ISSUECOUNT 10
#define ISSUEROWS 6   /* only the biggest ones show */
#define ISSUESIDES 3

struct issue {
    const char* name;
    const char* sides[ISSUESIDES];
    int care;
    int share[ISSUESIDES]; /* percent on every side */
};

const unsigned int side_colors[ISSUESIDES]={ COLRGB(110,220,120),GOLD,COLRGB(235,100,90) };

/* the first two sides, and whoever's left is on the last one */
void take_sides(struct issue* issue,int first,int second) {
    issue->share[0]=keep_between(first,2,94);
    issue->share[1]=keep_between(second,2,96-issue->share[0]);
    issue->share[2]=100-issue->share[0]-issue->share[1];
}

void name_issue(struct issue* issue,const char* name,const char* a,const char* b,const char* c,int care) {
    issue->name=name;issue->sides[0]=a;issue->sides[1]=b;issue->sides[2]=c;issue->care=bigger(care,0);
}

extern struct game* tab_game; /* the game the tabs show, in tabs.c */

/* percent prices went up this year. The town's bank keeps track */
int price_change_rate() { return (tab_game==NULL)?0: keep_between(tab_game->market->county.bank.inflation/10,-15,15); }

/* fills in every issue there is that year, the biggest first. Returns how many */
int public_issues(int year,struct issue* list) {
    int count=0,n,i,total=0,free_count=0,slave_count=0,native=0,south,sum;
    struct issue swap;
    for (n=0;n<REGIONS;n++) {
        if (nation.owner[n]!=OWNERUS) { continue; }
        if (nation.status[n]==STATUSNATIVE) { native++; }
        else if (nation.slave[n]) { slave_count++; }
        else { free_count++; }
    }
    south=100*slave_count/bigger(free_count+slave_count,1);

    if (!nation.happened[THINGFREEDOM]) {
        name_issue(&list[count],"Slavery","End it","Don't spread it","Keep it",12+nation.tension);
        take_sides(&list[count],6+(year-1800)/3+nation.tension/8,100-south-(6+(year-1800)/3+nation.tension/8)-6);count++;
    } else {
        n=year-nation.happened[THINGFREEDOM];
        name_issue(&list[count],"Equal rights","Equal by law","Go slowly","Against it",keep_between(60-n,14,60));
        take_sides(&list[count],n<12?42:26+(year-1880)/8,30);count++;
    }
    name_issue(&list[count],"The tariff","Raise it","Leave it","Cut it",8+nation.tariff/2+(nation.war_extra>0?6:0));
    take_sides(&list[count],58-south/2-nation.tariff/2,24);count++;

    n=bigger(nation.britain,nation.mexico);
    if (wars_going()) {
        name_issue(&list[count],"The war","Fight on","Make a deal","Stop now",70);
        take_sides(&list[count],56-nation.war_extra/20,24);
    } else {
        name_issue(&list[count],"Trouble abroad","Get ready","Talk it over","Stay out",4+n/2);
        take_sides(&list[count],10+n/2,45-n/5);
    }
    count++;
    name_issue(&list[count],"Taxes","Cut them","Fine as is","Pay the debt",6+nation.tax+smaller(nation.debt/4,20));
    take_sides(&list[count],34+nation.tax,42-nation.tax/2);count++;
    if (native>0) {
        name_issue(&list[count],"Western land","Free farms","Sell the land","Keep treaties",8+smaller(native,20)+(nation.happened[THINGHOMESTEAD]?0:6));
        take_sides(&list[count],34+(year-1800)/4,48-(year-1800)/4);count++;
    }
    name_issue(&list[count],"Money and banks","Gold only","Silver too","More paper",9+smaller(abs_val(price_change_rate())*2,24)+(year>=1873&&year<=1900?12:0));
    take_sides(&list[count],38+price_change_rate()*2,30);count++;
    if (year>=1826) {
        n=nation.happened[THINGDRY];
        name_issue(&list[count],"Whiskey","Ban it","Let towns pick","Leave it be",n?18:7+(year-1826)/7);
        take_sides(&list[count],n?44-(year-n)*3:14+(year-1826)/3,30-(year-1826)/10);count++;
    }
    if (year>=1840) {
        name_issue(&list[count],"Newcomers","Let them come","Fewer","Close the door",8+(year<1860?10:0)+(year-1840)/6);
        take_sides(&list[count],56-(year-1840)/4,28);count++;
    }
    if (year>=1848&&!nation.happened[THINGVOTE]) {
        name_issue(&list[count],"Votes for women","Yes","Not yet","No",4+(year-1848)/3);
        take_sides(&list[count],10+(year-1848)*5/8,32-(year-1848)/8);count++;
    }
    if (year>=1868) {
        name_issue(&list[count],"Railroads, trusts","Break them up","Set rules","Leave them be",12+(year-1868)/2);
        take_sides(&list[count],20+(year-1868)/3,30+(year-1868)/4);count++;
    }
    for (n=0;n<count;n++) { total+=list[n].care; }
    for (n=0,sum=0;n<count;n++) { list[n].care=list[n].care*100/bigger(total,1);sum+=list[n].care; }
    for (n=1;n<count;n++) { for (i=n;i>0&&list[i-1].care<list[i].care;i--) { swap=list[i];list[i]=list[i-1];list[i-1]=swap; } }
    if (count>0) { list[0].care+=100-sum; } /* what the rounding left over */
    return count;
}

int gui_issues(int year) {
    struct issue list[ISSUECOUNT];
    int count=public_issues(year,list),shown=smaller(count,ISSUEROWS),n,i,x,y,other=0;
    char text[260];
    gfx_draw_raw(GRAPHLEFT,68,"What people care about most",GOLD);
    for (n=0;n<=shown;n++) {
        int care;
        if (n==shown) { for (i=shown;i<count;i++) { other+=list[i].care; } if (other==0) { break; } }
        care=(n==shown)?other:list[n].care;
        y=84+n*15;
        gfx_draw_raw(GRAPHLEFT,y,n==shown?"Everything else":list[n].name,n==shown?GRAY:WHITE);
        gfx_rect_fill(GRAPHLEFT+144,y-1,232,10,NAVY);
        gfx_rect_fill(GRAPHLEFT+144,y-1,232*smaller(care,60)/60,10,n==shown?GRAY:ORANGE);
        text[0]='\0';text_add_int(text,care);text_add(text,"%");gfx_draw_raw(GRAPHLEFT+382,y,text,WHITE);
    }
    gfx_draw_raw(GRAPHLEFT,196,"Which side they're on",GOLD);
    for (n=0;n<shown;n++) {
        x=GRAPHLEFT+(n%2)*212;y=214+(n/2)*98;
        gfx_pie(x+34,y+48,33,list[n].share,ISSUESIDES,side_colors);
        gfx_draw_raw(x,y,list[n].name,WHITE);
        for (i=0;i<ISSUESIDES;i++) {
            gfx_rect_fill(x+76,y+25+i*18,8,8,side_colors[i]);
            text[0]='\0';text_add_int(text,list[n].share[i]);text_add(text,"% ");
            gfx_draw_raw(x+88,y+25+i*18,text,side_colors[i]);
            gfx_draw_raw(x+88,y+34+i*18,list[n].sides[i],WHITE);
        }
    }
    tension_line(text);
    return gfx_draw_wrapped(GRAPHLEFT,514,52,text,GRAY);
}

void print_issues(int year) {
    struct issue list[ISSUECOUNT];
    int count=public_issues(year,list),n,i;
    for (n=0;n<count;n++) {
        say(list[n].name);say(" ");print_int(list[n].care);say("%:");
        for (i=0;i<ISSUESIDES;i++) { say(" ");say(list[n].sides[i]);say(" ");print_int(list[n].share[i]);say("%"); }
        say("\n");
    }
}

#endif
