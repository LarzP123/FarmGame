#ifndef OUTCOME
#define OUTCOME

void draw_scene(const char* name,int x,int y,int scale);
const char* scene_now=NULL;     /* what picture goes with this event, when it isn't the one its name would get */

/*
What came of a choice. When you pick something in an event the farm gets written down, and as soon as the event is done
with you a screen says what happened and lists everything that's different now: money, the harvest, the crew, the
family. It compares the farm before and after, so every event gets one without doing anything itself.
Events call outcome_say when there's something the numbers don't say.
*/

#define OUTCOMEROWS 19
#define OUTCOMESTORY 700
#define OUTCOMEEFFECTS 60

struct outcome {
    int open;
    int note;       /* only a long message, so it doesn't say what changed */
    char scene[60],name[60],choice[90],story[OUTCOMESTORY];
    unsigned int color;
    char icon;
    int now[OUTCOMEROWS];
    int effect_count;
    struct effect* effects[OUTCOMEEFFECTS];
};
struct outcome outcome;
int wait_for_pick(const char* prompt,int option_count,int* ans);
void text_add_wage(char* text,int wage);
extern struct game* tab_game;

const char* outcome_labels[OUTCOMEROWS]={ "Your money","This harvest","Next harvest","Crew morale","Pay","Workers on the farm","Workers away","Children","Farms","Tools and buildings",
    "Minerals in your soil","Trust at home","Your mood","Work you can do","Jobs done by people helping","Wedding ring","What the town thinks of you","Your stress","Horses" };

void outcome_count(int* now) {
    struct game *g=tab_game;
    struct farm *farm;
    int n,m;
    mem_set(now,0,sizeof(int)*OUTCOMEROWS);
    now[0]=g->money;now[1]=labor.bonus;now[2]=life.carry+evening_work();
    now[3]=labor.morale;now[4]=pay_steps[labor.pay];
    for (n=0;n<roster.count;n++) { if (roster.people[n].away) { now[6]++; } else { now[5]++; } }
    now[7]=labor.kid_count;now[8]=count_farms(g->farms);
    for (n=0;n<ITEMCOUNT;n++) { now[9]+=g->items.owned[n]!=0; }
    for (farm=g->farms;farm!=NULL;farm=farm->next_farm) {
        for (n=0;n<ITEMCOUNT;n++) { now[9]+=(farm->upgrades>>n)&1; }
        for (m=0;m<MINERALCOUNT;m++) { now[10]+=farm->minerals[m]; }
    }
    now[11]=house.married?life.trust:0;now[12]=life.self.mood;now[13]=is_sick(&life.self,g->year+1)?illness_table[life.self.illness].left:100;
    now[14]=house.helper;now[15]=house.married;
    now[16]=town.standing;now[17]=world.mind.stress;now[18]=freight.horses;
}

/* the next question is still the same event, like day two of a trip. It gets one outcome screen, and that one compares
with how things were before the first question */
/* things it did that aren't numbers, like who likes you now. tales.c puts them here */
#define OUTCOMENOTES 6
char outcome_notes[OUTCOMENOTES][90];
unsigned int outcome_note_color[OUTCOMENOTES];
int outcome_note_count=0;
void outcome_note(const char* text,unsigned int color) {
    if (!outcome.open||outcome_note_count>=OUTCOMENOTES||my_strlen(text)>88) { return; }
    copy_string(outcome_notes[outcome_note_count],text);outcome_note_color[outcome_note_count++]=color;
}
int outcome_same=0;
void outcome_more() { if (outcome.open) { outcome.open=0;history_story=NULL;outcome_same=1; } }

void outcome_start(const char* scene,const char* name,char icon,unsigned int color,const char* choice) {
    struct effect *effect;
    int n;
    int same=outcome_same;
    outcome_same=0;
    if (watching||tab_game==NULL) { return; }
    outcome.open=1;outcome.note=0;outcome.story[0]='\0';outcome.color=color;outcome.icon=icon;
    for (n=0;n<59&&name[n];n++) { outcome.name[n]=name[n]; }
    outcome.name[n]='\0';
    copy_string(outcome.scene,scene_now!=NULL?scene_now:scene);
    for (n=0;n<89&&choice[n];n++) { outcome.choice[n]=choice[n]; }
    outcome.choice[n]='\0';
    if (!same) { outcome_note_count=0;outcome.effect_count=0;outcome_count(outcome.now); }
    for (effect=tab_game->effects;!same&&effect!=NULL&&outcome.effect_count<OUTCOMEEFFECTS;effect=effect->next_effect) { outcome.effects[outcome.effect_count++]=effect; }
    history_story=outcome.story;history_story_left=OUTCOMESTORY-1;
}

/* something to tell on the outcome screen. Everything that goes in the History gets told too */
void outcome_say(const char* text) { history_tell(text); }

/* "Your money   $50 > $45   -$5". Returns 0 when nothing changed */
int outcome_row(char* label,char* text,int row,int now,int* good) {
    int was=outcome.now[row],change=now-was;
    if (change==0) { return 0; }
    *good=change>0;
    copy_string(label,outcome_labels[row]);
    text[0]='\0';
    switch (row) {
        case 0: {
            text_add(text,(was<0)?"-$":"$");text_add_int(text,abs_val(was));text_add(text,(now<0)?" > -$":" > $");text_add_int(text,abs_val(now));
            text_add(text,"   ");text_add_money(text,change);break;
        }
        case 1: case 2: { text_add(text,(change<0)?"-":"+");text_add_int(text,abs_val(change));text_add(text,"% of a full harvest");break; }
        case 17: { *good=change<0; }
        /* fall through */
        case 3: case 12: case 16: { text_add_int(text,was);text_add(text," > ");text_add_int(text,now);text_add(text," out of 100");break; }
        case 4: { text_add_wage(text,labor.going*was/100);text_add(text," > ");text_add_wage(text,labor.going*now/100);text_add(text," a worker each year");break; }
        case 6: { *good=change<0;text_add_int(text,was);text_add(text," > ");text_add_int(text,now);break; }
        case 11: { text_add_int(text,was);text_add(text," > ");text_add_int(text,now);text_add(text," out of 5");break; }
        case 13: { text_add_int(text,was);text_add(text,"% > ");text_add_int(text,now);text_add(text,"%");break; }
        case 14: { text_add(text,"Somebody extra is helping out");break; }
        case 15: { text_add(text,now?"You're married":"You're not married anymore");break; }
        default: { text_add_int(text,was);text_add(text," > ");text_add_int(text,now); }
    }
    return 1;
}

/* shows the screen if a choice is waiting for one. Every place that runs an event calls this after */
void outcome_show(int* ans) {
    struct effect *effect;
    int now[OUTCOMEROWS],n,y,good,rows=0;
    char label[60],text[300];
    if (!outcome.open||tab_game==NULL) { return; }
    outcome.open=0;history_story=NULL;
    outcome_count(now);
    for (n=0;n<OUTCOMEROWS;n++) { rows+=now[n]!=outcome.now[n]; }
    for (effect=tab_game->effects;effect!=NULL;effect=effect->next_effect) {
        for (n=0;n<outcome.effect_count&&outcome.effects[n]!=effect;n++) { }
        rows+=n==outcome.effect_count;
    }
    if (outcome.story[0]=='\0') { copy_string(outcome.story,rows?"That's settled then. Here's what it did.":"Life went on like before."); }
    if (rows||outcome_note_count) { outcome.note=0; }
    rows=0;
    gui_basic_utils(tab_game->money,tab_game->year);
    print_text("\n--- What happened ---\n");print_text(outcome.story);print_text("\n");
    y=UITOP;
    if (gfx_ready()) {
        ui_screen("What happened",outcome.color);
        gfx_draw_big_string(UILEFT,y,outcome.name,my_strlen(tr(outcome.name))>39?1:2,outcome.color);y+=24;
        if (outcome.choice[0]) { gfx_draw_raw(UILEFT,y,"You picked:",GRAY);gfx_draw_raw(UILEFT+96,y,outcome.choice,WHITE);y+=20; }
        gfx_rect(SCREENW-UILEFT-100,UITOP,100,100,outcome.color);draw_scene(outcome.scene,SCREENW-UILEFT-98,UITOP+2,3);
        y=bigger(gfx_draw_wrapped(UILEFT,y,78,outcome.story,WHITE)+14,UITOP+116);
        if (!outcome.note) { gfx_hline(UILEFT,770,y-6,NAVY);gfx_draw_string(UILEFT,y,"What's different now",GOLD);y+=20; }
    }
    for (n=0;n<OUTCOMEROWS;n++) {
        if (!outcome_row(label,text,n,now[n],&good)) { continue; }
        rows++;
        print_text(label);print_text("  ");print_text(text);print_text("\n");
        if (gfx_ready()) {
            gfx_rect_fill(UILEFT,y-4,740,18,NAVY);gfx_rect_fill(UILEFT,y-4,5,18,good?GREEN:RED);
            gfx_draw_string(UILEFT+14,y,label,WHITE);gfx_draw_raw(UILEFT+260,y,text,good?GREEN:RED);y+=21;
        }
    }
    for (effect=tab_game->effects;effect!=NULL;effect=effect->next_effect) {
        for (n=0;n<outcome.effect_count&&outcome.effects[n]!=effect;n++) { }
        if (n<outcome.effect_count) { continue; }
        rows++;
        text[0]='\0';effect_description(text,effect,tab_game->crops);
        print_text(text);print_text("\n");
        if (gfx_ready()&&y<470) {
            gfx_rect_fill(UILEFT,y-4,740,18,NAVY);gfx_rect_fill(UILEFT,y-4,5,18,GOLD);
            gfx_draw_raw(UILEFT+14,y,text,GOLD);y+=21;
        }
    }
    for (n=0;n<outcome_note_count;n++) {
        rows++;
        print_text(outcome_notes[n]);print_text("\n");
        if (gfx_ready()&&y<490) { gfx_rect_fill(UILEFT,y-4,740,18,NAVY);gfx_rect_fill(UILEFT,y-4,5,18,outcome_note_color[n]);gfx_draw_raw(UILEFT+14,y,outcome_notes[n],outcome_note_color[n]);y+=21; }
    }
    if (!rows&&!outcome.note) {
        print_text("Nothing about the farm changed.\n");
        if (gfx_ready()) { gfx_draw_string(UILEFT+14,y,"Nothing about the farm changed.",GRAY);y+=21; }
    }
    if (gfx_ready()) { add_button(UILEFT,smaller(y+12,520),200,UIBUTTONH,"Okay",1,0,1);ui_hint("Okay goes on with the year."); }
    wait_for_pick("1-Okay: ",1,ans);
    *ans=0;
    gui_basic_utils(tab_game->money,tab_game->year);
}

#endif
