#ifndef HOME
#define HOME

#include "bank.c"

/*
Where your farm is. Every game it's somewhere new out in the Midwest, anywhere from Ohio to the Dakotas. One game in ten
it's up in Canada instead: Ontario, Manitoba or Saskatchewan.
- The weather: your harvest goes with the rain in your part of the country, the Northwest or the Plains.
- How far it is back east: the farther out, the more it costs to ship a harvest and the later the railroad gets there.
- The river your flatboats and steamboats use, and whether your state digs a canal to the lakes.
- Whose land it is in 1800. Out past the Mississippi it's France's until the Louisiana Purchase, and nobody out there
  collects federal taxes. Your state always comes in free, and it never leaves the Union.
Missouri isn't one of them: it came in with slavery, and your farm can't have that.
*/

#define HOMES 14
#define USHOMES 11      /* the ones after this are in Canada */
#define AREANORTHWEST 2 /* the parts of the country the weather keeps, the same as the SEC numbers in politics.c */
#define AREAPLAINS 3
#define FARFREIGHT 10   /* percent more shipping costs for every step farther out than Ohio */

struct home_info {
    const char* name;
    int area;          /* its part of the country, for the weather */
    int far;           /* how far it is past Ohio, 0 to 6 */
    int canal;         /* 1 if it can dig a canal to the lakes */
    const char* river; /* the river its boats go down */
};

const struct home_info home_table[HOMES]={
    { "Ohio",AREANORTHWEST,0,1,"Ohio" },
    { "Indiana",AREANORTHWEST,1,1,"Wabash" },
    { "Illinois",AREANORTHWEST,2,1,"Illinois" },
    { "Michigan",AREANORTHWEST,1,0,"Grand" },
    { "Wisconsin",AREANORTHWEST,3,0,"Wisconsin" },
    { "Minnesota",AREANORTHWEST,4,0,"Mississippi" },
    { "Iowa",AREAPLAINS,3,0,"Mississippi" },
    { "Kansas",AREAPLAINS,4,0,"Missouri" },
    { "Nebraska",AREAPLAINS,4,0,"Missouri" },
    { "South Dakota",AREAPLAINS,5,0,"Missouri" },
    { "North Dakota",AREAPLAINS,5,0,"Missouri" },
    { "Ontario",AREANORTHWEST,1,1,"Thames" },
    { "Manitoba",AREAPLAINS,5,0,"Red" },
    { "Saskatchewan",AREAPLAINS,6,0,"Saskatchewan" }
};

int home_pick=0; /* which one it is this game. Saves from before there was a choice are all Ohio */

const struct home_info* my_home() { return &home_table[home_pick]; }
int home_canada() { return home_pick>=USHOMES; }
int home_ontario() { return home_pick==USHOMES; }
/* somewhere new. Mostly the Midwest */
int roll_home() { return rand_range(1,100)<=10?rand_range(USHOMES,HOMES-1):rand_range(0,USHOMES-1); }
int home_area() { return home_table[home_pick].area; }

/* what shipping costs from here, in percent of what it costs from Ohio */
int land_freight();
int home_freight() { return 100+land_freight()+home_table[home_pick].far*FARFREIGHT; }

#endif
