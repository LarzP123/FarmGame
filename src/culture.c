#ifndef CULTURE
#define CULTURE

/*
What the town's like, from who lives in it (peoples.c). The biggest group from Europe decides how everything looks and what
it's called, and the second one gets the trim. It goes by the year something was built, so an old French street stays French
after everybody on it speaks German. Around 1900 it all starts turning into America, whoever they are.
*/

#define KINDAMERICA 8
#define LOOKKINDS 9
#define LOOKERAS 3

/* how many out of 1000, that year */
int town_share(int kind,int year) {
    int at=keep_between(year-PEOPLESTART,0,PEOPLEYEARS-1),n,sum=0;
    for (n=0;n<KINDS;n++) { sum+=peoples.past[n][at]; }
    return sum?peoples.past[kind][at]:peoples.share[kind];
}
/* the two biggest groups who build houses the way they do back in Europe. The second is -1 when there's hardly any */
void town_mix(int year,int* first,int* second) {
    int n;
    *first=*second=-1;
    for (n=0;n<KINDS;n++) {
        if (n==KINDNATIVE||n==KINDBLACK) { continue; }
        if (*first<0||town_share(n,year)>town_share(*first,year)) { *second=*first;*first=n; }
        else if (*second<0||town_share(n,year)>town_share(*second,year)) { *second=n; }
    }
    if (town_share(*second,year)*3<town_share(*first,year)) { *second=-1; }
}
int town_culture(int year) { int first,second;town_mix(year,&first,&second);return first; }
int native_town(int year) { return town_share(KINDNATIVE,year)>town_share(town_culture(year),year); }
int american(int year) { return keep_between((year-1896)*4,0,95); } /* percent of new things that look like a catalog */

/* ─── how a building looks ──────────────────────────────────────── */

/* whose, whose trim and when, in one number: 0 is English before 1830 */
int style_kind(int style) { return style/100; }
int style_trim(int style) { return style/10%10; }
int style_era(int style) { return style%10; }
int era_of(int year) { return year<1830?0:year<1875?1:2; }
int style_now(int year) {
    int first,second;
    if (rand_range(1,100)<=american(year)) { return KINDAMERICA*100+KINDAMERICA*10+rand_range(0,LOOKERAS-1); }
    town_mix(year,&first,&second);
    if (second>=0&&rand_range(1,1000)*2<=town_share(second,year)) { int swap=first;first=second;second=swap; }
    return first*100+(second<0?first:second)*10+era_of(year);
}
int style_fine(int style) { return style>=0&&style_kind(style)<LOOKKINDS&&style_trim(style)<LOOKKINDS&&style_era(style)<LOOKERAS; }
int native_home(int style) { return style_kind(style)==KINDNATIVE&&!style_era(style); }

/* Begin comma spacing override so lots of rows fit on a line */
const char* look_names[LOOKKINDS][LOOKERAS]={
    { "English saltbox","Greek columns, made of pine","English cottage, too many corners" },
    { "German timber frame","German stone house","German stepped gable" },
    { "Irish thatched cottage","Irish stone cottage","Irish row house" },
    { "French posts and a long porch","French cottage, blue shutters","French roof with windows in it" },
    { "Bark lodge","Log cabin","Log cabin, painted door" },
    { "Log cabin","Board house, gable first","Shotgun house, bright porch" },
    { "Log house, grass on the roof","Red house, white corners","Swedish yellow, white corners" },
    { "Polish log house, big roof","Polish log house, carved","Polish house with painted flowers" },
    { "Bungalow from a catalog","Square house from a catalog","White box from a catalog" }
};
/* what they call things. In the order of the PLOT numbers in plots.c, from the smithy to the paper */
#define PLACEWORDS 12
const char* place_words[KINDS][PLACEWORDS]={
    { "Smithy","Bank","Church","Jail","Doctor's","School","Store","Mill","Courthouse","Tavern","Undertaker's","Newspaper" },
    { "Schmiede","Bank","Kirche","Jail","Doktor","Schule","Kaufladen","Muehle","Courthouse","Gasthaus","Sargmacher","Zeitung" },
    { "Forge","Bank","Chapel","Jail","Doctor's","Schoolhouse","Shop","Mill","Courthouse","Public House","Wakes & Coffins","Paper" },
    { "Forge","Banque","Eglise","Prison","Docteur","Ecole","Magasin","Moulin","Tribunal","Taverne","Cercueils","Gazette" },
    { "Smithy","Bank","Church","Jail","Doctor's","School","Trading Post","Mill","Courthouse","Tavern","Undertaker's","Newspaper" },
    { "Smithy","Bank","Church","Jail","Doctor's","Academy","Store","Mill","Courthouse","Parlor","Funeral Home","Newspaper" },
    { "Smedja","Bank","Kyrka","Jail","Doktor","Skola","Handelsbod","Kvarn","Courthouse","Krog","Kistmakare","Tidning" },
    { "Kuznia","Bank","Kosciol","Jail","Doktor","Szkola","Sklep","Mlyn","Courthouse","Karczma","Trumny","Gazeta" }
};
/* the small things people say and eat. Everything that wants to sound like the town reads this */
#define SAYHELLO 0
#define SAYBYE 1
#define SAYOATH 2
#define SAYFOOD 3
#define SAYDRINK 4
#define SAYDANCE 5
#define SAYMAYOR 6
#define SAYPIE 7
#define SAYINGS 8
const char* culture_words[KINDS][SAYINGS]={
    { "Good day","Mind the step","Good heavens","mutton pie","cider","reel","Mayor","apple pie" },
    { "Guten Tag","Auf Wiedersehen","Donnerwetter","sausage","beer","polka","Buergermeister","plum cake" },
    { "God save all here","Safe home","Saints above","boiled cabbage","whiskey","jig","Mayor","soda bread" },
    { "Bonjour","Adieu","Sacrebleu","onion soup","wine","quadrille","Monsieur le Maire","sugar pie" },
    { "Boozhoo","See you again","Oh my","wild rice","maple tea","round dance","Mayor","maple cake" },
    { "How do","Go easy","Lord have mercy","smoked ham","sweet tea","ring dance","Mayor","sweet potato pie" },
    { "God dag","Farvel","Uff da","dried fish","coffee","waltz","Borgmester","almond ring" },
    { "Dzien dobry","Do widzenia","O rety","dumplings","plum brandy","mazurka","Burmistrz","poppy seed cake" }
};
/* End comma spacing override */

/* what the town calls it. After the first war with Germany everybody's sign is in English */
int word_kind(int year) { int k=town_culture(year);return year>=1917?KINDENGLISH:k; }
const char* town_word(int what,int year) {
    if (what==SAYMAYOR&&(year>=1917||town_culture(year)==KINDENGLISH)) { return home_foreign()?"Reeve":"Mayor"; } /* what they have up north */
    return culture_words[town_culture(year)][what];
}

/* Begin comma spacing override so lots of rows fit on a line */
/* the flags on a string over anything in town: two colors, and what's behind them */
const unsigned int town_flags[KINDS][2]={
    { COLRGB(190,40,50),COLRGB(230,230,230) }, { COLRGB(220,170,40),COLRGB(60,60,60) }, { COLRGB(40,140,70),COLRGB(230,140,40) }, { COLRGB(50,80,180),COLRGB(230,230,230) },
    { COLRGB(180,70,40),COLRGB(60,150,150) }, { COLRGB(140,70,150),COLRGB(230,180,50) }, { COLRGB(50,90,170),COLRGB(240,200,60) }, { COLRGB(230,230,230),COLRGB(210,50,60) }
};
const unsigned int tavern_walls[KINDS]={ COLRGB(43,21,20),COLRGB(50,34,14),COLRGB(18,40,26),COLRGB(24,28,56),COLRGB(43,30,20),COLRGB(48,20,44),COLRGB(20,34,50),COLRGB(56,22,24) };
const char* kind_adjective[KINDS]={ "English","German","Irish","French","Indian","Black","Nordic","Polish" };
/* End comma spacing override */
void town_flag_colors(int year,unsigned int* one,unsigned int* two) {
    int first,second;
    town_mix(year,&first,&second);
    *one=town_flags[first][0];*two=second<0?town_flags[first][1]:town_flags[second][0];
    if (year>=1917) { *one=home_foreign()?COLRGB(200,40,40):COLRGB(200,50,60);*two=home_foreign()?WHITE:COLRGB(60,80,180); }
}
/* a string of flags over the top of the screen. It's up in town, wherever you go */
void town_bunting(int year) {
    int n,row;
    unsigned int c[2];
    town_flag_colors(year,&c[0],&c[1]);
    gfx_hline(0,SCREENW-1,51,GRAY);
    for (n=0;n<40;n++) { for (row=0;row<8;row++) { gfx_hline(n*20+3+row*7/8,n*20+17-row*7/8,52+row,c[n%2]); } }
}
/* "Guten Tag! Mostly German, some French." */
void town_greeting(char* text,int year) {
    int first,second;
    town_mix(year,&first,&second);
    text_add(text,town_word(SAYHELLO,year));text_add(text,"! Mostly ");text_add(text,kind_adjective[native_town(year)?KINDNATIVE:first]);
    if (second>=0||native_town(year)) { text_add(text,", some ");text_add(text,kind_adjective[native_town(year)?first:second]); }
    text_add(text,".");
}

#endif
