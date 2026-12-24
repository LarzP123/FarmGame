#ifndef PEOPLES
#define PEOPLES

/*
Whose families live in town, out of every 1000 people, back to 1750. Newcomers come in waves and every game's waves are
different sizes, so the town can start out speaking French and end up speaking German, or never change at all.
Anybody new you meet gets picked from this.
*/

#define PEOPLESTART 1750
#define PEOPLEYEARS (GAMEYEARS+50)
#define KINDENGLISH 0   /* the first four are the same as where a person's family is from */
#define KINDNATIVE 4
#define KINDBLACK 5
#define KINDNORDIC 6
#define KINDEAST 7
#define KINDS 8

const char* kind_names[KINDS]={ "English","German","Irish","French","Indian","Black","Swedish & Norwegian","Polish & Czech" };
const unsigned int kind_colors[KINDS]={ COLRGB(90,150,240),COLRGB(240,200,70),COLRGB(80,200,110),COLRGB(200,110,220),COLRGB(190,120,70),COLRGB(140,140,150),COLRGB(120,220,230),COLRGB(235,110,90) };
const char* kind_talk[KINDS]={
    "English now. The preacher says hello to everybody twice.","German now. The bakery got a lot better.","with a brogue now. The fiddler has work every night.",
    "French now. Supper takes three hours.","Ojibwe and Lakota more than anything else.","the way they did in Kentucky and Virginia. The church choir doubled.",
    "Swedish and Norwegian now. There's fish in everything.","Polish and Czech now. Somebody brought an accordion."
};

struct peoples {
    int share[KINDS];
    int wave[KINDS];      /* percent of the usual number who come, different every game */
    int top;
    short past[KINDS][PEOPLEYEARS];
};
struct peoples peoples;

/* how many of the newcomers in a year are from where, before the game's own luck */
int kind_wave(int kind,int year) {
    switch (kind) {
        case KINDENGLISH: { return year<1790?22:year<1850?50:28; }
        case 1: { return year<1800?6:year<1830?14:year<1895?46:16; }
        case 2: { return year<1820?6:year<1844?16:year<1870?44:12; }
        case 3: { return year<1765?40:year<1810?12:4; }
        case KINDNATIVE: { return year<1790?12:2; }
        case KINDBLACK: { return year<1860?4:year<1910?9:20; }
        case KINDNORDIC: { return year<1850?0:year<1910?26:8; }
        default: { return year<1870?0:year<1915?30:10; }
    }
}

int top_kind() {
    int n,top=0;
    for (n=1;n<KINDS;n++) { if (peoples.share[n]>peoples.share[top]) { top=n; } }
    return top;
}

void peoples_start() {
    int n,sum=0,french=french_territory()||rand_range(1,100)<=35;
    mem_set(&peoples,0,sizeof(peoples));
    peoples.share[KINDNATIVE]=rand_range(300,460);
    peoples.share[3]=french?rand_range(260,420):rand_range(20,90);
    peoples.share[1]=rand_range(20,90);peoples.share[2]=rand_range(10,50);peoples.share[KINDBLACK]=rand_range(10,30);
    for (n=1;n<KINDS;n++) { sum+=peoples.share[n]; }
    peoples.share[KINDENGLISH]=1000-sum;
    for (n=0;n<KINDS;n++) { peoples.wave[n]=rand_range(0,3)==0?rand_range(150,260):rand_range(40,130); }
    peoples.top=top_kind();
}

/* one year. Returns the new biggest group, or -1 when it's the same as before */
int peoples_year(int year) {
    int n,total=0,sum=0,odds[KINDS],coming,top,index=year-PEOPLESTART;
    coming=rand_range(12,34);
    if (rand_range(1,14)==1) { peoples.wave[rand_range(0,KINDS-1)]=rand_range(30,320); }
    for (n=0;n<KINDS;n++) { odds[n]=kind_wave(n,year)*peoples.wave[n];total+=odds[n]; }
    for (n=0;n<KINDS;n++) { peoples.share[n]=bigger(peoples.share[n]*(1000-coming)/1000+(int)part_of(coming,odds[n],bigger(total,1)),0);sum+=peoples.share[n]; }
    /* whatever rounding lost or made up goes to the biggest group */
    top=top_kind();
    peoples.share[top]+=1000-sum;
    if (index>=0&&index<PEOPLEYEARS) { for (n=0;n<KINDS;n++) { peoples.past[n][index]=(short)peoples.share[n]; } }
    if (top!=peoples.top&&peoples.share[top]>peoples.share[peoples.top]+15) { peoples.top=top;return top; }
    return -1;
}

/* where a new person's family is from: one of the first four, by how many there are */
int peoples_pick() {
    int n,total=0,roll;
    for (n=0;n<4;n++) { total+=peoples.share[n]; }
    if (total<=0) { return LOCALFAMILY; }
    roll=rand_range(1,total);
    for (n=0;n<3&&roll>peoples.share[n];n++) { roll-=peoples.share[n]; }
    return n;
}

/* how much each group counts when a family moves into town. Most Indian families keep to their own towns, so you
mostly meet the settlers even when there are more of them than anybody. Everybody else in town is from Europe */
int kind_weight(int kind) { return kind==KINDBLACK?0:kind==KINDNATIVE?peoples.share[kind]/6:peoples.share[kind]; }

#endif
