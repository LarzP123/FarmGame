#ifndef RESIDENTS
#define RESIDENTS

/*
About 35 people in town with names. Where their families are from follows peoples.c. They're a sample of the county: they get born, marry, take jobs, feud, make up and
die whether you're watching or not, starting 50 years before you came. The men at the tavern, the people running for
mayor and the council all come from this list. townlife.c runs their years and townhall.c is the politics.
*/

#define TOWNSPOTS 44
#define NOBODY -1
#define TOWNYOU -2            /* you, where a spot in the list would go */
#define COUNCIL 5
#define TOWNLOG 160
#define TOWNLOGLEN 124
#define TOWNNAMES 30
#define SURNAMES 120       /* 36 English ones and 12 for everybody else */
#define ENGLISHSURNAMES 36
#define KINDNAMES 12

const char* town_men[TOWNNAMES]={
    "Ezra","Silas","Amos","Rufus","Caleb","Jethro","Enoch","Virgil","Homer","Barnaby","Cyrus","Ephraim","Gus","Hiram","Ike",
    "Jonah","Levi","Milo","Noah","Orville","Percy","Quincy","Reuben","Seth","Tobias","Ulysses","Vernon","Wendell","Zeke","Linus"
};
const char* town_women[TOWNNAMES]={
    "Abigail","Bertha","Constance","Dorcas","Edith","Fanny","Gertrude","Harriet","Inez","Josephine","Keziah","Lavinia","Mercy","Nettie","Olive",
    "Patience","Queenie","Rhoda","Sadie","Thelma","Ursula","Viola","Wilma","Zelda","Augusta","Beulah","Cora","Delia","Etta","Flora"
};
const char* surnames[SURNAMES]={
    "Turnipseed","Crabtree","Drinkwater","Grubb","Mudge","Snodgrass","Thistle","Applegate","Boggs","Clutterbuck","Gudgeon","Hobnail",
    "Kettle","Longbottom","Mutton","Nutter","Oatfield","Plunkett","Quimby","Ramsbottom","Sprout","Tubbs","Underhill","Whiffle",
    "Zook","Birdsong","Goodnight","Toothaker","Peabody","Stubbs","Winterbottom","Pickle","Hogwood","Fishback","Outhouse","Lovejoy",
    "Krautwurst","Dinkelmann","Butterbaum","Zwiebel","Strudelmeyer","Kesselring","Hasenpfeffer","Schnurrbart","Apfelbaum","Pretzler","Grubenhauer","Kuchenbecker",
    "O'Malarkey","McGillicutty","O'Rafferty","Muldoon","Flanagan","O'Hoolihan","McSweeney","Finnegan","Brannigan","O'Dooley","Shaughnessy","McSpuddin",
    "Beaubouton","LaFromage","Croissant","Bellefontaine","DuBois","Chapeau","Grandbois","LaRue","Baguette","Moutarde","Petitpont","Boulanger",
    "Whitebird","Redwing","Stillday","Kingbird","Beaulieu","Warren","Northbird","Bellanger","Morningstar","Goodwater","Longhill","Summerday",
    "Freeman","Carter","Booker","Banks","Fairweather","Bellamy","Goodwin","Whitlock","Merriweather","Hightower","Sweetwater","Hopewell",
    "Lutefisk","Halvorson","Snorrason","Fjordheim","Lindqvist","Smorgas","Tollefson","Bjornstad","Sunderlund","Haystrom","Knutson","Elgstrom",
    "Pierogowski","Kolachek","Dumplinski","Novotny","Kapusta","Zelenka","Wisniewski","Hrbacek","Kielbasa","Cermak","Baranek","Ogorek"
};

/* first names for the families that brought their own, by where they're from. The empty ones use the lists above */
/* Begin comma spacing override so lots of rows fit on a line */
const char* kind_men[FAMILIES][KINDNAMES]={
    { NULL },
    { "Otto","Fritz","Gustav","Heinrich","Karl","Ludwig","Wilhelm","Konrad","Helmut","Anton","Johann","Dieter" },
    { "Seamus","Liam","Finn","Colm","Rory","Declan","Cormac","Brendan","Fergus","Donal","Eamon","Cian" },
    { "Jacques","Pierre","Etienne","Gaston","Luc","Marcel","Henri","Antoine","Baptiste","Claude","Rene","Olivier" },
    { NULL }, { NULL },
    { "Arvid","Sven","Olaf","Nils","Anders","Gunnar","Erik","Leif","Bjorn","Knut","Torsten","Magnus" },
    { "Stanislaw","Vaclav","Kazimir","Jan","Josef","Pavel","Tomas","Wojciech","Ludvik","Marek","Antonin","Zygmunt" },
    { NULL }
};
const char* kind_women[FAMILIES][KINDNAMES]={
    { NULL },
    { "Greta","Liesel","Hilda","Frieda","Gerda","Ilse","Klara","Marta","Trudi","Elsa","Lotte","Bertha" },
    { "Brigid","Maeve","Nora","Kathleen","Siobhan","Moira","Fiona","Eileen","Una","Deirdre","Sheila","Roisin" },
    { "Colette","Margot","Odette","Celeste","Simone","Yvette","Genevieve","Adele","Camille","Lucie","Manon","Elise" },
    { NULL }, { NULL },
    { "Ingrid","Astrid","Sigrid","Karin","Solveig","Helga","Britta","Linnea","Signe","Freja","Kristin","Gudrun" },
    { "Zofia","Halina","Ludmila","Wanda","Bozena","Jadwiga","Milena","Danuta","Zdenka","Hana","Irena","Ruzena" },
    { NULL }
};
/* End comma spacing override */
const char* family_words[FAMILIES]={ "English","German","Irish","French","Ojibwe","Lakota","Swedish","Polish","Black" };
const char* family_hello[FAMILIES]={ "Good day to you.","Guten Tag!","Top of the morning!","Bonjour, mon ami !","Boozhoo!","Hau!","God dag!","Dzien dobry!","Good morning, neighbor." };

#define WORKHOME 0
#define WORKFARMER 1
#define WORKSMITH 2
#define WORKBANKER 3
#define WORKPREACHER 4
#define WORKSHERIFF 5
#define WORKDOCTOR 6
#define WORKTEACHER 7
#define WORKSTORE 8
#define WORKMILLER 9
#define WORKJUDGE 10
#define WORKBARKEEP 11
#define WORKCARPENTER 12
#define WORKGAMBLER 13
#define WORKHUNTER 14
#define WORKUNDERTAKER 15
#define WORKEDITOR 16
#define WORKCOUNT 17

#define PARTIES 3
const char* party_names[PARTIES]={ "Plow Party","Main Street Party","Sunday Party" };
const char* party_about[PARTIES]={ "Farmers. Low taxes, good roads and no bankers.","Shopkeepers. Railroads, roads and more customers.","Churchgoers. Schools, doctors and quiet Sundays." };
const unsigned int party_colors[PARTIES]={ COLRGB(110,220,120),COLRGB(90,160,250),COLRGB(240,200,90) };

struct work_info {
    const char* name;
    int one;          /* 1: the town only has one */
    int pay;          /* what they put away or lose in a year, in dollars */
    int women;        /* 1: women did this too back then */
    int party;
};
const struct work_info work_table[WORKCOUNT]={
    { "At home",0,0,1,2 },
    { "Farmer",0,2,1,0 },
    { "Smith",1,4,0,0 },
    { "Banker",1,9,0,1 },
    { "Preacher",1,1,0,2 },
    { "Sheriff",1,3,0,2 },
    { "Doctor",1,6,0,1 },
    { "Teacher",1,2,1,2 },
    { "Storekeeper",1,6,1,1 },
    { "Miller",1,4,0,0 },
    { "Judge",1,7,0,1 },
    { "Barkeep",1,4,1,1 },
    { "Carpenter",0,3,0,0 },
    { "Gambler",0,0,0,1 },
    { "Hunter",0,1,0,0 },
    { "Undertaker",1,4,0,2 },
    { "Newspaper editor",1,3,1,1 }
};

struct resident {
    struct person person;
    int used;
    int name,family;       /* spots in the name lists */
    int job,party;
    int spouse,father,mother,foe,pal; /* spots in the town, or NOBODY */
    int bond;              /* how much they like you, 0 to 5 */
    int money;             /* in dollars at 1800 prices */
    int owes,due;          /* dollars they borrowed from you, and the year they pay it back */
};

struct town_line { int year;unsigned int color;char text[TOWNLOGLEN]; };

/* ─── what the town can vote in ─────────────────────────────────── */

#define LAWROADS 0
#define LAWSCHOOL 1
#define LAWDOCTOR 2
#define LAWSUNDAY 3
#define LAWFENCE 4
#define LAWGRANARY 5
#define LAWTENHOURS 6
#define LAWRAILROAD 7
#define LAWWOMEN 8
#define LAWCROWS 9
#define LAWSPIT 10
#define LAWWATCH 11
#define LAWCOUNT 12

struct law_info {
    const char* name;
    const char* about;
    int harvest;      /* percent of a full harvest */
    int tax;          /* dollars a farm every year, at 1800 prices */
    int morale;
    int land;         /* percent more or less for land */
    int first_year;
    int likes[PARTIES]; /* percent of every party that's for it */
};
/* Begin comma spacing override so lots of rows fit on a line */
const struct law_info law_table[LAWCOUNT]={
    { "Road crew","Six men with shovels fill the holes. Wagons stop losing half the corn.",3,2,0,5,0, { 65,85,40 } },
    { "Schoolhouse","One room, one stove, one teacher. People pay more to live near it.",0,1,2,8,0, { 40,65,80 } },
    { "Town doctor","The doctor charges half as much and people get sick less.",0,1,1,0,0, { 50,60,75 } },
    { "Dry Sundays","No drinks on Sunday. More gets done on Monday, and everybody's cranky.",1,0,-4,0,0, { 35,25,95 } },
    { "Fence law","Whoever owns the cow pays for the fence. Fewer cows in the corn.",2,1,0,0,0, { 75,45,50 } },
    { "Town granary","A stone barn for everybody. Crops you store there don't rot and there's no fee.",0,1,0,2,0, { 85,50,50 } },
    { "Ten-hour day","Nobody has to work past ten hours. The workers love it.",-3,0,8,0,1835, { 30,45,60 } },
    { "Railroad bonds","The town borrows money so the tracks come here and not to the next town.",0,2,0,20,1845, { 45,90,40 } },
    { "Votes for women","Women vote in town elections and sit on the council.",0,0,2,0,1868, { 40,50,60 } },
    { "Crow bounty","A penny for every crow. Somebody is raising crows.",2,1,0,0,0, { 85,30,40 } },
    { "No spitting","Not in church, not in the store, not on Judge's porch.",0,0,-1,1,0, { 15,55,85 } },
    { "Night watch","Two men and a lantern. Fewer burned haystacks.",0,1,1,3,0, { 45,85,60 } }
};
/* End comma spacing override */

struct town {
    struct resident who[TOWNSPOTS];
    int mayor,council[COUNCIL]; /* spots in who, TOWNYOU or NOBODY */
    int laws[LAWCOUNT];         /* the year it passed, or 0 */
    int standing;               /* what the town thinks of you, 0 to 100 */
    int running,party;          /* 1: you're running for mayor, and for which party */
    int spent;                  /* votes you've worked for */
    int terms;                  /* times you've been elected */
    int log_first,log_count;
    struct town_line log[TOWNLOG];
};
struct town town;

int law_on(int law) { return town.laws[law]!=0; }
int law_harvest() { int n,sum=0;for (n=0;n<LAWCOUNT;n++) { if (town.laws[n]) { sum+=law_table[n].harvest; } } return sum; }
int law_morale() { int n,sum=0;for (n=0;n<LAWCOUNT;n++) { if (town.laws[n]) { sum+=law_table[n].morale; } } return sum; }
int law_land() { int n,sum=0;for (n=0;n<LAWCOUNT;n++) { if (town.laws[n]) { sum+=law_table[n].land; } } return sum; }
int law_tax() { int n,sum=0;for (n=0;n<LAWCOUNT;n++) { if (town.laws[n]) { sum+=law_table[n].tax; } } return sum; }

/* farmers who like you a lot come over and help at harvest */
int neighbor_help() {
    int n,count=0;
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&town.who[n].bond>=4&&town.who[n].job==WORKFARMER) { count++; } }
    return smaller(count,3);
}
int friend_doctor() {
    int n;
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&town.who[n].bond>=4&&town.who[n].job==WORKDOCTOR) { return 1; } }
    return 0;
}

int home_foreign(void);
/* what they do all day */
const char* resident_work(int i) {
    const struct resident *r=&town.who[i];
    return r->job==WORKHOME&&!r->person.female?"Retired":r->job==WORKSHERIFF&&home_foreign()?"Constable":work_table[r->job].name;
}
int native_origin(void);
/* the English names come first, and then 12 for everybody else in the same order as peoples.c */
int family_kind(int family) { return family<ENGLISHSURNAMES?KINDENGLISH:1+(family-ENGLISHSURNAMES)/KINDNAMES; }
int kind_origin(int kind) { return kind<KINDNATIVE?kind:kind==KINDNATIVE?native_origin():kind==KINDBLACK?BLACKFAMILY:kind==KINDNORDIC?NORDIC:SLAVIC; }
int origin_kind(int origin) { return is_native(origin)?KINDNATIVE:origin==BLACKFAMILY?KINDBLACK:origin==NORDIC?KINDNORDIC:origin==SLAVIC?KINDEAST:origin; }

const char* person_first(const struct person* p,int name) {
    if (is_native(p->origin)) {
        while (worker_female(name)!=p->female) { name++; }
        return hand_first_name(name,p->origin);
    }
    if (old_name(p,name)!=NULL) { return old_name(p,name); }
    if (kind_men[p->origin][0]!=NULL) { return (p->female?kind_women:kind_men)[p->origin][name%KINDNAMES]; }
    return p->female?town_women[name]:town_men[name];
}
const char* first_name(int i) { return person_first(&town.who[i].person,town.who[i].name); }
void add_resident(char* text,int i) {
    if (i==TOWNYOU) { text_add(text,"You");return; }
    if (i<0) { text_add(text,"nobody");return; }
    text_add(text,first_name(i));text_add(text," ");text_add(text,surnames[town.who[i].family]);
}
int resident_age(int i,int year) { return year-town.who[i].person.born; }

#include "souls.c"

#endif
