#ifndef DIGGING
#define DIGGING

/*
Under the barn. There's soil, then clay, then gravel with water in it, then limestone with holes in it, then shale with coal
in it, and then granite, and nobody knows what's under the granite. Every game's ground is different. Dig too wide without
timber and it comes down. Dig into the wet gravel and the water comes with you. Dig into the wrong hole and something's home.
*/

#define DIGSOIL 0
#define DIGCLAY 1
#define DIGGRAVEL 2
#define DIGSPRING 3
#define DIGLIME 4
#define DIGSHALE 5
#define DIGGRANITE 6
#define DIGCOAL 7
#define DIGLEAD 8
#define DIGSALT 9
#define DIGBONES 10
#define DIGARROWS 11
#define DIGCHEST 12
#define DIGCAVE 13
#define DIGGAS 14
#define DIGDEEPDOOR 15
#define DIGKINDS 16
struct dig_info { const char* name;unsigned int color,dots;const char* about; };
/* Begin comma spacing override so lots of rows fit on a line */
const struct dig_info dig_table[DIGKINDS]={
    { "Soil",COLRGB(112,78,48),0,"Soft. It comes down if you dig it wide." },
    { "Clay",COLRGB(160,96,64),0,"Holds itself up, mostly." },
    { "Gravel",COLRGB(140,130,116),COLRGB(110,100,90),"Comes down a lot." },
    { "Wet gravel",COLRGB(96,120,140),COLRGB(80,150,230),"There's water in it, and it would like to come in." },
    { "Limestone",COLRGB(196,190,170),0,"Good rock. You could live in it." },
    { "Shale",COLRGB(86,88,100),0,"Breaks into plates. So does the roof." },
    { "Granite",COLRGB(120,112,122),COLRGB(200,150,150),"Takes two." },
    { "Coal",COLRGB(86,88,100),COLRGB(20,20,24),"Burns, and it's worth something." },
    { "Lead",COLRGB(196,190,170),COLRGB(70,80,120),"Heavy and gray. The gun shop buys it." },
    { "Salt",COLRGB(196,190,170),COLRGB(255,255,255),"Keeps meat. The store buys it." },
    { "Something white",COLRGB(160,96,64),COLRGB(244,240,220),"It isn't a rock." },
    { "Something sharp",COLRGB(112,78,48),COLRGB(220,220,230),"Somebody made it." },
    { "Something square",COLRGB(160,96,64),COLRGB(230,180,60),"Nothing down here is square on its own." },
    { "A hole",COLRGB(30,24,40),0,"It goes back further than the lamp does." },
    { "Bad air",COLRGB(86,88,100),COLRGB(150,210,90),"It smells like nothing. That's the bad part." },
    { "A door",COLRGB(120,112,122),COLRGB(200,120,40),"There's a door down here." }
};
/* End comma spacing override */

int dig_kind(int r,int c) { return world.digs.ground[r][c]/DIGSTATES; }
int dig_state(int r,int c) { return world.digs.ground[r][c]%DIGSTATES; }
void dig_set(int r,int c,int kind,int state) { world.digs.ground[r][c]=kind*DIGSTATES+state; }
int dig_open(int r,int c) { return r>=0&&r<DIGROWS&&c>=0&&c<DIGCOLS&&dig_state(r,c)!=DIGNOTDUG; }
int dig_next(int r,int c) { return dig_open(r-1,c)||dig_open(r+1,c)||dig_open(r,c-1)||dig_open(r,c+1); }
/* you can stand next to it with dry feet */
int dig_dry(int r,int c) { return dig_open(r,c)&&dig_state(r,c)!=DIGWET; }
int can_dig(int r,int c) { return !dig_open(r,c)&&(dig_dry(r-1,c)||dig_dry(r+1,c)||dig_dry(r,c-1)||dig_dry(r,c+1)); }

/* n lumps of something that only comes in one kind of rock */
void dig_lumps(int kind,int in,int lumps,int size) {
    int n,k,r,c,tries;
    for (n=0;n<lumps;n++) {
        for (tries=0;tries<200;tries++) { r=rand_range(1,DIGROWS-1);c=rand_range(0,DIGCOLS-1);if (dig_kind(r,c)==in) { break; } }
        if (tries==200) { return; }
        for (k=0;k<size;k++) {
            if (r>0&&r<DIGROWS&&c>=0&&c<DIGCOLS&&dig_kind(r,c)==in) { dig_set(r,c,kind,DIGNOTDUG); }
            if (rand_range(0,3)==0) { r+=rand_range(0,1)*2-1; } else { c+=rand_range(0,1)*2-1; }
            r=keep_between(r,1,DIGROWS-1);c=keep_between(c,0,DIGCOLS-1);
        }
    }
}
void dig_start() {
    const int layers[5]={ DIGSOIL,DIGCLAY,DIGGRAVEL,DIGLIME,DIGSHALE };
    const int floors[5]={ 2,5,7,10,14 };
    int r,c,n,tilt=rand_range(-1,1),bump=0;
    for (c=0;c<DIGCOLS;c++) {
        if (rand_range(1,4)==1) { bump=keep_between(bump+rand_range(-1,1),-1,1); }
        for (r=0;r<DIGROWS;r++) {
            for (n=0;n<5&&r>=floors[n]+(n?bump+tilt*(c-DIGDOOR)/12:0);n++) { }
            dig_set(r,c,n==5||r==DIGROWS-1?DIGGRANITE:layers[n],DIGNOTDUG);
        }
    }
    dig_lumps(DIGSPRING,DIGGRAVEL,3,6);dig_lumps(DIGCAVE,DIGLIME,rand_range(1,3),7);
    dig_lumps(DIGCOAL,DIGSHALE,4,9);dig_lumps(DIGGAS,DIGSHALE,3,1);dig_lumps(DIGLEAD,DIGLIME,3,4);dig_lumps(DIGSALT,DIGLIME,2,3);
    dig_lumps(DIGBONES,DIGCLAY,2,3);dig_lumps(DIGARROWS,DIGSOIL,3,1);if (rand_range(0,2)) { dig_lumps(DIGCHEST,DIGCLAY,1,1); }
    dig_set(DIGROWS-1,rand_range(2,DIGCOLS-3),DIGDEEPDOOR,DIGNOTDUG);
    dig_set(0,DIGDOOR,DIGSOIL,DIGWOOD);
}

/* dry squares near the top, where it's cool. That's a cellar */
int cellar_size() { int r,c,n=0;for (r=1;r<5;r++) { for (c=0;c<DIGCOLS;c++) { n+=dig_dry(r,c); } } return n; }
/* what rots in the barn every year, in percent, before the town's granary */
int barn_rot() { return bigger(12-cellar_size(),3); }
/* a hole full of water is a well */
int dig_well() { int r,c,n=0;for (r=0;r<DIGROWS;r++) { for (c=0;c<DIGCOLS;c++) { n+=dig_state(r,c)==DIGWET; } } return smaller(n*3,18); }

/* water goes down first, and then sideways. Returns how many squares it got */
int dig_flood() {
    int r,c,got=0,go[DIGROWS][DIGCOLS];
    for (r=0;r<DIGROWS;r++) {
        for (c=0;c<DIGCOLS;c++) {
            go[r][c]=0;
            if (!dig_dry(r,c)||r==0) { continue; }
            if (r>0&&dig_state(r-1,c)==DIGWET) { go[r][c]=1; }
            if ((c>0&&dig_state(r,c-1)==DIGWET&&!dig_dry(r+1,c-1))||(c<DIGCOLS-1&&dig_state(r,c+1)==DIGWET&&!dig_dry(r+1,c+1))) { go[r][c]=1; }
        }
    }
    for (r=0;r<DIGROWS;r++) { for (c=0;c<DIGCOLS;c++) { if (go[r][c]) { world.digs.ground[r][c]+=DIGWET-dig_state(r,c);got++; } } }
    return got;
}
/* how wide the room is there without anything holding it up */
int dig_span(int r,int c) {
    int left=c,right=c;
    while (left>0&&dig_state(r,left-1)==DIGOPEN) { left--; }
    while (right<DIGCOLS-1&&dig_state(r,right+1)==DIGOPEN) { right++; }
    return right-left+1;
}
int dig_soft(int kind) { return kind==DIGSOIL||kind==DIGGRAVEL||kind==DIGSPRING?16:kind==DIGSHALE||kind==DIGCOAL||kind==DIGGAS?11:kind==DIGLIME||kind==DIGGRANITE||kind==DIGCAVE?2:7; }

/* people in town dig wells, and wells find things */
void dig_town(int year) {
    int i,n;
    if (rand_range(1,100)>4) { return; }
    i=pick_resident(year,0,NOBODY);if (i==NOBODY) { return; }
    n=rand_range(0,2)?DIGLEAD+rand_range(0,3):DIGCAVE;
    deed_add(n==DIGCAVE?DEEDWELLHOLE:DEEDWELL,rec_of(i),0,n==DIGCAVE?-1:n);
    if (n==DIGCAVE) { hurt_person(i,2,60); } else { town.who[i].money+=6; }
}

int dig_fine() {
    int r,c;
    const struct digs *d=&world.digs;
    for (r=0;r<DIGROWS;r++) { for (c=0;c<DIGCOLS;c++) { if (!in_range(d->ground[r][c],DIGKINDS*DIGSTATES)) { return 0; } } }
    return in_range(d->picks,20)&&in_range(d->bird,2)&&in_range(d->door,2);
}

#endif
