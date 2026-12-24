#ifndef BELIEFS
#define BELIEFS

/*
What people in town believe, sing and celebrate. Nobody wrote any of it ahead of time. A church is a name and three rules, and
when somebody can't stand the preacher they start one with a different rule. A song is about something that happened, and
people sing it until they forget who it was about. A holiday is the same thing with food.
*/

#define SECTFIRSTS 14
#define SECTSECONDS 12
/* Begin comma spacing override so lots of rows fit on a line */
const char* sect_firsts[SECTFIRSTS]={ "First","Second","Quiet","Loud","True","Truer","Upright","Unpainted","Slow","Regular","Improved","Original","Barefoot","Everlasting" };
const char* sect_seconds[SECTSECONDS]={ "Church of the Open Window","Meeting of the Long Hymn","Brethren of the Soup","Chapel of Good Posture","Assembly of Wet Boots","Fellowship of the Crooked Pew","Church of the Second Helping","Order of Plain Butter","Gathering in the Barn","Congregation of the Hill","Friends of the Bell","Meeting of the Early Risers" };
struct tenet_info { const char* text;int need,amount; };
#define TENETKINDS 20
const struct tenet_info tenet_table[TENETKINDS]={
    { "Supper after every service",NEEDCOMPANY,4 },
    { "No talking until noon",NEEDQUIET,4 },
    { "No drinking, not even at weddings",NEEDDRINK,-6 },
    { "One small glass is medicine",NEEDDRINK,3 },
    { "Everybody sings, even Amos",NEEDCHURCH,3 },
    { "The sermon ends when the candle does",NEEDCHURCH,2 },
    { "The sermon ends when somebody cries",NEEDCHURCH,4 },
    { "Buttons are for showing off",NEEDCOMPANY,-2 },
    { "Fish can hear you",NEEDQUIET,2 },
    { "Families sit together",NEEDFAMILY,4 },
    { "Men on the left, women on the right, geese outside",NEEDFAMILY,-3 },
    { "Work is a kind of praying",NEEDWORK,4 },
    { "Resting is a kind of praying",NEEDWORK,-3 },
    { "The left pew is holy",NEEDCHURCH,1 },
    { "No pie on Tuesdays",NEEDCOMPANY,-1 },
    { "Everybody confesses out loud",NEEDCOMPANY,3 },
    { "Nobody confesses anything",NEEDQUIET,3 },
    { "The bell rings at four in the morning",NEEDQUIET,-4 },
    { "Hats stay on",NEEDCHURCH,1 },
    { "Hats come off",NEEDCHURCH,1 }
};
#define SONGTITLES 8
const char* song_titles[SONGTITLES]={ "The Ballad of @","What @ Did","Oh, @","@ Down by the River","Don't Be Like @","Forty Verses on @","@ Never Said Goodbye","Goodnight, @" };
#define SONGTUNES 8
const char* song_starts[SONGTUNES]={ "Come gather round the stove, my dears, and somebody hold the dog,","Oh, the moon was up and the milk was sour and the rooster had it wrong,","I'll tell it once and I'll tell it slow, and then I'll tell it twice,","It was cold that night, or it was hot. My grandmother says both.",
    "Now some of you were there that day, and some of you owe me money,","Hey ho, the wagon broke, and nobody knew the way,","There's a stone out there by the crooked tree, and nobody reads the thing,","Sing it soft or sing it loud, but sing it before the pie," };
const char* song_ends[SONGTUNES]={ "And the river went on by, by, by, and the river went on by.","And that's why we don't, why we don't, why we don't anymore.","And if you see them, tell them so, and ask about the ladder.","And everybody cried but the goose, the goose, and everybody cried but the goose.",
    "So pass the potatoes and close the door, there's eleven more verses to go.","And the bell rang once for the ones who left, and twice for the ones who stayed.","Oh, it wasn't me and it wasn't you, but it might have been your brother.","And we never did find the hat, my dears. We never did find the hat." };
const char* month_names[12]={ "January","February","March","April","May","June","July","August","September","October","November","December" };
/* End comma spacing override */

/* The real ones. Who goes where comes from where their families are from, and only some of them let you get divorced */
struct creed_info { const char* name;const char* preacher;int divorce; };
/* Begin comma spacing override so lots of rows fit on a line */
const struct creed_info creed_table[CREEDS]={ { "Homemade","Preacher",1 }, { "Catholic","Father",0 }, { "Lutheran","Pastor",1 }, { "Anglican","Vicar",0 }, { "Reformed","Reverend",1 }, { "Baptist","Reverend",1 } };
#define CHURCHNAMES 48
#define CHURCHGROUP 6
const char* church_names[CHURCHNAMES]={
    "Saint Genevieve","Notre Dame of the Mud","Saint Louis","Sacred Heart","Saint Denis with the Head","Our Lady of the Long Lunch",
    "Saint Patrick's","Saint Brigid's","Saint Brendan's","Our Lady of the Wet Hill","Saint Columba's","Holy Redeemer",
    "Saint Stanislaus","Saint Casimir","Saint Hedwig","Saint Wenceslaus","Holy Trinity","Saint Florian of the Buckets",
    "Saint Boniface","Saint Joseph","Saint Hubert of the Deer","Saint Walburga","Saint Ulrich","Holy Cross",
    "Zion Lutheran","Trinity Lutheran","Saint John's Lutheran","Immanuel Lutheran","Old Zion Lutheran","Reformation Lutheran",
    "Our Savior's Lutheran","Nidaros Lutheran","Saint Olaf's Lutheran","Bethlehem Lutheran","Elim Lutheran","Long Winter Lutheran",
    "Christ Church","Saint George's","Saint Swithin's","All Saints","Saint Alban's","Holy Innocents",
    "First Presbyterian","Bethel A.M.E.","Second Presbyterian","Mount Zion Baptist","First Congregational","Shiloh Baptist"
};
/* End comma spacing override */
int creed_of(int origin,int family) {
    switch (origin_kind(origin)) {
        case FRENCH: case IRISH: case KINDEAST: { return CREEDCATHOLIC; }
        case GERMAN: { return family%4==0?CREEDCATHOLIC:CREEDLUTHERAN; }
        case KINDNORDIC: { return CREEDLUTHERAN; }
        case KINDBLACK: { return CREEDBAPTIST; }
        case KINDNATIVE: { return CREEDOWN; }
    }
    return family%2?CREEDANGLICAN:CREEDREFORMED;
}
int own_creed(int i) { return creed_of(town.who[i].person.origin,town.who[i].family); }
int church_name(int creed,int folk) {
    int row=creed==CREEDCATHOLIC?folk==IRISH?1:folk==KINDEAST?2:folk==GERMAN?3:0:creed==CREEDLUTHERAN?folk==KINDNORDIC?5:4:creed==CREEDANGLICAN?6:7,n,k,used,tries;
    for (tries=0;tries<30;tries++) {
        n=row<7?rand_range(0,CHURCHGROUP-1):rand_range(0,2)*2+(creed==CREEDBAPTIST);n+=row*CHURCHGROUP;
        for (k=0,used=0;k<SECTS;k++) { used+=world.sect[k].used&&world.sect[k].name==n+1; }
        if (!used) { break; }
    }
    return n+1;
}
/* yours, or whatever your family was if you don't go */
int your_creed() { return world.your_sect?world.sect[world.your_sect-1].creed:world.left_church?CREEDOWN:creed_of(life.self.origin,kin.who[kin.self].last); }

void add_sect(char* text,int n) { if (!in_range(n,SECTS)) { text_add(text,"no church");return; } if (world.sect[n].name) { text_add(text,church_names[world.sect[n].name-1]);return; } text_add(text,sect_firsts[world.sect[n].first]);text_add(text," ");text_add(text,sect_seconds[world.sect[n].second]); }
/* in the middle of a sentence */
void add_the_sect(char* text,int n) { if (in_range(n,SECTS)&&!world.sect[n].name) { text_add(text,"the "); } add_sect(text,n); }
void add_sect_name(char* text,int x) { if (x>=10000&&x-10000<CHURCHNAMES) { text_add(text,church_names[x-10000]);return; } if (x<0||x/100>=SECTFIRSTS||x%100>=SECTSECONDS) { return; } text_add(text,"the ");text_add(text,sect_firsts[x/100]);text_add(text," ");text_add(text,sect_seconds[x%100]); }
int pack_sect(int n) { return world.sect[n].name?9999+world.sect[n].name:world.sect[n].first*100+world.sect[n].second; }
int sect_members(int n) { int i,count=0;for (i=0;i<TOWNSPOTS;i++) { count+=town.who[i].used&&world.soul[i].faith==n+1; } return count+(world.your_sect==n+1); }
int sect_here(int n) { return world.sect[n].used&&!world.sect[n].gone; }
/* what their church does for a need every year */
int sect_gives(int i,int need) {
    int k,n=world.soul[i].faith-1,sum=0;
    if (n<0) { return 0; }
    for (k=0;k<TENETS;k++) { if (tenet_table[world.sect[n].tenet[k]].need==need) { sum+=tenet_table[world.sect[n].tenet[k]].amount; } }
    return need==NEEDCHURCH?sum/2:sum;
}

/* after is the one they walked out of, or -1. Returns its spot, or -1 */
int new_sect(int founder,int after,int creed) {
    int n,k,at=-1,tries;
    struct sect *s;
    for (n=0;n<SECTS;n++) { if (!world.sect[n].used) { at=n;break; } if (world.sect[n].gone&&(at<0||world.sect[n].gone<world.sect[at].gone)) { at=n; } }
    if (at<0) { return -1; }
    s=&world.sect[at];mem_set(s,0,sizeof(*s));
    for (tries=rand_range(0,3);tries<30;tries++) {
        s->first=rand_range(0,SECTFIRSTS-1);s->second=after>=0&&tries<2?world.sect[after].second:rand_range(0,SECTSECONDS-1);
        for (k=0,n=0;n<SECTS;n++) { k+=n!=at&&world.sect[n].used&&world.sect[n].first==s->first&&world.sect[n].second==s->second; }
        if (!k) { break; }
    }
    for (k=0;k<TENETS;k++) { s->tenet[k]=after>=0?world.sect[after].tenet[k]:rand_range(k*7,smaller(k*7+6,TENETKINDS-1)); }
    if (after>=0) { k=rand_range(0,TENETS-1);do { s->tenet[k]=rand_range(k*7,smaller(k*7+6,TENETKINDS-1)); } while (s->tenet[k]==world.sect[after].tenet[k]); }
    s->used=1;s->founder=rec_of(founder);s->preacher=town.who[founder].person.female?0:s->founder;s->year=world.now;s->after=after+1;
    for (n=0;n<TOWNSPOTS;n++) { if (world.soul[n].faith==at+1) { world.soul[n].faith=0; } }
    if (world.your_sect==at+1) { world.your_sect=0; }
    world.soul[founder].faith=at+1;s->folk=origin_kind(town.who[founder].person.origin);
    if (after>=0&&world.sect[after].creed!=CREEDCATHOLIC&&rand_range(0,1)) { s->creed=world.sect[after].creed; }
    if (creed) { s->creed=creed;s->name=church_name(creed,s->folk); }
    deed_add(creed?DEEDFOUNDED:after>=0?DEEDSCHISM:DEEDCHURCH,rec_of(founder),after>=0?world.sect[after].preacher:0,pack_sect(at));
    return at;
}

/* when there are enough of them they stop walking to the next town. Poles and Irish both want their own, and it's the same church */
void real_churches(int year) {
    int creed,folk,n,i,count,lead,k,have,here;
    for (creed=1;creed<CREEDS;creed++) {
        for (folk=0;folk<KINDS;folk++) {
            for (have=here=0,n=0;n<SECTS;n++) { here+=sect_here(n);if (sect_here(n)&&world.sect[n].creed==creed&&!world.sect[n].after) { have=bigger(have,world.sect[n].folk==folk?2:1); } }
            for (count=0,lead=NOBODY,i=0;i<TOWNSPOTS;i++) {
                if (!town.who[i].used||resident_age(i,year)<18||own_creed(i)!=creed||origin_kind(town.who[i].person.origin)!=folk) { continue; }
                count++;if (lead==NOBODY||world.soul[i].nature[NATUREFAITH]>world.soul[lead].nature[NATUREFAITH]) { lead=i; }
            }
            if (have==2||here>=SECTS-1||count<(have?8:4)||rand_range(1,100)>(have?12:40)) { continue; }
            k=new_sect(lead,-1,creed);if (k<0) { return; }
            world.sect[k].preacher=0;
            for (i=0;i<TOWNSPOTS;i++) { if (town.who[i].used&&own_creed(i)==creed&&(!world.soul[i].faith||origin_kind(town.who[i].person.origin)==folk)&&world.soul[i].nature[NATUREFAITH]>=22) { world.soul[i].faith=k+1; } }
        }
    }
}
/* people who can't stand each other anymore. What happens next is up to their church */
void couples_year(int year) {
    int i,j,k;
    for (i=0;i<TOWNSPOTS;i++) {
        j=town.who[i].spouse;
        if (!town.who[i].used||j==NOBODY||j<i||world.feel[i][j]+world.feel[j][i]>-20||rand_range(1,100)>20) { continue; }
        k=world.soul[i].faith?world.sect[world.soul[i].faith-1].creed:own_creed(i);
        if (creed_table[k].divorce||year>1915) {
            town.who[i].spouse=town.who[j].spouse=NOBODY;world.soul[i].stress=smaller(world.soul[i].stress+20,100);world.soul[j].stress=smaller(world.soul[j].stress+20,100);
            deed_add(DEEDDIVORCE,rec_of(i),rec_of(j),-1);
        } else { deed_add(DEEDAPART,rec_of(i),rec_of(j),-1);world.soul[i].need[NEEDQUIET]=world.soul[j].need[NEEDQUIET]=100;world.feel[i][j]=world.feel[j][i]=15; }
    }
}

void sects_year(int year) {
    int n,i,k,here=0,lead,best,score,left,tries;
    real_churches(year);
    for (n=0;n<SECTS;n++) { here+=sect_here(n); }
    if (here<2&&rand_range(1,100)<=(here?2:12)) {
        for (best=NOBODY,i=0;i<TOWNSPOTS;i++) { if (town.who[i].used&&resident_age(i,year)>=22&&!world.soul[i].jail&&(best==NOBODY||world.soul[i].nature[NATUREFAITH]+world.soul[i].skill[SKILLTALK]*2>world.soul[best].nature[NATUREFAITH]+world.soul[best].skill[SKILLTALK]*2)) { best=i; } }
        /* and their friends come along */
        k=best==NOBODY?-1:new_sect(best,-1,0);
        if (k>=0) { for (i=0;i<TOWNSPOTS;i++) { if (town.who[i].used&&(town.who[i].spouse==best||(!world.soul[i].faith&&here)||world.feel[i][best]>=20)) { world.soul[i].faith=k+1; } } }
    }
    /* kids go where their parents go, until they don't */
    for (i=0;i<TOWNSPOTS;i++) {
        struct soul *s=&world.soul[i];
        const struct resident *r=&town.who[i];
        if (!r->used||s->faith||s->nature[NATUREFAITH]<22) { continue; }
        k=r->mother!=NOBODY?world.soul[r->mother].faith:0;if (!k&&r->father!=NOBODY) { k=world.soul[r->father].faith; } if (!k&&r->spouse!=NOBODY) { k=world.soul[r->spouse].faith; }
        if (!k) {
            for (best=-1,score=-999,n=0;n<SECTS;n++) {
                if (!sect_here(n)) { continue; }
                lead=spot_of(world.sect[n].preacher);left=(lead==NOBODY?0:world.feel[i][lead])+smaller(sect_members(n),12)+(world.sect[n].creed&&world.sect[n].creed==own_creed(i)?70:0)+rand_range(-30,30);
                if (left>score) { score=left;best=n; }
            }
            k=best+1;
        }
        s->faith=k;
    }
    for (n=0;n<SECTS;n++) {
        struct sect *s=&world.sect[n];
        if (!sect_here(n)) { continue; }
        lead=spot_of(s->preacher);
        if (lead==NOBODY||world.soul[lead].faith!=n+1) {
            for (best=NOBODY,i=0;i<TOWNSPOTS;i++) {
                if (!town.who[i].used||town.who[i].person.female||world.soul[i].faith!=n+1||resident_age(i,year)<20) { continue; }
                score=world.soul[i].skill[SKILLTALK]*4+world.soul[i].nature[NATUREFAITH]+(town.who[i].job==WORKPREACHER?60:0);
                /* Rome wants him home alone */
                if (s->creed==CREEDCATHOLIC&&town.who[i].spouse!=NOBODY) { score-=200; }
                if (best==NOBODY||score>left) { best=i;left=score; }
            }
            lead=best;s->preacher=rec_of(best);
        }
        if (sect_members(n)<3&&(year-s->year>=4||lead==NOBODY)) {
            s->gone=year;deed_add(DEEDCHURCHEND,s->founder,0,pack_sect(n));if (world.your_sect==n+1) { world.your_sect=0; }
            for (i=0;i<TOWNSPOTS;i++) { if (world.soul[i].faith==n+1) { world.soul[i].faith=0; } }
            continue;
        }
        if (lead==NOBODY) { continue; } /* they read out loud to each other until somebody comes */
        if (rand_range(1,100)<=3) {
            deed_add(DEEDREVIVAL,s->preacher,0,pack_sect(n));
            for (i=0;i<TOWNSPOTS;i++) { if (town.who[i].used&&world.soul[i].faith==n+1) { world.soul[i].need[NEEDCHURCH]=100;world.soul[i].stress=bigger(world.soul[i].stress-10,0); } }
        }
        for (tries=0,i=NOBODY;tries<4;tries++) { i=pick_resident(year,0,lead);if (i!=NOBODY&&world.soul[i].faith==n+1&&world.feel[i][lead]<=-20) { break; } }
        if (tries==4) { continue; }
        if (world.soul[i].nature[NATUREFAITH]>=52&&sect_members(n)>=7&&here<SECTS-1&&rand_range(1,100)<=30) {
            /* everybody who likes them better than the preacher goes along, and the rest are mad about the chairs */
            k=new_sect(i,n,0);if (k<0) { continue; }
            here++;
            for (left=0;left<TOWNSPOTS;left++) {
                if (!town.who[left].used||left==i||left==lead||world.soul[left].faith!=n+1) { continue; }
                if (world.feel[left][i]>world.feel[left][lead]||town.who[left].spouse==i) { world.soul[left].faith=k+1;feel_add(left,lead,-25); } else { feel_add(left,i,-20); }
            }
        } else if (rand_range(1,3)==1) { world.soul[i].faith=0; }
    }
}

/* ─── songs ─────────────────────────────────────────────────────── */

void song_title(char* text,const struct song* s) {
    const char* t=song_titles[s->title];
    char name[80];
    name[0]='\0';
    if (deed_table[s->kind].what==XBEAST||deed_table[s->kind].what==XTHING) { add_what(name,deed_table[s->kind].what,s->x);if (name[0]>='a'&&name[0]<='z') { name[0]-=32; } } else { add_record(name,s->a); }
    for (;*t;t++) { if (*t=='@') { text_add(text,name); } else { text_add_char(text,*t); } }
}
void copied_deed(char* text,int kind,int a,int b,int x) { if (in_range(kind,DEEDKINDS)) { world_story(text,deed_words(kind,x),a,b,deed_table[kind].what,x); } }

/* something loud enough to remember, that had a person in it, or -1 */
int good_story(int newest,int oldest,int loud) {
    int tries,n,low=bigger(world.deeds-DEEDS,0);
    const struct deed *d;
    for (tries=0;tries<40&&world.deeds>low;tries++) {
        n=rand_range(low,world.deeds-1);d=deed_at(n);
        if (d->a&&deed_table[d->kind].loud>=loud&&d->kind!=DEEDSONG&&d->kind!=DEEDFEAST&&world.now-d->year>=newest&&world.now-d->year<=oldest) { return n; }
    }
    return -1;
}
int write_song(int i) {
    int n,k,at=0;
    const struct deed *d;
    struct song *s;
    n=good_story(0,25,50);if (n<0) { return -1; }
    for (k=0;k<SONGS;k++) { if (!world.song[k].used) { at=k;break; } if (world.song[k].known<world.song[at].known) { at=k; } }
    d=deed_at(n);s=&world.song[at];mem_set(s,0,sizeof(*s));
    s->used=1;s->kind=d->kind;s->a=d->a;s->b=d->b;s->x=d->thing;s->about=d->year;s->writer=rec_of(i);s->year=world.now;
    do { s->title=rand_range(0,SONGTITLES-1);for (k=0,n=0;n<SONGS;n++) { k+=n!=at&&world.song[n].used&&world.song[n].a==s->a&&world.song[n].title==s->title; } } while (k&&rand_range(0,9));
    s->tune=rand_range(0,SONGTUNES-1);s->known=5+world.soul[i].skill[SKILLMUSIC]*2;
    deed_add(DEEDSONG,s->writer,s->a,-1);
    return at;
}
void songs_year() {
    int n,i,k,subject;
    i=best_at(SKILLMUSIC);if (rand_range(0,1)) { i=pick_resident(world.now,0,NOBODY); }
    if (i!=NOBODY&&world.soul[i].skill[SKILLMUSIC]>=5&&!world.soul[i].jail&&rand_range(1,100)<=14) { write_song(i); }
    for (n=0;n<SONGS;n++) {
        struct song *s=&world.song[n];
        if (!s->used) { continue; }
        s->known=keep_between(s->known+rand_range(-7,8)+(world.now-s->year<10?4:-1),0,100);
        if (!s->known) { mem_set(s,0,sizeof(*s));continue; }
        subject=spot_of(s->a);
        if (subject!=NOBODY&&s->known>=30) { for (k=0;k<3;k++) { i=pick_resident(world.now,0,subject);feel_add(i,subject,deed_table[s->kind].color==RED||deed_table[s->kind].color==ORANGE?-3:4); } }
    }
}

/* ─── holidays ──────────────────────────────────────────────────── */

/* what it's called: 1000 and a thing, 2000 and an animal, or 3000 and a family */
void add_feast_name(char* text,int x) {
    int n=x%1000;
    if (x/1000==1&&n<THINGKINDS) { text_add(text,thing_nouns[n]);text_add(text," Day"); }
    else if (x/1000==2&&n<BEASTKINDS) { char t[40];copy_string(t,beast_kinds[n]);t[0]=(char)(t[0]-32);text_add(text,t);text_add(text," Night"); }
    else if (x/1000==3&&n<SURNAMES) { text_add(text,surnames[n]);text_add(text," Day"); }
    else { text_add(text,"the holiday"); }
}
int feasts_kept() { int n,count=0;for (n=0;n<FEASTS;n++) { count+=world.feast[n].used&&!world.feast[n].gone; } return count; }
void feasts_year() {
    int n,k,at=-1;
    if (feasts_kept()<5&&rand_range(1,100)<=6&&(n=good_story(4,40,90))>=0) {
        const struct deed *d=deed_at(n);
        struct feast *f;
        for (k=0;k<FEASTS;k++) { if (!world.feast[k].used) { at=k;break; } if (world.feast[k].gone&&(at<0||world.feast[k].gone<world.feast[at].gone)) { at=k; } }
        if (at<0) { return; }
        f=&world.feast[at];mem_set(f,0,sizeof(*f));
        f->used=1;f->kind=d->kind;f->a=d->a;f->b=d->b;f->x=d->thing;f->about=d->year;f->since=world.now;f->size=rand_range(25,60);f->month=rand_range(0,11);f->food=rand_range(0,GOODCOUNT-1);
        while ((good_table[f->food].is_crop==0||f->food==GOODCOTTON||f->food==GOODTOBACCO)&&f->food!=GOODPIE&&f->food!=GOODBREAD&&f->food!=GOODFISH) { f->food=rand_range(0,GOODCOUNT-1); }
        k=deed_table[f->kind].what;f->name=k==XTHING&&f->x>=0?1000+f->x/100:k==XBEAST&&f->x>=0?2000+f->x/100:3000+(f->a==RECYOU?SURNAMES:world.rec[f->a].family);
        if (f->a==RECYOU&&f->name>=3000) { f->name=0; }
        deed_add(DEEDFEAST,f->a,0,f->name);
    }
    for (n=0;n<FEASTS;n++) {
        struct feast *f=&world.feast[n];
        if (!f->used||f->gone) { continue; }
        f->size=keep_between(f->size+rand_range(-8,8)-(world.now-f->since>60?1:0),0,100);
        if (f->size<8) { f->gone=world.now;deed_add(DEEDFEASTEND,f->a,0,f->name); }
    }
}

int beliefs_fine() {
    int n,k;
    for (n=0;n<SECTS;n++) {
        const struct sect *s=&world.sect[n];
        if (!in_range(s->first,SECTFIRSTS)||!in_range(s->second,SECTSECONDS)||!in_range(s->preacher,RECORDS)||!in_range(s->founder,RECORDS)||!in_range(s->creed,CREEDS)||!in_range(s->folk,KINDS)||!in_range(s->name,CHURCHNAMES+1)) { return 0; }
        for (k=0;k<TENETS;k++) { if (!in_range(s->tenet[k],TENETKINDS)) { return 0; } }
    }
    for (n=0;n<SONGS;n++) { const struct song *s=&world.song[n];if (!in_range(s->kind,DEEDKINDS)||!in_range(s->a,RECORDS)||!in_range(s->b,RECORDS)||!in_range(s->writer,RECORDS)||!in_range(s->title,SONGTITLES)||!in_range(s->tune,SONGTUNES)) { return 0; } }
    for (n=0;n<FEASTS;n++) { const struct feast *f=&world.feast[n];if (!in_range(f->kind,DEEDKINDS)||!in_range(f->a,RECORDS)||!in_range(f->b,RECORDS)||!in_range(f->month,12)||!in_range(f->food,GOODCOUNT)) { return 0; } }
    for (n=0;n<TOWNSPOTS;n++) { if (!in_range(world.soul[n].faith,SECTS+1)) { return 0; } }
    return in_range(world.your_sect,SECTS+1);
}

#endif
