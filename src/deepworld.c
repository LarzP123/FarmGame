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
    int bag[WILDS];              /* how many you shot or caught last year */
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

/* what it's all built on, the bridges and what's in the water (land.c) */
#define BRIDGES 5                /* one for every street */
#define WATERS 7
struct bridge { int kind,built,shape,down,rec; }; /* down is the year it fell in, or 0 */
struct land {
    int river,river_name;        /* the column it runs down, plus 1, or 0 */
    int high,high_name,high_x,high_y,high_w; /* a hill or something, and where */
    int levee,flood,falls;       /* the year of the last flood, and how many bridges ever fell */
    int water[WATERS],spot[WATERS]; /* how much of everything is under town, and where it's worst */
    int pipes,pipe_year;
    int told,shut;               /* the year somebody found the lead, and the year they shut the bad wells */
    int well_at,well_deep;       /* your well, on the same map as digging.c */
    int tested,barrel,asked;     /* the year you had it tested, 1 for a rain barrel, and what's come up already */
    struct bridge bridge[BRIDGES];
};
#define LANDINTS ((int)(sizeof(struct land)/sizeof(int)))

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
struct tale { int used,due,began,a,b,plot,built,was,seed,kind,from_a,from_b,thing,year,last,how; }; /* used is the step plus 1. from kind to year is what it's about, if it started with something that happened. last and how are the step before this one and what came of it */
#define TALEINTS ((int)(sizeof(struct tale)/sizeof(int)))
#define GHOSTS 6
struct ghost { int used,rec,why,about,since; }; /* used is 1 */
#define GHOSTINTS ((int)(sizeof(struct ghost)/sizeof(int)))
#define SCHEMES 6
struct scheme { int used,kind,boss,helper,target,year,step,known; }; /* known is 0 to 100. The town finds out at 100 */
#define SCHEMEINTS ((int)(sizeof(struct scheme)/sizeof(int)))

/* what people know (ideas.c). Everybody has a bit for every idea, true or not */
#define IDEAS 20
struct idea { int first,year,from,tested,works,lost; }; /* who had it first and when, the town it came from plus 1, the year you tested it, 1 when it's true, and how often it was forgotten */
#define IDEAINTS ((int)(sizeof(struct idea)/sizeof(int)))
#define BOOKS 14
struct book { int used,writer,year,idea,deed_kind,a,b,x,title,copies; }; /* idea is one more than the idea in it, or 0 when it's a story */
#define BOOKINTS ((int)(sizeof(struct book)/sizeof(int)))

/* what the town makes out of what, and what's left of it (yard.c). It's counted in tenths of a wagon */
#define STUFFS 16
#define YARDYEARS 173
struct yard {
    int have[STUFFS],made[STUFFS],used[STUFFS],came[STUFFS],went[STUFFS],price[STUFFS],yours[STUFFS],paid[STUFFS];
    int past[STUFFS][YARDYEARS]; /* the price every year, in percent of what it usually is */
    int winter,hungry,cold,wagons,robbed,hunger_year; /* how bad the winter was, 0 to 100, and who went without */
};

/* who owes who (owes.c). Both ends are records, and either one can be you */
#define DEBTS 48
struct debt { int used,who,to,amount,year,due,missed,why; }; /* used is 1 */
#define DEBTINTS ((int)(sizeof(struct debt)/sizeof(int)))

/* words the town made up about things that happened (lingo.c) */
#define WORDS 24
struct coined { int used,family,rec,kind,year,known,x; }; /* known is the percent of the town that says it */
#define WORDINTS ((int)(sizeof(struct coined)/sizeof(int)))

/* the clock tower and everything else the town starts and maybe finishes (works.c) */
#define WORKSITES 6
struct worksite { int used,plot,boss,start,done,share,money,stuck,hurt,who; }; /* used is the kind plus 1, share is percent done, and who is whoever the statue's of */
#define WORKSITEINTS ((int)(sizeof(struct worksite)/sizeof(int)))
/* the ones who rob wagons (outlaws.c). Everybody in it has a house in town and waves at you */
#define GANGMOST 6
struct gang { int used,name,boss,member[GANGMOST],year,loot,heat,jobs,known,gone,you; }; /* heat is how close the sheriff is, and known is what you know, in bits */
#define GANGINTS ((int)(sizeof(struct gang)/sizeof(int)))
/* the hole somebody's getting rich out of (minetown.c) */
struct shaft { int used,ore,owner,year,deep,left,timber,gas,wet,crew,hurt,strike,closed,yours,paid,sank,sealed; };
#define SHAFTINTS ((int)(sizeof(struct shaft)/sizeof(int)))
/* cats and dogs (pets.c) */
#define PETS 24
struct pet { int used,dog,name,color,born,owner,catches,saved; }; /* used is 1, owner is a record or 0 */
#define PETINTS ((int)(sizeof(struct pet)/sizeof(int)))
/* somebody in town who doesn't get any older (night.c) */
struct stranger { int rec,born,fed,since,left,blamed,tried,guess[4]; };
#define STRANGERINTS ((int)(sizeof(struct stranger)/sizeof(int)))

/* what the mayor's decided this time (orders.c) */
struct decree { int used,year,until,by,broke,jailed,last; }; /* used is the order plus 1, and broke is how many people got fined */
#define DECREEINTS ((int)(sizeof(struct decree)/sizeof(int)))

#endif
