#ifndef THISYEAR
#define THISYEAR

extern int print_int(int num);
extern int print_char(char* c);

#include "gfx.c"
#include "initfarmsetup.c"
#include "effects.c"

/*
Everything that happened this year, so the Year Report can show it all in one place instead of a bunch of
popups and lines scattered all over the terminal.
News is what events told you that didn't need an answer. The harvest is what every farm made, and the costs
are what it took to run them. It all gets emptied at the start of every year.
*/

#define NEWSMAX 8
#define NEWSTEXTLEN 300
#define HARVESTMAX 26
#define COSTMAX 8
#define COSTNAMELEN 32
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
};

/* last_year is kept so the This Year tab has something to show while this year's events are still going */
struct this_year this_year,last_year;

/* a new or loaded game hasn't had a harvest yet */
void year_clear() {
    mem_set(&this_year,0,sizeof(struct this_year));
    mem_set(&last_year,0,sizeof(struct this_year));
}

void year_start(int year) {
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
    this_year.expenses=0;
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
    if (this_year.harvest_count>=HARVESTMAX) { return; }
    row=&this_year.harvest[this_year.harvest_count++];
    row->farm=farm;
    row->crop=crop;
    row->money=money;
    row->soil=soil;
    row->ruined=ruined;
}

void year_oil_add(int money) {
    this_year.oil+=money;
    this_year.income+=money;
}

void year_interest_add(int money) {
    this_year.interest+=money;
    this_year.income+=money;
}

void year_cost_add(const char* name,int money);

/* dividends and futures. Futures that lost money are a cost */
void year_exchange_add(int money) {
    if (money<0) { year_cost_add("Futures",-money);return; }
    this_year.exchange+=money;
    this_year.income+=money;
}

void year_cost_add(const char* name,int money) {
    this_year.expenses+=money;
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
    if (soil>100) { text_add(text,tr("Rich soil"));text_add(text," +");text_add_int(text,soil-100);text_add(text,"%"); }
    if (soil<100) { text_add(text,tr("Tired soil"));text_add(text," -");text_add_int(text,100-soil);text_add(text,"%"); }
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

/* the same thing in the GUI, for the Year Report and the This Year tab. Returns the y under it */
int gui_year_summary(struct this_year* summary,int x,int y,int max_y,int chars) {
    char text[200];
    int n,shown,rest_money=0,groups[HARVESTMAX],group_count;

    if (summary->news_count>0) {
        gfx_draw_string(x,y,"News",WHITE);y+=14;
        for (n=0;n<summary->news_count&&y<max_y-80;n++) {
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

#endif
