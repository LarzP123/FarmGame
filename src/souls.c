#ifndef SOULS
#define SOULS

/*
What goes on inside the people in residents.c, and everything the town remembers about anybody who ever lived in it.
A soul goes with a spot in town.who: what they're like, what they need, what they're good at, what hurts, what they want
out of life, what they keep thinking about and what they think of every other person in town. A record stays after they're
gone, so the legends can still tell about them. soulyear.c runs all of it and soulscreen.c shows it.
Records count from 1, and record 1 is always you.
*/

#define RECORDS 400
#define RECNONE 0
#define RECYOU 1
#define NATURES 8
#define SKILLS 10
#define NEEDS 6
#define WOUNDS 3
#define MEMORIES 6
#define DEEDS 2400
#define RELICS 48
#define BEASTS 10
#define CRIMES 40
#define RUMORS 14
#define CLUBS 8

#define NATUREBRAVE 0
#define NATUREGREED 1
#define NATUREKIND 2
#define NATUREPROUD 3
#define NATUREWONDER 4
#define NATUREHONEST 5
#define NATURETEMPER 6
#define NATUREFAITH 7

#define SKILLFARM 0
#define SKILLSMITH 1
#define SKILLWOOD 2
#define SKILLCOOK 3
#define SKILLSHOOT 4
#define SKILLDOCTOR 5
#define SKILLTALK 6
#define SKILLCARDS 7
#define SKILLMUSIC 8
#define SKILLSEW 9
#define SKILLMASTER 15
#define SKILLMOST 20

#define NEEDCOMPANY 0
#define NEEDCHURCH 1
#define NEEDDRINK 2
#define NEEDWORK 3
#define NEEDQUIET 4
#define NEEDFAMILY 5

/* these two only have ints in them, so the save writes them as one long list */
struct soul {
    int rec;                 /* their record */
    int nature[NATURES];     /* 0 to 100 */
    int skill[SKILLS];       /* 0 to SKILLMOST */
    int need[NEEDS];         /* 0 is starving for it and 100 is full */
    int stress;              /* 0 to 100 */
    int likes,hates;         /* goods */
    int wish,wish_year;      /* what they want out of life, and the year they got it, or 0 */
    int wound[WOUNDS],hurt[WOUNDS]; /* a spot in wound_table, and how much it still hurts */
    int memory[MEMORIES],about[MEMORIES],when[MEMORIES],weight[MEMORIES];
    int jail;                /* the year they get out, or 0 */
    int club;                /* one more than its spot, or 0 */
    int love;                /* the record of somebody they never told */
    int faith;               /* one more than their church, or 0 */
    int ideas;               /* a bit for everything in ideas.c they believe */
    int pantry;              /* months of food in the house */
    int rot;                 /* a cut that went bad, 0 to 100 */
};
#define SOULINTS ((int)(sizeof(struct soul)/sizeof(int)))
#define FATEHERE 0
#define FATEDEAD 1
#define FATELEFT 2
#define FATEPRISON 3
struct record { int used,name,family,job,fate,gone,father,mother,spouse,skill,from,went;struct person person; }; /* from and went are other towns, plus 1 */
#define RECORDINTS ((int)(sizeof(struct record)/sizeof(int)))
struct deed { int year,kind,a,b,thing; };
struct thing { int used,kind,word,maker,owner,year,quality,worth,shows; }; /* shows is a deed's number, counted from the first one ever, or -1 */
struct beast { int used,kind,name,lair,came,gone,killer,kills,raids,size; };
struct crime { int used,year,kind,who,victim,suspect,state,seen,thing; };
struct rumor { int used,year,kind,about,truth,from,heard[2]; };
struct club { int used,kind,name,leader,founder,year,gone,after; };
#define NEARBENDS 7
#include "deepworld.c"

struct world {
    struct soul soul[TOWNSPOTS];
    signed char feel[TOWNSPOTS][TOWNSPOTS]; /* what the first one thinks of the second, -100 to 100 */
    struct record rec[RECORDS];
    struct deed deed[DEEDS];
    int deeds;               /* how many there have ever been */
    struct thing thing[RELICS];
    struct beast beast[BEASTS];
    struct crime crime[CRIMES];
    struct rumor rumor[RUMORS];
    struct club club[CLUBS];
    int now,fate,loud;       /* this year, what happens to whoever leaves next, and how much the town book heard about */
    int your_club,contest;
    struct wild wild;
    struct digs digs;
    struct near near[NEARS];
    struct near_news near_log[NEARNEWS];
    int near_told;           /* how much news there's ever been */
    int seat,bell;           /* the town with the courthouse, and the one with your bell */
    int bends[NEARBENDS];    /* the river on the map */
    struct building plot[PLOTS];
    struct sect sect[SECTS];
    int your_sect,left_church; /* left_church: 1 when you walked out of the one your family had */
    struct song song[SONGS];
    struct feast feast[FEASTS];
    struct fight fight[FIGHTLOG];
    int fights;              /* how many there have ever been */
    struct mind mind;
    struct front issue[PAPERYEARS];
    struct tale tale[TALES];
    int told[TALEMOST];      /* the last year each step in the talebooks was used to start one */
    int paper_title;         /* what the paper's called now, or 0 */
    struct ghost ghost[GHOSTS];
    struct scheme scheme[SCHEMES];
    struct land land;
    struct idea idea[IDEAS];
    int your_ride;           /* the last year you sat in a ditch looking for robbers */
    int your_talk;           /* the last year you stood on the barrel */
    int your_ideas;          /* a bit for each one you know */
    struct book book[BOOKS];
    struct yard yard;
    struct debt debt[DEBTS];
    int purse,failed,panic;  /* what people paid you back since you looked, how many couldn't pay this year, and the year of the last panic */
    struct coined word[WORDS];
    struct worksite site[WORKSITES];
    struct gang gang;
    struct shaft mine;
    struct pet pet[PETS];
    struct stranger night;
    struct decree decree;
    int great_fire,great_size; /* the year of the last big one, and how many buildings it took */
};
struct world world;

/* what things do. Up to 3 good tools help with the harvest */
#define THINGTOOL 0
#define THINGPOT 1
#define THINGQUILT 2
#define THINGFIDDLE 3
#define THINGCHAIR 4
#define THINGGUN 5
#define THINGBOOK 6
#define THINGRUG 7
#define THINGKINDS 8
int your_things(int kind) {
    int n,count=0;
    for (n=0;n<RELICS;n++) { count+=world.thing[n].used&&world.thing[n].owner==RECYOU&&(kind<0||world.thing[n].kind==kind); }
    return count;
}
int tool_help() { return smaller(your_things(THINGTOOL),3); }

#endif
