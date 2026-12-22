#ifndef GHOSTSFILE
#define GHOSTSFILE

/*
Somebody who dies with something unfinished sometimes stays in the house. They aren't mean about it, but nobody there sleeps.
They go when somebody finishes it for them, when they get bored, or when the house burns down.
*/

#define GHOSTWISH 0
#define GHOSTFEUD 1
#define GHOSTLOVE 2
#define GHOSTTHING 3
#define GHOSTBILL 4
#define GHOSTWHYS 5
/* Begin comma spacing override so lots of rows fit on a line */
const char* ghost_whys[GHOSTWHYS]={ "never got to do what they wanted","isn't done being mad at #","never told #","wants to know who has their things","still owes the store for a ham" };
const char* ghost_signs[6]={ "The chairs are all facing the wall in the morning.","Something hums in the chimney, a little flat.","The dog won't go upstairs, and there's no upstairs.","The bread rises when nobody made any.","Every door is open at three, politely.","There's a cold spot by the stove, and it moves when you talk about it." };
/* End comma spacing override */

int ghost_here(int rec) { int n;for (n=0;n<GHOSTS;n++) { if (world.ghost[n].used&&world.ghost[n].rec==rec) { return n; } } return -1; }
int ghosts_now() { int n,count=0;for (n=0;n<GHOSTS;n++) { count+=world.ghost[n].used; } return count; }
/* called while they're still in their spot */
void ghost_maybe(int i) {
    const struct soul *s=&world.soul[i];
    const struct resident *r=&town.who[i];
    struct ghost *g;
    int n,why=-1,about=0;
    if (resident_age(i,world.now)<18||rand_range(1,100)>24) { return; }
    if (r->foe!=NOBODY&&rand_range(0,1)) { why=GHOSTFEUD;about=rec_of(r->foe); }
    else if (s->love&&spot_of(s->love)!=NOBODY) { why=GHOSTLOVE;about=s->love; }
    else if (!s->wish_year&&s->nature[NATUREWONDER]>=45) { why=GHOSTWISH; }
    else if (s->nature[NATUREGREED]>=60) { why=GHOSTTHING; }
    else if (r->money<4) { why=GHOSTBILL; }
    if (why<0) { return; }
    for (n=0;n<GHOSTS&&world.ghost[n].used;n++) { }
    if (n==GHOSTS) { return; }
    g=&world.ghost[n];g->used=1;g->rec=s->rec;g->why=why;g->about=about;g->since=world.now;
    deed_add(DEEDGHOST,s->rec,0,-1);
}
void ghost_goes(int n,int happy) { deed_add(happy?DEEDREST:DEEDFADED,world.ghost[n].rec,0,-1);mem_set(&world.ghost[n],0,sizeof(struct ghost)); }
/* the ones who live with it, or live closest */
int ghost_house(int n) {
    int i,rec=world.ghost[n].rec;
    for (i=0;i<TOWNSPOTS;i++) { if (town.who[i].used&&(world.rec[world.soul[i].rec].father==rec||world.rec[world.soul[i].rec].mother==rec||world.rec[rec].spouse==world.soul[i].rec)) { return i; } }
    for (i=0;i<TOWNSPOTS;i++) { if (town.who[i].used&&world.rec[world.soul[i].rec].family==world.rec[rec].family) { return i; } }
    return NOBODY;
}
void ghosts_year() {
    int n,i,k;
    for (n=0;n<GHOSTS;n++) {
        struct ghost *g=&world.ghost[n];
        if (!g->used) { continue; }
        if (((g->why==GHOSTFEUD||g->why==GHOSTLOVE)&&spot_of(g->about)==NOBODY)||rand_range(1,100)<=(world.now-g->since>25?16:5)) { ghost_goes(n,g->why==GHOSTLOVE||g->why==GHOSTFEUD);continue; }
        i=ghost_house(n);
        if (i!=NOBODY) { world.soul[i].stress=smaller(world.soul[i].stress+6,100);world.soul[i].need[NEEDQUIET]=bigger(world.soul[i].need[NEEDQUIET]-15,0);world.soul[i].need[NEEDCHURCH]=smaller(world.soul[i].need[NEEDCHURCH]+5,100); }
        if (g->why==GHOSTFEUD) { k=spot_of(g->about);if (k!=NOBODY) { world.soul[k].stress=smaller(world.soul[k].stress+10,100); } }
    }
}

int ghosts_fine() {
    int n;
    for (n=0;n<GHOSTS;n++) { if (!in_range(world.ghost[n].used,2)||!in_range(world.ghost[n].rec,RECORDS)||!in_range(world.ghost[n].about,RECORDS)||!in_range(world.ghost[n].why,GHOSTWHYS)||(world.ghost[n].used&&!world.rec[world.ghost[n].rec].used)) { return 0; } }
    return 1;
}

#endif
