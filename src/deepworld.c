#ifndef DEEPWORLD
#define DEEPWORLD

/*
What's around the town and under it: the animals in the woods and who eats who (wilds.c), and what's down there when you
dig under the barn (digging.c), the other towns in the county (nearby.c) and every building in this one (plots.c). It all goes in the world in souls.c, and there's nothing but ints in any of it.
*/

#define WILDS 16
#define WILDFIRST 1750
#define WILDYEARS 173
#define WILDGRASS 0
#define WILDTREES 1
#define WILDRABBITS 2
#define WILDDEER 3
#define WILDBUFFALO 4
#define WILDBEAVER 5
#define WILDPIGEONS 6
#define WILDMICE 7
#define WILDFISH 8
#define WILDWOLVES 9
#define WILDFOXES 10
#define WILDBEARS 11
#define WILDHAWKS 12
#define WILDBEES 13
#define WILDHOPPERS 14
#define WILDCROWS 15
#define RULELEAVE 0
#define RULEHUNT 1
#define RULEKEEP 2
struct wild {
    int now[WILDS];              /* 0 to 1000 */
    int rule[WILDS];             /* what you do about them */
    int gone[WILDS];             /* the year of the last one, or 0 */
    int past[WILDS][WILDYEARS];
};

#define DIGROWS 16
#define DIGCOLS 30
#define DIGDOOR 15               /* the column you start in */
#define DIGNOTDUG 0
#define DIGOPEN 1
#define DIGWOOD 2                /* dug, with timber holding it up */
#define DIGWET 3                 /* dug, and full of water */
#define DIGSTATES 4
struct digs {
    int ground[DIGROWS][DIGCOLS]; /* what it is times DIGSTATES, plus what you did to it */
    int picks;                   /* how many more you can dig this season */
    int bird;                    /* 1: you have a canary */
    int found,caved,deepest;     /* things you found, times it came down, and the lowest row */
    int door;                    /* 1: you opened it */
};

#define NEARS 8
#define NEARNEWS 160
#define NEARHOME 0               /* your town goes first */
struct near {
    int used,name,kind,people,money;
    int first,family;            /* who runs it, in the name lists */
    int since,gone;
    int rail,road;               /* the year the tracks came, and 1 when there's a good road from your town */
    int x,y;                     /* on the map, in percent */
    int feel[NEARS];             /* what they think of the other ones, -100 to 100 */
};
#define NEARINTS ((int)(sizeof(struct near)/sizeof(int)))
struct near_news { int year,kind,a,b; };

#define PLOTS 60
#define PLOTSWIDE 12
struct building {
    int used;                    /* what it is, plus 1 */
    int owner;                   /* a record, or 0 when it's empty */
    int built,shape,brick;       /* shape is 0 to 100 */
    int cash,closed;             /* for shops. closed is the year it closed, or 0 */
    int yours;                   /* 1: you own part of it */
    int style,redone;            /* see culture.c, and the year somebody fixed it up, or 0 */
    int sect;                    /* for a church. Whose it is, plus 1 */
    int family,title;            /* what the sign says: a last name and how it's put */
    int ran;                     /* the record of whoever went broke in it */
};
#define PLOTINTS ((int)(sizeof(struct building)/sizeof(int)))

/* churches, songs and holidays (beliefs.c), and who hit who with what (fights.c) */
/* what a church is. The ones people make up themselves are 0 */
#define CREEDOWN 0
#define CREEDCATHOLIC 1
#define CREEDLUTHERAN 2
#define CREEDANGLICAN 3
#define CREEDREFORMED 4
#define CREEDBAPTIST 5
#define CREEDS 6
#define SECTS 8
#define TENETS 3
struct sect { int used,first,second,tenet[TENETS],preacher,founder,year,gone,after,creed,folk,name; }; /* name is a spot in church_names plus 1 */
#define SECTINTS ((int)(sizeof(struct sect)/sizeof(int)))
/* songs and holidays keep their own copy of the deed they're about, so they can outlive it */
#define SONGS 14
struct song { int used,kind,a,b,x,about,writer,year,title,tune,known; };
#define SONGINTS ((int)(sizeof(struct song)/sizeof(int)))
#define FEASTS 8
struct feast { int used,kind,a,b,x,about,name,month,food,since,size,gone; };
#define FEASTINTS ((int)(sizeof(struct feast)/sizeof(int)))
#define FIGHTLOG 12
#define BLOWS 12
struct fight { int used,a,b,won,count,blow[BLOWS]; }; /* used is the year. won is 1 for a and 2 for b */
#define FIGHTINTS ((int)(sizeof(struct fight)/sizeof(int)))

/* what goes on inside you (mind.c). The two lists are as long as everybody else's in souls.c */
struct mind { int skill[10],need[6],fed[6],stress,hurt,wish,wish_year,trips,seen,wishes; }; /* seen has a bit for every town you've been to */
#define MINDINTS ((int)(sizeof(struct mind)/sizeof(int)))

/* the ones who didn't leave (ghosts.c), and who's up to something (schemes.c). All of these are records but why, kind and step */
/* every year's paper (paper.c), with its own copy of what was in it */
#define PAPERYEARS 173
#define PAPERLEADS 5
struct front { int title,editor,kind[PAPERLEADS],a[PAPERLEADS],b[PAPERLEADS],x[PAPERLEADS],slant[PAPERLEADS]; }; /* title is 0 when nobody printed one, and kind is a deed plus 1 */
#define ISSUEINTS ((int)(sizeof(struct front)/sizeof(int)))
/* a story from tales.c that isn't over yet */
#define TALES 20
#define TALEMOST 900
struct tale { int used,due,began,a,b,plot,built,was,seed,kind,from_a,from_b,thing,year; }; /* used is the step plus 1. The last five are what it's about, if it started with something that happened */
#define TALEINTS ((int)(sizeof(struct tale)/sizeof(int)))
#define GHOSTS 6
struct ghost { int used,rec,why,about,since; }; /* used is 1 */
#define GHOSTINTS ((int)(sizeof(struct ghost)/sizeof(int)))
#define SCHEMES 6
struct scheme { int used,kind,boss,helper,target,year,step,known; }; /* known is 0 to 100. The town finds out at 100 */
#define SCHEMEINTS ((int)(sizeof(struct scheme)/sizeof(int)))

#endif
