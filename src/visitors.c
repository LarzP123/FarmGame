#ifndef VISITORS
#define VISITORS

/*
People from the Indian nations around the farm, while it's still their land. They speak their own language, so you see
what they say and need a translator to know what it means. Every one of these is a real language, written the way its
own speakers write it, and who comes by goes by where your farm is. Numbers like \202 are letters English doesn't have.
They're at the end of the font in charbitmap.c.
*/

#define TRANSLATORCOST 2

#define NATIONS 9
#define SPEAKOJIBWE 0
#define SPEAKPOTAWATOMI 1
#define SPEAKMIAMI 2
#define SPEAKONEIDA 3
#define SPEAKCREE 4
#define SPEAKLAKOTA 5
#define SPEAKDAKOTA 6
#define SPEAKOMAHA 7
#define SPEAKOSAGE 8
struct nation_talk { const char* name;int origin;const char *says,*means,*thanks; };
/* Begin comma spacing override so lots of rows fit on a line */
const struct nation_talk nation_talks[NATIONS]={
    { "Ojibwe",OJIBWE,"Boozhoo! Niwii-anokii.","Hello! I want to work.","Miigwech!" },
    { "Potawatomi",OJIBWE,"Bozho! Ni je na?","Hello! How are you?","Migwetch!" },
    { "Miami",OJIBWE,"Aya! Neehahki-nko kiiyaawi?","Hello! Are you well?","Neewe!" },
    { "Oneida",OJIBWE,"Shek\203li! Ohsk\210n\210\212k\203\214 k\211?","Hello! How are you?","Yaw\210\212k\203\214!" },
    { "Plains Cree",OJIBWE,"T\207nisi!","Hello! How are you?","Kinan\207skomitin!" },
    { "Lakota",LAKOTA,"H\202u! Ton\205ktuka hwo?","Hello! How are you?","Phil\202mayaye!" },
    { "Dakota",LAKOTA,"H\202u! T\203khed ya\206\213 he?","Hello! How are you?","Pidamaya!" },
    { "Omaha",LAKOTA,"Aho! Thathithe udon!","It is good that you are here!","Wibthahon!" },
    { "Osage",LAKOTA,"Haw\204!","Hello!","" }
};
/* the two nations closest to every home in home.c, in the same order */
const int home_talks[HOMES][2]={
    { SPEAKMIAMI,SPEAKMIAMI }, { SPEAKMIAMI,SPEAKPOTAWATOMI }, { SPEAKPOTAWATOMI,SPEAKMIAMI }, { SPEAKOJIBWE,SPEAKPOTAWATOMI }, { SPEAKOJIBWE,SPEAKONEIDA }, { SPEAKDAKOTA,SPEAKOJIBWE }, { SPEAKDAKOTA,SPEAKDAKOTA },
    { SPEAKOSAGE,SPEAKPOTAWATOMI }, { SPEAKOMAHA,SPEAKLAKOTA }, { SPEAKLAKOTA,SPEAKDAKOTA }, { SPEAKLAKOTA,SPEAKDAKOTA }, { SPEAKOJIBWE,SPEAKOJIBWE }, { SPEAKCREE,SPEAKOJIBWE }, { SPEAKCREE,SPEAKCREE }
};
/* End comma spacing override */
/* the Oneida came to Wisconsin from New York in the 1820s, and the Potawatomi were pushed out to Kansas in the 1830s */
int native_talk(int year) {
    int n=home_talks[home_pick][rand_range(0,1)];
    if ((n==SPEAKONEIDA&&year<1822)||(home_talks[home_pick][0]==SPEAKOSAGE&&n==SPEAKPOTAWATOMI&&year<1837)) { n=home_talks[home_pick][0]; }
    return n;
}
int native_origin() { return nation_talks[home_talks[home_pick][0]].origin; }

void native_visit(struct game* game,int* ans) {
    struct event_info shown;
    const char* options[3];
    char text[EVENTTEXTLEN],hire[60];
    int cost=bigger(1,town_dollars(TRANSLATORCOST)),pick,which,understood=0;
    if (!home_wild(game->year)||life.ad||!crew_space()||rand_range(1,100)>14) { return; }
    new_applicant(roster.next,game->year);
    which=native_talk(game->year);
    life.applicant.origin=nation_talks[which].origin;
    life.applicant.style|=1;
    copy_string(hire,"Hire a translator  (-$");text_add_int(hire,cost);text_add(hire,")");
    options[0]=hire;options[1]="Try hand signs  (-2% harvest)";options[2]="Wave and go back to work";
    labor_event(&shown,"Visitors at the crossing",GOLD);
    text[0]='\0';text_add(text,"A trading party of ");text_add(text,nation_talks[which].name);
    text_add(text," people stopped by the river. This is their country, and they know it a lot better than you do. One of them walks over and talks to you. You don't know a word of it.");
    event_speaker=&life.applicant;event_speech=nation_talks[which].says;
    pick=show_event(&shown,text,options,3,ans);
    event_speaker=NULL;
    if (pick==1) {
        if (game->money>=cost) {
            game->money-=cost;year_cost_add("Translator",cost);town_pay(JOBSHOPKEEPERS,cost);understood=1;
            copy_string(text,"The fur trader from down the road came along to translate. That was ");text_add(text,nation_talks[which].name);
            text_add(text,": \"");text_add(text,nation_talks[which].means);text_add(text,"\" You talked for a while, and one of them is looking for work.");outcome_say(text);
        } else { outcome_say("You couldn't pay the translator, so you tried hand signs.");pick=2; }
    }
    if (pick==2) {
        labor.bonus-=2;
        understood=rand_range(1,100)<=55;
        outcome_say(understood?"It took all afternoon and a lot of pointing at the plow, but you got it: they're looking for work.":
            "You pointed at things until the sun went down. You traded some corn for maple sugar and never found out what they wanted.");
    }
    if (pick==3) { outcome_say("They waved back and moved on down the river.");return; }
    if (!understood) { return; }
    life.ad=2;
    text[0]='\0';add_hand_name(text,roster.next);
    text_add(text," is waiting to meet you. Open Workers at the Farmhouse to hire them.");
    history_add(GOLD,text);
}

#endif
