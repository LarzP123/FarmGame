#ifndef NEARBY
#define NEARBY

/*
The other towns in the county. They start with one wagon like yours did, and then they grow, burn, flood, find lead, run out of
lead, fight over the county seat, steal each other's bells and sometimes disappear. People who leave your town go to one of
them, and people who come are from one of them, so it matters who's mad at who.
*/

/* what people call a new town: the one they left, New and the one they left, or whatever they saw first when they got there */
#define OLDTOWNS 90
#define TOWNCOLORS 12
#define TOWNTHINGS 16
#define NEARNAMES (1+OLDTOWNS*2+TOWNCOLORS*TOWNTHINGS)
/* Begin comma spacing override so lots of rows fit on a line */
const char* old_towns[OLDTOWNS]={ "Hamburg","Bremen","Hanover","Berlin","Dresden","Potsdam","Leipzig","Lubeck","Kiel","Oldenburg","Heidelberg","Weimar","Cassel","Frankfort","Baden","Ulm","Minden","Rostock",
    "Paris","Versailles","Marseilles","Lyons","Calais","Nantes","Rouen","Verdun","Cherbourg","Toulon","Vichy","Montpellier","Sedan","Dijon","Limerick","Dublin","Belfast","Cork","Galway","Waterford","Tipperary","Kildare",
    "Warsaw","Krakow","Lublin","Posen","Radom","Danzig","Oxford","Cambridge","Bristol","Bath","Plymouth","Dover","Chester","Lancaster","Manchester","Bedford","Exeter","Windsor","Richmond","Norwich","Durham","Glasgow","Edinburgh","Aberdeen","Dundee",
    "Bergen","Stockholm","Upsala","Malmo","Viborg","Christiania","Stavanger","Vienna","Prague","Pilsen","Geneva","Zurich","Lucerne","Lausanne","Rome","Milan","Naples","Florence","Venice","Verona","Lisbon","Madrid","Cadiz","Moscow","Odessa" };
const char* town_colors[TOWNCOLORS]={ "Red","White","Black","Blue","Green","Yellow","Gray","Silver","Golden","Clear","Big","Little" };
const char* town_things[TOWNTHINGS]={ "Creek","River","Lake","Oak","Rock","Springs","Prairie","Bluff","Pine","Fork","Hill","Grove","Falls","Elm","Valley","Bend" };
/* End comma spacing override */
/* the name for a number. It's good until four more of them have been asked for */
const char* near_title(int n) {
    static char made[4][30];
    static int next=0;
    char* t;
    if (n<=0||n>=NEARNAMES) { return "Your town"; }
    if (n<=OLDTOWNS) { return old_towns[n-1]; }
    next=(next+1)%4;t=made[next];t[0]='\0';
    if (n<=OLDTOWNS*2) { text_add(t,"New ");text_add(t,old_towns[n-OLDTOWNS-1]);return t; }
    n-=OLDTOWNS*2+1;text_add(t,town_colors[n/TOWNTHINGS]);text_add(t," ");text_add(t,town_things[n%TOWNTHINGS]);
    return t;
}
int new_near_name() {
    int roll=rand_range(1,100);
    return roll<=40?rand_range(1,OLDTOWNS):roll<=70?rand_range(OLDTOWNS+1,OLDTOWNS*2):rand_range(OLDTOWNS*2+1,NEARNAMES-1);
}
/* Begin comma spacing override so lots of rows fit on a line */
#define NEARKINDS 7
const char* near_kinds[NEARKINDS]={ "Farm town","Mill town","Lead mine","River landing","Sawmill town","College town","Hot springs" };
#define NEWSFOUNDED 0
#define NEWSFLOOD 1
#define NEWSFIRE 2
#define NEWSLEAD 3
#define NEWSEMPTY 4
#define NEWSBOSS 5
#define NEWSMAD 6
#define NEWSFRIENDS 7
#define NEWSBELL 8
#define NEWSBELLBACK 9
#define NEWSSEAT 10
#define NEWSRAIL 11
#define NEWSNORAIL 12
#define NEWSGHOST 13
#define NEWSBALL 14
#define NEWSPIE 15
#define NEWSCOLLEGE 16
#define NEWSSICK 17
#define NEWSTREES 18
#define NEWSROAD 19
#define NEWSSTATUE 20
#define NEWSCIRCUS 21
#define NEWSKINDS 22
struct news_info { const char* text;int loud;unsigned int color; };
const struct news_info news_table[NEWSKINDS]={
    { "Somebody's wagon broke, and now there's a town called @.",100,GOLD },
    { "The river came through @. They named the new pond.",35,CYAN },
    { "@ burned down to the pump. They're putting it back closer to the pump.",50,ORANGE },
    { "They found lead under @. Everybody there bought a hat.",60,GOLD },
    { "The mine in @ is empty. So are the hats.",60,GRAY },
    { "@ has somebody new in charge. The first law was about ducks.",12,WHITE },
    { "@ and # aren't speaking. It's about a sign.",35,ORANGE },
    { "@ and # had a picnic and nobody got hurt.",20,GREEN },
    { "Somebody from @ stole the bell from #.",80,ORANGE },
    { "# has its bell back from @. It's a little flat now.",70,GREEN },
    { "@ took the county seat from #. They came at night with nine wagons and took the desks.",100,GOLD },
    { "The railroad came to @. The mayor hugged the engine and it was hot.",90,CYAN },
    { "The railroad went around @. They can hear it.",60,GRAY },
    { "The last people left @. One of them locked it.",100,GRAY },
    { "@ beat # at baseball, 41 to 38.",22,WHITE },
    { "@ won the county pie contest. # says there was a thumb in it.",25,GOLD },
    { "@ built a college. It has one book and they're proud of it.",70,CYAN },
    { "There's a fever in @. The road's closed.",45,ORANGE },
    { "@ cut down its last tree and is looking around for another one.",60,ORANGE },
    { "There's a real road between @ and # now.",70,GREEN },
    { "@ put up a statue of its mayor. The mayor paid for it and posed for it and wrote the plaque.",40,WHITE },
    { "A circus got stuck in @. Some of it stayed.",40,MAGENTA }
};
/* End comma spacing override */

/* a new mayor and a pie contest happen all the time, so they don't always read the same */
#define NEARWAYS 6
const char* near_bosses[NEARWAYS]={ "@ has somebody new in charge. The first law was about ducks.","@ has a new mayor. The old one won't give back the chair.",
    "@ picked a new mayor by who could stand on a barrel longest.","The new mayor of @ painted the town hall. Only the front.",
    "@ has a new mayor, and everybody there says it was somebody else's idea.","The mayor of @ quit to raise geese. The new one's scared of geese." };
const char* near_pies[NEARWAYS]={ "@ won the county pie contest. # says there was a thumb in it.","@ won the county pie contest, and # wants to see the pie.",
    "@ beat # in the pie contest by one slice.","@ won the tug of war against #. It ended in the river.","@ grew the biggest pumpkin in the county. # says it's two pumpkins.",
    "@ won the plowing contest. The man from # plowed the judge's hat." };
const char* near_words(const struct near_news* d) {
    if (d->kind==NEWSBOSS) { return near_bosses[in_range(d->b,NEARWAYS)?d->b:0]; }
    if (d->kind==NEWSPIE) { return near_pies[d->year%NEARWAYS]; }
    return news_table[d->kind].text;
}

const char* near_name(int n) { return n<0||n>=NEARS||!world.near[n].used?"another town":near_title(world.near[n].name); }
int near_here(int n) { return in_range(n,NEARS)&&world.near[n].used&&!world.near[n].gone; }
/* one that's still there and isn't yours, or -1 */
int pick_near(int never) {
    int n,count=0,list[NEARS];
    for (n=1;n<NEARS;n++) { if (near_here(n)&&n!=never) { list[count++]=n; } }
    return count?list[rand_range(0,count-1)]:-1;
}
void near_story(char* text,const char* story,int a,int b) {
    const char* start=story;
    int from=(int)my_strlen(text);
    for (;*story;story++) {
        if (*story=='@'||*story=='#') { int who=*story=='@'?a:b;text_add(text,who==NEARHOME&&story!=start?"your town":near_name(who)); }
        else { text_add_char(text,*story); }
    }
    big_letters(text,from);
}
void near_tell(int kind,int a,int b) {
    struct near_news *d=&world.near_log[world.near_told%NEARNEWS];
    char text[300];
    d->year=world.now;d->kind=kind;d->a=a;d->b=b;world.near_told++;
    if (rand_range(1,100)>news_table[kind].loud||(world.loud>=LOUDEST&&news_table[kind].loud<100)) { return; }
    world.loud++;text[0]='\0';near_story(text,near_words(d),a,b);town_log(world.now,news_table[kind].color,text);
}
void near_feel(int a,int b,int change) {
    if (a<0||b<0||a==b) { return; }
    world.near[a].feel[b]=keep_between(world.near[a].feel[b]+change,-100,100);
    world.near[b].feel[a]=keep_between(world.near[b].feel[a]+change*3/4,-100,100);
}
void near_boss(struct near* t) { t->first=rand_range(0,TOWNNAMES-1);t->family=rand_range(0,ENGLISHSURNAMES-1); }

void near_new(int year) {
    int n,k,tries,at=-1;
    struct near *t;
    for (n=1;n<NEARS;n++) { if (!world.near[n].used) { at=n;break; } }
    if (at<0) { return; }
    t=&world.near[at];mem_set(t,0,sizeof(*t));
    for (tries=0;tries<40;tries++) {
        t->name=new_near_name();
        for (k=0,n=0;n<NEARS;n++) { k+=n!=at&&world.near[n].used&&world.near[n].name==t->name; }
        if (!k) { break; }
    }
    /* not on top of another one */
    for (tries=0;tries<60;tries++) {
        t->x=rand_range(6,94);t->y=rand_range(8,92);
        for (k=0,n=0;n<NEARS;n++) { k+=n!=at&&world.near[n].used&&abs_val(world.near[n].x-t->x)+abs_val(world.near[n].y-t->y)<26; }
        if (!k) { break; }
    }
    t->used=1;t->kind=rand_range(0,NEARKINDS-1);if (t->kind==5&&year<1820) { t->kind=0; }
    t->people=rand_range(25,70);t->money=40;t->since=year;near_boss(t);
    for (n=0;n<NEARS;n++) { if (world.near[n].used) { t->feel[n]=rand_range(-20,20);world.near[n].feel[at]=rand_range(-20,20); } }
    near_tell(NEWSFOUNDED,at,-1);
}
void land_start();
void near_start(int year) {
    int n;
    struct near *t=&world.near[NEARHOME];
    t->used=1;t->people=22;t->money=40;t->since=year;t->x=rand_range(42,58);t->y=rand_range(40,60);
    for (n=0;n<NEARBENDS;n++) { world.bends[n]=keep_between((n?world.bends[n-1]:rand_range(20,80))+rand_range(-16,16),8,92); }
    world.seat=NEARHOME;world.bell=NEARHOME;land_start();near_new(year);near_new(year);
}

/* people move to and from towns in proportion to how big they are. Returns where, or -1 for out west */
int near_move(int people) {
    int n,sum=0,pick;
    if (people<0&&rand_range(1,100)<=30) { return -1; }
    for (n=1;n<NEARS;n++) { sum+=near_here(n)?world.near[n].people:0; }
    if (sum<=0) { return -1; }
    pick=rand_range(1,sum);
    for (n=1;n<NEARS;n++) {
        if (!near_here(n)) { continue; }
        pick-=world.near[n].people;
        if (pick<=0) { world.near[n].people=bigger(world.near[n].people+people,1);return n; }
    }
    return -1;
}

int near_growth(const struct near* t,int year) {
    switch (t->kind) {
        case 1: { return year<1890?1:-1; }
        case 2: { return t->money>0?5:-7; }
        case 3: { return year<1850?3:t->rail?1:-2; }
        case 4: { return world.wild.now[WILDTREES]>420?3:-4; }
        case 5: { return 2; }
        case 6: { return year>=1860?2:0; }
    }
    return 1;
}

void near_year(int year) {
    int n,k,rate,rich,roll,rain=weather.rain[home_area()];
    struct near *t;
    world.near[NEARHOME].people=town_count()*(10+settled(year)/2)/10;
    if (law_on(LAWRAILROAD)&&!world.near[NEARHOME].rail) { world.near[NEARHOME].rail=year; }
    for (n=0,k=0;n<NEARS;n++) { k+=near_here(n); }
    if (k<NEARS&&year<1880&&rand_range(1,100)<=5) { near_new(year); }
    for (n=1;n<NEARS;n++) {
        t=&world.near[n];
        if (!near_here(n)) { continue; }
        rate=near_growth(t,year)+(t->rail?2:year>=1865?-2:0)+(world.seat==n?2:0)+rand_range(-3,3)-(t->people>2500?2:0)-(t->people>6000?3:0);
        t->people=keep_between(t->people+t->people*rate/100+rand_range(-2,3),0,12000);
        t->money=keep_between(t->money+rand_range(-4,6)+(t->rail?2:0)-(t->kind==2?7:0),-40,400);
        if (t->kind==2&&t->money<=0) { t->kind=0;near_tell(NEWSEMPTY,n,-1);t->people=t->people*7/10; }
        if (t->people<14) { t->gone=year;near_tell(NEWSGHOST,n,-1);if (world.seat==n) { world.seat=NEARHOME; } if (world.bell==n) { world.bell=NEARHOME; } continue; }
        k=pick_near(n);if (rand_range(1,4)==1||k<0) { k=NEARHOME; }
        roll=rand_range(1,1000);
        if (roll<=12+(rain>125?40:0)&&t->kind==3) { t->people=t->people*92/100;near_tell(NEWSFLOOD,n,-1); }
        else if (roll<=26) { t->people=t->people*85/100;t->money-=20;near_tell(NEWSFIRE,n,-1); }
        else if (roll<=32&&t->kind==0&&year<1880) { t->kind=2;t->money=rand_range(80,260);near_tell(NEWSLEAD,n,-1); }
        else if (roll<=60) { near_boss(t);near_tell(NEWSBOSS,n,world.near_told%NEARWAYS); }
        else if (roll<=90) { near_feel(n,k,-rand_range(20,45));near_tell(NEWSMAD,n,k); }
        else if (roll<=125) { near_feel(n,k,rand_range(15,35));near_tell(NEWSFRIENDS,n,k); }
        else if (roll<=150&&k!=NEARHOME&&t->feel[k]<=-30) { near_feel(n,k,-25);near_tell(NEWSBELL,n,k); }
        else if (roll<=172&&year>=1867) { near_feel(n,k,-6);near_tell(NEWSBALL,n,k); }
        else if (roll<=195) { near_feel(n,k,-4);near_tell(NEWSPIE,n,k); }
        else if (roll<=203&&year>=1820&&t->people>400&&t->kind!=5) { t->kind=5;near_tell(NEWSCOLLEGE,n,-1); }
        else if (roll<=215) { t->people=t->people*93/100;near_tell(NEWSSICK,n,-1); }
        else if (roll<=222&&t->money>120) { t->money-=60;near_tell(NEWSSTATUE,n,-1); }
        else if (roll<=230&&year>=1810) { near_tell(NEWSCIRCUS,n,-1); }
        else if (roll<=300&&t->kind==4&&world.wild.now[WILDTREES]<420) { t->kind=0;near_tell(NEWSTREES,n,-1); }
        if (year>=1848&&!t->rail) {
            rich=t->people/120+t->money/40+(year-1848)/8;
            if (rand_range(1,100)<=smaller(rich,14)) { t->rail=year;near_tell(NEWSRAIL,n,-1); }
            else if (rand_range(1,300)==1) { near_tell(NEWSNORAIL,n,-1);t->people=t->people*9/10; }
        }
        /* the biggest one wants the courthouse */
        if (world.seat!=n&&t->people>world.near[world.seat].people*3/2+30&&year>=1800&&rand_range(1,100)<=5) {
            near_tell(NEWSSEAT,n,world.seat);near_feel(n,world.seat,-60);world.seat=n;
        }
        for (k=0;k<NEARS;k++) { if (rand_range(1,10)==1) { t->feel[k]=t->feel[k]*9/10; } }
    }
}

/* percent more for land around here */
int near_land() { int n,sum=world.seat==NEARHOME?4:-1;for (n=1;n<NEARS;n++) { sum+=near_here(n)&&world.near[n].road?2:0; } return sum; }

int near_fine() {
    int n,k;
    if (!in_range(world.seat,NEARS)||!in_range(world.bell,NEARS)||world.near_told<0||!world.near[NEARHOME].used) { return 0; }
    for (n=0;n<NEARBENDS;n++) { if (!in_range(world.bends[n],101)) { return 0; } }
    for (n=0;n<NEARS;n++) {
        const struct near *t=&world.near[n];
        if (!in_range(t->name,NEARNAMES)||!in_range(t->kind,NEARKINDS)||!in_range(t->first,TOWNNAMES)||!in_range(t->family,SURNAMES)||!in_range(t->x,101)||!in_range(t->y,101)||!in_range(t->people,20001)) { return 0; }
        for (k=0;k<NEARS;k++) { if (abs_val(t->feel[k])>100) { return 0; } }
    }
    for (n=0;n<NEARNEWS;n++) { if (!in_range(world.near_log[n].kind,NEWSKINDS)) { return 0; } }
    return 1;
}

#endif
