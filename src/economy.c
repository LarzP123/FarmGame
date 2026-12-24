#ifndef ECONOMY
#define ECONOMY

#include "county.c"

/* What the year added up to, your state, the weather, the barn, graphs, shipping routes, machines and goods */

/* ═══ what the year added up to ═════════════════════════════════════════ */

/*
Everything that happened this year, so the Year Report can show it all in one place instead of a bunch of
popups and lines scattered all over the terminal.
News is what events told you that didn't need an answer. The harvest is what every farm made, and the costs
are what it took to run them. It all gets emptied at the start of every year.
*/

#define NEWSMAX 8
#define NEWSTEXTLEN 700 /* as long as an event's text can get */
#define HARVESTMAX 26
#define COSTMAX 24
#define COSTNAMELEN 32
#define BOOKROWS 40
#define HARVESTSHORT 8 /* past this many farms the harvest gets added up by crop instead of one line a farm */

struct year_news {
    const char* name; /* the event's name. These are never freed, so pointing at them is fine */
    unsigned int color;
    char text[NEWSTEXTLEN];
};

struct harvest_row {
    char farm;
    struct crop* crop; /* NULL when the farm rested */
    int money;
    int soil;          /* percent. 100 is normal */
    int ruined;        /* a drought, a dry creek or blight got it */
};

struct cost_row {
    char name[COSTNAMELEN];
    int money;
};

struct this_year {
    int year;          /* 0 before the first harvest */
    int collecting;    /* news only waits for the report while the year's events are happening */
    int news_count;
    struct year_news news[NEWSMAX];
    int harvest_count;
    struct harvest_row harvest[HARVESTMAX];
    int oil;           /* from Oil Derricks */
    int interest;      /* the bank paid you on your money */
    int exchange;      /* dividends and futures, when they made money */
    int income;
    int cost_count;
    struct cost_row costs[COSTMAX];
    int expenses;
    int book_count;                 /* every reason your money went up or down since the year started */
    struct cost_row books[BOOKROWS]; /* more than 0 came in, less than 0 went out */
    int money_start;
    int money_end;
    int evening,helper,raise,visit,bonds; /* last turn's choices, as applied to this harvest */
};

/* last_year is kept so the This Year tab has something to show while this year's events are still going */
struct this_year this_year,last_year;

int* book_money=NULL; /* your money, so the books can check they add up */

/* writes down why money came in (more than 0) or went out (less than 0). The same reason twice goes on one line */
void book_add(const char* name,int money) {
    int n;
    if (money==0) { return; }
    for (n=0;n<this_year.book_count&&!same_text(this_year.books[n].name,name);n++) { }
    if (n==this_year.book_count) {
        if (n==BOOKROWS) { n=BOOKROWS-1;copy_string(this_year.books[n].name,"Other"); }
        else {
            this_year.book_count++;
            if (my_strlen(name)<COSTNAMELEN) { copy_string(this_year.books[n].name,(char*)name); } else { copy_string(this_year.books[n].name,"Other"); }
            this_year.books[n].money=0;
        }
    }
    this_year.books[n].money+=money;
}

int books_total(const struct this_year* summary) {
    int n,sum=summary->money_start;
    for (n=0;n<summary->book_count;n++) { sum+=summary->books[n].money; }
    return sum;
}

/* whatever happened to your money that nobody wrote down yet was because of this */
void book_rest(const char* name) {
    if (book_money!=NULL) { book_add(name,*book_money-books_total(&this_year)); }
}

/* a new or loaded game hasn't had a harvest yet */
void year_clear() {
    mem_set(&this_year,0,sizeof(struct this_year));
    mem_set(&last_year,0,sizeof(struct this_year));
    if (book_money!=NULL) { this_year.money_start=*book_money; }
}

void year_start(int year) {
    if (this_year.year!=0) { book_rest("Everything else"); }
    if (book_money!=NULL) { this_year.money_end=*book_money; }
    my_memcpy(&last_year,&this_year,sizeof(struct this_year));
    this_year.year=year;
    this_year.collecting=1;
    this_year.news_count=0;
    this_year.harvest_count=0;
    this_year.oil=0;
    this_year.interest=0;
    this_year.exchange=0;
    this_year.income=0;
    this_year.cost_count=0;
    this_year.book_count=0;
    if (book_money!=NULL) { this_year.money_start=*book_money; }
    this_year.expenses=0;
    this_year.evening=this_year.helper=this_year.raise=this_year.visit=this_year.bonds=0;
}

/* the year's events are over. Anything that happens after this gets its own popup again */
void year_events_done() {
    this_year.collecting=0;
}

/* Returns 1 if the news got saved for the report, 0 if it has to be shown now */
int year_news_add(const char* name,unsigned int color,const char* text) {
    struct year_news *news;
    if (!this_year.collecting||this_year.news_count>=NEWSMAX) { return 0; }
    news=&this_year.news[this_year.news_count++];
    news->name=name;
    news->color=color;
    if (my_strlen(text)<NEWSTEXTLEN) { copy_string(news->text,(char*)text); } else { news->text[0]='\0'; }
    return 1;
}

void year_harvest_add(char farm,struct crop* crop,int money,int soil,int ruined) {
    struct harvest_row *row;
    this_year.income+=money;
    if (crop!=NULL&&money!=0) {
        char name[COSTNAMELEN*2];
        copy_string(name,crop->name);text_add(name," harvest");
        book_add(name,money);
    }
    if (this_year.harvest_count>=HARVESTMAX) { return; }
    row=&this_year.harvest[this_year.harvest_count++];
    row->farm=farm;
    row->crop=crop;
    row->money=money;
    row->soil=soil;
    row->ruined=ruined;
}

void year_oil_add(int money) {
    this_year.oil+=money;book_add("Oil Derricks",money);
    this_year.income+=money;
}

void year_interest_add(int money) {
    this_year.interest+=money;book_add("Bank interest",money);
    this_year.income+=money;
}

void year_cost_add(const char* name,int money);

/* dividends and futures. Futures that lost money are a cost */
void year_exchange_add(int money) {
    if (money<0) { year_cost_add("Futures",-money);return; }
    this_year.exchange+=money;book_add("Shares and futures",money);
    this_year.income+=money;
}

void year_cost_add(const char* name,int money) {
    this_year.expenses+=money;book_add(name,-money);
    if (this_year.cost_count>=COSTMAX) { return; }
    if (my_strlen(name)<COSTNAMELEN) { copy_string(this_year.costs[this_year.cost_count].name,(char*)name); } else { copy_string(this_year.costs[this_year.cost_count].name,"Other"); }
    this_year.costs[this_year.cost_count].money=money;
    this_year.cost_count++;
}

/* what the farm did that year, or NULL if it's new since the harvest */
struct harvest_row* year_harvest_for(struct this_year* summary,char farm) {
    int n;
    for (n=0;n<summary->harvest_count;n++) {
        if (summary->harvest[n].farm==farm) { return &summary->harvest[n]; }
    }
    return NULL;
}

/* "+$69" or "-$12" */
void text_add_money(char* text,int money) {
    text_add(text,(money<0)?"-$":"+$");
    text_add_int(text,abs_val(money));
}

/* "Rich soil +20%", "Tired soil -10%", or nothing */
void text_add_soil(char* text,int soil) {
    if (soil>100) { text_add(text,"Moisture +");text_add_int(text,soil-100);text_add(text,"%"); }
    if (soil<100) { text_add(text,"Moisture -");text_add_int(text,100-soil);text_add(text,"%"); }
}

/* "Farm A  Squash  $54  Rich soil +20%" */
void harvest_row_text(char* text,struct harvest_row* row) {
    text[0]='\0';
    text_add(text,tr("Farm"));text_add(text," ");text_add_char(text,row->farm);text_add(text,"  ");
    if (row->crop==NULL) { text_add(text,tr("Resting"));return; }
    text_add(text,row->crop->name);text_add(text,"  $");text_add_int(text,row->money);
    if (row->ruined) { text_add(text,"  ");text_add(text,tr("Ruined"));return; }
    if (row->soil!=100) { text_add(text,"  ");text_add_soil(text,row->soil); }
}

/* the harvest added up by crop. Returns how many groups there are. groups[n] is the first row of each crop */
int harvest_groups(struct this_year* summary,int* groups) {
    int n,g,count=0;
    for (n=0;n<summary->harvest_count;n++) {
        for (g=0;g<count&&summary->harvest[groups[g]].crop!=summary->harvest[n].crop;g++) { }
        if (g==count) { groups[count++]=n; }
    }
    return count;
}

/* "Squash  16 farms  $198" or "Resting  2 farms" */
void harvest_group_text(struct this_year* summary,char* text,int first) {
    struct crop *crop=summary->harvest[first].crop;
    int n,farms=0,money=0,ruined=0;
    for (n=first;n<summary->harvest_count;n++) {
        if (summary->harvest[n].crop!=crop) { continue; }
        farms++;money+=summary->harvest[n].money;ruined+=summary->harvest[n].ruined;
    }
    text[0]='\0';
    text_add(text,(crop==NULL)?tr("Resting"):crop->name);text_add(text,"  ");
    text_add_int(text,farms);text_add(text," ");text_add(text,tr((farms==1)?"farm":"farms"));
    if (crop!=NULL) { text_add(text,"  $");text_add_int(text,money); }
    if (ruined>0) { text_add(text,"  ");text_add_int(text,ruined);text_add(text," ");text_add(text,tr("Ruined")); }
}

/* "Made $94, spent $25: +$69" */
void year_total_text(struct this_year* summary,char* text) {
    text[0]='\0';
    text_add(text,tr("Made"));text_add(text," $");text_add_int(text,summary->income);
    text_add(text,", ");text_add(text,tr("spent"));text_add(text," $");text_add_int(text,summary->expenses);
    text_add(text,": ");text_add_money(text,summary->income-summary->expenses);
}

/* "Costs: Farm upkeep $20, Bank Loan $15" */
void year_costs_text(struct this_year* summary,char* text) {
    int n;
    text[0]='\0';
    text_add(text,tr("Costs"));text_add(text,": ");
    for (n=0;n<summary->cost_count;n++) {
        if (n>0) { text_add(text,", "); }
        text_add(text,tr(summary->costs[n].name));text_add(text," $");text_add_int(text,summary->costs[n].money);
    }
    if (summary->cost_count==0) { text_add(text,"$0"); }
}

/* the harvest as one short block in the terminal */
void print_year_summary(int year,int money) {
    char text[200];
    int n;
    int groups[HARVESTMAX],group_count;
    say("--- ");print_int(year);say(" ");say("Harvest");say(" ---\n");
    if (this_year.harvest_count>HARVESTSHORT) {
        group_count=harvest_groups(&this_year,groups);
        for (n=0;n<group_count;n++) { harvest_group_text(&this_year,text,groups[n]);print_text(text);say("\n"); }
    } else {
        for (n=0;n<this_year.harvest_count;n++) { harvest_row_text(text,&this_year.harvest[n]);print_text(text);say("\n"); }
    }
    if (this_year.oil>0) { say("Oil Derricks");say(": $");print_int(this_year.oil);say("\n"); }
    if (this_year.interest>0) { say("Bank interest");say(": $");print_int(this_year.interest);say("\n"); }
    if (this_year.exchange>0) { say("Shares and futures");say(": $");print_int(this_year.exchange);say("\n"); }
    year_costs_text(&this_year,text);print_text(text);say("\n");
    year_total_text(&this_year,text);print_text(text);
    say(". ");say("Money");say(": $");print_int(money);say("\n");
}

/* every bit of money that came in and went out. Returns the y under it */
#define BOOKBAR 90
int gui_books(struct this_year* summary,int now,int y) {
    int side,n,i,row_y,sum,most=1,x,left,best,shown[BOOKROWS],bottom=y,end=(summary==&this_year)?now:summary->money_end;
    char text[80];
    unsigned int color;
    for (n=0;n<summary->book_count;n++) { most=bigger(most,abs_val(summary->books[n].money)); }
    text[0]='\0';text_add(text,"Started ");text_add_int(text,summary->year);text_add(text," with ");
    if (summary->money_start<0) { text_add(text,"-"); }
    text_add(text,"$");text_add_int(text,abs_val(summary->money_start));
    text_add(text,"      ");text_add(text,summary==&this_year?"Now ":"Ended with ");if (end<0) { text_add(text,"-"); }
    text_add(text,"$");text_add_int(text,abs_val(end));text_add(text,"      Change ");text_add_money(text,end-summary->money_start);
    gfx_draw_raw(UILEFT,y,text,WHITE);y+=22;
    for (side=0;side<2;side++) {
        x=side?410:UILEFT;row_y=y;sum=0;color=side?RED:GREEN;
        for (n=0;n<summary->book_count;n++) { if ((summary->books[n].money<0)==side) { sum+=abs_val(summary->books[n].money); } shown[n]=0; }
        text[0]='\0';text_add(text,side?"Costs  $":"Income  $");text_add_int(text,sum);
        gfx_draw_big_string(x,row_y,text,2,color);row_y+=24;
        gfx_hline(x,x+359,row_y-4,GRAY);
        /* the biggest first */
        for (i=0;i<summary->book_count;i++) {
            best=-1;
            for (n=0;n<summary->book_count;n++) {
                if (shown[n]||(summary->books[n].money<0)!=side||summary->books[n].money==0) { continue; }
                if (best<0||abs_val(summary->books[n].money)>abs_val(summary->books[best].money)) { best=n; }
            }
            if (best<0||row_y>UIHINTY-24) { break; }
            shown[best]=1;
            gfx_draw_string(x,row_y,summary->books[best].name,WHITE);
            left=abs_val(summary->books[best].money);
            gfx_rect_fill(x+359-BOOKBAR,row_y,bigger(left*BOOKBAR/most,1),8,color);
            text[0]='\0';text_add(text,"$");text_add_int(text,left);
            gfx_draw_raw(x+359-BOOKBAR-8-8*(int)my_strlen(text),row_y,text,color);
            row_y+=15;
        }
        if (sum==0) { gfx_draw_string(x,row_y,"Nothing yet",GRAY);row_y+=15; }
        bottom=bigger(bottom,row_y);
    }
    return bottom+6;
}

void print_books(struct this_year* summary) {
    char text[100];
    int n;
    for (n=0;n<summary->book_count;n++) {
        text[0]='\0';text_add(text,summary->books[n].name);text_add(text,"  ");text_add_money(text,summary->books[n].money);text_add(text,"\n");
        print_text(text);
    }
}

/* the same thing in the GUI, for the Year Report and the This Year tab. Returns the y under it */
int gui_year_summary(struct this_year* summary,int x,int y,int max_y,int chars) {
    char text[200];
    int n,shown,rest_money=0,groups[HARVESTMAX],group_count;

    if (summary->news_count>0) {
        gfx_draw_string(x,y,"News",WHITE);y+=14;
        for (n=0;n<summary->news_count&&y+26+12*wrapped_lines(summary->news[n].text,chars)<=max_y-60;n++) {
            /* dark blue is hard to read on black */
            gfx_draw_string(x,y,summary->news[n].name,(summary->news[n].color==BLUE)?CYAN:summary->news[n].color);y+=12;
            y=gfx_draw_wrapped(x+8,y,chars,summary->news[n].text,WHITE)+2;
        }
        y+=6;
    }

    gfx_draw_string(x,y,"Harvest",WHITE);y+=14;
    if (summary->harvest_count>HARVESTSHORT) {
        /* lots of farms get added up by crop */
        group_count=harvest_groups(summary,groups);
        for (n=0;n<group_count;n++) {
            harvest_group_text(summary,text,groups[n]);
            gfx_draw_raw(x+8,y,text,(summary->harvest[groups[n]].crop==NULL)?GRAY:summary->harvest[groups[n]].crop->color);y+=12;
        }
    } else {
        /* a line a farm. If there's lots of news and not room for them all, the last few get added up on one line */
        shown=summary->harvest_count;
        if (y+(shown+3)*12>max_y) { shown=(max_y-y)/12-4; }
        if (shown<0) { shown=0; }
        for (n=0;n<summary->harvest_count;n++) {
            if (n<shown) {
                harvest_row_text(text,&summary->harvest[n]);
                gfx_draw_raw(x+8,y,text,(summary->harvest[n].crop==NULL)?GRAY:summary->harvest[n].crop->color);y+=12;
            } else {
                rest_money+=summary->harvest[n].money;
            }
        }
        if (shown<summary->harvest_count) {
            text[0]='\0';
            text_add_int(text,summary->harvest_count-shown);text_add(text," ");text_add(text,tr("more farms"));
            text_add(text,"  $");text_add_int(text,rest_money);
            gfx_draw_raw(x+8,y,text,GRAY);y+=12;
        }
    }
    if (summary->oil>0) {
        text[0]='\0';text_add(text,tr("Oil Derricks"));text_add(text,"  $");text_add_int(text,summary->oil);
        gfx_draw_raw(x+8,y,text,GOLD);y+=12;
    }
    if (summary->interest>0) {
        text[0]='\0';text_add(text,tr("Bank interest"));text_add(text,"  $");text_add_int(text,summary->interest);
        gfx_draw_raw(x+8,y,text,GOLD);y+=12;
    }
    if (summary->exchange>0) {
        text[0]='\0';text_add(text,tr("Shares and futures"));text_add(text,"  $");text_add_int(text,summary->exchange);
        gfx_draw_raw(x+8,y,text,GOLD);y+=12;
    }
    year_costs_text(summary,text);
    y=gfx_draw_wrapped(x+8,y,chars,text,GRAY);
    year_total_text(summary,text);
    gfx_draw_raw(x+8,y,text,(summary->income>=summary->expenses)?GREEN:RED);y+=12;
    return y+6;
}

/* ═══ the history ═══════════════════════════════════════════════════════ */

/*
Everything you did, for the History tab: farms you bought and sold, what you planted, what you bought at the
General Store, what you picked when something happened, and how every harvest went.
It gets saved with the game. When it fills up, the oldest lines fall off the end.
*/

#define HISTORYMAX 500
#define HISTORYLEN 200
#define HISTORYWIDE 84 /* fits across the screen next to the year. Longer ones open when you click them */

struct history_line {
    int year;
    unsigned int color;
    char text[HISTORYLEN];
    char detail[400];
};

struct history_line history[HISTORYMAX];
int history_first=0,history_count=0; /* it goes around in a circle. history_first is the oldest line */
int history_year=1800;              /* the year things are happening in. play_game keeps it up to date */

void history_clear() {
    history_first=0;
    history_count=0;
}

/* line n, counting from the oldest one */
struct history_line* history_at(int n) {
    return &history[(history_first+n)%HISTORYMAX];
}

/* while a choice is playing out, everything that goes in the History goes on its outcome screen too */
char* history_story=NULL;
int history_story_left=0;
void history_tell(const char* text) {
    int length=(int)my_strlen(text);
    if (history_story==NULL||length==0||length+2>history_story_left) { return; }
    if (history_story[0]!='\0') { copy_string(history_story+my_strlen(history_story)," ");history_story_left--; }
    copy_string(history_story+my_strlen(history_story),(char*)text);
    history_story_left-=length;
}
void history_add_year(int year,unsigned int color,const char* text) {
    struct history_line *line;
    int n;
    if (history_count==HISTORYMAX) { history_first=(history_first+1)%HISTORYMAX;history_count--; }
    line=history_at(history_count++);
    line->detail[0]='\0';
    line->year=year;
    line->color=(color==BLUE)?CYAN:color; /* dark blue is hard to read on black */
    for (n=0;text[n]!='\0'&&n<HISTORYLEN-1;n++) { line->text[n]=text[n]; }
    line->text[n]='\0';
}

void history_add(unsigned int color,const char* text) {
    history_tell(text);
    history_add_year(history_year,color,text);
}

/* ═══ your state ════════════════════════════════════════════════════════ */

/*
Where your farm is. Every game it's somewhere new out in the Midwest, anywhere from Ohio to the Dakotas. One game in ten
it's up in Canada instead: Ontario, Manitoba or Saskatchewan.
- The weather: your harvest goes with the rain in your part of the country, the Northwest or the Plains.
- How far it is back east: the farther out, the more it costs to ship a harvest and the later the railroad gets there.
- The river your flatboats and steamboats use, and whether your state digs a canal to the lakes.
- Whose land it is in 1800. Out past the Mississippi it's France's until the Louisiana Purchase, and nobody out there
  collects federal taxes. Your state always comes in free, and it never leaves the Union.
Missouri isn't one of them: it came in with slavery, and your farm can't have that.
*/

#define HOMES 14
#define USHOMES 11      /* the ones after this are in Canada */
#define AREANORTHWEST 2 /* the parts of the country the weather keeps, the same as the SEC numbers in politics.c */
#define AREAPLAINS 3
#define FARFREIGHT 10   /* percent more shipping costs for every step farther out than Ohio */

struct home_info {
    const char* name;
    int area;          /* its part of the country, for the weather */
    int far;           /* how far it is past Ohio, 0 to 6 */
    int canal;         /* 1 if it can dig a canal to the lakes */
    const char* river; /* the river its boats go down */
};

const struct home_info home_table[HOMES]={
    { "Ohio",AREANORTHWEST,0,1,"Ohio" },
    { "Indiana",AREANORTHWEST,1,1,"Wabash" },
    { "Illinois",AREANORTHWEST,2,1,"Illinois" },
    { "Michigan",AREANORTHWEST,1,0,"Grand" },
    { "Wisconsin",AREANORTHWEST,3,0,"Wisconsin" },
    { "Minnesota",AREANORTHWEST,4,0,"Mississippi" },
    { "Iowa",AREAPLAINS,3,0,"Mississippi" },
    { "Kansas",AREAPLAINS,4,0,"Missouri" },
    { "Nebraska",AREAPLAINS,4,0,"Missouri" },
    { "South Dakota",AREAPLAINS,5,0,"Missouri" },
    { "North Dakota",AREAPLAINS,5,0,"Missouri" },
    { "Ontario",AREANORTHWEST,1,1,"Thames" },
    { "Manitoba",AREAPLAINS,5,0,"Red" },
    { "Saskatchewan",AREAPLAINS,6,0,"Saskatchewan" }
};

int home_pick=0; /* which one it is this game. Saves from before there was a choice are all Ohio */

const struct home_info* my_home() { return &home_table[home_pick]; }
int home_canada() { return home_pick>=USHOMES; }
int home_ontario() { return home_pick==USHOMES; }
/* somewhere new. Mostly the Midwest */
int roll_home() { return rand_range(1,100)<=10?rand_range(USHOMES,HOMES-1):rand_range(0,USHOMES-1); }
int home_area() { return home_table[home_pick].area; }

/* what shipping costs from here, in percent of what it costs from Ohio */
int land_freight();
int home_freight() { return 100+land_freight()+home_table[home_pick].far*FARFREIGHT; }

/* ═══ the weather ═══════════════════════════════════════════════════════ */

/*
The weather around the country. Every year each of the 8 parts of the country gets its own rain, and the Pacific swings
back and forth between El Nino and La Nina every few years.
- El Nino: the Pacific is warm. The South and the West get wetter, the Plains a bit wetter, and the Northwest a little better.
- La Nina: the Pacific is cold. The Plains and the South go dry, and the Plains go drier than the rest. Droughts on the
  Plains last, since dry ground makes the next year drier too.
- Next year's weather is already decided at the harvest, so the Almanac can tell you about it. The rain where your
  farm is is your harvest: more rain is a better year, but a drought or a flood is a bad one.
- Rain on the Plains moves what Wheat and Corn sell for back east, and rain in the Deep South moves Cotton.
- The Plains get plowed up as they fill with farms, and a lot faster when wheat sells high, like in a war in Europe.
  Plowed-up Plains plus two dry years in a row is dust storms: the dirt blows away. Wheat gets pricey back east, families
  from the Plains come to town looking for work, and now and then a black blizzard of dirt makes it all the way here.
- Soil keeps its minerals in a drought or a flood only if it has plenty of C (the stuff that holds dirt together).
  Otherwise a dry year blows a mineral away and a flood washes the N out. Farms taking the year off are covered in
  grass and don't lose anything.
events.c has the news and the pop-ups. The Weather view on the Nation screen has the map.
*/

#define LASTYEAR 1921       /* the last year of the longest game. It's 1922 when you retire */
#define GAMEYEARS (LASTYEAR-1800+2) /* 1800 to the year you retire */
#define AREAS 8             /* the same parts of the country as the SEC numbers in politics.c */
#define AREADEEP 7
#define ENSOON 10           /* El Nino at this or more, La Nina at minus this or less */
#define ENSOSTRONG 20
#define ENSOMAX 30
#define DROUGHTRAIN 75      /* a drought under this percent of the usual rain */
#define FLOODRAIN 135       /* a flood over it */
#define SOILHOLD 5          /* C at 50% or more holds on to the soil */
#define PLOWDUST 55         /* percent of the Plains plowed up before they can blow away */
#define PLOWMAX 90

struct weather {
    int enso;               /* the Pacific this year: El Nino above 0, La Nina under */
    int enso_last;          /* and last year, since it swings like a pendulum */
    int next_enso;          /* next year, already decided */
    int rain[AREAS];        /* percent of the usual rain this year */
    int next_rain[AREAS];
    int plowed;             /* percent of the Plains plowed up */
    int dry_years;          /* years in a row the Plains got under DROUGHTRAIN */
    int dust;               /* years of dust storms left, or 0 */
    int dust_count;         /* times the dust storms came this game */
    int past_enso[GAMEYEARS];
    int past_home[GAMEYEARS];
    int past_plains[GAMEYEARS];
    int past_plowed[GAMEYEARS];
    int past_dust[GAMEYEARS];
};
struct weather weather;

const char* area_names[AREAS]={ "New England","Middle States","Northwest","Plains","West","Border States","Upper South","Deep South" };

/* percent more rain El Nino brings each part of the country at ENSOSTRONG. La Nina takes it away, half again as much on
the Plains */
const int enso_rain[AREAS]={ 3,3,6,10,12,4,5,12 };

/* a year's rain: usually close to normal, now and then a dry spell or a soaking */
int rain_roll() {
    int rain=100+rand_range(-18,18);
    if (rand_range(1,100)<=8) { rain-=rand_range(15,30); }
    if (rand_range(1,100)<=6) { rain+=rand_range(15,35); }
    return rain;
}

int enso_effect(int enso,int area) {
    int effect=enso*enso_rain[area]/ENSOSTRONG;
    if (enso<0&&area==AREAPLAINS) { effect=effect*3/2; }
    return effect;
}

/* what next year's rain at your farm does to the harvest, in percent. It averages 100 like it always did */
int harvest_from_rain(int rain) {
    int harvest=100+(rain-100)*2/3+rand_range(-7,7);
    if (rain>FLOODRAIN) { harvest-=(rain-FLOODRAIN)*2; }
    return keep_between(harvest,55,125);
}

/* decides next year: the Pacific swings, and every part of the country gets its rain. Dry ground on the Plains stays dry */
void weather_plan() {
    int area,carry;
    weather.next_enso=keep_between((50*weather.enso-64*weather.enso_last)/100+rand_range(-16,16),-ENSOMAX,ENSOMAX);
    for (area=0;area<AREAS;area++) {
        carry=(area==AREAPLAINS)?(weather.rain[area]-100)*35/100:0;
        weather.next_rain[area]=keep_between(rain_roll()+enso_effect(weather.next_enso,area)+carry,30,180);
    }
}

void weather_defaults() {
    int area;
    mem_set(&weather,0,sizeof(weather));
    for (area=0;area<AREAS;area++) { weather.rain[area]=100;weather.next_rain[area]=100; }
}

/* a new game. Next year is 1800 */
void weather_start() {
    weather_defaults();
    weather_plan();
}

/* the year turns over: next year's weather is this year's now */
void weather_turn(int year) {
    int area,index=year-1800;
    weather.enso_last=weather.enso;
    weather.enso=weather.next_enso;
    for (area=0;area<AREAS;area++) { weather.rain[area]=weather.next_rain[area]; }
    if (weather.rain[AREAPLAINS]<DROUGHTRAIN) { weather.dry_years++; } else { weather.dry_years=0; }
    /* the second dry year in a row on plowed-up Plains, the dirt starts blowing */
    if (weather.dust>0) { weather.dust--; }
    if (weather.dust==0&&weather.plowed>=PLOWDUST&&weather.dry_years>=2) { weather.dust=rand_range(3,6);weather.dust_count++; }
    if (index>=0&&index<GAMEYEARS) {
        weather.past_enso[index]=weather.enso;
        weather.past_home[index]=weather.rain[home_area()];
        weather.past_plains[index]=weather.rain[AREAPLAINS];
        weather.past_plowed[index]=weather.plowed;
        weather.past_dust[index]=weather.dust;
    }
}

/* farms on the Plains break the sod. More farms out there means more plowing, and high wheat prices or a war in Europe
plow up a lot more. Dust storms and droughts make people give up */
void weather_plow(int settled,int europe_war) {
    int target=settled*8,change=0;
    if (weather.plowed<target) { change+=2; }
    else if (!europe_war&&east_extra[GOODWHEAT]<=10) { change-=1; }
    if (east_extra[GOODWHEAT]>10) { change+=2; }
    if (europe_war) { change+=6; }
    if (weather.dry_years>=2) { change-=2; }
    if (weather.dust>0) { change-=6; }
    weather.plowed=keep_between(weather.plowed+change,0,PLOWMAX);
}

/* what the weather does to prices back east this year. politics.c sets east_extra first. The Plains only count once
they're plowed up, since nobody back east buys wheat from grass. Cotton goes up in a drought or a flood in the Deep South,
and stays put in an ordinary year */
void weather_prices() {
    int plowed=smaller(weather.plowed,PLOWDUST);
    int dry_plains=(100-weather.rain[AREAPLAINS])*plowed/PLOWDUST,dry_home=100-weather.rain[home_area()];
    int odd_cotton=weather.rain[AREADEEP]-100;
    if (odd_cotton<0) { odd_cotton=-odd_cotton; }
    east_extra[GOODWHEAT]+=keep_between(dry_plains/4,-10,15);
    east_extra[GOODCORN]+=keep_between((dry_plains+dry_home)/10,-8,12);
    east_extra[GOODCOTTON]+=keep_between((odd_cotton-20)/3,0,10);
    if (weather.dust>0) { east_extra[GOODWHEAT]+=25;east_extra[GOODCORN]+=8; }
}

/* 1 if this year's rain at home counts as a drought, or a flood */
int home_drought() { return weather.rain[home_area()]<DROUGHTRAIN; }
int home_flood() { return weather.rain[home_area()]>FLOODRAIN; }

/* after the harvest: dry wind and floods take minerals from planted farms that don't have the C to hold them.
Returns how many farms lost some */
int weather_soil(struct farm* farms) {
    struct farm *farm_iter;
    int lost=0;
    if (!home_drought()&&!home_flood()) { return 0; }
    for (farm_iter=farms;farm_iter!=NULL;farm_iter=farm_iter->next_farm) {
        if (farm_iter->current_crop==FARMRESTING||farm_iter->minerals[MINERALCOUNT-1]>=SOILHOLD) { continue; }
        if (home_flood()) { add_mineral(farm_iter,0,-1); }
        else { add_mineral(farm_iter,rand_range(0,MINERALCOUNT-2),-1); }
        lost++;
    }
    return lost;
}

/* ═══ the barn ══════════════════════════════════════════════════════════ */

/*
The deeper end of the farm's money: crops you hold back to sell later, the price of land going up and down, a mortgage,
crop insurance, and what your seeds are made of. The screens for all of it are in townscreens.c.
*/

#define SEEDLOCI 4      /* genes for each thing a seed can be good at */
#define SEEDTRAITS 3
#define SEEDYIELD 0
#define SEEDDRY 1
#define SEEDTOUGH 2
#define SEEDMASK 4095
#define SEEDLINGS 6
#define INSURERS 5
#define LANDSTART 1750
#define LANDYEARS (GAMEYEARS+1800-LANDSTART)

const char* insurer_names[INSURERS]={ "Honest Abner's Crop Insurance","Three Cousins Mutual","The Rain or Shine Company","Prairie Handshake Insurance","Old Reliable (founded Tuesday)" };

struct seed { int side[2]; }; /* two copies of 12 genes, like everybody */

struct barn {
    int keep;               /* percent of the next harvest that goes in the barn */
    int loads[GOODCOUNT];   /* hundredths of a load in it */
    int sold[GOODCOUNT];    /* hundredths you sold since the last harvest. The town still has those next year */
    int land;               /* what land goes for, 100 is normal */
    int land_push;          /* how much it moved last year. People buy what's going up */
    int past_land[LANDYEARS];
    int worth;              /* what the crops on it say it should go for */
    int past_worth[LANDYEARS];
    int crowd;              /* 0 to 100: how many people are only buying to sell it again */
    int boom;               /* the last year the fever came up, or the year it broke */
    int lots,lot_paid;      /* lots you have in a town nobody built yet, and what you paid for them */
    int coins,coin_paid;    /* $10 gold coins under the floor */
    int debt;               /* what's left on the mortgage, in dollars */
    int rate;               /* tenths of a percent a year */
    int years;              /* payments left */
    int missed;
    int insured;            /* 1: the next harvest is */
    int insurer;            /* who with */
    int bred;               /* the last year you picked seeds */
    struct seed seeds[GOODCOUNT];
};
struct barn barn;

/* ─── seeds ─────────────────────────────────────────────────────── */

int new_seed_side() {
    int n,side=0;
    for (n=0;n<SEEDLOCI*SEEDTRAITS;n++) { if (rand_range(1,100)<=38) { side|=1<<n; } }
    return side;
}
int seed_pass(const struct seed* s) { int mask=rand_range(0,SEEDMASK);return (s->side[0]&mask)|(s->side[1]&~mask); }
struct seed cross_seeds(const struct seed* a,const struct seed* b) {
    struct seed out;
    out.side[0]=seed_pass(a);out.side[1]=seed_pass(b);
    if (rand_range(1,25)==1) { out.side[0]^=1<<rand_range(0,SEEDLOCI*SEEDTRAITS-1); }
    return out;
}
/* good copies out of 8 */
int seed_sum(const struct seed* s,int trait) {
    int n,sum=0;
    for (n=trait*SEEDLOCI;n<(trait+1)*SEEDLOCI;n++) { sum+=((s->side[0]>>n)&1)+((s->side[1]>>n)&1); }
    return sum;
}
/* how many genes have two different copies. Seeds with a lot of those grow better, and seeds saved from the same field too
many years in a row run out of them */
int seed_mixed(const struct seed* s) {
    int n,count=0;
    for (n=0;n<SEEDLOCI*SEEDTRAITS;n++) { count+=((s->side[0]>>n)&1)!=((s->side[1]>>n)&1); }
    return count;
}
/* percent more or less than plain seeds */
int seed_yield(const struct seed* s) { return keep_between((seed_sum(s,SEEDYIELD)-3)*2+seed_mixed(s)-5,-12,20); }
/* percent of a bad year's damage they get around */
int seed_dry(const struct seed* s) { return seed_sum(s,SEEDDRY)*7; }
int seed_tough(const struct seed* s) { return seed_sum(s,SEEDTOUGH)*8; }

const struct seed* crop_seed(struct crop* crop) {
    int good=good_for_crop(crop);
    return good==NOGOOD?NULL:&barn.seeds[good];
}

void barn_start() {
    int n;
    mem_set(&barn,0,sizeof(barn));
    barn.land=100;barn.worth=100;
    for (n=0;n<GOODCOUNT;n++) { barn.seeds[n].side[0]=new_seed_side();barn.seeds[n].side[1]=new_seed_side(); }
}

/* ─── holding crops back ────────────────────────────────────────── */

/* puts part of a farm's harvest in the barn. Returns the dollars you still get now */
int barn_fill(struct crop* crop,int profit) {
    int good=good_for_crop(crop),kept;
    if (!barn.keep||good==NOGOOD||profit<=0||crop->price<=0) { return profit; }
    kept=part_of(profit,barn.keep,100);
    barn.loads[good]+=part_of(kept,100,crop->price);
    return profit-kept;
}

/* ═══ graphs and the Year Report ════════════════════════════════════════ */

/*
How the market works:
- The whole county buys and sells. Townsfolk eat crops, and workshops buy them to make things: Corn goes into Whiskey,
  Wheat into Flour and then Bread, and so on. county.c has all of it. The town tries prices until what folks want matches
  what got grown, and that's the price you get.
- Rival farmers and your farms grow crops. That is the supply. The more farmhands in town, the more rival farms there are.
- Prices never go under 1/5 or over 3x the normal price. Merchants from the city ship crops in when they get way too pricey and buy up gluts.
- After every harvest rival farmers look at the prices. About half of them switch to whatever paid the best (price squared, so they really chase it).
  They always chase last year's price, so if everybody piles into Corn the Corn price crashes the next year.
- If food gets too expensive folks switch to other crops and people move away. Cheap food makes the town boom.
- The weather changes how much everybody harvests. economy.c has the rain all over the country and El Nino.
- Random events can mess with all of it (see county.c and events.c).
If you watch the graphs you can see where the rivals are going and plant the other thing.
*/

#define GRAPHYEARS 30
#define GRAPHROWS 11
#define GRAPHLEFT 350
#define GRAPHTOP 84
#define GRAPHW 420
#define GRAPHH 300
#define MAXCROPS 8
#define MAXNEWS 12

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
    struct county county;  /* everybody in town and everything they make */
};

const char* news_shortage[]={
    " ran low. People are lining up at the general store.",
    " ran short. The mayor is blaming the weather.",
    " cost a fortune. Grandma is hiding hers in the cellar.",
    " got so expensive that the bank takes sacks instead of money.",
    " ran out on every shelf in town. Riots are being considered."
};
const char* news_glut[]={
    " everywhere! The pigs are eating most of the crop.",
    " got cheap overnight. There's a pile outside the church.",
    " piled up everywhere. Kids are throwing some at each other.",
    " got so cheap that the general store gives some away with nails.",
    " went for less than the price of the barrel."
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

/* the county the planting screen reads its price guesses off of. There's only ever one game going */
struct county* guess_county=NULL;
struct market* guess_market=NULL; /* the game's town, for the Curves screen's machines */

struct market* create_market() {
    struct market *market=(struct market*)mem_alloc(sizeof(struct market));
    market->population=1000;
    market->growth=20;
    market->weather=100;
    weather_start();
    market->next_weather=harvest_from_rain(weather.next_rain[home_area()]);
    market->food_index=100;
    market->rival_total=36;
    market->news_count=0;
    market->history=NULL;
    mem_set(&market->county,0,sizeof(struct county));
    guess_county=&market->county;
    guess_market=market;
    return market;
}

/* headlines from before the harvest, like what Congress did. market_harvest puts them first */
int early_count=0;
char early_news[MAXNEWS][NEWSLEN];

/* "the Red Rock Ore Co.. Prices" only needs one of those */
void one_dot(char* text) {
    int n,at=0;
    for (n=0;text[n];n++) { if (text[n]!='.'||text[n+1]!='.'||text[n+2]=='.'||(n>0&&text[n-1]=='.')) { text[at++]=text[n]; } }
    text[at]='\0';
}
void add_early_news(const char* text) {
    int n;
    if (early_count>=MAXNEWS) { return; }
    for (n=0;text[n]!='\0'&&n<NEWSLEN-1;n++) { early_news[early_count][n]=text[n]; }
    early_news[early_count][n]='\0';
    early_count++;
}

void add_news(struct market* market,const char* part_1,const char* part_2,const char* part_3) {
    char whole[NEWSLEN*3];
    char* line;
    int n;
    if (market->news_count>=MAXNEWS) { return; }
    line=market->news[market->news_count++];
    /* NEWSLEN is long enough for the longest headline + crop name. Anything longer gets cut off */
    whole[0]='\0';
    text_add(whole,part_1);
    text_add(whole,part_2);
    text_add(whole,part_3);
    one_dot(whole);
    for (n=0;whole[n]!='\0'&&n<NEWSLEN-1;n++) { line[n]=whole[n]; }
    line[n]='\0';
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

/* the county works out who does what before the first year. Old saves that don't have a county do it when they load */
void market_settle(struct market* market,struct crop* crops) {
    struct crop *crop_iter;
    int good;
    town_level=LEVELONE;world_level=LEVELONE;
    county_settle(&market->county,crops,&market->population,&market->rival_total);
    bank_settle(&market->county,1800);
    for (crop_iter=crops;crop_iter!=NULL;crop_iter=crop_iter->next_crop) {
        good=good_for_crop(crop_iter);
        if (good==NOGOOD) { continue; }
        crop_iter->demand=bigger(1,(market->county.wanted[good]+50)/100);
        crop_iter->supply=crop_iter->rival_farms;
    }
}

/* you paid a job in town some dollars, or got paid by one when it's less than 0 */
void town_pay(int job,int dollars) {
    bank_player_pays(guess_county,job,dollars);
}

/* dollars at 1800 prices, at the prices in town this year */
int town_dollars(int dollars) {
    return part_of(dollars,town_level,LEVELONE);
}

/* and at the prices back east, for things that come from there */
int east_dollars(int dollars) {
    return part_of(dollars,world_level,LEVELONE);
}

/* the bank pays interest on your money, or charges it on what you owe, and you lose part of it when the bank fails.
It shows up in This Year */
int bank_interest(struct market* market,int money) {
    int lost=bank_player_lost(&market->county,money),interest;
    if (lost>0) { year_cost_add("Bank failure",lost); }
    interest=bank_player_interest(&market->county,money-lost);
    if (interest>0) { year_interest_add(interest); }
    if (interest<0) { year_cost_add("Bank interest",-interest); }
    return interest-lost;
}

/* about what a crop sells for if this many farms grow it, read off the town's demand curve. -1 before the first harvest */
int market_guess(struct crop* crop,int farms) {
    if (guess_county==NULL) { return -1; }
    return county_guess(guess_county,good_for_crop(crop),farms*100);
}

/* the headlines the county came up with, starting at first */
void add_county_news(struct market* market,int first) {
    int n;
    for (n=first;n<market->county.news_count;n++) { add_news(market,market->county.news[n],"",""); }
}

/* Every crop gets sold. The whole county's supply and demand set this year's prices */
/* Events such as hail already penalize individual farms via EFFECTHARVEST.
   Use the unmodified season here to avoid charging for them twice. */
int growing_percent=100;
void market_harvest(struct market* market,struct farm* farms,struct crop* crops,struct effect* effects,int year) {
    struct county *county=&market->county;
    struct crop *crop_iter;
    struct crop_year *new_year;
    int grown[GOODCOUNT],rival_grown[GOODCOUNT],demand_pct[GOODCOUNT];
    int crop_n=0,index_acc=0,old_price,rival_supply,good;

    market->news_count=0;
    for (crop_n=0;crop_n<early_count;crop_n++) { add_news(market,early_news[crop_n],"",""); }
    early_count=0;crop_n=0;
    growing_percent=market->next_weather;
    market->weather=effect_percent(effects,EFFECTWEATHER,ALLTARGETS,market->next_weather);
    /* next year gets decided now, all over the country. Only the Almanac knows */
    weather_plan();
    market->next_weather=harvest_from_rain(weather.next_rain[home_area()]);
    if (market->weather>=110) { add_news(market,"Great growing weather! Everybody harvested extra.","",""); }
    if (market->weather<=90) { add_news(market,"A rough growing season. Harvests came in light.","",""); }

    /* what every farm grew, in bushels. 100 bushels is a farm's worth */
    if (!county->settled) { market_settle(market,crops); }
    for (good=0;good<GOODCOUNT;good++) { grown[good]=0;rival_grown[good]=0;demand_pct[good]=100; }
    for (crop_iter=crops;crop_iter!=NULL;crop_iter=crop_iter->next_crop,crop_n++) {
        good=good_for_crop(crop_iter);
        if (good==NOGOOD) { continue; }
        rival_supply=effect_percent(effects,EFFECTRIVALS,crop_n,crop_iter->rival_farms*(market->weather+rand_range(-10,10)));
        if (effect_active(effects,EFFECTBUGS,crop_n)||effect_active(effects,EFFECTBLIGHT,crop_n)) { rival_supply/=2; }
        rival_grown[good]=rival_supply;
        grown[good]=rival_supply+player_farms_growing(farms,crop_n,effects)*(100-barn.keep)+barn.sold[good];
        demand_pct[good]=effect_percent(effects,EFFECTDEMAND,crop_n,100);
    }
    mem_set(barn.sold,0,sizeof(barn.sold));
    county->bessemer=(year>=BESSEMERYEAR);
    bank_before(county,year);
    county_year(county,crops,grown,rival_grown,demand_pct,market->population,year);
    if (year==BESSEMERYEAR) { county_news(county,"The first Bessemer converter fired up. Steel takes a lot less iron and coal to make now.","","",""); }
    bank_after(county,year);

    crop_n=0;
    for (crop_iter=crops;crop_iter!=NULL;crop_iter=crop_iter->next_crop) {
        old_price=crop_iter->price;
        good=good_for_crop(crop_iter);
        if (good!=NOGOOD) {
            crop_iter->price=old_price>0?(old_price*3+county->price[good]+2)/4:county->price[good];
            crop_iter->supply=bigger(1,(county->made[good]+50)/100);
            crop_iter->demand=bigger(1,(county->wanted[good]+50)/100);
        }
        if (effect_active(effects,EFFECTCRASH,crop_n)) { crop_iter->price=0; }
        /* next to what's normal at this year's prices, so plain inflation doesn't look like a shortage */
        index_acc+=crop_iter->price*100/((good!=NOGOOD)?normal_price(good):crop_iter->base_price*FARMPREMIUM/100);
        old_price=part_of(old_price,1000+county->bank.inflation,1000);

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
        crop_n++;
    }
    market->food_index=index_acc/crop_n;
    add_county_news(market,0);
}

/* ─── the cobweb ────────────────────────────────────────────────── */

#define COBODDS 3     /* out of 100 years one starts, when some crop is pricey enough */
#define COBYEARS 7
#define COBPRICEY 112 /* percent of normal it has to cost to get everybody going */
const int cob_most[COBYEARS]={ 8,14,21,27,32,36,40 }; /* the most percent the farms swing with this many years to go, so it calms down */

/* Every now and then all the rival farmers plant whatever was pricey last year, all at once. Then there's way too much of
it and the price drops, so next year nobody plants it and it's pricey again. On the supply and demand graph it goes around
like a spider web. It's only ever one crop, it can only swing so far, and it stops after a few years */
void cobweb_year(struct market* market,struct crop* crops) {
    struct economy *eco=&market->county.bank.eco;
    struct crop *crop,*picked=NULL;
    int good,pct,found=0,most;
    if (!market->county.past_count) { return; }
    if (!eco->cob_left) {
        if (rand_range(1,100)>COBODDS) { return; }
        for (crop=crops;crop!=NULL;crop=crop->next_crop) {
            good=good_for_crop(crop);
            if (good==NOGOOD||crop->rival_farms<4||market->county.price[good]*100/normal_price(good)<COBPRICEY) { continue; }
            if (rand_range(1,++found)==1) { picked=crop; }
        }
        if (picked==NULL) { return; }
        eco->cob_good=good_for_crop(picked);eco->cob_start=market->county.past_year[0];eco->cob_left=COBYEARS;
        eco->cob_farms=picked->rival_farms;eco->cob_count++;
        add_news(market,"Everybody saw the price of ",picked->name,", and now everybody wants to plant some.");
    }
    for (crop=crops;crop!=NULL&&good_for_crop(crop)!=eco->cob_good;crop=crop->next_crop) { }
    if (crop==NULL) { eco->cob_left=0;return; }
    eco->cob_left--;
    most=cob_most[eco->cob_left];
    pct=market->county.price[eco->cob_good]*100/normal_price(eco->cob_good);
    crop->rival_farms=bigger(part_of(eco->cob_farms,100+keep_between((pct-100)*2,-most,most),100),1);
    if (!eco->cob_left) { add_news(market,"The price of ",crop->name," should stop jumping up and down so much now."); }
}

/* People move in or out and switch jobs, rival farmers decide what to plant next year, and tastes change */
void market_plan_next_year(struct market* market,struct crop* crops) {
    struct county *county=&market->county;
    struct crop *crop_iter;
    int weight_sum=0,target,old_rivals,old_population=market->population,first_news=county->news_count,farms;

    /* the town grows about like it always did. Pricey food and hungry folks slow it down */
    market->growth=rand_range(10,30);
    if (market->food_index>150) { market->growth-=25;add_news(market,"Food is too expensive. People are moving away.","",""); }
    if (market->food_index<80) { market->growth+=10;add_news(market,"Food is cheap! The town is booming.","",""); }
    if (county_hungry(county)>15) {
        market->growth-=county_hungry(county);
        add_news(market,"People are going hungry. Some of them packed up and left.","","");
    }
    county_plan(county,market->growth,&market->population,&market->rival_total);
    add_county_news(market,first_news);

    /* high prices bring in new farmers with their farmhands, and low ones bust some */
    if (market->food_index>140) {
        farms=rand_range(1,3);
        market->rival_total+=farms;
        county_add_folks(county,JOBFARMHANDS,farms*county->farmhands_per_farm);
        add_news(market,"Food prices are so high new farmers are moving to town.","","");
    }
    if (market->food_index<70&&market->rival_total>10) {
        farms=rand_range(1,3);
        market->rival_total-=farms;
        county_add_folks(county,JOBFARMHANDS,-farms*county->farmhands_per_farm);
        add_news(market,"Food prices are so low some rival farmers went bust.","","");
    }
    market->population=county_total(county)/10;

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
        if (crop_iter->price>crop_iter->base_price*FARMPREMIUM/100*3/2&&rand_range(0,1)) { crop_iter->taste--; }
        if (crop_iter->price<crop_iter->base_price*FARMPREMIUM/100*2/3&&rand_range(0,1)) { crop_iter->taste++; }
        if (rand_range(1,12)==1) {
            crop_iter->taste+=rand_range(0,1)?2:-2;
            add_news(market,crop_iter->name,(crop_iter->taste>10)?" got popular in town, so people buy more.":" went out of style in town, so people buy less.","");
        }
        if (crop_iter->taste<4) { crop_iter->taste=4; }
        if (crop_iter->taste>20) { crop_iter->taste=20; }
    }
    county_tastes(county,crops);
    cobweb_year(market,crops);

    if (market->population/1000!=old_population/1000) {
        add_news(market,market->population>old_population?"The town grew past another 1000 people!":"The town shrank by another 1000 people.","","");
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
#define NOPOINT -999999 /* a year a line on a graph has nothing for */

/* A crop that showed up later has fewer years, so the years before it came are NOPOINT, and nothing gets drawn there */
int all_crop_history(struct crop* crops,int field,int* values,int* series_count) {
    int temp[GRAPHYEARS];
    struct crop *crop_iter;
    int count=0,most=0,i;
    for (crop_iter=crops,i=0;crop_iter!=NULL&&i<MAXCROPS;crop_iter=crop_iter->next_crop,i++) { most=bigger(most,crop_history(crop_iter,field,temp)); }
    *series_count=0;
    while (crops!=NULL&&*series_count<MAXCROPS) {
        count=crop_history(crops,field,temp);
        for (i=0;i<most;i++) { values[*series_count*most+i]=(i<most-count)?NOPOINT:temp[i-(most-count)]; }
        (*series_count)++;
        crops=crops->next_crop;
    }
    return most;
}

int market_history(struct market* market,int field,int* out) {
    struct market_year *year_iter=market->history;
    int count=0,i;
    /* your money only goes back to when you got here. The town goes back before that */
    while (year_iter!=NULL&&count<GRAPHYEARS&&(field!=FIELDMONEY||year_iter->year>=1800)) { count++;year_iter=year_iter->next_year; }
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
        if (values[i]==NOPOINT) { continue; }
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
                if (values[series*point_count+i]==NOPOINT) { continue; }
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

/* bushels as loads with one number after the dot, like 12.3. With with_sign it gets a + when it's more than 0 */
/* "2.9" for 29, "-0.4" for -4 */
void text_add_tenths(char* text,int tenths) {
    if (tenths<0) { text_add(text,"-");tenths=-tenths; }
    text_add_int(text,tenths/10);text_add(text,".");text_add_int(text,tenths%10);
}

void loads_text(char* out,int bushels,int with_sign) {
    char num_buf[12];
    out[0]='\0';
    if (bushels<0) { text_add(out,"-");bushels=-bushels; } else if (with_sign&&bushels>0) { text_add(out,"+"); }
    bushels=(bushels+5)/10; /* tenths of a load */
    int_to_str(bushels/10,num_buf);
    text_add(out,num_buf);
    text_add_char(out,'.');
    text_add_char(out,(char)('0'+bushels%10));
}

/* prints text in the current language and spaces after it out to width. Always at least one space */
void print_column(const char* text,int width) {
    int len=say(text);
    do { say(" "); } while (++len<width);
}

void print_raw_column(const char* text,int width) {
    int len=print_text(text);
    do { print_text(" "); } while (++len<width);
}

void print_percent_column(int value,int width) {
    int len=print_int(value);
    len+=print_text("%");
    do { print_text(" "); } while (++len<width);
}

/* what happened to a good's price since last year, like +5 or -12 */
void price_change_text(char* out,int now,int before) {
    out[0]='\0';
    if (now>before) { text_add_char(out,'+'); }
    text_add_int(out,now-before);
}

void print_goods_table(struct county* county) {
    char text[20];
    int good,n;
    say("\nEverything bought and sold in town this year. Loads, and $ a load\n");
    print_column("Good",16);print_column("Price",8);print_column("Normal",8);print_column("Made",9);print_column("Wanted",9);print_column("Shipped",9);say("+/-\n");
    for (n=0;n<GOODCOUNT;n++) {
        good=good_order[n];
        if (!county->have[good]) { continue; }
        print_column(good_table[good].name,16);
        text[0]='\0';text_add_char(text,'$');text_add_int(text,county->price[good]);print_raw_column(text,8);
        print_percent_column(county->price[good]*100/normal_price(good),8);
        loads_text(text,county->made[good],0);print_raw_column(text,9);
        loads_text(text,county->wanted[good],0);print_raw_column(text,9);
        loads_text(text,county->shipped[good],1);print_raw_column(text,9);
        price_change_text(text,county->price[good],county->last_price[good]);print_text(text);
        say("\n");
    }
    say("Shipped is what merchants from the city brought in (+) or bought up and took away (-).\n");
}

void print_townsfolk_table(struct county* county) {
    char text[20];
    int n,row;
    say("\nEvery job in town and how it's doing\n");
    print_column("Job",16);print_column("People",8);print_column("Pay",7);print_column("Fed",7);print_column("Fun",7);print_column("Moved",8);say("Busy\n");
    for (row=0;row<JOBCOUNT;row++) {
        n=job_order[row];
        if (county->people[n]<10&&!(is_workshop(n)&&county->open[n])) { continue; }
        print_column(job_table[n].name,16);
        text[0]='\0';text_add_int(text,county->people[n]/10);print_raw_column(text,8);
        print_percent_column(county->pay[n],7);
        print_percent_column(county->fed[n],7);
        print_percent_column(county->fun[n],7);
        text[0]='\0';
        if (county->moved[n]>=10) { text_add_char(text,'+'); }
        if (county->moved[n]>=10||county->moved[n]<=-10) { text_add_int(text,county->moved[n]/10); }
        print_raw_column(text,8);
        if (is_workshop(n)) { print_int(county->run[n]);print_text("%"); }
        say("\n");
    }
    say("Pay is what they made for every $100 it costs them to live. Fun is how many of the nice things they could afford.\n");
    say("Busy is how hard the workshop ran. Workshops slow down when what they make sells for less than what it's made of.\n");
}

/* which good the Curves screen shows */
#define MACHINECOUNT 5 /* the machines the makers in town make, economy.c's recipes */
#define THINGCOUNT (GOODCOUNT+MACHINECOUNT) /* every good, then every machine. The Curves screen has a page for each */
#define ICONCODE 100 /* clicking a good's picture on the Year Report's Curves gives ICONCODE plus which one */
#define CURVEICONCODE (VIEWCODE-61) /* and in the Market tab, CURVEICONCODE minus which one */

struct crop* shown_crops=NULL; /* the crops on the last graph, for what a farm gets paid */
int curve_good=GOODCORN; /* the page the Curves screen is on, a good or GOODCOUNT and up for a machine */

/* the goods page is in economy.c, after the machines */
void print_curve_table(struct county* county);
int gui_curve_graph(struct county* county);
int curve_spot_pick(int code);

/* moves the Curves screen to the next good in town, or the one before with step -1 */
/* how much folks care what it costs */
const char* give_about(int good) {
    if (good_table[good].tier==TIERINPUT) { return "Derived demand. Workshops buy it to make things, so demand depends on what those sell for."; }
    return give_text[good_table[good].give];
}

void print_crop_land(struct crop* crops,int year);
void print_market_graph(struct market* market,struct crop* crops,int graph) {
    int values[MAXCROPS*GRAPHYEARS];
    char symbols[MAXCROPS+1];
    struct crop *crop_iter;
    int series=0,count=0,max_val=1;

    for (crop_iter=crops;crop_iter!=NULL&&series<MAXCROPS;crop_iter=crop_iter->next_crop) {
        symbols[series]=crop_iter->name[0];
        if (crop_iter->supply>max_val) { max_val=crop_iter->supply; }
        if (crop_iter->demand>max_val) { max_val=crop_iter->demand; }
        series++;
    }

    switch (graph) {
        case 2: {
            say("\nCrop Prices (each crop is its first letter, * is more than one)\n");
            count=all_crop_history(crops,FIELDPRICE,values,&series);
            print_ascii_graph(values,series,count,symbols,first_graph_year(market,count),"$");
            break;
        }
        case 3: { print_curve_table(&market->county);break; }
        case 4: {
            print_crop_land(crops,history_year);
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
        case 8: { print_goods_table(&market->county);break; }
        case 9: { print_townsfolk_table(&market->county);break; }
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
    if (!watching) { print_year_summary(year,money); }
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

int graph_high=GRAPHH; /* the goods page makes its graph shorter for a while, to fit all the icons under it */

int graph_y(int value,int low,int high) {
    return GRAPHTOP+graph_high-1-(value-low)*(graph_high-1)/(high-low);
}

int graph_least=1; /* graphs that start in 1800 have room for this many years, so they don't squeeze together as the years go by */

int graph_x(int i,int point_count) {
    if (point_count<graph_least) { point_count=graph_least; }
    return GRAPHLEFT+((point_count>1)?i*(GRAPHW-1)/(point_count-1):0);
}

void gui_graph_frame(int low,int high,int tick,const char* title,const char* unit,int first_year,int point_count) {
    int value,y,x,label_x,year,year_step,label_step;
    char num_buf[12];

    graph_least=(first_year==1800&&point_count>0)?GRAPHYEARS:1;
    if (point_count<graph_least) { point_count=graph_least; }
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
    if (point_count>2) {
        /* a dotted line every 5 or 10 years, with the year under it if it has room. Long graphs only label every 20 */
        year_step=(point_count<=21)?5:10;
        label_step=(point_count<=60)?year_step:20;
        for (year=first_year+1;year<first_year+point_count-1;year++) {
            if (year%year_step!=0) { continue; }
            x=graph_x(year-first_year,point_count);
            for (y=GRAPHTOP+2;y<GRAPHTOP+GRAPHH-1;y+=4) { gfx_put_pixel(x,y,BLUE); }
            gfx_vline(x,GRAPHTOP+GRAPHH,GRAPHTOP+GRAPHH+3,WHITE);
            if (year%label_step==0&&x>GRAPHLEFT+48&&x<GRAPHLEFT+GRAPHW-56) {
                int_to_str(year,num_buf);
                gfx_draw_string(x-16,GRAPHTOP+GRAPHH+5,num_buf,GRAY);
            }
        }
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
            if (values[series*point_count+i]==NOPOINT) { continue; }
            x=graph_x(i,point_count);
            y=graph_y(values[series*point_count+i],low,high);
            if (i>0&&values[series*point_count+i-1]!=NOPOINT) { gfx_line(last_x,last_y,x,y,colors[series]); }
            gfx_rect_fill(x-1,y-1,3,3,colors[series]);
            last_x=x;last_y=y;
        }
    }
}

/* returns the y of its last line */
int gui_crop_legend(struct crop* crops,int y) {
    int x=GRAPHLEFT;
    while (crops!=NULL) {
        if (x+12+8*(int)my_strlen(tr(crops->name))>SCREENW-UILEFT) { x=GRAPHLEFT;y+=12; }
        gfx_rect_fill(x,y,8,8,crops->color);
        x=gfx_draw_string(x+12,y,crops->name,crops->color)+16;
        crops=crops->next_crop;
    }
    return y;
}

/* the pies of what's planted where, in tabs.c */
void gui_crop_land(struct crop* crops,int year);
/* and these are in tabs.c */
void gui_population(struct market* market);
void gui_your_money(struct market* market);
void gui_food_prices(struct market* market,struct crop* crops);

/* the Year Report has these views. This Year is the summary, and the rest are graphs */
#define REPORTVIEWS 10
#define VIEWTHISYEAR 2
int watch_report_view=VIEWTHISYEAR;
#define VIEWGOODS 9
#define VIEWTOWNSFOLK 10
#define VIEWLAND 5
#define VIEWCURVES 4 /* Supply & Demand, in economy.c */
const char* report_labels[REPORTVIEWS]={ "Continue","This Year","Crop Prices","Supply & Demand","Crop Land","Population","Your Money","Food Prices","Goods","Jobs" };

/* headlines and ongoing effects, wrapped to fit. Returns the y under them */
int gui_headlines(struct market* market,struct crop* crops,struct effect* effects,int x,int y,int chars,int max_y) {
    char effect_text[200];
    int n;
    if (market->news_count>0&&y<max_y) { gfx_draw_string(x,y,"Headlines",WHITE);y+=14; }
    for (n=0;n<market->news_count&&y<max_y;n++) {
        if (y+12*wrapped_lines(market->news[n],chars)>max_y) { break; }
        y=gfx_draw_wrapped(x+8,y,chars,market->news[n],YELLOW);
    }
    if (effects!=NULL&&y<max_y-16) { y+=4;gfx_draw_string(x,y,"Ongoing",WHITE);y+=14; }
    for (;effects!=NULL&&y<max_y;effects=effects->next_effect) {
        effect_description(effect_text,effects,crops);
        if (y+12*wrapped_lines(effect_text,chars)>max_y) { break; }
        y=gfx_draw_wrapped(x+8,y,chars,effect_text,CYAN);
    }
    return y;
}

/* ─── GUI tables ────────────────────────────────────────────────── */

#define TABLEX 295
#define TABLEROW 13

/* text in the current language, cut down to chars so it stays in its column */
void draw_cut(int x,int y,const char* text,int chars,unsigned int color) {
    char cut[24];
    const char *translated=tr(text);
    int n;
    for (n=0;n<chars&&n<23&&translated[n]!='\0';n++) { cut[n]=translated[n]; }
    cut[n]='\0';
    gfx_draw_raw(x,y,cut,color);
}

void draw_percent(int x,int y,int value,unsigned int color) {
    char text[16];
    text[0]='\0';
    text_add_int(text,value);
    text_add_char(text,'%');
    gfx_draw_raw(x,y,text,color);
}

/* every good in town, its price, and how much got made and wanted. Returns the y under it */
int gui_goods_table(struct county* county) {
    const int column[7]={ 0,120,176,240,304,368,432 };
    const char* headers[7]={ "Good","Price","Normal","Made","Wanted","Shipped","+/-" };
    char text[20];
    int good,n,y=GRAPHTOP,pct;
    unsigned int color;

    gfx_draw_string(TABLEX,GRAPHTOP-15,"Everything bought and sold in town this year",WHITE);
    for (n=0;n<7;n++) { draw_cut(TABLEX+column[n],y,headers[n],(n==0)?14:7,GRAY); }
    y+=TABLEROW+2;
    for (n=0;n<GOODCOUNT;n++) {
        good=good_order[n];
        if (!county->have[good]) { continue; }
        draw_cut(TABLEX,y,good_table[good].name,14,good_table[good].color);
        text[0]='\0';text_add_char(text,'$');text_add_int(text,county->price[good]);
        gfx_draw_raw(TABLEX+column[1],y,text,WHITE);
        pct=county->price[good]*100/normal_price(good);
        color=(pct>=150)?ORANGE:(pct<=60)?CYAN:WHITE;
        draw_percent(TABLEX+column[2],y,pct,color);
        loads_text(text,county->made[good],0);gfx_draw_raw(TABLEX+column[3],y,text,WHITE);
        loads_text(text,county->wanted[good],0);gfx_draw_raw(TABLEX+column[4],y,text,WHITE);
        if (county->shipped[good]/10!=0) {
            loads_text(text,county->shipped[good],1);
            gfx_draw_raw(TABLEX+column[5],y,text,(county->shipped[good]>0)?ORANGE:CYAN);
        }
        price_change_text(text,county->price[good],county->last_price[good]);
        gfx_draw_raw(TABLEX+column[6],y,text,(county->price[good]>county->last_price[good])?GREEN:(county->price[good]<county->last_price[good])?RED:GRAY);
        y+=TABLEROW;
    }
    y=gfx_draw_wrapped(TABLEX,y+4,60,"In loads, and $ a load. Shipped is what merchants from the city brought in (+) or bought up and took away (-).",GRAY);
    return y;
}

unsigned int job_color(int job) {
    if (job_table[job].makes!=NOGOOD) { return good_table[job_table[job].makes].color; }
    if (job==JOBFARMHANDS) { return YELLOW; }
    if (job==JOBSHOPKEEPERS) { return GREEN; }
    if (job==JOBRICHFOLKS) { return GOLD; }
    return GRAY;
}

/* every job in town and how it's doing. Returns the y under it */
int gui_townsfolk_table(struct county* county) {
    const int column[7]={ 0,120,176,232,288,344,408 };
    const char* headers[7]={ "Job","People","Pay","Fed","Fun","Moved","Busy" };
    char text[20];
    int n,row,y=GRAPHTOP;

    text[0]='\0';text_add_int(text,county_total(county)/10);
    gfx_draw_raw(gfx_draw_string(TABLEX,GRAPHTOP-15,"Every job in town. Population:",WHITE)+8,GRAPHTOP-15,text,YELLOW);
    for (n=0;n<7;n++) { draw_cut(TABLEX+column[n],y,headers[n],(n==0)?14:6,GRAY); }
    y+=TABLEROW+2;
    for (row=0;row<JOBCOUNT;row++) {
        n=job_order[row];
        if (county->people[n]<10&&!(is_workshop(n)&&county->open[n])) { continue; }
        draw_cut(TABLEX,y,job_table[n].name,14,job_color(n));
        text[0]='\0';text_add_int(text,county->people[n]/10);
        gfx_draw_raw(TABLEX+column[1],y,text,WHITE);
        draw_percent(TABLEX+column[2],y,county->pay[n],(county->pay[n]<80)?RED:(county->pay[n]>130)?GREEN:WHITE);
        draw_percent(TABLEX+column[3],y,county->fed[n],(county->fed[n]<90)?RED:WHITE);
        draw_percent(TABLEX+column[4],y,smaller(county->fun[n],999),WHITE);
        if (county->moved[n]>=10||county->moved[n]<=-10) {
            text[0]='\0';
            if (county->moved[n]>0) { text_add_char(text,'+'); }
            text_add_int(text,county->moved[n]/10);
            gfx_draw_raw(TABLEX+column[5],y,text,(county->moved[n]>0)?GREEN:RED);
        }
        if (is_workshop(n)) { draw_percent(TABLEX+column[6],y,county->run[n],(county->run[n]<50)?ORANGE:WHITE); }
        y+=TABLEROW;
    }
    y=gfx_draw_wrapped(TABLEX,y+4,60,"Pay is what they made for every $100 it costs them to live. Fun is how many of the nice things they could afford. Busy is how hard the workshop ran.",GRAY);
    return y;
}

/* ─── the Curves screen ─────────────────────────────────────────── */

int curve_x(int bushels,int most) {
    return GRAPHLEFT+part_of(keep_between(bushels,0,most),GRAPHW-1,bigger(most,1));
}

/* a dot for every point, joined up in order */
void draw_points(const int* bushels,const int* prices,int count,int most,int top,unsigned int color,int dot) {
    int n,x,y,last_x=0,last_y=0;
    for (n=0;n<count;n++) {
        x=curve_x(bushels[n],most);
        y=graph_y(keep_between(prices[n],0,top),0,top);
        if (n>0) { gfx_line(last_x,last_y,x,y,color); }
        gfx_rect_fill(x-dot/2,y-dot/2,dot,dot,color);
        last_x=x;last_y=y;
    }
}

/* the smallest of 1, 2, 5, 10, 20, 50 and so on that's at least at_least */
int nice_step(int at_least) {
    int step=1;
    while (1) {
        if (step>=at_least) { return step; }
        if (step*2>=at_least) { return step*2; }
        if (step*5>=at_least) { return step*5; }
        step*=10;
    }
}

/* a value up the side of a graph from low to high, for when the graph isn't years across */
void axis_labels(int low,int high,int tick,const char* unit) {
    int value,y,x;
    char num_buf[16];
    for (value=low;value<=high;value+=tick) {
        y=graph_y(value,low,high);
        for (x=GRAPHLEFT;x<GRAPHLEFT+GRAPHW;x+=4) { gfx_put_pixel(x,y,BLUE); }
        int_to_str(value,num_buf);text_add(num_buf,unit);
        gfx_draw_raw(GRAPHLEFT-8-8*(int)my_strlen(num_buf),y-4,num_buf,WHITE);
    }
}

/* across the bottom, from low to high */
void bottom_labels(int low,int high,const char* unit,const char* name) {
    int n,x,y;
    char num_buf[16];
    for (n=0;n<=4;n++) {
        x=GRAPHLEFT+n*(GRAPHW-1)/4;
        for (y=GRAPHTOP;y<GRAPHTOP+GRAPHH;y+=4) { gfx_put_pixel(x,y,BLUE); }
        num_buf[0]='\0';if (unit[0]=='$') { text_add(num_buf,"$"); }
        text_add_int(num_buf,low+(high-low)*n/4);
        if (unit[0]!='$') { text_add(num_buf,unit); }
        gfx_draw_raw(x-((n==4)?8*(int)my_strlen(num_buf):0),GRAPHTOP+GRAPHH+5,num_buf,WHITE);
    }
    /* between the first two numbers, if it has one */
    if (name[0]!='\0') { gfx_draw_string(GRAPHLEFT+24,GRAPHTOP+GRAPHH+5,name,GRAY); }
}

int scatter_x(int value,int low,int high) {
    return GRAPHLEFT+part_of(keep_between(value,low,high)-low,GRAPHW-1,bigger(high-low,1));
}

/* where a number goes on a scale from low to high that's 4 nice steps, with the step in tick */
void nice_range(int lowest,int highest,int* low,int* high,int* tick) {
    *tick=nice_step(bigger((highest-lowest+3)/4,1));
    *low=(lowest<0)?-((-lowest+*tick-1)/(*tick)*(*tick)):lowest/(*tick)*(*tick);
    *high=*low+*tick*4;
    while (*high<highest) { *high+=*tick; }
}

int graph_note(int y,const char* text,unsigned int color) {
    return gfx_draw_wrapped(GRAPHLEFT,y,52,text,color);
}

int legend_item(int x,int y,unsigned int color,const char* label) {
    gfx_rect_fill(x,y,8,8,color);
    return gfx_draw_string(x+12,y,label,color)+16;
}

/* one of the graphs, with the headlines under it. view is the same as the Year Report's buttons, 3 and up */
void gui_market_graph(struct market* market,struct crop* crops,struct effect* effects,int view) {
    int values[MAXCROPS*GRAPHYEARS];
    unsigned int colors[MAXCROPS];
    struct crop *crop_iter;
    int n,count=0,series=0,news_y=GRAPHTOP+GRAPHH+40;

    switch (view) {
        case 3: {
            count=all_crop_history(crops,FIELDPRICE,values,&series);
            for (crop_iter=crops,n=0;crop_iter!=NULL&&n<MAXCROPS;crop_iter=crop_iter->next_crop) { colors[n++]=crop_iter->color; }
            gui_line_graph(values,series,count,colors,"Crop Prices","$",first_graph_year(market,count));
            news_y=bigger(news_y,gui_crop_legend(crops,GRAPHTOP+GRAPHH+20)+18);
            break;
        }
        case VIEWLAND: { gui_crop_land(crops,history_year);return; }
        case 6: { gui_population(market);return; }
        case 7: { gui_your_money(market);return; }
        case VIEWGOODS: { news_y=bigger(news_y,gui_goods_table(&market->county)+8);break; }
        case VIEWTOWNSFOLK: { news_y=bigger(news_y,gui_townsfolk_table(&market->county)+8);break; }
        case VIEWCURVES: { shown_crops=crops;gui_curve_graph(&market->county);return; } /* takes up the whole side */
        default: { gui_food_prices(market,crops);return; }
    }
    /* to the right of the buttons, since there can be a lot of buttons */
    gui_headlines(market,crops,effects,TABLEX,news_y,57,UIHINTY-8);
}

/* in a Just Watch game, under the report buttons */
void gui_watch_buttons() {
    if (!watching||watch_final) { return; }
    add_plain_button(UILEFT,UITOP+REPORTVIEWS*UIROW,UIBUTTONW/2-4,UIBUTTONH,"Skip to End",ANSEND,0);
    add_plain_button(UILEFT+UIBUTTONW/2+4,UITOP+REPORTVIEWS*UIROW,UIBUTTONW/2-4,UIBUTTONH,"Main Menu",ANSMENU,0);
}

void gui_market_report(struct market* market,struct crop* crops,struct effect* effects,int view) {
    int n,y,row=0;

    if (!gfx_ready()) { return; }
    ui_screen("Year Report",YELLOW);
    for (n=0;n<REPORTVIEWS;n++) {
        if(watching&&(n==6||(watch_final&&n==0))) { continue; }
        add_button(UILEFT,UITOP+row++*UIROW,UIBUTTONW,UIBUTTONH,(char*)(n==0?(watching?"Next Year":"Back"):watching&&n==1?"World news":report_labels[n]),n+1,0,view==n+1);
    }

    if (view==VIEWTHISYEAR) {
        /* everything that happened this year, then what folks in town are talking about */
        y=watching?UITOP:gui_year_summary(&this_year,UINOTEX+15,UITOP,UIHINTY-8,57);
        gui_headlines(market,crops,effects,UINOTEX+15,y,56,UIHINTY-8);
        if (watching) {
            ui_hint(watch_final?"Explore the final year. Click Finish below to leave.":"Click Next Year or hold Enter to advance. Your current chart or map stays open.");
        } else {
            ui_hint("The buttons on the left show graphs of how things have been going.");
        }
        gui_watch_buttons();
        return;
    }
    gui_market_graph(market,crops,effects,view);
    gui_watch_buttons();
}

void market_report_menu(struct market* market,struct crop* crops,struct effect* effects,int money,int year,int* ans) {
    char prompt[500];
    int view=watching?watch_report_view:VIEWTHISYEAR;

    print_market_report(market,crops,effects,year,money);
    /* skipping to the end, it only stops long enough to show the year */
    if (watching&&watch_to_end) {
        gui_market_report(market,crops,effects,view);
        ui_keep_alive();
        free_buttons();
        return;
    }
    options_prompt(prompt,report_labels,REPORTVIEWS);
    if (watching) {
        /* "1-Continue, ... 10-Jobs. Enter for the next year, end to skip to the end, menu for the main menu: " */
        prompt[my_strlen(prompt)-my_strlen(tr("What do"))-2]='\0';
        text_add(prompt,tr("Enter for the next year, end to skip to the end, menu for the main menu"));text_add(prompt,": ");
    }
    gui_market_report(market,crops,effects,view);
    if (watching&&watch_tab!=TABHOME&&but_iter) {
        watch_refreshing=1;
        ui_show_tab(watch_tab);
        watch_refreshing=0;
    }
    say(prompt);
    *ans=0;

    while (*ans!=1) {
        ui_wait(ans);
        if (*ans==1) { if (watching) { watch_report_view=view; } break; }
        if (*ans==ANSEND) { watch_to_end=1;break; }
        if (*ans==ANSMENU) { watch_quit=1;break; }
        /* a good's picture, or its number typed in */
        if (*ans>=ICONCODE&&*ans<ICONCODE+THINGCOUNT) { curve_good=*ans-ICONCODE;*ans=VIEWCURVES; }
        if (curve_spot_pick(*ans)) { *ans=view==VIEWLAND?VIEWLAND:VIEWCURVES; }
        if (*ans>REPORTVIEWS||*ans<0||(watching&&*ans==7)) {
            feedback_update("That number isn't one of the choices.\n");
        } else {
            view=*ans;
            if (view==VIEWTHISYEAR) { print_year_summary(year,money); } else { print_market_graph(market,crops,view-1); }
            free_buttons();
            gui_basic_utils(money,year);
            gui_market_report(market,crops,effects,view);
        }
        *ans=0;
        say(prompt);
    }
    free_buttons();
}

/* ═══ things you can buy ════════════════════════════════════════════════ */

/* ═══ roads, rivers and rails ═══════════════════════════════════════════ */

/*
How a harvest gets to the city, and what that costs. Everything here is in hundredths of a dollar for one farm's harvest,
at 1800 prices, so it can be next to the price of a crop.
- Routes: a wagon road back east, flatboats down the river to New Orleans, steamboats, the canal to Lake Erie, and the
  railroad. Each one opens in its own year, a little different every game, and some years a route is shut.
- Part of what a route costs is fuel or feed: corn for horses and mules, timber, coal, and gasoline at the very end.
  That part goes up and down with what those cost in town.
- Your team hauls the harvest to the landing, or all the way back east on the wagon road: horses, oxen, mules, a steam
  wagon or a motor wagon. Steam and motor wagons get better every year after they come out.
- A crop sells for the most it can: the town price, or the city price after the freight and whatever spoils on the way.
- Merchants ship things in and out of town past a price band. The band is as wide as freight makes it: 180% and 60% of
  the price back east in 1800, and narrower as the cheapest way gets cheaper.
trade.c runs the year and the events, and tabs.c has the Shipping screens.
*/

#define FREIGHTYEARS GAMEYEARS
#define ROUTES 5
#define ROUTEWAGON 0
#define ROUTEFLATBOAT 1
#define ROUTESTEAMBOAT 2
#define ROUTECANAL 3
#define ROUTERAIL 4
#define NOROUTE -1
#define SHIPBEST 0          /* freight.how: the best way for every crop */
#define SHIPTOWN 1          /* sell it all in town */
#define SHIPROUTE 2         /* 2 and up: always this route, when it beats the town price */
#define TEAMS 5
#define HORSEMOST 12
#define TEAMHORSES 0
#define TEAMOXEN 1
#define TEAMMULES 2
#define TEAMSTEAM 3
#define TEAMMOTOR 4
#define PROPANEODDS 3 /* out of 1000 games, how many have a jug that starts hissing */
#define FUELS 4
#define FUELCORN 0
#define FUELTIMBER 1
#define FUELCOAL 2
#define FUELGAS 3
#define FUELBOAT 4          /* a route whose fuel is timber before the woods run out and coal after */
#define ROADTOLLS 500       /* inns and tolls on the wagon road */
#define ROADHAULS 9         /* the wagon road back east is this many hauls to the landing */
#define REFCOST 1850        /* the cheapest way in 1800: a flatboat and the haul to the river */
#define BANDIN 80
#define BANDOUT 40
#define BANDLOW 40          /* the band never gets narrower than 40% of 1800's, or wider than 125% */
#define BANDHIGH 125
#define RAILNAMES 12
#define MOTORNAMES 6
#define SPOILCROPS 10
#define CITYDEPTH 4         /* percent less the city pays for every harvest of the same crop you already shipped this year */

struct route_info {
    const char* name;
    int cost;          /* in 1800, before fuel */
    int fuel_pct;      /* how much of that is fuel or feed */
    int fuel;
    int weeks;         /* on the way */
    int risk;          /* tenths of a percent of the harvest lost on the way, in a normal year */
    unsigned int color;
};

const struct route_info route_table[ROUTES]={
    { "Wagon road",ROADTOLLS,0,FUELCORN,5,10,BROWN },
    { "Flatboat",1500,40,FUELTIMBER,8,60,ORANGE },
    { "Steamboat",1300,40,FUELBOAT,2,15,WHITE },
    { "Canal",700,25,FUELCORN,3,10,CYAN },
    { "Railroad",600,30,FUELBOAT,1,5,YELLOW }
};

struct team_info {
    const char* name;
    int haul;          /* to the landing, in 1800 */
    int fuel_pct;
    int fuel;
    int weeks;         /* slower than horses */
    int price;         /* dollars at 1800 prices */
    int start;         /* percent of the haul in the first year it's sold. Steam and motor wagons get better */
    int better;        /* percent less every year after that */
    const char* about;
};

const struct team_info team_table[TEAMS]={
    { "Horses",350,60,FUELCORN,0,8,100,0,"Quick and steady. They eat a lot of corn." },
    { "Oxen",280,60,FUELCORN,1,6,100,0,"Cheap to feed, slow as molasses. A week longer on the way." },
    { "Mules",320,60,FUELCORN,0,10,100,0,"Stubborn, but they don't get sick or stolen as much." },
    { "Steam Wagon",320,60,FUELCOAL,0,60,120,3,"Burns coal and scares the neighbors. Gets better every year." },
    { "Motor Wagon",300,50,FUELGAS,0,90,150,8,"Runs on gasoline and breaks down a lot. Gets better fast." }
};

const char* fuel_names[FUELS]={ "Corn","Timber","Coal","Gasoline" };

/* tenths of a percent of a harvest that spoils every week on the way, for the crops in crop order */
const int spoil_rates[SPOILCROPS]={ 5,5,50,20,5,120,2,10,30,5 };

const char* rail_first[RAILNAMES]={ "Great Muskrat","Prairie Molasses","Thunder Bucket","Pickle Junction","Great Lakes Gravy","Big Turnip",
    "Hog Valley","Grand Doodle","Upper Sassafras","Fiddlesticks","Pumpkin Ridge","Mighty Walrus" };
const char* rail_last[RAILNAMES]={ "and Western","Line","and Gulf","Air Line","and Southern","Short Line","Express","and Pacific",
    "Railway","Central","and Northern","Fast Freight" };
const char* motor_names[MOTORNAMES]={ "Puttering Brothers","Zephyr Horseless Carriage","Dingle and Sons","Clatterbuck","Wheezy Motor","Sputter-Kelley" };

struct freight {
    int how;               /* SHIPBEST, SHIPTOWN, or SHIPROUTE and a route */
    int team;
    int horses;            /* how many you own. Two of them pull the wagon, when that's your team */
    int grange;            /* 1 once you've joined. Your railroad freight costs 15% less */
    int road_year;         /* the National Road gets here */
    int erie_year;         /* the Erie Canal opens in New York. 0 if it never does */
    int canal_vote;        /* your state votes to build a canal. 0 if it doesn't */
    int canal_year;        /* and it opens */
    int canal_gone;        /* the year the railroad bought the canal and shut it */
    int steam_year;        /* steamboats on your river */
    int coal_year;         /* the woods by the river run out, so steamboats and trains burn coal */
    int flat_last;         /* the last year anybody builds a flatboat */
    int rail_year;         /* the railroad gets here */
    int rail2_year;        /* a second one, and a rate war. 0 if not */
    int trust_year;        /* the railroads join up and charge more. 0 if not */
    int granger_year;      /* your state limits what railroads charge. 0 if not */
    int icc_year;          /* so does Congress */
    int reefer_year;       /* refrigerator cars */
    int steamwagon_year;
    int motor_year;
    int paved_year;        /* the roads get paved for motor wagons */
    int markup;            /* percent of its costs the railroad charges */
    int rail_name;         /* rail_first and rail_last, picked once */
    int rail2_name;
    int motor_name;
    int river_closed;      /* the river is shut through this year */
    int canal_closed;      /* the canal is shut through this year */
    int gas;               /* percent of normal for gasoline */
    int epizootic;         /* the year the horses all got sick */
    int fuel[FUELS];       /* this year's fuel and feed in percent of normal */
    int extra[ROUTES];     /* percent more a route costs this year, from low water and snow */
    int team_extra;        /* percent more your team costs this year */
    int delay;             /* weeks late this year */
    int shipped[ROUTES];   /* dollars of harvest that went this way this year */
    int lost;              /* dollars of it lost on the way */
    int past_cost[ROUTES][FREIGHTYEARS]; /* what it cost, 0 when it wasn't running */
    int past_band[FREIGHTYEARS];         /* the merchants' band in percent of 1800's */
};

struct freight freight;

int sold_by=NOROUTE; /* how the last crop_sale went: a route, or NOROUTE for in town */

/* ─── when things open ──────────────────────────────────────────── */

int river_open(int year) { return freight.river_closed<year; }

int route_open(int route,int year) {
    switch (route) {
        case ROUTEFLATBOAT: { return year<=freight.flat_last&&river_open(year); }
        case ROUTESTEAMBOAT: { return year>=freight.steam_year&&river_open(year); }
        case ROUTECANAL: {
            if (freight.canal_year==0||freight.erie_year==0) { return 0; }
            if (freight.canal_gone>0&&year>=freight.canal_gone) { return 0; }
            return year>=freight.canal_year&&year>=freight.erie_year&&freight.canal_closed<year;
        }
        case ROUTERAIL: { return freight.rail_year>0&&year>=freight.rail_year; }
        default: { return 1; }
    }
}

/* the railroad is being built through the county, and hiring every hand it can */
int railroad_building(int year) {
    return freight.rail_year>0&&year>=freight.rail_year-3&&year<freight.rail_year+20;
}

/* a steam or motor wagon is for sale */
int team_for_sale(int team,int year) {
    if (team==TEAMSTEAM) { return year>=freight.steamwagon_year; }
    if (team==TEAMMOTOR) { return year>=freight.motor_year; }
    return 1;
}

/* ─── what things cost ──────────────────────────────────────────── */

/* steamboats and trains burn timber until the woods by the river run out */
int route_fuel(int route,int year) {
    if (route_table[route].fuel==FUELBOAT) { return (year>=freight.coal_year)?FUELCOAL:FUELTIMBER; }
    return route_table[route].fuel;
}

/* the part that isn't fuel, plus the fuel at this year's price */
int with_fuel(int cost,int fuel_pct,int fuel) {
    return part_of(cost,100-fuel_pct,100)+part_of(part_of(cost,fuel_pct,100),freight.fuel[fuel],100);
}

/* a route before fuel, at 1800 prices. Steamboats and railroads get cheaper as they get bigger */
int route_base(int route,int year) {
    int cost=route_table[route].cost,years;
    if (route==ROUTESTEAMBOAT) {
        years=keep_between(year-freight.steam_year,0,30);
        cost-=500*years/30;
    }
    if (route==ROUTERAIL) {
        years=keep_between(year-freight.rail_year,0,40);
        cost=(cost-250*years/40)*freight.markup/100;
    }
    return cost;
}

/* percent of its first year's haul a steam or motor wagon needs by now */
int team_efficiency(int team,int year) {
    const struct team_info *info=&team_table[team];
    int first=(team==TEAMSTEAM)?freight.steamwagon_year:freight.motor_year;
    if (info->better==0) { return 100; }
    return bigger(info->start-info->better*bigger(year-first,0),60);
}

/* the car that runs on propane. trade.c has how it goes */
struct propane_car { int step,when,skill,tries,works,kits; };
struct propane_car propane;

/* your team hauling one harvest to the landing */
int team_haul(int team,int year) {
    const struct team_info *info=&team_table[team];
    int cost=with_fuel(info->haul,info->fuel_pct,info->fuel);
    if (team==TEAMMOTOR&&propane.works) { cost-=part_of(cost,info->fuel_pct/2,100); }
    cost=cost*team_efficiency(team,year)/100;
    return part_of(cost,100+freight.team_extra,100);
}

/* the same with horses at 1800 prices, which is what merchants count on */
int standard_haul() { return team_table[TEAMHORSES].haul; }

/* what you pay to ship one harvest a way, haul and all */
int route_cost(int route,int year) {
    int cost;
    if (route==ROUTEWAGON) {
        cost=ROADTOLLS+ROADHAULS*team_haul(freight.team,year);
        if (year>=freight.road_year) { cost=cost*3/4; }
        if (freight.paved_year>0&&year>=freight.paved_year) { cost=cost*3/4; }
    } else {
        cost=with_fuel(route_base(route,year),route_table[route].fuel_pct,route_fuel(route,year));
        if (route==ROUTERAIL&&freight.grange) { cost=cost*85/100; }
        cost+=team_haul(freight.team,year);
    }
    return part_of(part_of(cost,100+freight.extra[route],100),home_freight(),100);
}

/* what merchants pay: horses, no Grange, fuel at its normal price */
int merchant_cost(int route,int year) {
    int cost;
    if (route==ROUTEWAGON) {
        cost=ROADTOLLS+ROADHAULS*standard_haul();
        if (year>=freight.road_year) { cost=cost*3/4; }
        if (freight.paved_year>0&&year>=freight.paved_year) { cost=cost*3/4; }
        return part_of(cost,home_freight(),100);
    }
    return part_of(route_base(route,year)+standard_haul(),home_freight(),100);
}

int cheapest_route(int year) {
    int route,best=merchant_cost(ROUTEWAGON,year);
    for (route=1;route<ROUTES;route++) {
        if (route_open(route,year)) { best=smaller(best,merchant_cost(route,year)); }
    }
    return best;
}

/* the merchants' band in percent of 1800's. It only moves when a way opens, shuts, or gets cheaper */
int freight_band(int year) {
    return keep_between(cheapest_route(year)*100/REFCOST,BANDLOW,BANDHIGH);
}

void set_ship_band(int year) {
    int band=freight_band(year);
    ship_in_pct=100+BANDIN*band/100;
    ship_out_pct=100-BANDOUT*band/100;
}

/* ─── what a crop sells for ─────────────────────────────────────── */

int route_weeks(int route) {
    return route_table[route].weeks+team_table[freight.team].weeks+freight.delay;
}

/* tenths of a percent of the harvest that spoils on the way */
int spoil_tenths(int good,int route,int year) {
    int rate=(good>=0&&good<SPOILCROPS)?spoil_rates[good]:5;
    if (route==ROUTERAIL&&freight.reefer_year>0&&year>=freight.reefer_year) { rate=rate/3; }
    return smaller(rate*route_weeks(route),1000);
}

/* dollars a harvest of the good brings shipped this way, after freight and spoiling. Shipping costs town prices */
/* how many harvests of this crop already went to the city this year. Whoever asks what a harvest brings sets it */
int ships_before=0;

int route_net(int good,int route,int year) {
    int city=part_of(world_price(good)*100,100,100+CITYDEPTH*ships_before),net;
    net=city-part_of(city,spoil_tenths(good,route,year),1000)-town_dollars(route_cost(route,year));
    return bigger(net,0)/100;
}

/* the same, counting what usually gets lost on the way. This is how Best Way picks */
int route_expect(int good,int route,int year) {
    return part_of(route_net(good,route,year),1000-route_table[route].risk,1000);
}

/* the best way to ship this good, or NOROUTE if you'd never ship it. Fills in what it brings */
int best_route(int good,int year,int* net) {
    int route,best=NOROUTE,best_expect=-1,expect;
    *net=0;
    if (good==NOGOOD||freight.how==SHIPTOWN) { return NOROUTE; }
    for (route=0;route<ROUTES;route++) {
        if (!route_open(route,year)) { continue; }
        if (freight.how>=SHIPROUTE&&route!=freight.how-SHIPROUTE) { continue; }
        expect=route_expect(good,route,year);
        if (expect>best_expect) { best_expect=expect;best=route;*net=route_net(good,route,year); }
    }
    return best;
}

/* the most a load of a crop sells for, in town or shipped. sold_by says which */
int ship_or_sell(int good,int town,int year) {
    int net,route=best_route(good,year,&net);
    sold_by=NOROUTE;
    if (route==NOROUTE) { return town; }
    if (part_of(net,1000-route_table[route].risk,1000)<=town) { return town; }
    sold_by=route;
    return net;
}

/* ─── starting out ──────────────────────────────────────────────── */

/* what happened to the railroad names in this game. "Great Muskrat and Western" */
void rail_name_text(char* text,int name) {
    text_add(text,rail_first[name/RAILNAMES]);text_add(text," ");text_add(text,rail_last[name%RAILNAMES]);
}

void freight_defaults() {
    int n;
    mem_set(&freight,0,sizeof(freight));
    freight.how=SHIPBEST;
    freight.team=TEAMHORSES;freight.horses=2;
    freight.markup=130;
    for (n=0;n<FUELS;n++) { freight.fuel[n]=100; }
    freight.gas=100;
}

/* a new game: everything opens in its own year. The farther out your farm is, the later the road, the steamboats and
the railroad get there, and only states on the way to the lakes dig a canal */
void freight_start() {
    int far=my_home()->far;
    freight_defaults();
    mem_set(&propane,0,sizeof(propane));
    if (rand_range(1,1000)<=PROPANEODDS) { propane.step=1;propane.when=rand_range(1908,1912); } /* most games it never comes up */
    freight.road_year=rand_range(1828,1838)+far*3;
    freight.erie_year=roll_pct(95)?rand_range(1823,1827):0;
    freight.canal_vote=(my_home()->canal&&roll_pct(90))?rand_range(1822,1828)+far*4:0;
    freight.canal_year=(freight.canal_vote>0)?freight.canal_vote+rand_range(3,7):0;
    freight.steam_year=rand_range(1815,1820)+far*3;
    freight.coal_year=rand_range(1840,1855);
    freight.rail_year=rand_range(1848,1858)+far*4;
    freight.flat_last=freight.rail_year+rand_range(8,14);
    freight.rail2_year=roll_pct(70)?freight.rail_year+rand_range(5,15):0;
    freight.trust_year=roll_pct(35)?rand_range(1878,1892):0;
    freight.granger_year=roll_pct(80)?rand_range(1871,1877):0;
    freight.icc_year=roll_pct(90)?rand_range(1885,1889):0;
    freight.reefer_year=bigger(rand_range(1878,1886),freight.rail_year+3);
    freight.steamwagon_year=rand_range(1866,1874);
    freight.motor_year=rand_range(1892,1897);
    freight.markup=rand_range(110,160);
    freight.rail_name=rand_range(0,RAILNAMES*RAILNAMES-1);
    freight.rail2_name=(freight.rail_name+rand_range(1,RAILNAMES-1)*(RAILNAMES+1))%(RAILNAMES*RAILNAMES);
    freight.motor_name=rand_range(0,MOTORNAMES-1);
    freight.paved_year=rand_range(1911,1921);
}

/* what every way cost this year, for the graph */
void freight_record(int year) {
    int index=year-1800,route;
    if (index<0||index>=FREIGHTYEARS) { return; }
    for (route=0;route<ROUTES;route++) {
        freight.past_cost[route][index]=route_open(route,year)?route_cost(route,year):0;
    }
    freight.past_band[index]=freight_band(year);
}

/* ═══ things you can buy ════════════════════════════════════════════════ */

/*
Things you can buy at the General Store.
Every game is different: each item only has a chance of showing up, it shows up in a random year after it was invented,
and prices change a little bit. Some things never show up unless something makes them, like Pesticide after the Boll Weevils.
Some things are bought for one farm at a time, like an Aqueduct. Those are kept in the farm's upgrades.
To add an item: add a row to the items table, add its ITEM define, bump ITEMCOUNT, and give it something to do.
Items that just make harvests bigger or make a crop sell for more don't need any code, the table does it.
*/

#define ITEMCOUNT 28

#define ITEMSEEDDRILL 0
#define ITEMMULE 1
#define ITEMSTEELPLOW 2
#define ITEMREAPER 3
#define ITEMTRACTOR 4
#define ITEMTELEGRAPH 5
#define ITEMNITROGEN 6
#define ITEMPOTASH 7
#define ITEMCOMPOST 8
#define ITEMPESTICIDE 9
#define ITEMALMANAC 10
#define ITEMAQUEDUCT 11
#define ITEMWINDMILL 12
#define ITEMGREENHOUSE 13
#define ITEMDERRICK 14
#define ITEMSILO 15
#define ITEMGRISTMILL 16
#define ITEMFLOURMILL 17
#define ITEMCOTTONGIN 18
#define ITEMCANNINGJARS 19
#define ITEMPEANUTBUTTER 20
#define ITEMROOTCELLAR 21
#define ITEMPIESHOP 22
#define ITEMBEANCANNERY 23
#define ITEMGUARDDOG 24
#define ITEMBARBEDWIRE 25
#define ITEMLIGHTNINGROD 26
#define ITEMSCARECROW 27

#define AISLECOUNT 5
#define AISLETOOLS 0
#define AISLESOIL 1
#define AISLEBUILDINGS 2
#define AISLEKITCHEN 3
#define AISLEODDS 4
const char* aisle_names[AISLECOUNT]={ "Tools and Machines","Soil and Bugs","Farm Buildings","Mills and Kitchens","Odds and Ends" };

#define TRACTORCOAL 5  /* the Steam Tractor eats this much coal every year */
#define DERRICKOIL 50  /* an Oil Derrick pumps this much money every year */
#define TOPUP 5        /* fertilizers keep a mineral at least this high (50%) */

struct item_info {
    const char* name;
    char icon;
    unsigned int color;
    int aisle;
    int price;
    int first_year;    /* when it was invented */
    int chance;        /* percent chance a salesman brings it to town this game */
    int per_farm;      /* bought for one farm at a time */
    int harvest;       /* every harvest is this percent bigger */
    const char* crop;  /* a crop it needs. That crop sells for crop_bonus percent more */
    int crop_bonus;
    const char* about;
};

const struct item_info items_table[ITEMCOUNT]={
    /* Begin comma spacing override so the columns of the table line up */
    /* name                 icon color   aisle          price year chance farm harvest crop  bonus about */
    { "Seed Drill",         'S',GREEN,  AISLETOOLS,     30,1800,60,0, 5,"",0,        "Plants seeds in neat little rows. Every harvest is 5% bigger." },
    { "Mule",               'M',BROWN,  AISLETOOLS,     25,1800,80,0, 5,"",0,        "Stubborn, but strong. Every harvest is 5% bigger." },
    { "Steel Plow",         'P',GRAY,   AISLETOOLS,     60,1837,60,0,10,"",0,        "Cuts right through the sod. Every harvest is 10% bigger." },
    { "Mechanical Reaper",  'R',RED,    AISLETOOLS,     90,1834,100,0,10,"",0,       "Saves one job per farm. Every harvest is 10% bigger." },
    { "Steam Tractor",      'T',ORANGE, AISLETOOLS,    200,1868,100,0,25,"",0,       "Saves one job per farm. +25% harvest, $5 a year for coal." },
    { "Telegraph",          'T',WHITE,  AISLETOOLS,     60,1844,50,0, 5,"",0,        "Wire the big city to find the best buyer. Harvests sell 5% higher." },
    { "Nitrogen Fertilizer",'N',RED,    AISLESOIL,      80,1840,45,0, 0,"",0,        "Every farm gets topped up to 50% N every year." },
    { "Potash",             'K',GREEN,  AISLESOIL,      60,1800,45,0, 0,"",0,        "Every farm gets topped up to 50% K every year." },
    { "Compost Heap",       'C',BROWN,  AISLESOIL,      25,1800,60,0, 0,"",0,        "Every farm gets 10% more of its lowest mineral every year." },
    { "Pesticide",          '!',MAGENTA,AISLESOIL,      70,1867,30,0, 0,"",0,        "You can plant crops even while bugs are eating them." },
    { "Farmers Almanac",    'A',YELLOW, AISLESOIL,      15,1800,70,0, 0,"",0,        "Tells you how good the growing weather will be next year." },
    { "Aqueduct",           '~',BLUE,   AISLEBUILDINGS, 80,1800,40,1, 0,"",0,        "One farm never runs out of water again." },
    { "Windmill",           'W',WHITE,  AISLEBUILDINGS, 40,1854,50,1,10,"",0,        "Pumps water all day. One farm's harvest is 10% bigger." },
    { "Greenhouse",         'G',CYAN,   AISLEBUILDINGS,120,1850,35,1, 0,"",0,        "Bad weather can't knock one farm's harvest under 75%." },
    { "Oil Derrick",        'O',GRAY,   AISLEBUILDINGS,100,1859, 0,1, 0,"",0,        "Pumps $50 of oil a year out of a farm that has oil." },
    { "Silo",               'S',YELLOW, AISLEBUILDINGS,100,1873,50,0, 0,"",0,        "Wait out bad prices. Crops never sell for under half the normal price." },
    { "Grist Mill",         'M',YELLOW, AISLEKITCHEN,   50,1800,50,0, 0,"Corn",25,   "Grind your own cornmeal. Corn sells for 25% more." },
    { "Flour Mill",         'F',GOLD,   AISLEKITCHEN,   60,1800,60,0, 0,"Wheat",30,  "Grind your own flour. Wheat sells for 30% more." },
    { "Cotton Gin",         'G',WHITE,  AISLEKITCHEN,   70,1800,70,0, 0,"Cotton",50, "Pulls the seeds out for you. Cotton sells for 50% more." },
    { "Canning Jars",       'J',MAGENTA,AISLEKITCHEN,   40,1858,60,0, 0,"Tomatoes",30,"Tomatoes keep all winter. They sell for 30% more." },
    { "Peanut Butter Press",'P',BROWN,  AISLEKITCHEN,   40,1880,70,0, 0,"Peanuts",50,"Turns Peanuts into Peanut Butter. They sell for 50% more." },
    { "Root Cellar",        'R',CYAN,   AISLEKITCHEN,   35,1800,50,0, 0,"Potatoes",30,"Potatoes stay fresh until spring. They sell for 30% more." },
    { "Pie Shop",           'P',ORANGE, AISLEKITCHEN,   45,1800,50,0, 0,"Pumpkins",40,"Everybody loves pie. Pumpkins sell for 40% more." },
    { "Baked Bean Cannery", 'B',GREEN,  AISLEKITCHEN,   45,1810,50,0, 0,"Beans",25,  "Beans in a can! Beans sell for 25% more." },
    { "Guard Dog",          'D',BROWN,  AISLEODDS,      25,1800,70,0, 0,"",0,        "Bandits and pickpockets don't stand a chance." },
    { "Barbed Wire",        '#',GRAY,   AISLEODDS,      40,1874,60,0, 0,"",0,        "Keeps the pigs in and the squatters out." },
    { "Lightning Rod",      '/',YELLOW, AISLEODDS,      20,1800,60,0, 0,"",0,        "Barns don't burn down anymore." },
    { "Scarecrow",          'X',ORANGE, AISLEODDS,      10,1800,80,0, 0,"",0,        "A really scary one. Crows stay away." }
    /* End comma spacing override */
};

/* the machines get made in town by MAKERCOUNT makers. economy.c has who they are */
#define MAKERCOUNT 3
#define MAKERYEARS 30   /* years of reputations the makers screen shows */
#define NOMAKER -1      /* a salesman brought it */
#define GRADES 3
#define GRADECHEAP 0
#define GRADEREGULAR 1
#define GRADEBEST 2

struct items {
    int arrive_year[ITEMCOUNT]; /* when a salesman brings it to the General Store. 0 if one never does this game */
    int price[ITEMCOUNT];       /* prices are a little different every game */
    int in_stock[ITEMCOUNT];
    int owned[ITEMCOUNT];       /* things bought one farm at a time are in the farms' upgrades instead */
    int made_by[ITEMCOUNT];     /* the maker of the one you own, or NOMAKER */
    int made_grade[ITEMCOUNT];  /* and what grade of materials it's made of */
    int rep[MAKERCOUNT];        /* every maker's reputation, 0 to 100 */
    int grade[MAKERCOUNT];      /* the grade of materials it's using right now */
    int in_use[MAKERCOUNT];     /* tenths of the machines it made that the rival farms are using */
    int sold[MAKERCOUNT];       /* tenths of machines it sold this year */
    int broke[MAKERCOUNT];      /* and that broke this year */
    int past_count;
    int past_year[MAKERYEARS];             /* newest first */
    int past_rep[MAKERCOUNT*MAKERYEARS];
    int maker_pick[MAKERCOUNT];  /* which of the names for its grade each maker got this game */
    int maker_way[MAKERCOUNT];   /* and how it does business */   /* MAKERYEARS of reputations for each maker */
};

/* what something in the store costs when it comes from back east. Machines made in town go by economy.c instead */
int item_east_price(struct items* items,int item) {
    return bigger(east_dollars(items->price[item]),1);
}

struct items* guess_items=NULL; /* the game's, for the Curves screen. create_items sets it */

void create_items(struct items* items) {
    int n,first_year;
    guess_items=items;
    for (n=0;n<ITEMCOUNT;n++) {
        first_year=(items_table[n].first_year<1800)?1800:items_table[n].first_year;
        items->arrive_year[n]=(rand_range(1,100)<=items_table[n].chance)?first_year+rand_range(0,20):0;
        if (n==ITEMREAPER||n==ITEMTRACTOR) { items->arrive_year[n]=first_year; }
        items->price[n]=items_table[n].price*rand_range(80,120)/100;
        items->in_stock[n]=0;
        items->owned[n]=0;
        items->made_by[n]=NOMAKER;
        items->made_grade[n]=GRADEREGULAR;
    }
    for (n=0;n<MAKERCOUNT;n++) {
        items->rep[n]=35+n*20;
        items->grade[n]=n; /* maker n starts out with grade n. They're in that order */
        items->in_use[n]=200;
        items->sold[n]=0;items->broke[n]=0;
    }
    items->past_count=0;
}

/* makes sure an item shows up within a few years, even if it wasn't going to this game */
void rush_item(struct items* items,int item,int year) {
    int rushed_year=year+rand_range(1,4);
    if (items->in_stock[item]) { return; }
    if (items->arrive_year[item]==0||items->arrive_year[item]>rushed_year) { items->arrive_year[item]=rushed_year; }
}

int has_crop(struct crop* crops,const char* name) {
    for (;crops!=NULL;crops=crops->next_crop) {
        if (same_text(crops->name,name)) { return 1; }
    }
    return 0;
}

int farm_has(struct farm* farm,int item) {
    return (farm->upgrades&(1<<item))!=0;
}

/* do you have this item anywhere */
int has_item(struct items* items,struct farm* farms,int item) {
    if (!items_table[item].per_farm) { return items->owned[item]; }
    for (;farms!=NULL;farms=farms->next_farm) {
        if (farm_has(farms,item)) { return 1; }
    }
    return 0;
}

/* farms that an item could still go on */
int farms_without(struct farm* farms,int item) {
    int count=0;
    for (;farms!=NULL;farms=farms->next_farm) {
        if (farm_has(farms,item)) { continue; }
        if (item==ITEMDERRICK&&!farms->has_oil) { continue; }
        count++;
    }
    return count;
}

/* can the item be sold here yet. Things for a crop need that crop to be around */
int item_ready(struct crop* crops,struct farm* farms,int item) {
    if (items_table[item].crop[0]!='\0'&&!has_crop(crops,items_table[item].crop)) { return 0; }
    if (item==ITEMDERRICK&&farms_without(farms,ITEMDERRICK)==0) { return 0; }
    return 1;
}

/* can you buy it right now */
int item_for_sale(struct items* items,struct crop* crops,struct farm* farms,int item) {
    if (!items->in_stock[item]||!item_ready(crops,farms,item)) { return 0; }
    if (items_table[item].per_farm) { return farms_without(farms,item)>0; }
    return !items->owned[item];
}

/* you got an item. Farm is the farm it goes on, for things bought one farm at a time. Returns the new start of the effects list */
struct effect* give_item(struct items* items,struct farm* farm,int item,struct effect* effects) {
    if (!items_table[item].per_farm) {
        items->owned[item]=1;
        return effects;
    }
    farm->upgrades|=1<<item;
    if (item==ITEMAQUEDUCT) { effects=remove_effects(effects,EFFECTNOWATER,farm->name); }
    return effects;
}

/* ─── what items do ───────────────────────────────────────────── */

/* percent of a full crew's work your farms get this year. labor.c sets it every year */
int work_percent=100;

/* percent of a normal harvest a farm brings in from all the tools you own */
int harvest_bonus(struct items* items,struct farm* farm) {
    int n,percent=100;
    for (n=0;n<ITEMCOUNT;n++) {
        if (items_table[n].per_farm?farm_has(farm,n):items->owned[n]) { percent+=items_table[n].harvest; }
    }
    return percent;
}

/* percent of the price a crop sells for after mills and kitchens */
int crop_bonus(struct items* items,struct crop* crop) {
    int n,percent=100;
    for (n=0;n<ITEMCOUNT;n++) {
        if (items->owned[n]&&items_table[n].crop[0]!='\0'&&same_text(items_table[n].crop,crop->name)) { percent+=items_table[n].crop_bonus; }
    }
    return percent;
}

/* what one farm makes this year. The market price, then the Silo, then the mills, the soil, the tools and the crew, then
the weather */
int farm_profit(struct items* items,struct effect* effects,struct farm* farm,struct crop* crop,int growing,int work) {
    int profit=crop->price,before_weather;
    const struct seed *seed=crop_seed(crop);
    if (items->owned[ITEMSILO]&&profit<crop->base_price/2) { profit=crop->base_price/2; }
    /* a load sells in town or gets shipped, whichever brings more. Cheap Imports make it worth nothing anywhere */
    sold_by=NOROUTE;
    if (crop->price>0) { profit=ship_or_sell(good_for_crop(crop),profit,history_year); }
    profit=profit*crop_bonus(items,crop)/100;
    profit=profit*soil_percent(farm,crop)/100;
    profit=profit*harvest_bonus(items,farm)/100;
    profit=profit*work/100;
    if (seed!=NULL) {
        profit=part_of(profit,100+seed_yield(seed),100);
        if (growing<100) { growing+=(100-growing)*seed_dry(seed)/100; }
    }
    before_weather=profit;
    profit=part_of(profit,growing,100);
    profit=effect_percent(effects,EFFECTHARVEST,farm->name,profit);
    if (farm_has(farm,ITEMGREENHOUSE)&&profit<before_weather*3/4) { profit=before_weather*3/4; }
    return profit;
}

/* fertilizer and compost, after the harvest every year */
void feed_soil(struct items* items,struct farm* farm) {
    int n,lowest=0;
    if (items->owned[ITEMNITROGEN]&&farm->minerals[0]<TOPUP) { farm->minerals[0]=TOPUP; }
    if (items->owned[ITEMPOTASH]&&farm->minerals[1]<TOPUP) { farm->minerals[1]=TOPUP; }
    if (items->owned[ITEMCOMPOST]) {
        for (n=1;n<MINERALCOUNT;n++) {
            if (farm->minerals[n]<farm->minerals[lowest]) { lowest=n; }
        }
        add_mineral(farm,lowest,1);
    }
}

/* the Almanac puts next year's weather in the news */
void almanac_news(struct items* items,struct market* market) {
    if (!items->owned[ITEMALMANAC]) { return; }
    if (market->next_weather>=108) {
        add_news(market,"Your Almanac says next year will have great growing weather. Rivals will harvest a lot.","","");
    } else if (market->next_weather<=92) {
        add_news(market,"Your Almanac says next year will be a rough season. Rivals won't harvest much.","","");
    } else {
        add_news(market,"Your Almanac says next year's weather will be pretty normal.","","");
    }
    if (weather.next_enso>=ENSOON&&weather.enso<ENSOON) { add_news(market,tr("Your Almanac says El Nino is coming next year. Wet in the South and the West."),"",""); }
    if (weather.next_enso<=-ENSOON&&weather.enso>-ENSOON) { add_news(market,tr("Your Almanac says La Nina is coming next year. The Plains could go dry."),"",""); }
}

/* builds a list of everything you own, like "Mule, Steel Plow, Aqueduct (Farm A B)" */
void owned_list(char* text,int text_size,struct items* items,struct farm* farms) {
    int n,first=1,letters;
    struct farm *farm_iter;
    text[0]='\0';
    for (n=0;n<ITEMCOUNT;n++) {
        if (!has_item(items,farms,n)) { continue; }
        if ((int)my_strlen(text)+60>text_size) { text_add(text,", and more");return; }
        if (!first) { text_add(text,", "); }
        first=0;
        text_add(text,items_table[n].name);
        if (items_table[n].per_farm) {
            text_add(text," (Farm");
            letters=0;
            for (farm_iter=farms;farm_iter!=NULL;farm_iter=farm_iter->next_farm) {
                if (!farm_has(farm_iter,n)) { continue; }
                if (letters<8) { text_add_char(text,' ');text_add_char(text,farm_iter->name); }
                letters++;
            }
            if (letters>8) { text_add(text," ..."); }
            text_add(text,")");
        }
    }
    if (first) { text_add(text,tr("Nothing yet")); }
}

/* ═══ who makes the machines ════════════════════════════════════════════ */

/*
The machines in the Tools and Machines aisle get made right here in town out of Iron, Steel, Timber and Coal, so what
they cost goes up and down with what those cost. There are three makers, and each one builds with a different grade of
materials. Cheap stuff makes a cheap machine that breaks a lot, and the best stuff makes one that hardly ever breaks.
- A machine costs its materials at the grade the maker uses, plus the work, plus the maker's profit. A maker with a
  better reputation can take a bigger profit.
- The rival farms buy machines every year too, more from makers with a good reputation and low prices. When theirs
  break everybody hears about it, so a maker's reputation goes toward how often its machines break.
- Makers switch materials. When iron and steel get pricey a regular maker might start using cheap iron, and when a
  maker's reputation gets bad enough it goes back to better stuff.
- What you pay goes to the Iron Miners, Steelworkers, Lumberjacks and Coal Miners for the materials, and to the
  Blacksmiths for the work and the profit
- Every game gets different makers. There's always one that uses cheap stuff, one regular and one the best, but who they
  are and how they do business gets picked at the start: some are greedy, some never change, some cut corners
*/

#define WORKSHARE 80    /* the work on a machine costs this percent of what regular materials for it cost at normal prices.
                           It's mostly pay, so it goes with prices in town, not with what the materials cost this year */
#define RECIPECOUNT MACHINECOUNT
#define USEDYEARS 10    /* the rival farms keep a machine about this long, if it doesn't break first */
#define SETTLEYEARS 5  /* makers stick with their materials the first few years, while prices in town settle down */

const int grade_cost[GRADES]={ 70,100,145 }; /* percent of what the regular stuff costs */
const int grade_breaks[GRADES]={ 15,6,2 };   /* percent chance a year a machine made of it breaks */
const char* grade_names[GRADES]={ "cheap","regular","the best" };

/* Maker n likes to use grade n, so there's always a cheap one, a regular one and one that uses the best. Every game
picks one of the names for each grade. New names go on the end of their grade, so old saves still line up */
#define MAKERPOOL 4
#define MAKERWAYS 6
const char* maker_pool[GRADES*MAKERPOOL]={
    "Cut-Rate Clem's","Bargain Bertie's","Two-Bit Tobias & Co.","Jiffy Jack's",
    "Honest Abner's","Plainview Plow Works","Mabel Tidwell & Sons","Steady Eddie's",
    "Phineas & Daughters","Fairweather & Co.","Silverbrook Forge","Gilded Gideon's"
};
const unsigned int maker_colors[MAKERCOUNT]={ ORANGE,GREEN,MAGENTA };

/* how a maker does business */
struct maker_way {
    const char* name;
    const char* about;
    int profit;    /* percent more (or less) it takes on top */
    int switching; /* percent of the usual odds it switches materials */
    int scandals;  /* percent of the usual odds a whole batch of its cheap machines breaks */
    int ribbons;   /* percent of the usual odds its best machines win a ribbon */
    int tattle;    /* reputation it loses when one of your machines from it breaks */
};

const struct maker_way maker_ways[MAKERWAYS]={
    { "Plain","Does things the way everybody does.",0,100,100,100,3 },
    { "Greedy","Takes a big cut on everything.",12,100,100,100,3 },
    { "Stubborn","Never changes how it does things.",0,15,100,100,3 },
    { "Shifty","Cuts corners the minute iron gets pricey.",3,220,180,50,4 },
    { "Proud","Fusses over every bolt and loves a ribbon.",6,50,60,220,5 },
    { "Easygoing","Charges a little less and doesn't sweat it.",-4,100,100,100,2 }
};

const char* maker_name(struct items* items,int maker) {
    return maker_pool[maker*MAKERPOOL+keep_between(items->maker_pick[maker],0,MAKERPOOL-1)];
}

const struct maker_way* way_of(struct items* items,int maker) {
    return &maker_ways[keep_between(items->maker_way[maker],0,MAKERWAYS-1)];
}

/* a new game's makers */
void makers_draw(struct items* items) {
    int n;
    for (n=0;n<MAKERCOUNT;n++) {
        items->maker_pick[n]=rand_range(0,MAKERPOOL-1);
        items->maker_way[n]=rand_range(0,MAKERWAYS-1);
        items->rep[n]=keep_between(items->rep[n]+rand_range(-10,10),5,95);
    }
}

/* what a machine is made of: up to 3 materials and how many bushels of each */
struct recipe {
    int item;
    int good_1;
    int per_1;
    int good_2;
    int per_2;
    int good_3;
    int per_3;
};

const struct recipe recipe_table[RECIPECOUNT]={
    { ITEMSEEDDRILL,GOODTIMBER,31,GOODIRON,12,NOGOOD,0 },
    { ITEMSTEELPLOW,GOODSTEEL,16,GOODTIMBER,19,NOGOOD,0 },
    { ITEMREAPER,GOODIRON,47,GOODSTEEL,8,GOODTIMBER,28 },
    { ITEMTRACTOR,GOODSTEEL,39,GOODIRON,54,GOODCOAL,23 },
    { ITEMTELEGRAPH,GOODIRON,39,GOODTIMBER,34,NOGOOD,0 }
};

/* what every grade of every material gets called, cheap to best */
const char* material_names[4][GRADES]={
    { "Bog iron","Pig iron","Swedish iron" },
    { "Blister steel","Cast steel","Crucible steel" },
    { "Green pine","Seasoned ash","Seasoned oak" },
    { "Slack coal","Lump coal","Anthracite" }
};

const char* material_name(int good,int grade) {
    if (good==GOODIRON) { return material_names[0][grade]; }
    if (good==GOODSTEEL) { return material_names[1][grade]; }
    if (good==GOODTIMBER) { return material_names[2][grade]; }
    return material_names[3][grade];
}

const char* makers_about="A maker's reputation goes toward how often its machines break. Machines made of cheap stuff break about 15% of years, regular stuff about 6% and the best stuff about 2%. A good reputation lets a maker charge more, and the rival farms buy more from makers with a good reputation and a low price.";

/* the job that makes a material */
int material_job(int good) {
    if (good==GOODIRON) { return JOBIRONMINERS; }
    if (good==GOODSTEEL) { return JOBSTEELWORKERS; }
    if (good==GOODTIMBER) { return JOBLUMBERJACKS; }
    return JOBCOALMINERS;
}

/* the recipe for a machine, or -1 if it isn't made in town */
int recipe_of(int item) {
    int n;
    for (n=0;n<RECIPECOUNT;n++) {
        if (recipe_table[n].item==item) { return n; }
    }
    return -1;
}

/* the materials in a recipe, NOGOOD past the end */
int recipe_good(int recipe,int n) {
    if (n==0) { return recipe_table[recipe].good_1; }
    return (n==1)?recipe_table[recipe].good_2:recipe_table[recipe].good_3;
}

int recipe_per(int recipe,int n) {
    if (n==0) { return recipe_table[recipe].per_1; }
    return (n==1)?recipe_table[recipe].per_2:recipe_table[recipe].per_3;
}

/* cents a bushel of a material costs in town. When nobody in town makes it, it comes from back east */
int material_price(int good) {
    if (guess_county==NULL||!guess_county->have[good]||guess_county->price[good]<=0) { return world_price(good); }
    return guess_county->price[good];
}

/* cents of one material in a machine, at a grade */
int material_cost(int recipe,int n,int grade) {
    return part_of(recipe_per(recipe,n)*material_price(recipe_good(recipe,n)),grade_cost[grade],100);
}

/* the work on a machine, in cents. It's the same whatever it's made of */
int work_cost(int recipe) {
    int n,total=0;
    for (n=0;n<3;n++) {
        if (recipe_good(recipe,n)!=NOGOOD) { total+=recipe_per(recipe,n)*normal_price(recipe_good(recipe,n)); }
    }
    return part_of(total,WORKSHARE,100);
}

/* percent a maker takes on top. A good reputation lets it take more */
int maker_profit(struct items* items,int maker) {
    return bigger(5+items->rep[maker]/4+way_of(items,maker)->profit,1);
}

/* what a maker charges for a machine, in dollars, and how much of it is materials and work */
int maker_price_parts(struct items* items,int item,int maker,int* materials,int* work) {
    int recipe=recipe_of(item),n,cents=0;
    *materials=0;*work=0;
    if (recipe<0) { return item_east_price(items,item); }
    for (n=0;n<3;n++) {
        if (recipe_good(recipe,n)!=NOGOOD) { cents+=material_cost(recipe,n,items->grade[maker]); }
    }
    *materials=cents;
    *work=work_cost(recipe);
    return bigger(part_of(cents+*work,100+maker_profit(items,maker),100)/100,1);
}

int maker_price(struct items* items,int item,int maker) {
    int materials,work;
    return maker_price_parts(items,item,maker,&materials,&work);
}

/* what something in the store costs. Machines made in town go by the cheapest maker, everything else comes from back east */
int item_price(struct items* items,int item) {
    int n,price,best=0;
    if (recipe_of(item)<0) { return item_east_price(items,item); }
    for (n=0;n<MAKERCOUNT;n++) {
        price=maker_price(items,item,n);
        if (best==0||price<best) { best=price; }
    }
    return best;
}

/* "$1.40" for 140 cents */
void text_add_dollars(char* text,int cents) {
    text_add(text,"$");text_add_int(text,cents/100);text_add(text,".");
    if (cents%100<10) { text_add(text,"0"); }
    text_add_int(text,cents%100);
}

/* "Swedish iron 16 x $0.72 = $11, Seasoned oak 40 x $0.36 = $14, work $9, profit $8" */
void maker_breakdown(char* text,struct items* items,int item,int maker) {
    int recipe=recipe_of(item),n,good,grade=items->grade[maker],materials,work,price;
    text[0]='\0';
    if (recipe<0) { return; }
    for (n=0;n<3;n++) {
        good=recipe_good(recipe,n);
        if (good==NOGOOD) { continue; }
        if (n>0) { text_add(text,", "); }
        text_add(text,tr(material_name(good,grade)));text_add(text," ");text_add_int(text,recipe_per(recipe,n));
        text_add(text," x ");text_add_dollars(text,part_of(material_price(good),grade_cost[grade],100));
        text_add(text," = $");text_add_int(text,material_cost(recipe,n,grade)/100);
    }
    price=maker_price_parts(items,item,maker,&materials,&work);
    text_add(text,", ");text_add(text,tr("work"));text_add(text," $");text_add_int(text,work/100);
    text_add(text,", ");text_add(text,tr("profit"));text_add(text," $");text_add_int(text,price-(materials+work)/100);
}

/* "Reputation 62, Greedy. Uses regular materials, breaks 6% of years" */
void maker_summary(char* text,struct items* items,int maker) {
    text[0]='\0';
    text_add(text,tr("Reputation"));text_add(text," ");text_add_int(text,items->rep[maker]);text_add(text,", ");
    text_add(text,tr(way_of(items,maker)->name));text_add(text,". ");
    text_add(text,tr("Uses"));text_add(text," ");text_add(text,tr(grade_names[items->grade[maker]]));text_add(text," ");
    text_add(text,tr("materials"));text_add(text,", ");text_add(text,tr("breaks"));text_add(text," ");
    text_add_int(text,grade_breaks[items->grade[maker]]);text_add(text,"% ");text_add(text,tr("of years"));
}

/* you bought a machine. The money goes to whoever made the materials and the rest to the Blacksmiths */
void maker_sell(struct items* items,int item,int maker) {
    int recipe=recipe_of(item),n,good,dollars,paid=0,price=maker_price(items,item,maker);
    for (n=0;n<3;n++) {
        good=recipe_good(recipe,n);
        if (good==NOGOOD) { continue; }
        dollars=smaller(material_cost(recipe,n,items->grade[maker])/100,price-paid);
        /* whatever the town doesn't make came from back east */
        if (guess_county!=NULL&&guess_county->have[good]) { town_pay(material_job(good),dollars); }
        paid+=dollars;
    }
    town_pay(JOBBLACKSMITHS,price-paid);
    items->made_by[item]=maker;
    items->made_grade[item]=items->grade[maker];
    items->sold[maker]+=10;
    items->in_use[maker]+=10;
}

/* how much the rival farms want a maker's machines: a lot more when its reputation is good, and a lot less when it's pricey */
int maker_pull(struct items* items,int maker) {
    int rep=items->rep[maker]+10,cost=part_of(grade_cost[items->grade[maker]]+WORKSHARE,100+maker_profit(items,maker),100);
    return rep*rep*100/bigger(cost*cost,1);
}

/* a maker switches materials, with a line in the news */
void maker_switch(struct market* market,struct items* items,int maker,int grade,const char* why) {
    char text[NEWSLEN*3];
    items->grade[maker]=grade;
    text[0]='\0';
    text_add(text,maker_name(items,maker));text_add(text," ");text_add(text,tr(why));
    add_news(market,text,"","");
}

/* ─── the market for machines ───────────────────────────────────── */

#define NORMALPROFIT 20 /* about what a maker takes on top */

/* dollars a machine goes for with regular materials at normal prices and the usual profit */
int machine_normal_price(int recipe) {
    int n,cents=0;
    for (n=0;n<3;n++) {
        if (recipe_good(recipe,n)!=NOGOOD) { cents+=recipe_per(recipe,n)*normal_price(recipe_good(recipe,n)); }
    }
    return bigger(part_of(cents+work_cost(recipe),100+NORMALPROFIT,100)/100,1);
}

/* what the rival farms paid for one on average, since they buy more from the makers they like */
int machine_price(struct items* items,int recipe) {
    int n,pull,total=0,sum=0;
    for (n=0;n<MAKERCOUNT;n++) {
        pull=maker_pull(items,n);
        total+=pull;sum+=pull*maker_price(items,recipe_table[recipe].item,n);
    }
    return (total>0)?sum/total:item_price(items,recipe_table[recipe].item);
}

/* Tenths of one kind of machine the rival farms buy in a year at a price, not counting the ones to replace what broke.
Every farm gets one about every USEDYEARS years, and fewer when they're pricey */
int machine_wanted(int rival_farms,int recipe,int price) {
    return part_of(rival_farms*10/USEDYEARS,price_response(machine_normal_price(recipe),price,GIVESOME),100);
}

int machine_invented(int recipe,int year) {
    return items_table[recipe_table[recipe].item].first_year<=year;
}

/* the year the makers last sold, for the Curves screen */
int machine_year() {
    return (guess_items!=NULL&&guess_items->past_year[0]>0)?guess_items->past_year[0]:1800;
}

/* Every year the rival farms buy machines, some of the old ones break, everybody talks about whose broke, and the makers
change their materials if they have to */
void makers_year(struct items* items,struct market* market,int year) {
    int n,broke,wanted,total_pull=0,pull[MAKERCOUNT],seen,target,costs,back;
    const struct maker_way *way;
    char text[NEWSLEN*3];
    struct county *county=&market->county;

    for (n=0;n<MAKERCOUNT;n++) { items->sold[n]=0;items->broke[n]=0; }
    /* how pricey iron and steel are next to normal */
    costs=(material_price(GOODIRON)*100/normal_price(GOODIRON)+material_price(GOODSTEEL)*100/normal_price(GOODSTEEL))/2;
    wanted=0; /* tenths of machines a year, of every kind there is */
    for (n=0;n<RECIPECOUNT;n++) {
        if (machine_invented(n,year)) { wanted+=machine_wanted(market->rival_total,n,machine_price(items,n)); }
    }
    for (n=0;n<MAKERCOUNT;n++) {
        broke=part_of(items->in_use[n],grade_breaks[items->grade[n]]*rand_range(60,140),10000);
        items->broke[n]+=broke;
        items->in_use[n]-=broke+items->in_use[n]/USEDYEARS;
        wanted+=broke;
    }
    for (n=0;n<MAKERCOUNT;n++) { pull[n]=maker_pull(items,n);total_pull+=pull[n]; }
    for (n=0;n<MAKERCOUNT;n++) {
        items->sold[n]+=share_of(wanted,pull[n],bigger(total_pull,1));
        items->in_use[n]+=share_of(wanted,pull[n],bigger(total_pull,1));
        /* the reputation goes a quarter of the way to what everybody saw break */
        seen=per_mille(items->broke[n],bigger(items->in_use[n]+items->broke[n],1));
        target=keep_between(100-seen*4/10,5,98);
        items->rep[n]=keep_between((items->rep[n]*3+target)/4+rand_range(-3,3),0,100);
    }

    /* now and then something happens to a maker. How likely depends on how it does business */
    for (n=0;n<MAKERCOUNT;n++) {
        way=way_of(items,n);
        if (items->grade[n]==GRADECHEAP&&rand_range(1,1000)<=60*way->scandals/100) {
            items->rep[n]=bigger(items->rep[n]-25,0);
            text[0]='\0';text_add(text,tr("A whole batch of machines from"));text_add(text," ");text_add(text,maker_name(items,n));
            text_add(text," ");text_add(text,tr("broke in the first frost."));
            add_news(market,text,"","");
        }
        if (items->grade[n]==GRADEBEST&&rand_range(1,1000)<=40*way->ribbons/100) {
            items->rep[n]=smaller(items->rep[n]+10,100);
            text[0]='\0';text_add(text,maker_name(items,n));text_add(text," ");text_add(text,tr("won a blue ribbon at the county fair."));
            add_news(market,text,"","");
        }
    }

    /* makers change their materials. Maker n usually uses grade n */
    for (n=0;n<MAKERCOUNT&&year>=1800+SETTLEYEARS;n++) {
        way=way_of(items,n);
        /* a maker that went cheaper goes back once it costs too much reputation, or the materials got cheap again */
        back=(n==GRADEBEST)?(items->rep[n]<60):(items->rep[n]<40||costs<115);
        if (items->grade[n]<n&&back) {
            maker_switch(market,items,n,n,"went back to its usual materials.");
        } else if (items->grade[n]==n) {
            /* one that switches a lot does it when iron is only a little pricey, one that never does waits for a lot */
            if (n==GRADECHEAP&&items->rep[n]<25&&rand_range(1,100)<=smaller(50*way->switching/100,100)) {
                maker_switch(market,items,n,GRADEREGULAR,"swore off cheap iron after its reputation hit rock bottom.");
            } else if (n==GRADEREGULAR&&costs>=135-(way->switching-100)/8&&rand_range(1,100)<=smaller(40*way->switching/100,100)) {
                maker_switch(market,items,n,GRADECHEAP,"started using cheap iron to keep its prices down.");
            } else if (n==GRADEBEST&&items->sold[n]*8<wanted&&rand_range(1,100)<=smaller(20*way->switching/100,100)) {
                maker_switch(market,items,n,GRADEREGULAR,"started using regular materials so it could sell more.");
            }
        } else if (items->grade[n]>n&&items->rep[n]>=55&&rand_range(1,100)<=smaller(30*way->switching/100,100)) {
            maker_switch(market,items,n,n,"went back to its old ways. Cheap iron is cheaper.");
        }
    }
    if (county->bessemer&&year==BESSEMERYEAR) { add_news(market,tr("Steel is a lot cheaper now, so the machines made of it are too."),"",""); }

    /* this year, for the makers screen */
    for (n=MAKERYEARS-1;n>0;n--) { items->past_year[n]=items->past_year[n-1]; }
    for (n=MAKERCOUNT*MAKERYEARS-1;n>=MAKERCOUNT;n--) { items->past_rep[n]=items->past_rep[n-MAKERCOUNT]; }
    items->past_year[0]=year;
    for (n=0;n<MAKERCOUNT;n++) { items->past_rep[n]=items->rep[n]; }
    items->past_count=smaller(items->past_count+1,MAKERYEARS);
}

/* ═══ every good there is ═══════════════════════════════════════════════ */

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

/* where the curves can look: your town, or a spot in map.c's places */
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
            gfx_draw_raw(x+6,bigger(y-12,GRAPHTOP+2),num_buf,WHITE);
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
        gfx_draw_raw(x+6,bigger(y-12,GRAPHTOP+2),num_buf,WHITE);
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
    p->x_low=p->x_low>=0?p->x_low/tick*tick:-((-p->x_low+tick-1)/tick*tick);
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
void trade_solve(int thing,int year); /* these are in map.c */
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
    x=legend_item(GRAPHLEFT,y,CYAN,"Demand");x=legend_item(x,y,ORANGE,"Domestic supply");
    x=legend_item(x,y,WHITE,"With tariff");legend_item(x,y,GRAY,"Without");
    y+=12;
    x=legend_item(GRIDLEFT,y,GREEN,"Producers");x=legend_item(x,y,GOLD,"Buyers");
    x=legend_item(x,y,MAGENTA,"Merchants");legend_item(x,y,RED,"Deadweight loss");
    gui_icon_grid(county,curve_good,icon_code(0),(ui_tab==TABHOME)?1:-1);
    y=LINKTOP;
    if (!here) { text_add(text,"All over the US. "); }
    text_add(text,"The tariff puts ");text_add_dollars(text,duty*10);text_add(text,here?" on a load from back east. ":is_machine(good)?" on one from another country. ":" on a load from another country. ");
    if (!with.imports&&!without.imports) { text_add(text,"None comes in anyway, so nobody pays it."); }
    else if (!duty) { text[0]='\0';text_add(text,"There's no tariff now, so nobody pays it."); }
    else if (!with.imports) { text_add(text,"That keeps all of it out, so the government gets nothing and buyers pay ");text_add_dollars(text,rise*10);text_add(text," more."); }
    else {
        n=rise*100/bigger(duty,1);
        text_add(text,"Tax incidence: buyers pay ");text_add_int(text,n);text_add(text,"% and merchants pay ");text_add_int(text,100-n);text_add(text,"%.");
    }
    y=gfx_draw_wrapped(LINKLEFT,y,58,text,WHITE)+3;
    all=makers+buyers+wasted;
    if (all>0&&duty) {
        text[0]='\0';
        if (here) { text_add(text,"Lost consumer surplus is ");text_add_dollars(text,all);text_add(text,": ");text_add_dollars(text,makers);text_add(text," goes to producers, ");text_add_dollars(text,buyers);text_add(text," to the government and ");text_add_dollars(text,wasted);text_add(text," is deadweight loss."); }
        else {
            n=per_hundred(makers,all);q=per_hundred(buyers,all);
            text_add(text,"Of the lost consumer surplus, ");text_add_int(text,n);text_add(text,"% goes to producers here, ");text_add_int(text,q);text_add(text,"% to the government and ");text_add_int(text,100-n-q);text_add(text,"% is deadweight loss.");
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
