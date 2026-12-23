#ifndef IDEASFILE
#define IDEASFILE

/*
What people know. Somebody curious works something out, or it comes in on a wagon, and then it goes from friend to friend. Proud
people don't listen and religious ones ask the preacher first. Some of it is wrong. When the last person who knows a thing dies
it's gone, unless they wrote it down. The rest of the town asks idea_share() how many people do it that way.
*/

#define IDEAHANDS 0
#define IDEABOIL 1
#define IDEACANS 2
#define IDEATURNS 3
#define IDEAROD 4
#define IDEASCRATCH 5
#define IDEAWIRE 6
#define IDEATRUSS 7
#define IDEASTOVE 8
#define IDEASMOKE 9
#define IDEABOOKS 10
#define IDEASTRETCH 11
#define IDEAGLASSES 12
#define IDEABUCKETS 13
#define IDEAONION 14
#define IDEABLEED 15
#define IDEANIGHT 16
#define IDEAMOON 17
#define IDEAFISH 18
#define IDEATONIC 19
#define IDEAUNSURE 2     /* it's true in some games and not in others */
struct idea_info { const char* name;const char* about;const char* truth;int first,works,skill; };
/* Begin comma spacing override so lots of rows fit on a line */
const struct idea_info idea_table[IDEAS]={
    { "Washing your hands","Before the doctor touches anything, and not only after.","Cuts don't go bad as much.",1795,1,SKILLDOCTOR },
    { "Boiling the water","It kills whatever's swimming in it.","Half as many people get sick from the water.",1780,1,SKILLCOOK },
    { "Canning","Cook it, put it in a jar and don't open it until February.","Food lasts the winter.",1812,1,SKILLCOOK },
    { "Turning the fields","Wheat, then turnips, then nothing, then wheat.","More grain from the same dirt, and yours gets some nitrogen back.",1750,1,SKILLFARM },
    { "Lightning rods","A long iron stick on the roof with its feet in the ground.","Fewer fires.",1755,1,SKILLSMITH },
    { "The cow scratch","Get a little sick from a cow and you won't get a lot sick from a person.","Smallpox goes around people who had it.",1798,1,SKILLDOCTOR },
    { "Wire with teeth","It's a fence, and it's angry.","Animals with names stay out of barns.",1868,1,SKILLSMITH },
    { "Triangles","A bridge made of triangles doesn't fold.","Bridges fall in half as often.",1820,1,SKILLWOOD },
    { "The iron stove","Put the fire in a box and the heat stays in the room.","Half as much firewood.",1770,1,SKILLSMITH },
    { "The smokehouse","Hang a pig in smoke for a month.","Meat keeps, even without salt.",1750,1,SKILLCOOK },
    { "Writing it down twice","Once for what came in and once for what went out.","Shops go broke less.",1765,1,SKILLTALK },
    { "Bending your knees","When you lift something. Not your back. Your knees.","Fewer people get hurt.",1800,1,SKILLWOOD },
    { "Glass on your nose","The letters come closer if you look through a window.","Old people don't forget how to do things.",1760,1,SKILLSEW },
    { "Standing in a line","With buckets, from the river to the fire.","Fires don't spread as far.",1760,1,SKILLTALK },
    { "An onion in your sock","It pulls the fever out through your foot.","Your sock smells. That's all it does.",1750,0,SKILLDOCTOR },
    { "Letting some blood out","There's too much of it, and that's why you're sick.","It makes sick people sicker.",1750,0,SKILLDOCTOR },
    { "Night air is poison","Shut every window and stuff the keyhole.","Everybody breathes on each other all night and gets sick.",1750,0,SKILLTALK },
    { "Planting by the moon","Roots when it's thin and corn when it's fat.","",1750,IDEAUNSURE,SKILLFARM },
    { "A fish under the corn","One fish for every hill of corn. The corn eats it.","",1750,IDEAUNSURE,SKILLFARM },
    { "A spoon of tonic","For your blood, your hair and your marriage.","",1815,IDEAUNSURE,SKILLTALK }
};
#define BOOKTITLES 10
const char* story_titles[BOOKTITLES]={ "The Year It Happened","I Was There","What Really Happened","A True Account","Nobody Asked Me","My Side of It","It Was Worse Than They Say","Remembering","A Warning","Everybody Lied" };
const char* idea_titles[BOOKTITLES]={ "How To","Common Sense About","The Plain Truth of","A Friend to","Twelve Lessons in","The Secret of","A Mother's Book of","Against the Enemies of","A Short Word on","An Extremely Long Word on" };
/* End comma spacing override */

int knows(int i,int kind) { return i==TOWNYOU?(world.your_ideas>>kind)&1:(world.soul[i].ideas>>kind)&1; }
/* percent of the grown-ups in town who do it */
int idea_share(int kind) {
    int n,all=0,sum=0;
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&resident_age(n,world.now)>=16) { all++;sum+=knows(n,kind); } }
    return sum*100/bigger(all,1);
}
/* the same, but only when there's anything to it */
int idea_help(int kind) { return world.idea[kind].works?idea_share(kind):0; }
int in_a_book(int kind) { int n;for (n=0;n<BOOKS;n++) { if (world.book[n].used&&world.book[n].idea==kind+1) { return 1; } } return 0; }
void add_idea(char* text,int kind) { if (in_range(kind,IDEAS)) { text_add(text,idea_table[kind].name); } }
void add_book(char* text,int n) {
    const struct book *b=&world.book[n];
    if (b->idea) { text_add(text,idea_titles[b->title]);text_add(text," ");add_idea(text,b->idea-1); } else { text_add(text,story_titles[b->title]); }
}

void ideas_start(int year) {
    int n;
    for (n=0;n<IDEAS;n++) { world.idea[n].works=idea_table[n].works==IDEAUNSURE?rand_range(0,1):idea_table[n].works; }
    world.idea[IDEASMOKE].year=world.idea[IDEABLEED].year=world.idea[IDEANIGHT].year=year;
}
/* what somebody brings with them when they get here. The older the year, the less there is to know */
void ideas_pack(int i,int year) {
    int n;
    for (n=0;n<IDEAS;n++) {
        if (year<idea_table[n].first||(!world.idea[n].year&&rand_range(1,100)>3)) { continue; }
        if (rand_range(1,100)<=smaller(8+(year-idea_table[n].first)/3,45)) { world.soul[i].ideas|=1<<n;if (!world.idea[n].year) { world.idea[n].year=year;world.idea[n].first=world.soul[i].rec; } }
    }
}
/* 1 when they let somebody tell them something */
int listens(int i,int from,int kind) {
    const struct soul *s=&world.soul[i];
    int odds=20+s->nature[NATUREWONDER]/3-s->nature[NATUREPROUD]/4-(kind!=IDEANIGHT&&kind!=IDEAONION&&kind!=IDEABLEED?s->nature[NATUREFAITH]/8:-6);
    if (from>=0) { odds+=world.feel[i][from]/4+world.soul[from].skill[SKILLTALK]+(town.who[i].spouse==from?15:0); }
    return rand_range(1,100)<=keep_between(odds,2,80);
}
void idea_starts(int i,int kind,int from) {
    struct idea *d=&world.idea[kind];
    int again=d->lost>0;
    if (!d->year) { d->first=rec_of(i); }
    d->year=world.now;d->from=from;
    if (i==TOWNYOU) { world.your_ideas|=1<<kind; } else { world.soul[i].ideas|=1<<kind; }
    deed_add(from?DEEDIDEACAME:again?DEEDIDEAAGAIN:DEEDIDEA,rec_of(i),0,kind);
}
void write_book(int i,int kind) {
    int n,at=0;
    struct book *b;
    const struct deed *d=NULL;
    for (n=0;n<BOOKS;n++) { if (!world.book[n].used) { at=n;break; } if (world.book[n].copies<world.book[at].copies) { at=n; } }
    b=&world.book[at];
    if (kind<0) {
        for (n=0;n<20&&(d==NULL||deed_table[d->kind].loud<60||d->kind==DEEDBOOK);n++) { d=deed_at(rand_range(bigger(world.deeds-900,0),world.deeds-1)); }
        if (d==NULL||deed_table[d->kind].loud<60||d->kind==DEEDTALE||d->kind==DEEDBOOK) { return; }
    }
    mem_set(b,0,sizeof(*b));b->used=1;b->writer=rec_of(i);b->year=world.now;b->idea=kind+1;b->title=rand_range(0,BOOKTITLES-1);b->copies=rand_range(3,12);
    if (d!=NULL) { b->deed_kind=d->kind;b->a=d->a;b->b=d->b;b->x=d->thing; }
    deed_add(DEEDBOOK,rec_of(i),0,at);if (i>=0) { soul_memory(i,MEMMADE,0,45);world.soul[i].need[NEEDWORK]=100; }
}

void ideas_year(int year) {
    int n,i,k,kind,from;
    /* somebody figures something out. It takes a curious one, and it helps to be good at it */
    for (n=0;n<3;n++) {
        kind=rand_range(0,IDEAS-1);i=pick_resident(year,0,NOBODY);
        if (i==NOBODY||year<idea_table[kind].first||world.idea[kind].year||world.soul[i].jail) { continue; }
        if (rand_range(1,1000)<=world.soul[i].nature[NATUREWONDER]/3+world.soul[i].skill[idea_table[kind].skill]*3+(year-idea_table[kind].first)/3) { idea_starts(i,kind,0); }
    }
    /* and some of it comes with a wagon */
    if (rand_range(1,100)<=9) {
        kind=rand_range(0,IDEAS-1);i=pick_resident(year,0,NOBODY);from=pick_near(-1);
        if (i!=NOBODY&&from>0&&year>=idea_table[kind].first+10&&!knows(i,kind)&&idea_share(kind)<5) { idea_starts(i,kind,from+1); }
    }
    for (i=0;i<TOWNSPOTS;i++) {
        struct soul *s=&world.soul[i];
        if (!town.who[i].used||resident_age(i,year)<10) { continue; }
        kind=rand_range(0,IDEAS-1);
        /* parents, friends and whoever's standing around the store */
        for (k=0;k<3;k++) {
            from=k==0?town.who[i].father:k==1?town.who[i].pal:pick_resident(year,0,i);
            if (from!=NOBODY&&!knows(i,kind)&&knows(from,kind)&&listens(i,from,kind)) { s->ideas|=1<<kind;break; }
        }
        if (!knows(i,kind)&&in_a_book(kind)&&plot_open(6)&&rand_range(1,100)<=12) { s->ideas|=1<<kind; }
        /* what doesn't work wears off, slowly, and mostly on people who look at things */
        if (knows(i,kind)&&!world.idea[kind].works&&rand_range(1,100)<=2+s->nature[NATUREWONDER]/20+(world.idea[kind].tested?10:0)+(year>1870?5:0)) { s->ideas&=~(1<<kind); }
        if (s->skill[SKILLTALK]>=8&&resident_age(i,year)>=25&&rand_range(1,1000)<=13) {
            for (k=0,n=0;n<IDEAS;n++) { if (knows(i,n)&&!in_a_book(n)&&rand_range(0,2)==0) { k=n+1; } }
            write_book(i,rand_range(0,2)?k-1:-1);
        }
    }
    for (n=0;n<BOOKS;n++) { if (world.book[n].used) { world.book[n].copies=smaller(world.book[n].copies+rand_range(-3,3)/3,99);if (world.book[n].copies<=0) { mem_set(&world.book[n],0,sizeof(struct book)); } } }
    /* gone when the last one who knew it is */
    for (n=0;n<IDEAS;n++) {
        if (!world.idea[n].year||idea_share(n)>0||in_a_book(n)) { continue; }
        if (world.idea[n].year<year) { world.idea[n].lost++;if (idea_table[n].works==1) { deed_add(DEEDIDEALOST,0,0,n); } }
        world.idea[n].year=0;
    }
}
int ideas_fine() {
    int n;
    for (n=0;n<IDEAS;n++) { if (!in_range(world.idea[n].first,RECORDS)||!in_range(world.idea[n].from,NEARS+1)||!in_range(world.idea[n].works,2)) { return 0; } }
    for (n=0;n<BOOKS;n++) { const struct book *b=&world.book[n];if (!in_range(b->writer,RECORDS)||!in_range(b->idea,IDEAS+1)||!in_range(b->title,BOOKTITLES)||!in_range(b->a,RECORDS)||!in_range(b->b,RECORDS)||!in_range(b->deed_kind,DEEDKINDS)) { return 0; } }
    return 1;
}

#endif
