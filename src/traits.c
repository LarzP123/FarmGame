#ifndef TRAITS
#define TRAITS

/*
What people are like. Everybody has a few traits, and each one is a little picture you can hover over to read what it does.
- The main one goes with who they are: kid_traits for your kids, hand_traits for workers, farmer_traits for you.
- Everybody also has two quirks from quirk_table. Quirks work the same for everybody: some help the harvest, some cheer
  the crew up, and some make people likelier to stay or go. Kids get one of theirs from a parent.
- Sleep apnea isn't picked. It comes from the things people are born with, in people.c.
Nothing here is just for show. If a trait does something, its box says how much.
*/

#define ICONSUN 0
#define ICONLEAF 1
#define ICONHAMMER 2
#define ICONNOTE 3
#define ICONSMILE 4
#define ICONPOT 5
#define ICONDOVE 6
#define ICONCLOUD 7
#define ICONCRACK 8
#define ICONQUESTION 9
#define ICONSHIELD 10
#define ICONBOOT 11
#define ICONSTAR 12
#define ICONARM 13
#define ICONZZZ 14
#define ICONCANDLE 15
#define ICONCOMPASS 16
#define ICONHOUSE 17
#define ICONWEIGHT 18
#define ICONBOOK 19
#define ICONIMP 20
#define ICONFLOWER 21
#define ICONARROW 22
#define ICONPEOPLE 23
#define ICONANCHOR 24
#define ICONHEART 25
#define ICONFROWN 26
#define ICONCOIN 27
#define ICONROCK 28
#define ICONCROSS 29
#define ICONMOON 30
#define ICONFLAME 31
#define ICONBUBBLE 32
#define ICONMUSCLE 33
#define ICONFEATHER 34
#define ICONGLASS 35
#define ICONHAND 36
#define ICONSHORT 37
#define ICONEAR 38
#define ICONSPECS 39
#define ICONCANE 40
#define ICONLUNGS 41
#define ICONDROP 42
#define ICONBOLT 43
#define ICONLEAFLESS 44
#define ICONFACE 45
#define ICONCOUNT 46

/* 8x8, one byte a row */
const unsigned char trait_icons[ICONCOUNT][8]={
    /* sun */ { 153,60,126,255,255,126,60,153 },
    /* leaf */ { 7,31,61,123,118,108,88,128 },
    /* hammer */ { 126,126,126,24,24,24,24,24 },
    /* note */ { 31,17,17,17,17,119,255,102 },
    /* smile */ { 60,66,165,129,165,153,66,60 },
    /* pot */ { 36,18,255,126,126,126,126,60 },
    /* dove */ { 192,226,247,126,62,28,40,0 },
    /* cloud */ { 0,56,124,255,255,36,72,18 },
    /* crack */ { 126,153,137,153,177,145,137,126 },
    /* question */ { 60,102,6,12,24,24,0,24 },
    /* shield */ { 255,255,219,129,219,126,60,24 },
    /* boot */ { 120,120,120,120,124,126,127,99 },
    /* star */ { 24,24,255,126,60,126,102,129 },
    /* arm */ { 0,96,112,24,62,127,126,60 },
    /* zzz */ { 248,16,32,71,242,4,15,0 },
    /* candle */ { 16,48,48,16,60,60,60,126 },
    /* compass */ { 60,74,153,185,157,153,82,60 },
    /* house */ { 24,60,126,255,126,102,102,102 },
    /* weight */ { 0,66,195,255,255,195,66,0 },
    /* book */ { 0,231,153,153,153,153,231,24 },
    /* imp */ { 129,195,126,189,153,255,189,66 },
    /* flower */ { 36,126,102,60,126,36,24,24 },
    /* arrow */ { 24,60,126,255,24,24,24,24 },
    /* people */ { 102,102,0,255,255,255,102,102 },
    /* anchor */ { 24,36,24,126,24,153,219,126 },
    /* heart */ { 102,255,255,255,126,60,24,0 },
    /* frown */ { 195,102,0,36,0,60,66,0 },
    /* coin */ { 60,90,189,161,189,133,124,60 },
    /* rock */ { 0,28,62,126,127,255,255,126 },
    /* cross */ { 24,24,126,126,24,24,24,24 },
    /* moon */ { 28,48,96,96,97,51,30,0 },
    /* flame */ { 8,24,56,60,126,110,70,60 },
    /* bubble */ { 126,129,169,129,126,48,32,0 },
    /* arm */ { 96,112,48,48,54,127,126,60 },
    /* feather */ { 3,14,30,60,56,80,64,128 },
    /* hourglass */ { 255,126,60,24,24,60,126,255 },
    /* hand */ { 84,84,85,253,255,126,60,60 },
    /* short */ { 0,0,24,24,126,24,36,255 },
    /* ear */ { 60,66,90,74,18,36,40,16 },
    /* glasses */ { 0,0,102,153,255,153,102,0 },
    /* cane */ { 56,68,68,4,4,4,4,4 },
    /* lungs */ { 24,24,90,219,219,219,195,129 },
    /* drop */ { 16,16,56,124,254,254,124,56 },
    /* bolt */ { 14,28,56,126,28,24,48,64 },
    /* bare tree */ { 145,82,52,24,24,24,24,60 },
    /* eye patch */ { 60,66,255,241,241,129,90,60 }
};

#define QUIRKCOUNT 13
#define QUIRKSEACH 2
#define NOQUIRK -1

struct quirk {
    const char* name;
    int icon;
    unsigned int color;
    int harvest;      /* percent of a full harvest more or less */
    int morale;       /* added to what the crew's morale heads for */
    int leave;        /* 1 leaves twice as easily, -1 half as easily */
    const char* about;
};

const struct quirk quirk_table[QUIRKCOUNT]={
    { "Early riser",ICONSUN,YELLOW,1,0,0,"Up before the rooster." },
    { "Green thumb",ICONLEAF,GREEN,2,0,0,"Everything they plant comes up." },
    { "Handy",ICONHAMMER,GRAY,1,0,0,"Fixes the fence before anybody asks." },
    { "Singer",ICONNOTE,CYAN,0,2,0,"Sings while they hoe." },
    { "Joker",ICONSMILE,YELLOW,0,3,0,"Knows every joke about a cow." },
    { "Good cook",ICONPOT,ORANGE,0,2,0,"Their stew keeps everyone going." },
    { "Peacemaker",ICONDOVE,WHITE,0,3,0,"Talks people out of fights." },
    { "Grump",ICONCLOUD,GRAY,0,-3,0,"Complains about the weather, even when it is nice." },
    { "Clumsy",ICONCRACK,ORANGE,-1,0,0,"Breaks a hoe handle every spring." },
    { "Forgetful",ICONQUESTION,MAGENTA,-1,0,0,"Leaves the gate open." },
    { "Loyal",ICONSHIELD,GOLD,0,0,-1,"Sticks around when others leave." },
    { "Footloose",ICONBOOT,BROWN,0,0,1,"Always looking down the road." },
    { "Brave",ICONSTAR,GOLD,1,1,0,"Chased a wolf off with a broom." }
};

/* ─── being sick, and how people feel ───────────────────────────── */

#define ILLNESSES 17
#define ILLLEAD 16
#define ILLPICKS 7     /* the ones anybody can get any year. The rest need a reason */
#define ILLSHOT 9
struct illness {
    const char* name;
    int left;          /* percent of their work they still do */
    int years;         /* harvests it lasts */
    int odds;          /* out of 100 people who get sick */
    const char* about;
};
const struct illness illness_table[ILLNESSES]={
    { "A bad cold",80,1,26,"Sneezing all over the corn." },
    { "The ague",50,1,24,"Chills and fever from the swamp. Half the county has it." },
    { "A bad back",60,2,16,"They can walk, but not lift." },
    { "A broken arm",30,1,12,"It healed crooked last time." },
    { "Milk sickness",20,1,6,"A cow ate the wrong weeds." },
    { "Rheumatism",70,3,8,"Their knees know when it's going to rain." },
    { "Consumption",45,3,8,"A cough that won't quit. The doctor says to try the mountains." },
    { "Cholera",30,1,0,"Bad water. Half the town has it." },
    { "The flu",35,1,0,"Everybody's wearing a mask and nobody's shaking hands." },
    { "Shot",20,2,0,"The doctor got most of it out." },
    { "Smallpox",10,1,0,"Itching, and not allowed to." },
    { "The measles",45,1,0,"More dots than person." },
    { "Scarlet fever",35,1,0,"Red all over and mad about it." },
    { "Typhoid",25,1,0,"Somebody's well was too close to somebody's outhouse." },
    { "The strangles",30,1,0,"A sore throat that means it." },
    { "The hiccups",85,1,0,"Nine weeks now. They've tried everything, including the pond." },
    { "Lead colic",45,2,0,"A bellyache, shaky hands and a blue line on the gums. It's in the water." }
};

#define MOODLOW 30     /* under this they do less and think about leaving */
#define MOODAWFUL 14   /* and under this it can get dangerous */
#define MOODHIGH 75    /* over this they do more */
const char* feeling(int mood) {
    return mood<MOODAWFUL?"Furious":mood<MOODLOW?"Unhappy":mood<50?"Grumbling":mood<MOODHIGH?"Content":"Happy";
}

/* two different quirks. The first can come from a parent */
void pick_quirks(int* quirks,int first) {
    quirks[0]=(first!=NOQUIRK)?first:rand_range(0,QUIRKCOUNT-1);
    quirks[1]=(quirks[0]+rand_range(1,QUIRKCOUNT-1))%QUIRKCOUNT;
}

/* "+2% harvest. -3 morale." Nothing when both are 0 */
void text_add_effects(char* text,int harvest,int morale) {
    if (harvest) { text_add(text," ");text_add(text,harvest>0?"+":"");text_add_int(text,harvest);text_add(text,"% harvest."); }
    if (morale) { text_add(text," ");text_add(text,morale>0?"+":"");text_add_int(text,morale);text_add(text," crew morale."); }
}

/* what a quirk's box says */
void quirk_text(char* text,int quirk) {
    const struct quirk *info=&quirk_table[quirk];
    text[0]='\0';
    text_add(text,info->about);
    text_add_effects(text,info->harvest,info->morale);
    if (info->leave>0) { text_add(text," Twice as likely to leave."); }
    if (info->leave<0) { text_add(text," Half as likely to leave."); }
}

#endif
