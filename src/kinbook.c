#ifndef KINBOOK
#define KINBOOK

/*
The family book. Everybody you're related to is in it, alive or dead, with who their parents were, who they married, what
they did all day, who they can't stand and what they'd rather you didn't know. Nobody ever gets taken out, so a spot in it is
always the same person. Spot 0 is nobody.
The ones on the farm and your four closest cousins get copied in every year. Everybody else lives their own life in here:
they marry, have kids, go broke, start grudges and die, and you hear about it when they write.
*/

void remember_home(const char* text,unsigned int color);
int final_year_of_life(const struct person* p,int year);
void add_resident(char* text,int i);

#define RELATIVES 420
#define KINROOM 60          /* spots kept for the people on your own farm */
#define KINCROWD 34         /* relatives far off slow down having kids past this many */
#define KINLOG 600
#define KINLOGLEN 118
#define KINNAME 14
#define HEIRLOOMS 14
#define KINYEARS (GAMEYEARS+1800-KINSTART)
#define KINSTART 1750
#define KINTHREADS 10       /* family trouble that isn't over yet */
#define DRAMAS 48           /* kinds of trouble. The table is in kinevents.c */
#define PARTYQUEUE 12

#define LIVEFAR 0
#define LIVEYOU 1
#define LIVEHOME 2          /* on the farm, or a kid in town */
#define LIVECOUSIN 3        /* one of the four on the tree */
#define LIVECOURTED 4

/* ─── what they do and where ────────────────────────────────────── */

struct kin_job { const char* name;int first,last;int women;int pay; };
#define KINJOBS 30
/* Begin comma spacing override so lots of rows fit on a line */
const struct kin_job kin_jobs[KINJOBS]={
    { "At home",0,2000,1,0 }, { "Farmer",0,2000,0,2 }, { "Ferry owner",0,1890,0,3 }, { "Tanner",0,1900,0,3 }, { "Sailor",0,2000,0,1 },
    { "Preacher",0,2000,0,1 }, { "Peddler",0,1910,0,2 }, { "Hat maker",0,1915,0,3 }, { "Fiddler",0,2000,0,0 }, { "Beekeeper",0,2000,0,1 },
    { "Barmaid",0,2000,2,2 }, { "Whaler",0,1870,0,4 }, { "Clock mender",0,2000,0,3 }, { "Lawyer",0,2000,0,8 }, { "Smuggler",0,1865,0,6 },
    { "Mill worker",1822,1922,0,1 }, { "Riverboat pilot",1816,1890,0,7 }, { "Canal digger",1817,1850,0,1 }, { "Schoolteacher",0,2000,1,2 }, { "Railroad man",1838,2000,0,3 },
    { "Gold digger",1849,1899,0,-1 }, { "Telegraph clerk",1850,2000,0,3 }, { "Photographer",1858,2000,0,3 }, { "Cowboy",1866,1900,0,1 }, { "Steelworker",1870,2000,0,2 },
    { "Oil driller",1862,2000,0,5 }, { "Circus acrobat",1840,2000,0,1 }, { "Office clerk",1885,2000,0,3 }, { "Car salesman",1908,2000,0,6 }, { "Moving picture pianist",1905,2000,0,2 }
};
#define KINPLACES 20
const char* kin_places[KINPLACES]={
    "Philadelphia","Boston","New York","Baltimore","Vermont","Virginia","Kentucky","Cincinnati","Pittsburgh","New Orleans",
    "Tennessee","Quebec","Ohio","the next county","a valley with no name","Buffalo","St. Louis","Chicago","Texas","California"
};
const int kin_place_from[KINPLACES]={ 0,0,0,0,0,0,1780,1795,1770,1804,1790,0,0,1790,1790,1810,1808,1835,1836,1849 };

/* what's on their mind. Nobody has all of these, everybody has three */
#define KINLIKES 24
/* what somebody likes. at is 0 to 2, and it's never the same thing twice */
const char* kin_likes[KINLIKES]={
    "pie","mules","the color brown","other people's business","sharp knives","quiet","thunderstorms","being right","ducks","old hats",
    "coffee you can stand a spoon in","long sermons","strong cheese","a good fence","card tricks","the smell of rain","turnips","a clean floor","gossip","fishing",
    "fires","counting things","arguing with the almanac","sad songs"
};
const char* kin_like(int style,int at) {
    int a=style%KINLIKES,b=(style/3+7)%KINLIKES,c=(style/5+14)%KINLIKES;
    if (b==a) { b=(b+1)%KINLIKES; }
    while (c==a||c==b) { c=(c+1)%KINLIKES; }
    return kin_likes[at==0?a:at==1?b:c];
}
#define KINHATES 16
const char* kin_hates[KINHATES]={
    "geese","lawyers","wet socks","being called short","the neighbors","banjos","Tuesdays","cold soup","people who whistle","the river",
    "being told what to do","tight collars","cats","anything new","advice","how people hold a fork"
};

/* ─── grudges ───────────────────────────────────────────────────── */

/* @ is the one who's mad and # is who they're mad at */
#define GRUDGES 26
#define GRUDGEWILL 0
#define GRUDGEFARM 1
#define GRUDGESECRET 2
#define GRUDGEMONEY 3
#define GRUDGEPARTY 4
#define GRUDGECOURT 5
#define GRUDGECHILD 6
#define GRUDGERANDOM 7      /* from here on they can come out of nowhere */
const char* grudge_table[GRUDGES]={
    "@ says # got more than their share of the will.",
    "@ thinks the farm should've gone to them and not #.",
    "@ hasn't forgiven # for telling everybody.",
    "@ lent # money and never saw it again.",
    "@ says # ruined the party on purpose.",
    "@ can't stand who # picked.",
    "@ says # never once wrote back.",
    "@ says # sold them a blind horse.",
    "@ heard what # said about the potato salad.",
    "@ still talks about the time # lost the good boat.",
    "@ named a pig after # and # found out.",
    "@ says # broke grandma's bowl and blamed the cat.",
    "@ won't sit in a room with # since the election.",
    "@ says # cheats at checkers.",
    "@ thinks # laughed at the funeral.",
    "@ and # both wanted the same rocking chair.",
    "@ says # taught the baby a bad word.",
    "@ was not invited, and # knows why.",
    "@ says # cut down the wrong tree.",
    "@ hasn't spoken to # since the thing with the ham.",
    "@ thinks # reads other people's mail.",
    "@ says # told the preacher.",
    "@ says # copied the name of their dog.",
    "@ blames # for the wagon. Everybody blames # for the wagon.",
    "@ never got the ladder back from #.",
    "@ says # snores loud enough to be rude."
};

/* ─── secrets ───────────────────────────────────────────────────── */

#define SECRETS 28
#define SECRETNONE 0
#define SECRETFATHER 1      /* this one is real. The genes say so */
#define SECRETRANDOM 2
struct kin_secret { const char* text;int adult;int bad; }; /* bad: how mad somebody gets when it comes out, 0 to 100 */
const struct kin_secret secret_table[SECRETS]={
    { "",0,0 },
    { "@ doesn't look much like the rest of the family. There was a farm worker with the same ears.",0,90 },
    { "@ has a whole other family in Ohio.",25,95 },
    { "@ can't read, and nods a lot when you hand over a letter.",14,30 },
    { "@ lost the family Bible in a card game and wrote a new one from memory.",18,60 },
    { "@ wasn't in the war. @ was in a barn with a book.",25,70 },
    { "@ has $ buried under the henhouse.",20,20 },
    { "@ never buys the pies. No, @ always buys the pies. They were never homemade.",18,50 },
    { "@ was married once before, for nine days.",20,65 },
    { "@ burned down the old barn. It wasn't lightning.",12,80 },
    { "@ writes the angry letters in the newspaper under another name.",18,35 },
    { "@ is wanted in Kentucky for something about a horse.",20,70 },
    { "@ sold the same land to two people.",22,75 },
    { "@ has been wearing a wig since Christmas.",25,25 },
    { "@ owes $ to a man called Shorty.",18,45 },
    { "@ is scared of cows, and has forty cows.",16,20 },
    { "@ waters down the milk.",16,55 },
    { "@ voted for the other party. Twice, on the same day.",21,50 },
    { "@ made up the story about the bear.",14,30 },
    { "@ took the money from the church roof and meant to put it back.",20,85 },
    { "@ sings in the well at night. That's what the ghost is.",12,10 },
    { "@ is five years older than everybody thinks.",25,25 },
    { "@ can't swim, and owns a ferry ride's worth of stories about swimming.",14,15 },
    { "@ wrote love letters to the judge.",18,55 },
    { "@ poisoned the neighbor's prize pumpkin.",16,60 },
    { "@ found gold once and never told anybody where.",20,15 },
    { "@ hates everybody's cooking and feeds it to the dog. The dog hates it too.",10,40 },
    { "@ used to be a spy. Nobody knows who for, and @ doesn't either.",28,35 }
};

/* ─── things that happen far away ───────────────────────────────── */

struct kin_news { const char* text;int adult;int money;int mood;int scar; };
#define KINNEWS 44
const struct kin_news kin_news[KINNEWS]={
    { "@ was kicked by a mule and bought the mule.",12,-3,0,1 },
    { "@ lost everything on a silver mine. It was a hole with a sign.",20,-25,-10,0 },
    { "@ won a house in a raffle. It was in a tree.",18,15,8,0 },
    { "@ fell in the canal and came up with a watch.",10,3,0,0 },
    { "@ opened an inn. The first guest never left.",22,9,0,0 },
    { "@ wrote a hymn. They sing it when they want people to go home.",16,2,4,0 },
    { "@ got into a fight about cheese.",16,0,-3,1 },
    { "@ was struck by lightning and says it helped with the knee.",14,0,0,0 },
    { "@ ran for sheriff and lost to a man who had died.",25,-6,-6,0 },
    { "@ invented a better mousetrap. The mice like it too.",18,8,4,0 },
    { "@ went over a waterfall by accident and got paid for it.",16,12,6,0 },
    { "@ spent the winter snowed in with a goat. They're still friends.",14,0,0,0 },
    { "@ found a tooth as big as a loaf of bread and sold it to a professor.",10,10,4,0 },
    { "@ ate a bad oyster and saw the future. It was mostly oysters.",16,0,-2,0 },
    { "@ sold a painting of a cow to a rich man who thought it was his wife.",18,14,6,0 },
    { "@ got lost on the way to church and came back in June.",12,0,0,0 },
    { "@ stood up in church and said sorry for something. Nobody knows what.",16,0,3,0 },
    { "@ was robbed on the road and got the robber to carry the bags.",18,-4,2,0 },
    { "@ planted an orchard upside down.",18,-5,-3,0 },
    { "@ taught a parrot to pray. It prays for crackers.",10,0,4,0 },
    { "@ bought a bridge from a man in a nice hat.",20,-18,-8,0 },
    { "@ was bitten by a preacher's dog and stopped going.",10,0,-4,1 },
    { "@ got a medal for pulling two people out of a river, and a fine for the boat.",16,-1,8,0 },
    { "@ slept through a tornado and woke up in the next field.",8,-3,0,0 },
    { "@ and a cousin don't talk about the boat.",16,-6,-2,0 },
    { "@ lost a finger at the mill and named it.",16,0,-6,1 },
    { "@ was in the newspaper. They spelled it wrong.",14,0,5,0 },
    { "@ saw the President and said the wrong name.",12,0,0,0 },
    { "@ made a fortune in buttons and lost it in zippers.",30,-10,0,0 },
    { "@ grew a beard down to the belt. It counts as a coat now.",30,0,3,0 },
    { "@ gave up drinking for the third time this year.",22,3,-4,0 },
    { "@ inherited eleven cats from somebody they'd never met.",18,0,3,0 },
    { "@ bet the wagon on a frog.",18,-9,-5,0 },
    { "@ bet the wagon on a frog, and now has two wagons.",18,9,7,0 },
    { "@ dug a well and hit a cellar with somebody else in it.",18,0,0,0 },
    { "@ sat for a portrait and the painter cried.",16,-2,-4,0 },
    { "@ was in jail for one night for singing.",18,-2,1,0 },
    { "@ walked 200 miles to give somebody their hat back.",18,0,6,0 },
    { "@ got the whole town sick with a chowder.",20,-3,-6,0 },
    { "@ read every book in the house. It was one book. It was about ferns.",8,0,4,0 },
    { "@ saw something in the woods and moved.",14,-2,-6,0 },
    { "@ caught the fish everybody's been after and let it go. Nobody believes it.",10,0,6,0 },
    { "@ took up boxing. It lasted nine seconds.",17,0,-3,1 },
    { "@ was asked to leave the choir.",12,0,-5,0 }
};

/* what the old people say happened before anybody wrote it down */
#define LEGENDS 16
const char* legend_table[LEGENDS]={
    "The first of the family came over in a barrel. Not on purpose.",
    "Somebody in the family sold a king a horse that was two men.",
    "A great-great-uncle was swallowed by a pig, or it was the other way around.",
    "The family used to have a castle. It was more of a chimney.",
    "The two oldest brothers fought about a spoon for 40 years. The spoon was tin.",
    "A woman in the family put out a fire with soup and got a village named after her.",
    "Somebody crossed the ocean to get away from a goose, and the goose was on the boat.",
    "One of us was hanged by mistake. They apologized to the hat.",
    "The family name was spelled wrong at the dock. Nobody remembers what it was.",
    "Six brothers went looking for gold and found each other.",
    "A great-aunt wrestled a bear for a ham. The bear got the ham.",
    "Somebody hid the family money so well that this is why you're a farmer.",
    "One of us taught a cardinal to whistle. The bird, not the priest. Then the priest.",
    "The family was asked to leave three towns. It was the same year.",
    "Somebody walked across a frozen sea to pay back nine cents.",
    "The oldest thing anybody remembers is a cow, and that the cow was angry."
};

/* ─── heirlooms ─────────────────────────────────────────────────── */

#define HEIRLOOMKINDS 20
struct heirloom_kind { const char* name;const char* about;int worth; };
const struct heirloom_kind heirloom_table[HEIRLOOMKINDS]={
    { "The Crooked Clock","It runs backwards on Sundays.",9 },
    { "Grandpa's Good Fiddle","Three strings and a bullet hole.",8 },
    { "The Black Skillet","It has never been washed and nobody is allowed to say so.",3 },
    { "The Bear Quilt","There's a picture of a man hitting a bear with a ham. The bear looks sorry.",6 },
    { "The Long Rifle","It shoots a little to the left of everything.",10 },
    { "The Family Bible","Births, deaths and one recipe.",5 },
    { "The Ring With No Stone","Everybody has a story about the stone.",7 },
    { "The Silver Spoon","It's one of a set of one.",6 },
    { "The War Hat","There's a hole in the front and no hole in the back.",4 },
    { "The Blue Teapot","It pours when it wants to.",5 },
    { "The Pig Painting","Its eyes follow you, and so does the smell.",11 },
    { "The Rocking Chair","It rocks on its own. It's the floor. It's probably the floor.",6 },
    { "The Pocket Compass","It points at the farm. Always the farm.",7 },
    { "The Wooden Tooth","Nobody will say whose.",2 },
    { "The Music Box","Half a song. The other half is in Virginia.",9 },
    { "The Iron Goose","It was a doorstop, and then it was a weapon, and then it was a doorstop.",4 },
    { "The Wedding Shoes","Four brides, two feet.",3 },
    { "The Map to Somewhere","Somewhere is not marked.",8 },
    { "The Christmas Ham Hook","No ham has ever fallen off of it.",3 },
    { "The Sad Mirror","It adds ten pounds and takes away ten years.",7 }
};
/* End comma spacing override */

struct heirloom {
    int kind;
    int made;       /* the year, or 0 when there isn't one */
    int maker;      /* who had it first */
    int owner;      /* a spot in the book, or 0 when it's lost */
    int since;      /* the year the owner got it */
    int hands;      /* how many people have had it */
    int stolen;     /* 1: the owner took it without asking */
};

/* ─── the book ──────────────────────────────────────────────────── */

#define CAUSEAGE 1
#define CAUSEFEVER 2
#define CAUSEBIRTH 3
#define CAUSEWAR 4
#define CAUSEGUN 5
#define CAUSEACCIDENT 6
#define CAUSECHOLERA 7
#define CAUSEFLU 8
#define CAUSELUNGS 9
#define CAUSETONIC 10
#define CAUSELEAD 11
#define CAUSES 12
const char* cause_words[CAUSES]={ "","in their sleep","of a fever","having a baby","in the war","from a gunshot","in an accident","of cholera","of the flu","of consumption","from a mystery tonic","of the water" };
const char* cause_names[CAUSES]={ "","Old age","Fever","Having a baby","War","Shot","Accident","Cholera","The flu","Consumption","Tonic","Lead" };

struct relative {
    struct person person;
    char name[KINNAME];
    int hand;               /* the id they'd work under, or -1 when they have a farm kid's name */
    int last;               /* a spot in surnames */
    int father,mother,spouse;
    int wed;                /* the year they got married */
    int died,cause;
    int live;
    int job,place;
    int money;              /* in dollars at 1800 prices */
    int bond;               /* with you, 0 to 5 */
    int mood;
    int grudge,why,mad;     /* who they can't stand, a spot in grudge_table, and since when */
    int secret,known;       /* known: 1 you know it, 2 everybody does */
    int kids;
};
struct kin_line { int year;unsigned int color;int a,b;char text[KINLOGLEN]; };
struct kin_thread { int drama,a,b,year; };

struct kin_book {
    int count,self;
    struct relative who[RELATIVES];
    int log_first,log_count;
    struct kin_line log[KINLOG];
    struct heirloom things[HEIRLOOMS];
    struct kin_thread threads[KINTHREADS];
    int alive[KINYEARS],born[KINYEARS],gone[KINYEARS];
    int funeral;            /* somebody close who still has to be buried, for when it happens at the end of the year */
    int last_drama[3];      /* so the same thing doesn't happen twice in a row */
    int parties,secrets_told;
};
struct kin_book kin;

/* weddings and funerals this year. Somebody in town is copied, since they might be gone by the time you get there */
#define PARTYWEDDING 1
#define PARTYFUNERAL 2
struct party {
    int kind,a,b;           /* spots in the book, or 0 for somebody in town */
    int close;              /* how much it matters to you. The biggest one is the one you get asked to */
    int cause;
    struct person who[2];
    char name[2][40];
};
struct party parties[PARTYQUEUE];
int party_count=0;

/* ─── names ─────────────────────────────────────────────────────── */

struct relative* kin_at(int i) { return &kin.who[i>0&&i<=kin.count?i:0]; }
int kin_alive(int i) { return i>0&&i<=kin.count&&!kin.who[i].died; }
int kin_age(int i,int year) { return (kin_at(i)->died?kin_at(i)->died:year)-kin_at(i)->person.born; }
void kin_full(char* text,int i) {
    text_add(text,kin_at(i)->name);text_add(text," ");text_add(text,surnames[kin_at(i)->last]);
}

/* how many generations up from i somebody is, or -1. The closest way counts */
int kin_up(int i,int who,int deep) {
    int a,b;
    if (i==who) { return 0; }
    if (i<=0||deep<=0) { return -1; }
    a=kin_up(kin.who[i].father,who,deep-1);b=kin_up(kin.who[i].mother,who,deep-1);
    if (a<0) { return b<0?-1:b+1; }
    return (b<0||a<=b?a:b)+1;
}

/* who's in the way between two people: up from a and up from b to the closest person they both come from. Returns 0 when they
aren't family */
int kin_steps(int a,int b,int* up_a,int* up_b) {
    int list[62],at[62],n=0,count=1,best=99,x,y;
    list[0]=a;at[0]=0;
    for (;n<count;n++) {
        x=list[n];
        y=kin_up(b,x,5);
        if (y>=0&&y+at[n]<best) { best=y+at[n];*up_a=at[n];*up_b=y; }
        if (at[n]>=4) { continue; }
        if (kin.who[x].father&&count<62) { list[count]=kin.who[x].father;at[count++]=at[n]+1; }
        if (kin.who[x].mother&&count<62) { list[count]=kin.who[x].mother;at[count++]=at[n]+1; }
    }
    return best<99;
}

/* "cousin", "great-aunt", "sister" and so on, for somebody who's blood */
void blood_word(char* text,int up_you,int up_them,int female) {
    int n;
    const char* sorts[3]={ "cousin","second cousin","third cousin" };
    if (!up_you&&!up_them) { text_add(text,"self");return; }
    if (!up_you||!up_them) {
        n=up_you+up_them;
        for (;n>2;n--) { text_add(text,"great-"); }
        if (n==2) { text_add(text,"grand"); }
        text_add(text,up_you?(female?"mother":"father"):(n==2||up_them>2?(female?"daughter":"son"):(female?"daughter":"son")));return;
    }
    if (up_you==1&&up_them==1) { text_add(text,female?"sister":"brother");return; }
    if (up_you==1) { for (n=up_them;n>2;n--) { text_add(text,"great-"); } text_add(text,female?"niece":"nephew");return; }
    if (up_them==1) { for (n=up_you;n>2;n--) { text_add(text,"great-"); } text_add(text,female?"aunt":"uncle");return; }
    text_add(text,sorts[keep_between(smaller(up_you,up_them)-2,0,2)]);
}
/* what somebody is to somebody else, like "your cousin's husband" without the "your" */
void kin_word(char* text,int from,int i) {
    int a=0,b=0;
    struct relative *r=kin_at(i);
    if (from==i) { text_add(text,"self");return; }
    if (kin.who[from].spouse==i) { text_add(text,r->person.female?"wife":"husband");return; }
    if (kin_steps(from,i,&a,&b)) { blood_word(text,a,b,r->person.female);return; }
    if (r->spouse&&kin_steps(from,r->spouse,&a,&b)) {
        if (a==1&&b==1) { text_add(text,r->person.female?"sister-in-law":"brother-in-law");return; }
        if (!a&&b==1) { text_add(text,r->person.female?"daughter-in-law":"son-in-law");return; }
        blood_word(text,a,b,kin_at(r->spouse)->person.female);text_add(text,r->person.female?"'s wife":"'s husband");return;
    }
    if (kin.who[from].spouse&&kin_steps(kin.who[from].spouse,i,&a,&b)) { blood_word(text,a,b,r->person.female);text_add(text,"-in-law");return; }
    /* once, a long time ago, and there are kids who look like both of you */
    if (r->wed) { for (a=1;a<=kin.count;a++) { if ((kin.who[a].father==from&&kin.who[a].mother==i)||(kin.who[a].mother==from&&kin.who[a].father==i)) { text_add(text,r->person.female?"ex-wife":"ex-husband");return; } } }
    text_add(text,"family friend");
}
int kin_close(int i) {
    int a=0,b=0;
    if (!i) { return 0; }
    if (i==kin.self||kin.who[kin.self].spouse==i) { return 12; }
    if (kin_steps(kin.self,i,&a,&b)) { return bigger(11-(a+b)*2-(a&&b&&a+b>2?1:0),0)+kin.who[i].bond; }
    if (kin.who[i].spouse&&kin_steps(kin.self,kin.who[i].spouse,&a,&b)) { return bigger(8-(a+b)*2,0)+kin.who[i].bond; }
    return kin.who[i].bond;
}

/* "you" where a name would go, with the word after it changed to fit: "you say", "you are", "your". story is on the @ and
it comes back on the last letter that got used up */
const char* you_word(char* text,const char* story,int big) {
    char verb[24];
    int n;
    text_add(text,big?"You":"you");
    if (story[1]=='\''&&story[2]=='s') { text_add(text,"r");return story+2; }
    if (story[1]!=' ') { return story; }
    for (n=0;n<20&&story[n+2]>='a'&&story[n+2]<='z';n++) { verb[n]=story[n+2]; }
    verb[n]='\0';
    if (same_text(verb,"is")) { text_add(text," are"); }
    else if (same_text(verb,"was")) { text_add(text," were"); }
    else if (same_text(verb,"wasn")) { text_add(text," weren"); }
    else if (same_text(verb,"isn")) { text_add(text," aren"); }
    else if (same_text(verb,"has")) { text_add(text," have"); }
    else if (same_text(verb,"hasn")) { text_add(text," haven"); }
    else if (same_text(verb,"does")) { text_add(text," do"); }
    else if (same_text(verb,"doesn")) { text_add(text," don"); }
    else if (same_text(verb,"goes")) { text_add(text," go"); }
    else if (n>2&&verb[n-1]=='s'&&verb[n-2]!='s') { verb[n-1]='\0';text_add(text," ");text_add(text,verb); }
    else { return story; }
    return story+n+1;
}
/* "@ says # snores." @ is the first person and # the second. % and ^ are what they are to you, and $ is money */
int book_names=0;    /* 1 writes your name where it would say "you" */
void kin_story(char* text,const char* story,int a,int b,int money) {
    for (;*story;story++) {
        if (*story=='@'||*story=='#') {
            int i=*story=='@'?a:b;
            if (i==kin.self&&!book_names) { story=you_word(text,story,0); } else { text_add(text,kin_at(i)->name); }
        } else if (*story=='~'||*story=='^') { kin_word(text,kin.self,*story=='~'?a:b); }
        else if (*story=='$') { text_add(text,"$");text_add_int(text,money); }
        else { text_add_char(text,*story); }
    }
}
/* the same, but with everybody's real name, for the book */
void kin_log(int year,unsigned int color,const char* story,int a,int b,int money) {
    struct kin_line *line;
    char text[400];
    int n;
    book_names=1;text[0]='\0';kin_story(text,story,a,b,money);book_names=0;
    if (kin.log_count==KINLOG) { kin.log_first=(kin.log_first+1)%KINLOG;kin.log_count--; }
    line=&kin.log[(kin.log_first+kin.log_count++)%KINLOG];
    line->year=year;line->color=color;line->a=a;line->b=b;
    for (n=0;text[n]&&n<KINLOGLEN-1;n++) { line->text[n]=text[n]; }
    line->text[n]='\0';
}
struct kin_line* kin_line_at(int n) { return &kin.log[(kin.log_first+n)%KINLOG]; }
int name_part(const char* text,char look) { for (;*text;text++) { if (*text==look) { return 1; } } return 0; }
/* your year's news, and the book, unless it says what somebody is to you */
void kin_tell(int year,unsigned int color,const char* story,int a,int b,int money) {
    char text[400];
    if (!name_part(story,'~')&&!name_part(story,'^')) { kin_log(year,color,story,a,b,money); }
    text[0]='\0';kin_story(text,story,a,b,money);
    if (text[0]>='a'&&text[0]<='z') { text[0]-=32; }
    remember_home(text,color);
}

/* ─── putting people in ─────────────────────────────────────────── */

int family_surname(int origin) {
    const int polish[7]={ 0,2,4,6,8,10,11 }; /* the other ones in that row are Czech */
    int kind=origin_kind(origin);
    if (origin==SLAVIC) { return ENGLISHSURNAMES+(kind-1)*KINDNAMES+polish[rand_range(0,6)]; }
    return (kind==KINDENGLISH?0:ENGLISHSURNAMES+(kind-1)*KINDNAMES)+rand_range(0,(kind==KINDENGLISH?ENGLISHSURNAMES:KINDNAMES)-1);
}
int hand_for(int female) {
    int id;
    do { id=rand_range(0,HANDIDS-1); } while (worker_female(id)!=female);
    return id;
}
void kin_named(struct relative* r,const char* name) {
    int n;
    for (n=0;name[n]&&n<KINNAME-1;n++) { r->name[n]=name[n]; }
    r->name[n]='\0';
}
/* Returns the new spot, or 0 when the book is full */
int kin_add(const struct person* p,const char* name,int hand,int last,int father,int mother) {
    struct relative *r;
    int n,k;
    if (kin.count>=RELATIVES-1) { return 0; }
    /* old names for the old ones, and not one somebody already has if there's another */
    for (n=0;n<OLDNAMES&&name==NULL&&old_name(p,0)!=NULL;n++) {
        for (k=1;k<=kin.count&&!same_text(kin.who[k].name,old_name(p,p->style+n));k++) { }
        if (k>kin.count||n==OLDNAMES-1) { name=old_name(p,p->style+n); }
    }
    /* brothers and sisters don't share one either */
    for (n=0;name==NULL&&father&&n<40;n++) {
        for (k=1;k<=kin.count&&kin.who[k].hand!=hand&&(kin.who[k].father!=father||!same_text(kin.who[k].name,hand_first_name(hand,p->origin)));k++) { }
        if (k>kin.count) { break; }
        hand=hand_for(p->female);
    }
    r=&kin.who[++kin.count];
    mem_set(r,0,sizeof(*r));
    r->person=*p;r->hand=hand;r->last=last;r->father=father;r->mother=mother;r->bond=1;r->mood=60;
    kin_named(r,name!=NULL?name:hand_first_name(hand,p->origin));
    kin.who[father].kids+=father>0;kin.who[mother].kids+=mother>0;
    r->place=father?kin.who[father].place:0;
    r->money=rand_range(4,20);
    return kin.count;
}
void kin_marry(int a,int b,int year) {
    int man=kin.who[a].person.female?b:a,woman=man==a?b:a;
    if (!a||!b) { return; }
    kin.who[a].spouse=b;kin.who[b].spouse=a;kin.who[a].wed=kin.who[b].wed=year;
    kin.who[woman].last=kin.who[man].last;
    if (rand_range(1,10)<=9) { kin.who[woman].job=0; }
    if (kin.who[a].live==LIVEFAR) { kin.who[b].place=kin.who[a].place; } else { kin.who[a].place=kin.who[b].place; }
}
/* somebody from outside the family. name can be NULL */
int kin_stranger(int year,int born,int female,int origin,const char* name) {
    struct person p;
    new_neighbor(&p,born,female,origin);
    return kin_add(&p,name,hand_for(female),family_surname(origin),0,0);
}
int kin_child(int year,int father,int mother,int female) {
    struct person p;
    int i;
    inherit_person(&p,&kin.who[father].person,&kin.who[mother].person,year,female);
    p.mood=60;
    i=kin_add(&p,NULL,hand_for(female),kin.who[father].last,father,mother);
    return i;
}
/* women teach, or they work at a bar, or they're at home. Nobody hires them for anything else, and a wife mostly stays home */
int kin_job_for(int i,int year) {
    int tries,job;
    if (kin.who[i].person.female&&rand_range(1,100)<=(kin.who[i].spouse&&kin_alive(kin.who[i].spouse)?90:60)) { return 0; }
    for (tries=0;tries<40;tries++) {
        job=rand_range(0,3)?rand_range(1,KINJOBS-1):1;
        if (year<kin_jobs[job].first||year>kin_jobs[job].last) { continue; }
        if (kin.who[i].person.female?!kin_jobs[job].women:kin_jobs[job].women==2) { continue; }
        return job;
    }
    return 1;
}
/* what the book says somebody does all day */
const char* kin_job_name(int i) {
    const struct relative *r=kin_at(i);
    if (r->job||!r->person.female) { return kin_jobs[r->job].name; }
    if (r->spouse&&!kin_alive(r->spouse)) { return "Widow"; }
    return r->kids&&r->spouse?"Mom at home":"At home";
}
int kin_place_for(int year) {
    int place;
    do { place=rand_range(0,KINPLACES-1); } while (year<kin_place_from[place]);
    return place;
}

void party_add(int kind,int a,int b,int close,int cause) {
    struct party *p;
    if (party_count>=PARTYQUEUE||(kind==PARTYFUNERAL&&a==kin.funeral)) { return; }
    p=&parties[party_count++];
    mem_set(p,0,sizeof(*p));
    p->kind=kind;p->a=a;p->b=b;p->close=close;p->cause=cause;
}
/* somebody in town got married or died, and you know them */
void party_town(int kind,int a,int b,int year,int cause) {
    int bond=bigger(town.who[a].bond,b>=0?town.who[b].bond:0);
    struct party *p;
    if (year<1800||watching||bond<(kind==PARTYWEDDING&&rand_range(0,2)==0?1:2)||party_count>=PARTYQUEUE) { return; }
    p=&parties[party_count];
    party_add(kind,0,0,bond,cause);
    p->who[0]=town.who[a].person;add_resident(p->name[0],a);
    if (b>=0) { p->who[1]=town.who[b].person;add_resident(p->name[1],b); }
}

/* ─── grudges, secrets and heirlooms ────────────────────────────── */

void kin_bond(int i,int change) {
    int n;
    struct relative *r=kin_at(i);
    if (!i||i==kin.self) { return; }
    r->bond=keep_between(r->bond+change,0,5);
    for (n=0;n<COUSINS;n++) { if (life.cousins[n].book==i) { life.cousins[n].bond=r->bond; } }
    for (n=0;n<labor.kid_count;n++) { if (labor.kids[n].book==i) { labor.kids[n].friend.bond=r->bond; } }
    if (house.married&&life.town[house.partner].book==i) { house.bond=life.town[house.partner].bond=bigger(r->bond,1); }
}
void kin_mood(int i,int change) {
    int n;
    if (i==kin.self) { life.self.mood=keep_between(life.self.mood+change,0,100);return; }
    kin_at(i)->mood=keep_between(kin_at(i)->mood+change,0,100);
    for (n=0;n<labor.kid_count;n++) { if (labor.kids[n].book==i) { labor.kids[n].person.mood=keep_between(labor.kids[n].person.mood+change,0,100); } }
}
/* a gets mad at b. A grudge doesn't change hands while the old one is still good */
int kin_grudge(int a,int b,int why,int year) {
    if (!kin_alive(a)||!kin_alive(b)||a==b||kin.who[a].grudge) { return 0; }
    kin.who[a].grudge=b;kin.who[a].why=why;kin.who[a].mad=year;
    if (b==kin.self) { kin_bond(a,-2); }
    kin_log(year,ORANGE,grudge_table[why],a,b,0);
    return 1;
}
void kin_forgive(int a,int year) {
    int b=kin.who[a].grudge;
    if (!b) { return; }
    kin.who[a].grudge=0;
    if (kin.who[b].grudge==a) { kin.who[b].grudge=0; }
    kin_log(year,GREEN,"@ and # made up.",a,b,0);
}
int kin_feuds() { int n,count=0;for (n=1;n<=kin.count;n++) { count+=kin.who[n].grudge&&!kin.who[n].died; } return count; }

int secret_money(int i) { return bigger(town_dollars(20+kin.who[i].person.style%40),1); }
/* everybody finds out */
void secret_out(int i,int year,int teller) {
    struct relative *r=kin_at(i);
    int hurt=r->spouse&&kin_alive(r->spouse)?r->spouse:r->father&&kin_alive(r->father)?r->father:0;
    if (!r->secret||r->known==2) { return; }
    r->known=2;kin.secrets_told++;
    kin_tell(year,MAGENTA,secret_table[r->secret].text,i,0,secret_money(i));
    kin_mood(i,-secret_table[r->secret].bad/5);
    if (r->secret==SECRETFATHER) { hurt=r->father;i=r->mother;if (!kin_alive(i)) { return; } }
    if (hurt&&hurt!=kin.self&&rand_range(1,100)<=secret_table[r->secret].bad) { kin_grudge(hurt,i,GRUDGESECRET,year); }
    if (teller&&rand_range(1,100)<=60+secret_table[r->secret].bad/3) { kin_grudge(i,teller,GRUDGESECRET,year); }
}

int heirlooms_of(int i) { int n,count=0;for (n=0;n<HEIRLOOMS;n++) { count+=i>0&&kin.things[n].made&&kin.things[n].owner==i; } return count; }
const char* heirloom_name(int n) { return heirloom_table[kin.things[n].kind].name; }
void heirloom_to(int n,int who,int year,int stolen) {
    struct heirloom *h=&kin.things[n];
    h->owner=who;h->since=year;h->hands+=who>0;h->stolen=stolen;
}

/* the kids they still have, oldest first */
int kin_children(int i,int* list,int most,int living) {
    int n,count=0;
    for (n=1;n<=kin.count&&count<most;n++) {
        if ((kin.who[n].father!=i&&kin.who[n].mother!=i)||(living&&kin.who[n].died)) { continue; }
        list[count++]=n;
    }
    return count;
}

/* what they owned goes to whoever's left: the husband or wife, then the kids. The oldest gets the heirlooms and somebody else
gets mad about it. Your own part of a will is read to you at the funeral */
void kin_divide(int i,int year) {
    int list[16],n,k=0,count,left=kin.who[i].spouse,share,thing;
    char text[160];
    count=kin_children(i,list,16,1);
    if (left&&kin_alive(left)) { kin.who[left].money+=kin.who[i].money;kin.who[i].money=0; }
    share=count?kin.who[i].money/count:0;
    for (n=0;n<count;n++) { if (list[n]!=kin.self) { kin.who[list[n]].money+=share; } }
    for (thing=0;thing<HEIRLOOMS;thing++) {
        if (!kin.things[thing].made||kin.things[thing].owner!=i) { continue; }
        if (!count&&!(left&&kin_alive(left))) {
            if (rand_range(0,1)) { heirloom_to(thing,0,year,0);continue; }
            /* nobody close is left, so it goes to whoever shows up first */
            for (n=0;n<60;n++) { k=rand_range(1,kin.count);if (kin_alive(k)&&kin_age(k,year)>=18) { break; } }
            heirloom_to(thing,kin_alive(k)?k:0,year,0);continue;
        }
        k=count?list[rand_range(0,2)?0:rand_range(0,count-1)]:left;
        heirloom_to(thing,k,year,0);
        copy_string(text,"@ got ");text_add(text,heirloom_name(thing));text_add(text," from #.");kin_log(year,GOLD,text,k,i,0);
        if (count>1&&rand_range(1,100)<=35) { n=list[rand_range(0,count-1)];if (n!=k&&n!=kin.self) { kin_grudge(n,k,GRUDGEWILL,year); } }
    }
}

/* everybody who dies in the family goes through here. Somebody who isn't in the book is 0 */
void kin_dies(int i,int year,int cause) {
    char text[200];
    int n;
    struct relative *r=kin_at(i);
    if (!i||r->died) { return; }
    r->died=year;r->cause=cause;r->grudge=0;
    kin.gone[keep_between(year-KINSTART,0,KINYEARS-1)]++;
    copy_string(text,"@ died ");text_add(text,cause_words[cause]);text_add(text,", age ");text_add_int(text,year-r->person.born);text_add(text,".");
    kin_log(year,GRAY,text,i,0,0);
    for (n=1;n<=kin.count;n++) { if (kin.who[n].grudge==i) { kin.who[n].grudge=0;if (!kin.who[n].died) { kin.who[n].mood=bigger(kin.who[n].mood-8,0); } } }
    if (i==kin.self) { return; }
    n=kin_close(i);
    if (n>=5) {
        /* one funeral a year. Whoever it isn't gets divided up without you */
        if (!kin.funeral) { kin.funeral=i; }
        else if (kin_close(kin.funeral)<n) { kin_divide(kin.funeral,year);kin.funeral=i; }
        if (r->live==LIVEFAR||r->live==LIVECOUSIN) {
            text[0]='\0';kin_story(text,"A letter came. Your ~ @ died ",i,0,0);text_add(text,cause_words[cause]);text_add(text,".");remember_home(text,GRAY);
        }
    }
    if (kin.funeral!=i) { kin_divide(i,year); }
}

/* ─── keeping up with the people on the farm ────────────────────── */

void kin_copy(int book,const struct person* p,int bond,int live) {
    struct relative *r=kin_at(book);
    if (!book||r->died) { return; }
    r->person=*p;r->live=live;r->mood=p->mood;if (bond>=0) { r->bond=bond; }
}
void kin_moves_out(int book,int year,const char* husband,int origin);
/* a kid in the house who isn't in the book yet, with whoever's married to you as the mother */
void kin_sync(int year) {
    int n,wife=house.married?life.town[house.partner].book:0;
    for (n=1;n<=kin.count;n++) { kin.who[n].live=LIVEFAR; }
    kin_copy(kin.self,&life.self,-1,LIVEYOU);
    if (house.bond&&life.town[house.partner].book) { kin_copy(life.town[house.partner].book,&life.town[house.partner].person,house.bond,house.married?LIVEHOME:LIVECOURTED); }
    for (n=0;n<labor.kid_count;n++) {
        struct kid *k=&labor.kids[n];
        if (!k->book) {
            k->book=kin_add(&k->person,kid_names[k->name],-1,kin.who[kin.self].last,kin.self,wife?wife:kin.who[kin.self].spouse);
            if (k->book) {
                kin.born[keep_between(year-KINSTART,0,KINYEARS-1)]++;
                kin_log(k->person.born,GREEN,"@ was born on the farm.",k->book,0,0);
                if (life.other_man==k->person.born) { kin.who[k->book].secret=SECRETFATHER; }
            }
        }
        kin_copy(k->book,&k->person,k->friend.bond,k->status==KIDGONE?LIVEFAR:LIVEHOME);
        if (k->book&&k->status==KIDGONE&&!kin.who[k->book].job&&year-k->person.born>=18) { kin_moves_out(k->book,year,NULL,0); }
    }
    for (n=0;n<COUSINS;n++) { kin_copy(life.cousins[n].book,&life.cousins[n].person,life.cousins[n].bond,hand_index(life.cousins[n].id)>=0?LIVEHOME:LIVECOUSIN); }
    for (n=0;n<LOCALS;n++) {
        struct contact *c=&life.town[n];
        if (!c->support_start) { continue; }
        if (!c->book) { c->book=kin_add(&c->person,local_name(n),-1,family_surname(c->person.origin),0,0); }
        if (!c->child_book) { c->child_book=kin_add(&c->child,kid_names[c->child_name],-1,kin_at(c->book)->last,kin.self,c->book); }
        kin_copy(c->book,&c->person,c->bond,LIVEHOME);kin_copy(c->child_book,&c->child,-1,LIVEHOME);
    }
    /* a cousin who used to work for you and isn't one of the four any more still works for you */
    for (n=0;n<roster.count;n++) { int i;for (i=1;i<=kin.count;i++) { if (kin.who[i].hand==roster.people[n].id&&!kin.who[i].died&&kin.who[i].person.born==roster.people[n].person.born) { kin.who[i].live=LIVEHOME; } } }
}
void kin_wife(int i,int year) {
    struct contact *c=&life.town[i];
    if (!c->book) { c->book=kin_add(&c->person,local_name(i),-1,family_surname(c->person.origin),0,0); }
    if (!c->book) { return; }
    kin_marry(kin.self,c->book,year);kin.who[c->book].live=LIVEHOME;
    kin_log(year,GOLD,"@ and # got married.",kin.self,c->book,0);
}
/* one of yours leaves and marries somebody by that name */
void kin_moves_out(int book,int year,const char* husband,int origin) {
    int man;
    if (!book) { return; }
    if (husband!=NULL) {
        man=kin_stranger(year,kin.who[book].person.born-rand_range(0,6),0,origin,husband);
        kin.who[man].place=kin_place_for(year);kin.who[man].job=kin_job_for(man,year);kin.who[book].live=LIVEFAR;
        kin_marry(man,book,year);
        kin_log(year,GOLD,"@ and # got married.",book,man,0);
        party_add(PARTYWEDDING,book,man,14,0);
    } else { kin.who[book].place=kin_place_for(year);kin.who[book].job=kin_job_for(book,year);kin_log(year,WHITE,"@ left the farm.",book,0,0); }
}

/* ─── the start of the book ─────────────────────────────────────── */

/* the great-grandparents, when both sides of the family have the same ones. They go in first, because a save wants
everybody's parents ahead of them. at gets their spots, or 0 for the ones there isn't any use for */
void circle_book(int* at,int last,int other) {
    int n;
    if (circle==3) { at[4]=kin_add(&roots_old[4],NULL,hand_for(0),last,0,0);at[5]=kin_add(&roots_old[5],NULL,hand_for(1),last,0,0);kin_marry(at[4],at[5],1697); }
    for (n=0;n<(circle>1?4:2);n++) {
        at[n]=kin_add(&roots_old[n],NULL,hand_for(n%2),n<2?last:other,n==0||n==3?at[4]:0,n==0||n==3?at[5]:0);
    }
    kin_marry(at[0],at[1],1726);if (circle>1) { kin_marry(at[2],at[3],1729); }
}

void kin_start(int year) {
    struct person p;
    int n,i,j,at[ROOTSOLD],last,order[HEIRLOOMKINDS],dad_pa,dad_ma,mom_pa,mom_ma,pa,ma,uncle,aunt,uncle_wife,aunt_man,origin=life.self.origin;
    mem_set(&kin,0,sizeof(kin));party_count=0;
    for (n=0;n<5;n++) { kin_log(1590+n*37+rand_range(0,20),CYAN,legend_table[(life.self.style+n*3)%LEGENDS],0,0,0); }
    for (n=0;n<ROOTSOLD;n++) { at[n]=0; }
    last=family_surname(origin);
    if (circle&&circle<4) { circle_book(at,last,family_surname(origin)); }
    dad_pa=kin_add(&life.old[0],NULL,hand_for(0),last,at[0],at[1]);dad_ma=kin_add(&life.old[1],NULL,hand_for(1),last,at[2],at[3]);
    if (circle==4) { at[0]=dad_pa;at[1]=dad_ma; }
    mom_pa=circle==5?0:kin_add(&life.old[2],NULL,hand_for(0),circle?last:family_surname(origin),at[0],at[1]);mom_ma=kin_add(&life.old[3],NULL,hand_for(1),mom_pa?kin.who[mom_pa].last:last,at[2],at[3]);
    kin_marry(dad_pa,dad_ma,circle>3?1733:1753);if (mom_pa) { kin_marry(mom_pa,mom_ma,1756); }
    pa=kin_add(&life.parent[0],NULL,hand_for(0),kin.who[dad_pa].last,dad_pa,dad_ma);
    if (!mom_pa) { mom_pa=pa;kin_marry(pa,mom_ma,1756); }
    ma=kin_add(&life.parent[1],NULL,hand_for(1),kin.who[mom_pa].last,mom_pa,mom_ma);
    if (circle!=5) { kin_marry(pa,ma,1780);kin_log(1780,GOLD,circle?"@ and # got married. Nobody had to be introduced.":"@ and # got married. It rained on the pie.",pa,ma,0); }
    uncle=kin_add(&life.uncle,NULL,hand_for(0),kin.who[dad_pa].last,dad_pa,dad_ma);
    inherit_person(&p,&life.old[2],&life.old[3],1760,1);aunt=kin_add(&p,NULL,hand_for(1),kin.who[mom_pa].last,mom_pa,mom_ma);
    uncle_wife=kin_stranger(year,1759,1,origin,NULL);aunt_man=kin_stranger(year,1756,0,origin,NULL);
    kin_marry(uncle,uncle_wife,1778);kin_marry(aunt_man,aunt,1779);
    for (n=1;n<=kin.count;n++) { kin.who[n].place=n==uncle||n==uncle_wife?rand_range(3,5):n==aunt||n==aunt_man?2:rand_range(0,1);kin.who[n].job=kin_job_for(n,1785); }
    kin.self=kin_add(&life.self,NULL,hand_for(0),kin.who[pa].last,pa,ma);
    kin_log(1782,GREEN,"@ was born. #'s hat was on fire at the time.",kin.self,pa,0);
    /* the four cousins, half from each side */
    for (n=0;n<COUSINS;n++) {
        struct cousin *c=&life.cousins[n];
        int side=n%2&&circle!=5; /* her sister's kids would be your nieces in that one */
        inherit_person(&c->person,&kin.who[side?aunt_man:uncle].person,&kin.who[side?aunt:uncle_wife].person,c->person.born,worker_female(c->id));
        c->person.mood=60;
        c->book=kin_add(&c->person,NULL,c->id,kin.who[side?aunt_man:uncle].last,side?aunt_man:uncle,side?aunt:uncle_wife);
        c->id=kin.who[c->book].hand;kin.who[c->book].bond=c->bond;
    }
    /* a sister or brother who stayed back east */
    for (n=0;n<2&&circle!=5;n++) {
        i=kin_child(1784+n*3+rand_range(0,1),pa,ma,rand_range(0,1));
        kin_log(kin.who[i].person.born,GREEN,"@ was born.",i,0,0);
        if (n&&rand_range(0,1)) { kin_dies(i,kin.who[i].person.born+2,CAUSEFEVER); }
        else { kin.who[i].bond=3; }
    }
    if (rand_range(0,2)) { kin_dies(dad_pa,rand_range(1785,1798),CAUSEAGE); }
    kin_dies(rand_range(0,1)&&circle!=5?mom_pa:mom_ma,rand_range(1786,1799),rand_range(1,2));
    for (n=ROOTSOLD-1;n>=0;n--) { if (at[n]&&circle<4) { kin_dies(at[n],n>3?KINSTART:rand_range(1762,1779),CAUSEAGE); } }
    if (circle>3) { kin_dies(dad_pa,rand_range(1777,1788),CAUSEAGE);kin_dies(dad_ma,rand_range(1779,1795),CAUSEAGE); }
    kin.funeral=0;
    for (n=0;n<HEIRLOOMKINDS;n++) { order[n]=n; }
    for (n=0;n<8;n++) {
        i=rand_range(n,HEIRLOOMKINDS-1);j=order[n];order[n]=order[i];order[i]=j;
        kin.things[n].kind=order[n];kin.things[n].made=rand_range(1690,1770);kin.things[n].maker=rand_range(dad_pa,mom_ma);
        kin.things[n].hands=1+(1800-kin.things[n].made)/40;
        do { i=rand_range(1,kin.count); } while (!kin_alive(i)||i==kin.self||kin_age(i,1800)<18);
        kin.things[n].owner=i;kin.things[n].since=rand_range(1790,1799);
    }
    for (n=0;n<3;n++) { kin_grudge(rand_range(pa,kin.count),rand_range(pa,kin.count),rand_range(GRUDGERANDOM,GRUDGES-1),1796+n); }
    for (n=1;n<=kin.count;n++) { if (kin_alive(n)&&n!=kin.self&&kin_age(n,1800)>=16&&rand_range(1,100)<=40) { kin.who[n].secret=rand_range(SECRETRANDOM,SECRETS-1); } }
    for (n=1;n<=kin.count;n++) { for (i=0;i<=1799-KINSTART;i++) { if (kin.who[n].person.born<=KINSTART+i&&(!kin.who[n].died||kin.who[n].died>KINSTART+i)) { kin.alive[i]++; } } }
}

/* somebody in the book who could be one of the four cousins on the tree now: grown, far off and not too far from your age */
int kin_next_cousin(int year) {
    int n,a=0,b=0,list[RELATIVES],count=0,age;
    if (!kin.count) { return 0; }
    for (n=1;n<=kin.count;n++) {
        struct relative *r=&kin.who[n];
        age=year-r->person.born;
        if (r->died||r->live!=LIVEFAR||r->hand<0||age<17||age>48||n==kin.self||name_taken(r->hand)||cousin_with_id(r->hand)>=0) { continue; }
        if (!kin_steps(kin.self,n,&a,&b)||a<2||b<2||a+b>7||(r->spouse&&kin_alive(r->spouse)&&rand_range(0,3))) { continue; }
        list[count++]=n;
    }
    return count?list[rand_range(0,count-1)]:0;
}

/* there's always one more. A cousin nobody mentioned, from a side of the family nobody mentioned */
int kin_lost_cousin(int id,int year) {
    int pa=kin.who[kin.self].father,man,wife,i,born=keep_between(kin.who[kin.self].person.born+rand_range(-6,7),year-50,year-17);
    if (!kin.count||kin.count>=RELATIVES-4) { return 0; }
    man=kin_child(born-28,kin.who[pa].father,kin.who[pa].mother,0);wife=kin_stranger(year,born-26,1,life.self.origin,NULL);
    if (!man||!wife) { return 0; }
    if (!kin.who[pa].father||!kin.who[pa].mother) { new_neighbor(&kin.who[man].person,born-28,0,life.self.origin);kin.who[man].last=kin.who[kin.self].last; }
    kin.who[man].job=kin_job_for(man,year);kin.who[man].place=kin.who[wife].place=kin_place_for(year);kin_marry(man,wife,born-1);
    i=kin_child(born,man,wife,worker_female(id));if (!i) { return 0; }
    kin.who[i].hand=id;kin_named(&kin.who[i],hand_first_name(id,kin.who[i].person.origin));
    return i;
}
void kin_cousin_is(struct cousin* c,int book) {
    mem_set(c,0,sizeof(*c));
    c->book=book;c->id=kin.who[book].hand;c->person=kin.who[book].person;c->bond=kin.who[book].bond;c->person.mood=kin.who[book].mood;
    kin.who[book].live=LIVECOUSIN;
}
void kin_clear(void) { mem_set(&kin,0,sizeof(kin));party_count=0; }

/* ─── a year far away ───────────────────────────────────────────── */

/* how likely two people are to have the same gene from the same ancestor, out of 1024. Parents always come before their kids
in the book, so the later one is always the one to look up from */
int kin_shared(int a,int b,int deep) {
    int swap;
    if (!a||!b||deep<=0) { return 0; }
    if (a==b) { return (1024+kin_shared(kin.who[a].father,kin.who[a].mother,deep-1))/2; }
    if (a<b) { swap=a;a=b;b=swap; }
    if (!kin.who[a].father&&!kin.who[a].mother) { return 0; }
    return (kin_shared(kin.who[a].father,b,deep-1)+kin_shared(kin.who[a].mother,b,deep-1))/2;
}

void kin_have_baby(int mother,int year) {
    int father=kin.who[mother].spouse,i;
    if (kin.count>=RELATIVES-KINROOM) { return; }
    i=kin_child(year,father,mother,rand_range(0,1));
    if (!i) { return; }
    if (pregnancy_loss(&kin.who[mother].person,&kin.who[i].person)) {
        kin.count--;kin.who[father].kids--;kin.who[mother].kids--;
        kin_mood(mother,-12);kin_mood(father,-8);
        if (kin_close(mother)>=6) { kin_tell(year,GRAY,"@ and # lost a baby.",mother,father,0); }
        return;
    }
    kin.born[keep_between(year-KINSTART,0,KINYEARS-1)]++;
    kin_log(year,GREEN,"@ was born. # is the mother.",i,mother,0);
    if (kin_close(mother)>=8) { kin_tell(year,GREEN,"@ was born. Your ^ # wrote you four pages about it.",i,mother,0); }
    if (rand_range(1,250)<=1) { kin_dies(mother,year,CAUSEBIRTH); }
}

void kin_far_year(int i,int year,int crowd,int going) {
    struct relative *r=&kin.who[i];
    int age=year-r->person.born,mate,n;
    if (final_year_of_life(&r->person,year)) { kin_dies(i,year,CAUSEAGE);return; }
    if (going&&rand_range(1,100)<=(going==ILLCHOLERA?6:4)*catches(&r->person,going==ILLCHOLERA?HIDCHOLERA:HIDFLU)/100) { kin_dies(i,year,going==ILLCHOLERA?CAUSECHOLERA:CAUSEFLU);return; }
    if (rand_range(1,1000)<=(age<5?16:age<18?4:3)+bigger(born_sick(&r->person),0)/3) { kin_dies(i,year,age<18?CAUSEFEVER:rand_range(0,2)?CAUSEFEVER:CAUSEACCIDENT);return; }
    if (age>=16&&rand_range(1,10000)<=30*catches(&r->person,HIDLUNGS)/100) { kin_dies(i,year,CAUSELUNGS);return; }
    if (draft_war_going()&&!r->person.female&&age>=18&&age<=36&&rand_range(1,1000)<=14) { kin_dies(i,year,CAUSEWAR);return; }
    if (age==14||(age>18&&((!r->job&&!r->person.female)||rand_range(1,r->person.female?12:45)==1||year>kin_jobs[r->job].last))) { r->job=age==14?0:kin_job_for(i,year);if (age>18&&rand_range(0,2)==0) { r->place=kin_place_for(year); } }
    if (age>=74) { r->job=0; }
    r->money=keep_between(r->money+kin_jobs[r->job].pay+rand_range(-3,2)-(age<18?0:1),0,900);
    r->mood=keep_between(r->mood+(60-r->mood)/4+rand_range(-6,6),0,100);
    if (r->bond>1&&rand_range(1,14)==1) { r->bond--; }
    mate=r->spouse;
    if (mate&&kin.who[mate].died&&kin.who[mate].died<year-1&&age<50) { mate=0; }
    if (!mate&&age>=19&&age<=46&&rand_range(1,100)<=13&&kin.count<RELATIVES-KINROOM) {
        mate=kin_stranger(year,year-keep_between(age+rand_range(-5,5),18,60),!r->person.female,town_origin(year),NULL);
        kin.who[mate].place=r->place;kin.who[mate].job=kin_job_for(mate,year);
        kin_marry(i,mate,year);kin_log(year,GOLD,"@ and # got married.",i,mate,0);
        n=kin_close(i);if (n>=2) { party_add(PARTYWEDDING,i,mate,n,0); }
        return;
    }
    if (r->person.female&&mate&&kin_alive(mate)&&age>=18&&age<=43&&rand_range(1,100)<=(crowd<KINCROWD?22:crowd<KINCROWD+12?11:4)*big_family(&r->person)/100) { kin_have_baby(i,year);return; }
    if (age>=16&&!r->secret&&rand_range(1,100)<=2) { r->secret=rand_range(SECRETRANDOM,SECRETS-1);if (secret_table[r->secret].adult>age) { r->secret=0; } }
    if (rand_range(1,100)<=4) {
        n=rand_range(0,KINNEWS-1);
        if (kin_news[n].adult>age) { return; }
        r->money=bigger(r->money+kin_news[n].money,0);kin_mood(i,kin_news[n].mood);if (kin_news[n].scar) { r->person.scar=1; }
        if (kin_close(i)>=7&&rand_range(0,1)) { kin_tell(year,CYAN,kin_news[n].text,i,0,0); } else { kin_log(year,WHITE,kin_news[n].text,i,0,0); }
    }
    /* the ones with a temper go looking for it */
    if (age>=16&&!r->grudge&&rand_range(1,1000)<=6+hidden_sum(&r->person,HIDTEMPER)*4) {
        for (n=0;n<30;n++) { mate=rand_range(1,kin.count);if (kin_alive(mate)&&mate!=i&&kin_age(mate,year)>=14&&kin_close(mate)>=2) { break; } }
        if (n<30) { kin_grudge(i,mate,rand_range(GRUDGERANDOM,GRUDGES-1),year); }
    }
    if (r->grudge&&year-r->mad>=3&&rand_range(1,100)<=7) { kin_forgive(i,year); }
}

/* everybody in the book has their year. Before the people on the farm have theirs */
void kin_year(int year) {
    int n,crowd=0,at=keep_between(year-KINSTART,0,KINYEARS-1),last=kin.count,going=epidemic(year);
    if (!kin.count) { return; }
    kin_sync(year);
    for (n=1;n<=last;n++) { crowd+=!kin.who[n].died; }
    for (n=1;n<=last;n++) {
        if (kin.who[n].died||(kin.who[n].live!=LIVEFAR&&kin.who[n].live!=LIVECOUSIN)) { continue; }
        kin_far_year(n,year,crowd,going);
    }
    for (n=0,crowd=0;n<=kin.count;n++) { crowd+=n&&!kin.who[n].died; }
    kin.alive[at]=crowd;
    /* a cousin on the tree who died, or got old */
    for (n=0;n<COUSINS;n++) {
        struct cousin *c=&life.cousins[n];
        if (c->book&&kin.who[c->book].died&&hand_index(c->id)<0) { new_cousin(n,year); }
        else if (c->book) { c->person.mood=kin.who[c->book].mood;c->bond=kin.who[c->book].bond; }
    }
}

#endif
