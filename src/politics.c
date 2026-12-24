#ifndef POLITICS
#define POLITICS

#include "events.c"

/* The country: states, wars, tariffs, slavery and money */

/* ═══ the country ═══════════════════════════════════════════════════════ */

/*
The country the farm is in. Every year territories get organized, states join, Congress fights over tariffs and
slavery, a President gets elected every 4 years, and now and then there's a war. What really happened is the likeliest
way it goes, but every game rolls its own dice: the War of 1812 might not happen, Texas might stay its own country, the
South might leave peacefully, or fewer states might leave. Once in a long while the North breaks away instead.

- The map: 49 squares, one for every state there is by 1912 roughly where they are, and South California, which stays
  part of California unless Congress cuts it off. Each one has an owner (the US,
  France, Spain, Mexico, Britain, the Texas Republic, the Confederacy...) and, if it's American, a status: Indian land
  (American Indian nations live there and the US claims it), a Territory, or a State.
- Tension: how angry the North and the South are at each other, from 0 to 100. Slave states and free states coming in
  unevenly, new land in the West, a high tariff and elections push it up. Compromises bring it down. When it gets too
  high the South might leave the Union.
- Wars: about 30 kinds, from the Barbary pirates to the Civil War, with American Indian nations fighting for their land
  along the frontier. Each has the years it could start in, its odds, where the fighting is, and what it costs.
- What it does to your farm:
  - Prices back east go up in wars and come back down after (war_level in county.c).
  - The armies buy food, and hands leave to fight, so farms cost more to run.
  - Every farm pays a federal tax. The country splits what it spends over all its states, so more states means less
    for each farm, and wars and the debt they leave make it more.
  - The tariff decides how pricey things have to get before merchants ship them in from back east.
  - A blockade of the South makes Cotton and Tobacco pricey back east.

nation_step only changes the country. nation_year runs it and then does everything it means for the farm. History mode
makes everything happen the year it really did, for old saves and for checking the numbers.
*/

#define REGIONS 49
#define NOREGION -1
#define NATIONYEARS GAMEYEARS
#define TELLMAX 14
#define TELLLEN 300

/* who has a region */
#define OWNERUS 0
#define OWNERFRANCE 1
#define OWNERSPAIN 2
#define OWNERMEXICO 3
#define OWNEROREGON 4     /* Britain and the US both claim it */
#define OWNERBRITAIN 5
#define OWNERTEXAS 6      /* the Texas Republic */
#define OWNERSOUTH 7      /* the Confederate States */
#define OWNERNORTH 8      /* New England, if it breaks away */
#define OWNERPACIFIC 9    /* the Pacific Republic */
#define OWNERCALIFORNIA 10
#define OWNERDESERET 11   /* the Mormon settlers' own country around the Great Salt Lake */
#define OWNERLOUISIANA 12
#define OWNERAFRICA 13
#define OWNERCANADA 14
#define OWNERS 15

/* what an American region is */
#define STATUSNATIVE 0
#define STATUSTERRITORY 1
#define STATUSSTATE 2

#define SECNEWENGLAND 0
#define SECMIDDLE 1
#define SECNORTHWEST 2
#define SECPLAINS 3
#define SECWEST 4
#define SECBORDER 5
#define SECUPPER 6   /* the upper South */
#define SECDEEP 7    /* the Deep South */

/* slave in region_table: whether slavery would be legal there once it's a state */
#define SLAVEFREE 0
#define SLAVEYES 1
#define SLAVEEITHER 2

#define REGME 0
#define REGWI 1
#define REGVT 2
#define REGNH 3
#define REGWA 4
#define REGID 5
#define REGMT 6
#define REGND 7
#define REGMN 8
#define REGIL 9
#define REGMI 10
#define REGNY 11
#define REGMA 12
#define REGOR 13
#define REGNV 14
#define REGWY 15
#define REGSD 16
#define REGIA 17
#define REGIN 18
#define REGOH 19
#define REGPA 20
#define REGNJ 21
#define REGCT 22
#define REGRI 23
#define REGCA 24
#define REGUT 25
#define REGCO 26
#define REGNE 27
#define REGMO 28
#define REGKY 29
#define REGWV 30
#define REGVA 31
#define REGMD 32
#define REGDE 33
#define REGAZ 34
#define REGNM 35
#define REGKS 36
#define REGAR 37
#define REGTN 38
#define REGNC 39
#define REGSC 40
#define REGOK 41
#define REGLA 42
#define REGMS 43
#define REGAL 44
#define REGGA 45
#define REGTX 46
#define REGFL 47
#define REGSO 48   /* South California, below 36 30' */

struct region_info {
    const char* abbr;
    const char* name;
    int col,row;    /* its square on the map */
    int section;
    int slave;
    int owner;      /* in 1800 */
    int status;     /* in 1800, if it's American */
    int organize;   /* the year it really became a territory */
    int statehood;  /* and a state */
};

const struct region_info region_table[REGIONS]={
    { "ME","Maine",10,0,SECNEWENGLAND,SLAVEFREE,OWNERUS,STATUSSTATE,0,1820 },
    { "WI","Wisconsin",5,1,SECNORTHWEST,SLAVEFREE,OWNERUS,STATUSNATIVE,1836,1848 },
    { "VT","Vermont",9,1,SECNEWENGLAND,SLAVEFREE,OWNERUS,STATUSSTATE,0,1791 },
    { "NH","New Hampshire",10,1,SECNEWENGLAND,SLAVEFREE,OWNERUS,STATUSSTATE,0,1788 },
    { "WA","Washington",0,2,SECWEST,SLAVEFREE,OWNEROREGON,STATUSNATIVE,1853,1889 },
    { "ID","Idaho",1,2,SECWEST,SLAVEFREE,OWNEROREGON,STATUSNATIVE,1863,1890 },
    { "MT","Montana",2,2,SECWEST,SLAVEFREE,OWNERFRANCE,STATUSNATIVE,1864,1889 },
    { "ND","North Dakota",3,2,SECPLAINS,SLAVEFREE,OWNERFRANCE,STATUSNATIVE,1861,1889 },
    { "MN","Minnesota",4,2,SECNORTHWEST,SLAVEFREE,OWNERUS,STATUSNATIVE,1849,1858 },
    { "IL","Illinois",5,2,SECNORTHWEST,SLAVEFREE,OWNERUS,STATUSNATIVE,1809,1818 },
    { "MI","Michigan",6,2,SECNORTHWEST,SLAVEFREE,OWNERUS,STATUSNATIVE,1805,1837 },
    { "NY","New York",8,2,SECMIDDLE,SLAVEFREE,OWNERUS,STATUSSTATE,0,1788 },
    { "MA","Massachusetts",9,2,SECNEWENGLAND,SLAVEFREE,OWNERUS,STATUSSTATE,0,1788 },
    { "OR","Oregon",0,3,SECWEST,SLAVEFREE,OWNEROREGON,STATUSNATIVE,1848,1859 },
    { "NV","Nevada",1,3,SECWEST,SLAVEFREE,OWNERSPAIN,STATUSNATIVE,1861,1864 },
    { "WY","Wyoming",2,3,SECWEST,SLAVEFREE,OWNERFRANCE,STATUSNATIVE,1868,1890 },
    { "SD","South Dakota",3,3,SECPLAINS,SLAVEFREE,OWNERFRANCE,STATUSNATIVE,1861,1889 },
    { "IA","Iowa",4,3,SECPLAINS,SLAVEFREE,OWNERFRANCE,STATUSNATIVE,1838,1846 },
    { "IN","Indiana",5,3,SECNORTHWEST,SLAVEFREE,OWNERUS,STATUSTERRITORY,1800,1816 },
    { "OH","Ohio",6,3,SECNORTHWEST,SLAVEFREE,OWNERUS,STATUSTERRITORY,1787,1803 },
    { "PA","Pennsylvania",7,3,SECMIDDLE,SLAVEFREE,OWNERUS,STATUSSTATE,0,1787 },
    { "NJ","New Jersey",8,3,SECMIDDLE,SLAVEFREE,OWNERUS,STATUSSTATE,0,1787 },
    { "CT","Connecticut",9,3,SECNEWENGLAND,SLAVEFREE,OWNERUS,STATUSSTATE,0,1788 },
    { "RI","Rhode Island",10,3,SECNEWENGLAND,SLAVEFREE,OWNERUS,STATUSSTATE,0,1790 },
    { "CA","California",0,4,SECWEST,SLAVEFREE,OWNERSPAIN,STATUSNATIVE,1848,1850 },
    { "UT","Utah",1,4,SECWEST,SLAVEEITHER,OWNERSPAIN,STATUSNATIVE,1850,1896 },
    { "CO","Colorado",2,4,SECWEST,SLAVEFREE,OWNERFRANCE,STATUSNATIVE,1861,1876 },
    { "NE","Nebraska",3,4,SECPLAINS,SLAVEEITHER,OWNERFRANCE,STATUSNATIVE,1854,1867 },
    { "MO","Missouri",4,4,SECBORDER,SLAVEYES,OWNERFRANCE,STATUSNATIVE,1812,1821 },
    { "KY","Kentucky",5,4,SECBORDER,SLAVEYES,OWNERUS,STATUSSTATE,0,1792 },
    { "WV","West Virginia",6,4,SECBORDER,SLAVEFREE,OWNERUS,STATUSSTATE,0,1863 },
    { "VA","Virginia",7,4,SECUPPER,SLAVEYES,OWNERUS,STATUSSTATE,0,1788 },
    { "MD","Maryland",8,4,SECBORDER,SLAVEYES,OWNERUS,STATUSSTATE,0,1788 },
    { "DE","Delaware",9,4,SECBORDER,SLAVEYES,OWNERUS,STATUSSTATE,0,1787 },
    { "AZ","Arizona",1,5,SECWEST,SLAVEEITHER,OWNERSPAIN,STATUSNATIVE,1863,1912 },
    { "NM","New Mexico",2,5,SECWEST,SLAVEEITHER,OWNERSPAIN,STATUSNATIVE,1850,1912 },
    { "KS","Kansas",3,5,SECPLAINS,SLAVEEITHER,OWNERFRANCE,STATUSNATIVE,1854,1861 },
    { "AR","Arkansas",4,5,SECUPPER,SLAVEYES,OWNERFRANCE,STATUSNATIVE,1819,1836 },
    { "TN","Tennessee",5,5,SECUPPER,SLAVEYES,OWNERUS,STATUSSTATE,0,1796 },
    { "NC","North Carolina",6,5,SECUPPER,SLAVEYES,OWNERUS,STATUSSTATE,0,1789 },
    { "SC","South Carolina",7,5,SECDEEP,SLAVEYES,OWNERUS,STATUSSTATE,0,1788 },
    { "OK","Oklahoma",3,6,SECPLAINS,SLAVEEITHER,OWNERFRANCE,STATUSNATIVE,1890,1907 },
    { "LA","Louisiana",4,6,SECDEEP,SLAVEYES,OWNERFRANCE,STATUSNATIVE,1804,1812 },
    { "MS","Mississippi",5,6,SECDEEP,SLAVEYES,OWNERUS,STATUSTERRITORY,1798,1817 },
    { "AL","Alabama",6,6,SECDEEP,SLAVEYES,OWNERUS,STATUSNATIVE,1817,1819 },
    { "GA","Georgia",7,6,SECDEEP,SLAVEYES,OWNERUS,STATUSSTATE,0,1788 },
    { "TX","Texas",3,7,SECDEEP,SLAVEYES,OWNERSPAIN,STATUSNATIVE,0,1845 },
    { "FL","Florida",7,7,SECDEEP,SLAVEYES,OWNERSPAIN,STATUSNATIVE,1822,1845 },
    { "SO","South California",0,5,SECWEST,SLAVEEITHER,OWNERSPAIN,STATUSNATIVE,1850,1858 }
};

/* the regions in home_table, in the same order */
const int home_regions[HOMES]={ REGOH,REGIN,REGIL,REGMI,REGWI,REGMN,REGIA,REGKS,REGNE,REGSD,REGND,NOREGION,NOREGION,NOREGION };
/* NOREGION when your farm is in Canada */
int home_region() { return home_regions[home_pick]; }

const char* owner_names[OWNERS]={
    "United States","France","Spain","Mexico","Oregon Country","Britain","Texas Republic","Confederate States",
    "The North","Pacific Republic","California Republic","Deseret","Louisiana","New Africa","Canada"
};

/* ─── the wars ──────────────────────────────────────────────────── */

#define CONFLICTFOREIGN 0
#define CONFLICTNATIVE 1  /* American Indian nations fighting for their land. Winning means the Army forced them out */
#define CONFLICTINSIDE 2  /* part of the country fighting the rest */

#define CBARBARY 0
#define CBRITAIN 1
#define CWABASH 2
#define CCREEK 3
#define CSEMINOLE1 4
#define CFLORIDA 5
#define CSAUK 6
#define CSEMINOLE2 7
#define CFRANCE 8
#define CMAINE 9
#define COREGON 10
#define CMEXICO 11
#define CUTAH 12
#define CCIVIL 13
#define CDAKOTA 14
#define CCOLORADO 15
#define CPOWDER 16
#define CSIOUX 17
#define CNEZPERCE 18
#define CAPACHE 19
#define CREDRIVER 20
#define CWOUNDED 21
#define CSPAIN 22
#define CMEXICO2 23
#define CTRENT 24
#define CYAKIMA 25
#define CMODOC 26
#define CSEMINOLE3 27
#define CBARBARY2 28
#define CNULLIFY 29
#define CNORTHWAR 30
#define CPHILIPPINE 31
#define CBORDER 32
#define CWORLDWAR 33    /* the US joining the war in Europe. nation_abroad starts it */
#define CCANADA 34      /* the US going after Britain instead, while Britain's busy in Europe */
#define CLOUISIANA 35
#define CONFLICTKINDS 36
#define MAXCONFLICTS 40

/* how a war came out */
#define OUTGOING 0
#define OUTWON 1       /* for the US. In a war with a nation on the frontier, the Army forced them off their land */
#define OUTLOST 2      /* the other side got what it wanted, or a treaty that keeps its land */
#define OUTDRAW 3      /* the War of 1812 the way it really went */
#define OUTDETROIT 4   /* the War of 1812, and Britain kept Michigan */
#define OUTOREGON 5    /* the War of 1812, and Britain gave up Oregon */
#define OUTPEACE 6     /* the Civil War, and both sides gave up and the South left */
#define OUTCANADA 7    /* the War of 1812, and the US kept Canada */

struct conflict_info {
    const char* name;       /* also the name of its effects, so under EFFECTNAMELEN */
    int kind;
    int first,last;         /* the years it could start */
    int odds;               /* percent a year it starts, once it can */
    int region_1,region_2;  /* where the fighting is */
    int min_years,max_years;
    int win;                /* percent the US wins */
    int push;               /* percent prices back east go up each year of it */
    int cost;               /* dollars at 1800 prices the country spends on it a year */
    int demand;             /* percent of the usual food the town wants while the armies buy it, or 0 */
    int hands;              /* dollars more every farm costs to run while hands are off fighting */
    const char* start;
    const char* won;
    const char* lost;
};

const struct conflict_info conflict_table[CONFLICTKINDS]={
    { "Barbary War",CONFLICTFOREIGN,1801,1803,60,NOREGION,NOREGION,2,5,90,1,20,0,0,
      "Pirates from the Barbary Coast keep grabbing American ships, so the Navy sailed off to fight them.",
      "The Barbary War is over. The pirates leave American ships alone now.",
      "The Barbary War is over. The US pays the pirates to leave its ships alone." },
    { "War of 1812",CONFLICTFOREIGN,1809,1816,15,REGMI,REGNY,2,4,0,16,160,115,2,
      "The US declared war on Britain over sailors and trade. Prices back east are going up, the army needs food, and taxes went up.",
      "","" },
    { "Wabash War",CONFLICTNATIVE,1809,1814,20,REGIN,REGIL,1,3,80,0,30,0,0,
      "A league of Shawnee and other nations is fighting to stop settlers from taking more land along the Wabash. The Army marched on them.",
      "The league broke up after the Army burned its town. Settlers are moving into Indiana and Illinois.",
      "The league held the Army off. Settlers are staying out of Indiana and Illinois for now." },
    { "Creek War",CONFLICTNATIVE,1812,1816,25,REGAL,NOREGION,1,2,85,0,30,0,0,
      "War broke out between the Army and the Creek, who are fighting to keep their land in Alabama.",
      "The Creek lost and had to give up most of their land in Alabama.",
      "The Creek made the Army sign a treaty. Alabama stays their land for now." },
    { "First Seminole War",CONFLICTNATIVE,1816,1819,25,REGFL,NOREGION,1,2,80,0,30,0,0,
      "The Army crossed into Florida to fight the Seminole and the people who escaped slavery to live with them.",
      "The Seminole were pushed deep into Florida. Spain can't hold on to Florida much longer.",
      "The Army pulled back out of Florida." },
    { "Florida War",CONFLICTFOREIGN,1820,1830,20,REGFL,NOREGION,1,2,85,2,50,0,0,
      "Spain won't sell Florida, so the US went to war with Spain over it.",
      "Spain lost and gave up Florida.",
      "Spain kept Florida." },
    { "Sauk and Meskwaki War",CONFLICTNATIVE,1830,1834,20,REGIL,REGWI,1,1,85,0,25,0,0,
      "The Sauk and Meskwaki came back across the Mississippi to farm their old land in Illinois. The Army went after them.",
      "The Sauk and Meskwaki were beaten and had to give up their land in Iowa too.",
      "The Sauk and Meskwaki got a treaty that lets them stay." },
    { "Second Seminole War",CONFLICTNATIVE,1835,1840,20,REGFL,NOREGION,3,8,75,1,40,0,0,
      "The Army is trying to force the Seminole out of Florida. They're fighting back from the swamps.",
      "Most of the Seminole were forced west. A few hid deep in the swamps and never left.",
      "The Army gave up. The Seminole keep southern Florida." },
    { "French Debt War",CONFLICTFOREIGN,1834,1836,6,NOREGION,NOREGION,1,1,70,2,40,0,0,
      "France won't pay what it owes for American ships it grabbed years ago. The two navies are squaring off.",
      "France paid up.",
      "The US let France off the hook." },
    { "War over Maine",CONFLICTFOREIGN,1838,1840,6,REGME,NOREGION,1,2,60,6,80,108,0,
      "Lumberjacks from Maine and New Brunswick started a fight over the border, and now the US and Britain are at war.",
      "Britain gave up the woods in northern Maine.",
      "Britain kept the woods in northern Maine." },
    { "Oregon War",CONFLICTFOREIGN,1844,1847,8,REGOR,REGWA,1,2,55,6,80,108,0,
      "The US and Britain both want Oregon and neither will budge. It's war.",
      "Britain gave up Oregon.",
      "Britain kept Washington and Idaho. Oregon stays American." },
    { "Mexican War",CONFLICTFOREIGN,1845,1849,50,REGTX,REGNM,1,3,85,3,70,108,1,
      "The US and Mexico are at war over Texas and the land west of it. The army needs food and taxes went up.",
      "Mexico lost. California, Nevada, Utah, Arizona and New Mexico belong to the US now.",
      "The war ended in a draw. Mexico kept everything west of Texas." },
    { "Utah War",CONFLICTINSIDE,1856,1859,30,REGUT,NOREGION,1,1,95,0,20,0,0,
      "The Army marched on Utah to put in a new governor. The settlers there got ready to fight.",
      "The Utah War is over. Nobody fought a big battle.",
      "The Utah War is over. Nobody fought a big battle." },
    { "Civil War",CONFLICTINSIDE,0,0,0,NOREGION,NOREGION,1,6,0,21,500,130,3,"","","" },
    { "Dakota War",CONFLICTNATIVE,1858,1866,15,REGMN,NOREGION,1,1,90,0,30,0,0,
      "The Dakota in Minnesota are starving because the government didn't pay what their treaty promised. War broke out.",
      "The Dakota were beaten and forced out of Minnesota.",
      "The Dakota got a new treaty and the food they were promised." },
    { "Colorado War",CONFLICTNATIVE,1862,1868,15,REGCO,NOREGION,1,2,85,0,30,0,0,
      "Settlers and the Army are fighting the Cheyenne and Arapaho in Colorado.",
      "The Cheyenne and Arapaho were forced out of Colorado.",
      "The Cheyenne and Arapaho got a treaty that keeps part of Colorado theirs." },
    { "Powder River War",CONFLICTNATIVE,1865,1869,20,REGWY,REGMT,2,3,40,0,40,0,0,
      "The Lakota, Cheyenne and Arapaho are fighting to stop a road and forts going through their hunting grounds.",
      "The Army beat the Lakota and kept its forts.",
      "The Lakota won. The Army gave up its forts and signed a treaty." },
    { "Great Sioux War",CONFLICTNATIVE,1870,1880,12,REGSD,REGMT,1,2,75,0,40,0,0,
      "Gold was found in the Black Hills, and miners poured onto Lakota land. The Lakota and Cheyenne are fighting the Army.",
      "The Lakota were forced onto reservations and lost the Black Hills.",
      "The Lakota kept the Black Hills for now." },
    { "Nez Perce War",CONFLICTNATIVE,1872,1880,10,REGID,NOREGION,1,1,85,0,25,0,0,
      "The Army tried to force the Nez Perce onto a small reservation. They fought and fled toward Canada.",
      "The Nez Perce were caught just short of Canada and sent far from their land.",
      "The Nez Perce made it to Canada." },
    { "Apache Wars",CONFLICTNATIVE,1861,1886,8,REGAZ,REGNM,3,15,80,0,30,0,0,
      "The Apache are fighting the Army and settlers across Arizona and New Mexico.",
      "The last Apache bands surrendered.",
      "The Apache are still free in the mountains." },
    { "Red River War",CONFLICTNATIVE,1870,1878,12,REGOK,REGTX,1,1,85,0,25,0,0,
      "Hunters killed off the buffalo the Comanche, Kiowa and Cheyenne live on. They're fighting the Army along the Red River.",
      "The Comanche, Kiowa and Cheyenne were forced onto reservations.",
      "The Comanche, Kiowa and Cheyenne got a treaty." },
    { "Wounded Knee",CONFLICTNATIVE,1885,1895,10,REGSD,NOREGION,1,1,95,0,20,0,0,
      "The Army opened fire on a Lakota camp at Wounded Knee Creek. Hundreds of men, women and children were killed.",
      "After Wounded Knee, the fighting on the Plains is over.",
      "After Wounded Knee, the fighting on the Plains is over." },
    { "Spanish-American War",CONFLICTFOREIGN,1895,1900,10,REGFL,NOREGION,1,1,95,2,60,105,0,
      "The US went to war with Spain over Cuba. It should be quick.",
      "Spain lost. Cuba is free of Spain, and the US got Puerto Rico and the Philippines.",
      "The war with Spain ended in a draw." },
    { "Second Mexican War",CONFLICTFOREIGN,1870,1895,4,REGNM,REGAZ,1,2,80,3,70,108,0,
      "The US and Mexico went to war again over the Southwest.",
      "Mexico gave up the Southwest.",
      "Mexico kept the Southwest." },
    { "Trent War",CONFLICTFOREIGN,1861,1865,4,REGMI,REGME,1,2,50,8,150,0,0,
      "Britain is angry the Navy grabbed two Southern diplomats off a British ship. Now Britain is fighting the Union too.",
      "Britain made peace with the Union.",
      "Britain made peace, but it helped the South a lot." },
    { "Yakima War",CONFLICTNATIVE,1855,1858,15,REGWA,NOREGION,1,3,85,0,25,0,0,
      "The Yakima and their neighbors are fighting settlers who moved onto their land in Washington.",
      "The Yakima were forced onto a reservation.",
      "The Yakima got a treaty that keeps more of their land." },
    { "Modoc War",CONFLICTNATIVE,1870,1875,8,REGOR,REGCA,1,1,90,0,20,0,0,
      "The Modoc wouldn't stay on a reservation with their old enemies and dug in among the lava beds.",
      "The Modoc were beaten and sent to Indian Territory.",
      "The Modoc got their own reservation." },
    { "Third Seminole War",CONFLICTNATIVE,1855,1858,12,REGFL,NOREGION,1,3,85,0,25,0,0,
      "The Army is trying to force the last Seminole out of Florida.",
      "Almost all of the Seminole who were left have been forced west.",
      "The last Seminole kept their swamps." },
    { "Second Barbary War",CONFLICTFOREIGN,1815,1816,40,NOREGION,NOREGION,1,1,95,0,10,0,0,
      "Pirates from Algiers started grabbing American ships again. The Navy sailed back.",
      "Algiers backed down.",
      "The US paid Algiers off." },
    { "Nullification War",CONFLICTINSIDE,0,0,0,REGSC,NOREGION,1,1,95,2,40,0,0,
      "South Carolina says it won't follow the tariff law and left the Union. The Army marched in.",
      "South Carolina gave up and came back.",
      "South Carolina is staying gone." },
    { "War for the Union",CONFLICTINSIDE,0,0,0,REGMA,REGNY,1,3,16,10,250,115,2,
      "The free states that left the Union are fighting to stay gone.",
      "The free states that left came back.",
      "The free states are their own country now." },
    { "Philippine War",CONFLICTFOREIGN,1899,1903,50,NOREGION,NOREGION,1,4,85,1,40,0,0,
      "People in the Philippines wanted to be free, not handed from Spain to the US. Now the Army is fighting them.",
      "The fighting in the Philippines is over. The US keeps the islands for now.",
      "The US gave up and let the Philippines go." },
    { "Border War",CONFLICTFOREIGN,1910,1919,8,REGNM,REGTX,1,2,60,1,40,0,0,
      "Raiders from the civil war in Mexico burned a town in New Mexico. The Army chased them across the border.",
      "The Army caught the raiders. The border is quiet again.",
      "The Army never caught the raiders and came home. The border is quiet again." },
    { "World War",CONFLICTFOREIGN,0,0,0,NOREGION,NOREGION,1,3,90,14,600,120,3,
      "Submarines keep sinking American ships, so the US joined the war in Europe. The army needs food and workers, and prices are going up.",
      "The World War is over and the Army is coming home. Europe won't need as much of our food now.",
      "The World War ended without a winner. The Army is coming home." },
    { "Invasion of Canada",CONFLICTFOREIGN,1900,LASTYEAR,3,REGNY,REGMI,1,2,60,6,150,110,2,
      "Britain keeps grabbing American ships on their way to Europe. With Britain busy over there, the Army marched into Canada.",
      "Britain made peace to get the Army out of Canada. Canada stays British, but everybody up there is grumpy about it.",
      "The Army got stuck in the snow outside Montreal and came home." },
    { "Louisiana War",CONFLICTFOREIGN,0,0,0,REGMO,REGAR,2,5,84,6,130,110,1,
      "Congress wants the western lands. US troops crossed the Mississippi into the Republic of Louisiana.",
      "Louisiana ceded its northern and western lands. The republic keeps New Orleans and the lower delta.",
      "Louisiana held the river crossings. The US withdrew and recognized the republic's borders." }
};

/* things that happen once. nation.happened says the year, or 0 */
#define THINGLOUISIANA 0
#define THINGMEXICO 1       /* Mexico gets its independence from Spain */
#define THINGFLORIDA 2
#define THINGMISSOURI 3     /* Missouri asked to come in */
#define THINGLINE 4         /* the Missouri Compromise line: no slavery north of it */
#define THINGIMPORTS 5      /* Congress banned bringing in enslaved people from abroad */
#define THINGEMBARGO 6
#define THINGREMOVAL 7      /* the Indian Removal Act */
#define THINGTEARS 8        /* the Cherokee forced west */
#define THINGTEXAS 9        /* Texas broke away from Mexico */
#define THINGANNEX 10       /* Texas joined the US */
#define THINGOREGON 11      /* Oregon got split with Britain */
#define THINGCESSION 12     /* Mexico gave up the Southwest */
#define THINGCOMP1850 13
#define THINGKANSAS 14      /* Kansas and Nebraska got to vote on slavery */
#define THINGNULLIFY 15
#define THINGSECESSION 16   /* the year the South (or the North) tried to leave */
#define THINGFREEDOM 17     /* slavery ended in the US */
#define THINGSOUTHFREE 18   /* and in the Confederate States, if they got away */
#define THINGNEWENGLAND 19  /* New England broke away during a war with Britain */
#define THINGPACIFIC 20
#define THINGCALIFORNIA 21  /* California broke away from Mexico */
#define THINGTOLEDO 22
#define THINGHONEY 23
#define THINGPIG 24
#define THINGRAID 25
#define THINGAROOSTOOK 26
#define THINGCRISIS 27      /* a secession crisis is coming next year */
#define THINGTOLD 28        /* the last tension warning, so it isn't said every year */
#define THINGHOSTILE 29     /* the last year people talked about war with Britain */
#define THINGWV 30
#define THINGHOMESTEAD 31   /* Congress can pass the Homestead Act */
#define THINGSMUGGLERS 32   /* the smugglers asked you during the embargo */
#define THINGEUROPE 33      /* a big war started in Europe */
#define THINGPEACE 34       /* and ended */
#define THINGINCOME 35      /* the income tax */
#define THINGRESERVE 36     /* the Federal Reserve, a bank for the banks */
#define THINGDRY 37         /* Prohibition: no more whiskey, by law */
#define THINGVOTE 38        /* women can vote everywhere */
#define THINGQUEBEC 39      /* Quebec broke away from Canada */
#define THINGSOUTHRUN 40    /* not a year: how many elections in a row the South has won */
#define THINGDESERET 41
#define THINGPACIFICVOTE 42
#define THINGNEWAFRICA 43
#define THINGOREGONNORTH 44
#define THINGLOUISIANAFREE 45
#define THINGQUEBECVOTE 46
#define THINGCANADAFREE 47
#define THINGGULFPACT 48
#define THINGTAMAULIPAS 49
#define THINGMONTERREY 50
#define THINGNORTHMEXICO 51  /* not a year: a bit for every state of Mexico the US has. The map knows which is which */
#define THINGNORTHNAME 52    /* not a year: which of split_names the free states picked */
#define THINGS 53
#define GLUTYEARS 3         /* years crops sell cheap back east after the war in Europe, while Europe farms again */

/* how the South leaving went */
#define SPLITNONE 0
#define SPLITWAR 1
#define CUBASPAIN 0
#define CUBAFREE 1
#define CUBAUS 2
#define CUBACSA 3
#define ROUTEUTAH 0
#define ROUTEWISCONSIN 1
#define ROUTEMEXICO 2
#define SPLITPEACE 2
#define SPLITDEAL 3     /* a last-minute deal and they came back */
#define SPLITNORTH 4    /* New England left instead */

/* who won the last election */
#define LEANSOUTH 0
#define LEANMIDDLE 1
#define LEANNORTH 2
#define LEANFREESOIL 3  /* wants to keep slavery out of the West */

/* who has Canada */
#define CANADABRITISH 0
#define CANADAWEST 1    /* the US took all of it but Quebec, which went its own way */
#define CANADAALL 2     /* the US took all of it */
#define CANADAFREE 3

struct nation {
    int owner[REGIONS];
    int status[REGIONS];
    int slave[REGIONS];      /* 1 if slavery is legal there */
    int slip[REGIONS];       /* years later than it really happened that a region organizes and joins. Less is sooner */
    int part_of[REGIONS];    /* the state it's still part of, like Maine and Massachusetts, or NOREGION */
    int joined[REGIONS];     /* the year it became a state, or 0 */
    int fighting[REGIONS];   /* 1 if there's fighting there this year */
    int tension;
    int britain;             /* how angry Britain and the US are at each other, 0 to 100 */
    int mexico;
    int tariff;              /* percent */
    int war_extra;           /* per mille prices back east are up from wars */
    int war_slow;            /* years war money keeps coming back down slowly, after a big war paid for with paper money */
    int debt;                /* dollars at 1800 prices the country owes for its wars */
    int tax;                 /* tenths of a dollar every farm pays this year */
    int split;
    int lean;
    int embargo;             /* years left of the embargo */
    int happened[THINGS];
    int tried[CONFLICTKINDS]; /* 1 once a kind of war has happened. Most only happen once */
    int conflict_count;
    int conflict_kind[MAXCONFLICTS];
    int conflict_start[MAXCONFLICTS];
    int conflict_end[MAXCONFLICTS];     /* the year it ended, or 0 while it's going */
    int conflict_front[MAXCONFLICTS];   /* the Civil War: 100 or more and the Union wins, -60 or less and the South does */
    int conflict_out[MAXCONFLICTS];
    int asked[MAXCONFLICTS];            /* the choices a war brought you, so each comes once a war */
    int bonds;                          /* dollars the government owes you for war bonds */
    int bond_war;                       /* the war they were for, plus 1, or 0 */
    int up_to;     /* the state the Upper Peninsula ends up in: Michigan, or Wisconsin */
    int shore_to;  /* the state Virginia's Eastern Shore is in: Virginia, or Maryland */
    int canada;    /* CANADABRITISH, CANADAWEST, CANADAALL or CANADAFREE */
    int nueces;    /* 1 if Mexico has Texas south of the Nueces River, instead of the border being the Rio Grande */
    int gila_mexico; /* 1 if the desert south of the Gila River is still Mexico's */
    int notch_to;  /* the state Utah's northeast corner is in: Wyoming, Utah (a perfect rectangle), or NOREGION till it's decided */
    int texas_cut; /* 1 if Texas gave New Mexico the land west of the Pecos River, plus 2 if it gave the Panhandle too */
    int baja;      /* 1 if Baja California is American, part of California */
    int cuba;
    int settlement_route; /* destination of a second party of Mormon settlers */
    int past_tension[NATIONYEARS];
    int past_tariff[NATIONYEARS];
    int past_free[NATIONYEARS];
    int past_slave[NATIONYEARS];
    int past_tax[NATIONYEARS];          /* tenths of a dollar a farm */
    int past_war[NATIONYEARS];          /* war_extra */
};

struct nation nation;

int french_land(int region) { return nation.owner[region]==OWNERFRANCE||nation.owner[region]==OWNERLOUISIANA; }
int french_territory(void) { return !home_canada()&&french_land(home_region()); }
int american_canada(void) { return nation.canada==CANADAALL||nation.canada==CANADAWEST; }
/* your farm is in Canada, and the US hasn't taken it */
int home_foreign(void) { return home_canada()&&!american_canada(); }
/* it's still mostly the tribes' land around your farm */
int home_wild(int year) { return home_canada()?year<(home_ontario()?1830:1885):nation.status[home_region()]==STATUSNATIVE; }
/* francs on French land and pounds in British Canada, which goes over to dollars once it's its own country in 1867 */
int home_coin(int year) {
    int owner=home_canada()?(american_canada()?OWNERUS:nation.canada==CANADABRITISH&&year<1867?OWNERBRITAIN:OWNERCANADA):nation.owner[home_region()];
    return owner==OWNERFRANCE||owner==OWNERLOUISIANA?COINFRANCS:owner==OWNERBRITAIN?COINPOUNDS:COINDOLLARS;
}
/* what a farm like yours pays a year in tenths of a dollar at 1800 prices. Nobody collects taxes out past the
Mississippi, or on the prairies before there's a Manitoba. Canada runs a cheaper government */
int home_tax(int year) {
    if (home_foreign()) { return !home_ontario()&&year<1870?0:year<1867?5:year<1914?8:16; }
    return home_canada()||nation.owner[home_region()]==OWNERUS?nation.tax:0;
}
/* Illinois is the closest available location on the state-level map. */
int near_chicago(int year) { return home_region()==REGIL&&year>=1835; }

/* what happened this year, for nation_year to tell you about */
struct nation_tell {
    const char* name; /* the event name. Has to stay around, since the Year Report keeps a pointer to it */
    unsigned int color;
    int big;          /* 1 goes in the year's events, 0 is a headline */
    char text[TELLLEN];
};
struct nation_tell tells[TELLMAX];
int tell_count=0;

/* ─── little helpers ────────────────────────────────────────────── */

/* every part in the current language, so names in between still translate */
void nation_text(char* text,const char* part_1,const char* part_2,const char* part_3,const char* part_4) {
    text[0]='\0';
    if (part_1!=NULL) { text_add(text,tr(part_1)); }
    if (part_2!=NULL) { text_add(text,tr(part_2)); }
    if (part_3!=NULL) { text_add(text,tr(part_3)); }
    if (part_4!=NULL) { text_add(text,tr(part_4)); }
}

void nation_tell(const char* name,unsigned int color,int big,const char* text) {
    if (tell_count>=TELLMAX) { return; }
    tells[tell_count].name=name;
    tells[tell_count].color=color;
    tells[tell_count].big=big;
    tells[tell_count].text[0]='\0';
    if (my_strlen(text)<TELLLEN) { text_add(tells[tell_count].text,text); }
    tell_count++;
}

/* nation_tell with the text made out of parts */
void nation_say(const char* name,unsigned int color,int big,const char* part_1,const char* part_2,const char* part_3,const char* part_4) {
    char text[TELLLEN*2];
    nation_text(text,part_1,part_2,part_3,part_4);
    nation_tell(name,color,big,text);
}

int is_state(int region) {
    return nation.owner[region]==OWNERUS&&nation.status[region]==STATUSSTATE&&nation.part_of[region]==NOREGION;
}

/* states that are in the Union and pay federal taxes */
int states_paying() {
    int n,count=0;
    for (n=0;n<REGIONS;n++) { if (is_state(n)) { count++; } }
    return count;
}

int count_states(int slave) {
    int n,count=0;
    for (n=0;n<REGIONS;n++) { if (is_state(n)&&nation.slave[n]==slave) { count++; } }
    return count;
}

/* territories and Indian land the US looks after */
int count_frontier() {
    int n,count=0;
    for (n=0;n<REGIONS;n++) { if (nation.owner[n]==OWNERUS&&nation.status[n]!=STATUSSTATE) { count++; } }
    return count;
}

int count_owned(int owner) {
    int n,count=0;
    for (n=0;n<REGIONS;n++) { if (nation.owner[n]==owner&&nation.part_of[n]==NOREGION) { count++; } }
    return count;
}

/* the slot of a war that's going on, or -1 */
void change_owner(int region,int owner) {
    if (owner==OWNERUS&&nation.owner[region]!=OWNERUS&&nation.status[region]!=STATUSSTATE) { nation.status[region]=STATUSNATIVE; }
    nation.owner[region]=owner;
}

/* Quebec leaves Canada, or the US if the US has it. It hardly matters to the farm, but it's a new country */
void quebec_free(int year) {
    if (nation.happened[THINGQUEBEC]) { return; }
    nation.happened[THINGQUEBEC]=year;
    if (nation.canada==CANADAALL) {
        nation.canada=CANADAWEST;
        nation_say("Quebec",CYAN,1,"Quebec broke away from the US and is its own country now. The first thing it did was put a tiny tariff on American wheat. Wheat sells for 1% less back east.",NULL,NULL,NULL);
        return;
    }
    nation_say("Quebec",CYAN,1,"Quebec broke away from Canada and is its own country now. The first thing it did was put a tiny tariff on American wheat. Wheat sells for 1% less back east.",NULL,NULL,NULL);
}

/* your farm was in Canada, and now it's in the US without going anywhere */
void new_flag(void) {
    if (home_canada()&&!watching) { nation_say("A new flag",YELLOW,1,"Your farm is in the US now. A man came by with a flag, a tax form and a lot of questions about tea.",NULL,NULL,NULL); }
}

/* the parts of the map Britain had, and Oregon if it was on its own, are American now */
void britain_leaves() {
    int n;
    for (n=0;n<REGIONS;n++) { if (nation.owner[n]==OWNERBRITAIN||(nation.owner[n]==OWNEROREGON&&!french_land(REGIA))) { change_owner(n,OWNERUS); } }
}

void new_england_back() {
    int n;
    for (n=0;n<REGIONS;n++) { if (nation.owner[n]==OWNERNORTH) { nation.owner[n]=OWNERUS; } }
}

/* nobody's enslaved in owner's states anymore */
void end_slavery(int owner) {
    int n;
    for (n=0;n<REGIONS;n++) { if (nation.owner[n]==owner) { nation.slave[n]=0; } }
}

/* the US keeps the Canada it took. Quebec mostly speaks French and wants no part of it, so a lot of the time it's let go.
All that land up north will be free states someday, so the South is furious */
void take_canada(int year,int all) {
    if (nation.happened[THINGQUEBEC]) { all=0; }
    nation.canada=all?CANADAALL:CANADAWEST;
    britain_leaves();
    nation.tension+=15;nation.britain=60;
    if (all) {
        nation_say("Canada",GOLD,1,"The US kept all of Canada! It's American land now, from the Great Lakes to the Arctic. The South is furious, since all of it will be free states someday.",NULL,NULL,NULL);
        new_flag();
        return;
    }
    if (!nation.happened[THINGQUEBEC]) { nation.happened[THINGQUEBEC]=year; }
    nation_say("Canada",GOLD,1,"The US kept Canada except for independent Quebec. Southern leaders fear the new territory will become free states.",NULL,NULL,NULL);
    new_flag();
}

/* Britain sells the rest of Canada once Quebec has split it in two */
void canada_purchase() {
    nation.canada=CANADAWEST;
    britain_leaves();
    nation.debt+=40;nation.tension+=8;nation.britain=20;
    nation_say("Canada Purchase",GOLD,1,"With Quebec gone, the rest of British North America was cut in two, so Britain sold all of it to the US. The South is grumpy, since it'll all be free states someday.",NULL,NULL,NULL);
    new_flag();
}

/* the Mormon settlers around the Great Salt Lake start their own country. It's rare */
void deseret(int year,const char* why) {
    int was=nation.owner[REGUT],south=0,sea=0;
    if (nation.happened[THINGDESERET]) { return; }
    nation.happened[THINGDESERET]=year;
    nation.owner[REGUT]=OWNERDESERET;nation.status[REGUT]=STATUSTERRITORY;
    if (nation.owner[REGNV]==was&&nation.status[REGNV]!=STATUSSTATE) { nation.owner[REGNV]=OWNERDESERET;nation.status[REGNV]=STATUSTERRITORY; }
    /* the Deseret the Mormons asked for went all the way down to Mexico, and out to the sea at San Diego */
    if (nation.owner[REGAZ]==was&&nation.status[REGAZ]!=STATUSSTATE&&rand_range(1,100)<=50) {
        nation.owner[REGAZ]=OWNERDESERET;nation.status[REGAZ]=STATUSTERRITORY;south=1;
        if (nation.part_of[REGSO]==NOREGION&&nation.owner[REGSO]==was&&nation.status[REGSO]!=STATUSSTATE&&rand_range(1,100)<=40) {
            nation.owner[REGSO]=OWNERDESERET;nation.status[REGSO]=STATUSTERRITORY;sea=1;
        }
    }
    nation_say("Deseret",GOLD,1,why," Their country is called Deseret.",
        sea?"It runs all the way south to Mexico, and out to the sea at San Diego.":(south?"It runs all the way south to Mexico.":NULL),NULL);
}

/* 1 if the US won a kind of war */
int war_won(int kind) {
    int n;
    for (n=0;n<nation.conflict_count;n++) {
        if (nation.conflict_kind[n]==kind&&nation.conflict_out[n]==OUTWON) { return 1; }
    }
    return 0;
}

int europe_at_war() { return nation.happened[THINGEUROPE]>0&&nation.happened[THINGPEACE]==0; }

int war_going(int kind) {
    int n;
    for (n=0;n<nation.conflict_count;n++) {
        if (nation.conflict_kind[n]==kind&&nation.conflict_end[n]==0) { return n; }
    }
    return -1;
}

int wars_going() {
    int n,count=0;
    for (n=0;n<nation.conflict_count;n++) { if (nation.conflict_end[n]==0) { count++; } }
    return count;
}

/* the year a region really organizes or joins, give or take this game's slip */
int when(int real_year,int region) {
    return real_year+nation.slip[region];
}

/* a region changes hands. Coming to the US it starts out as Indian land unless it was already a state */
/* a region's name. Dakota is just Dakota if it came in as one state */
const char* region_name(int region) {
    if ((region==REGND&&nation.part_of[REGSD]==REGND)||(region==REGSD&&nation.part_of[REGND]==REGSD)) { return "Dakota"; }
    return region_table[region].name;
}

const char* home_name() { return home_canada()?my_home()->name:region_name(home_region()); }

/* ─── a new game ────────────────────────────────────────────────── */

void mint_start(void);
void mint_prices(void);
void nation_start() {
    int n;
    mint_start();
    mem_set(&nation,0,sizeof(struct nation));
    for (n=0;n<REGIONS;n++) {
        nation.owner[n]=region_table[n].owner;
        nation.status[n]=region_table[n].status;
        nation.slave[n]=(region_table[n].status==STATUSSTATE||region_table[n].status==STATUSTERRITORY)&&region_table[n].slave==SLAVEYES;
        nation.slip[n]=rand_range(-5,8);
        nation.part_of[n]=NOREGION;
        if (nation.status[n]==STATUSSTATE) { nation.joined[n]=region_table[n].statehood; }
    }
    /* Maine is still part of Massachusetts, and West Virginia part of Virginia */
    nation.part_of[REGME]=REGMA;nation.joined[REGME]=0;
    nation.part_of[REGWV]=REGVA;nation.joined[REGWV]=0;
    nation.part_of[REGSO]=REGCA;nation.joined[REGSO]=0; /* and South California part of California */
    nation.up_to=REGMI;nation.shore_to=REGVA;nation.gila_mexico=1;nation.notch_to=NOREGION;
    if (!home_canada()) { nation.slip[home_region()]=0; } /* your farm's state comes in about when it really did */
    nation.tension=15;
    nation.britain=40;
    nation.mexico=20;
    nation.tariff=10;
    nation.lean=LEANMIDDLE;
    tell_count=0;
}

/* ─── wars ──────────────────────────────────────────────────────── */

char british_war[48];
const char* conflict_title(int slot) {
    int year=nation.conflict_start[slot];
    if (nation.conflict_kind[slot]==CTRENT&&nation.happened[THINGGULFPACT]) { return "Britain-CSA Pact"; }
    if (nation.conflict_kind[slot]!=CBRITAIN) { return conflict_table[nation.conflict_kind[slot]].name; }
    if (year%7==0) { return "Second Revolutionary War"; }
    copy_string(british_war,"War of ");text_add_int(british_war,year);return british_war;
}
void conflict_start(int kind,int year) {
    const struct conflict_info *info=&conflict_table[kind];
    int slot;
    if (nation.conflict_count>=MAXCONFLICTS) { return; }
    slot=nation.conflict_count++;
    nation.conflict_kind[slot]=kind;
    nation.conflict_start[slot]=year;
    nation.conflict_end[slot]=0;
    nation.conflict_front[slot]=0;
    nation.conflict_out[slot]=OUTGOING;
    nation.tried[kind]=1;
    if (kind==CTRENT&&nation.happened[THINGGULFPACT]) {
        nation_say("Britain-CSA Pact",RED,1,"Britain allied with the Confederacy for cotton and access to Gulf ports. British forces opened a northern front, drawing Union troops away from the South.",NULL,NULL,NULL);
    } else if (kind!=CCIVIL&&info->start[0]!='\0') { nation_say(conflict_title(slot),(info->kind==CONFLICTNATIVE)?ORANGE:RED,1,info->start,NULL,NULL,NULL); }
}

/* whether a kind of war can start this year */
int conflict_possible(int kind,int year) {
    const struct conflict_info *info=&conflict_table[kind];
    if (nation.tried[kind]||year<info->first||year>info->last) { return 0; }
    switch (kind) {
        case CBRITAIN: { return nation.britain>=70; }
        case CWABASH: { return nation.owner[REGIN]==OWNERUS&&nation.status[REGIL]==STATUSNATIVE; }
        case CCREEK: { return nation.status[REGAL]==STATUSNATIVE; }
        case CSEMINOLE1: { return nation.owner[REGFL]!=OWNERUS&&nation.owner[REGGA]==OWNERUS; }
        case CFLORIDA: { return nation.owner[REGFL]==OWNERSPAIN; }
        case CSAUK: { return nation.status[REGWI]==STATUSNATIVE||nation.status[REGIA]!=STATUSSTATE; }
        case CSEMINOLE2: { return nation.owner[REGFL]==OWNERUS; }
        case CMAINE: { return is_state(REGME)&&nation.britain>=45&&nation.canada==CANADABRITISH; }
        case COREGON: { return !french_land(REGIA)&&nation.owner[REGOR]==OWNEROREGON&&nation.britain>=50; }
        case CMEXICO: { return nation.owner[REGTX]==OWNERUS&&nation.owner[REGCA]==OWNERMEXICO; }
        case CUTAH: { return nation.owner[REGUT]==OWNERUS&&nation.status[REGUT]==STATUSTERRITORY; }
        case CDAKOTA: { return is_state(REGMN); }
        case CCOLORADO: { return nation.owner[REGCO]==OWNERUS&&nation.status[REGCO]!=STATUSNATIVE; }
        case CPOWDER: { return nation.owner[REGWY]==OWNERUS&&!is_state(REGWY); }
        case CSIOUX: { return nation.owner[REGSD]==OWNERUS&&!is_state(REGSD); }
        case CNEZPERCE: { return nation.owner[REGID]==OWNERUS&&nation.status[REGID]==STATUSTERRITORY; }
        case CAPACHE: { return nation.owner[REGAZ]==OWNERUS||nation.owner[REGNM]==OWNERUS; }
        case CREDRIVER: { return nation.owner[REGOK]==OWNERUS&&nation.owner[REGTX]==OWNERUS; }
        case CWOUNDED: { return nation.owner[REGSD]==OWNERUS; }
        case CMEXICO2: { return nation.owner[REGNM]==OWNERMEXICO&&nation.owner[REGTX]==OWNERUS; }
        case CTRENT: { return nation.canada==CANADABRITISH&&war_going(CCIVIL)>=0; }
        case CSPAIN: { return nation.cuba==CUBASPAIN; }
        case CPHILIPPINE: { return war_won(CSPAIN); }
        case CBORDER: { return nation.owner[REGNM]==OWNERUS&&nation.owner[REGTX]==OWNERUS; }
        case CCANADA: { return europe_at_war()&&war_going(CWORLDWAR)<0&&!nation.tried[CWORLDWAR]&&nation.canada==CANADABRITISH; }
        case CYAKIMA: { return nation.owner[REGWA]==OWNERUS&&nation.status[REGWA]==STATUSTERRITORY; }
        case CMODOC: { return is_state(REGOR)||is_state(REGCA); }
        case CSEMINOLE3: { return nation.owner[REGFL]==OWNERUS&&nation.tried[CSEMINOLE2]; }
        case CBARBARY2: { return war_going(CBRITAIN)<0; }
        case CCIVIL: case CNULLIFY: case CNORTHWAR: case CWORLDWAR: case CLOUISIANA: { return 0; }
        default: { return 1; }
    }
}

/* a war with a nation on the frontier ended. Losing their land opens it to settlers sooner */
void native_end(int kind,int won) {
    const struct conflict_info *info=&conflict_table[kind];
    int regions[2],n,r;
    regions[0]=info->region_1;regions[1]=info->region_2;
    for (n=0;n<2;n++) {
        r=regions[n];
        if (r==NOREGION) { continue; }
        if (won) { nation.slip[r]-=3; } else { nation.slip[r]+=rand_range(5,15); }
    }
}

/* the US gets the Southwest from Mexico */
void take_southwest();

/* now and then the US takes Baja California too, and it goes in with California */
void take_baja(int odds) {
    if (nation.baja||rand_range(1,100)>odds) { return; }
    nation.baja=1;
    nation_say("Baja California",GOLD,0,"The US took Baja California too. It's part of California now.",NULL,NULL,NULL);
}

/* what the US takes after winning the Mexican War. Texas goes to the Rio Grande. The South wants as much as it can get for
slavery to grow into, and the North mostly wants California. The border goes along the Gila River, unless the South
gets its way. Returns 1 if Mexico kept Arizona and New Mexico, 2 if the US got the land south of the Gila too */
/* the Mexican states along the border, by their numbers on the map */
#define MEXSONORA (1<<10)
#define MEXCHIHUAHUA (1<<11)
#define MEXCOAHUILA (1<<14)
#define MEXNUEVOLEON (1<<15)
#define MEXTAMAULIPAS (1<<16)
#define MEXICODEALS 5
struct mexico_deal { int odds,south,states;const char* text; }; /* south is how much likelier it is when the South runs Congress */
const struct mexico_deal mexico_deals[MEXICODEALS]={
    { 9,9,MEXSONORA,"The US took Sonora too, all the way down to the Gulf of California." },
    { 7,8,MEXCOAHUILA|MEXNUEVOLEON|MEXTAMAULIPAS,"The Army was sitting in Monterrey and didn't get up. Coahuila, Nuevo Leon and Tamaulipas are American now." },
    { 7,7,MEXSONORA|MEXCHIHUAHUA,"The US took Sonora and Chihuahua too, for the silver." },
    { 6,4,MEXTAMAULIPAS,"The US took Tamaulipas too, so the whole Rio Grande is American." },
    { 3,5,MEXSONORA|MEXCHIHUAHUA|MEXCOAHUILA|MEXNUEVOLEON|MEXTAMAULIPAS,"Congress couldn't agree on where to stop, so it took the whole north of Mexico." }
};
/* sometimes the line goes a lot further south than it really did */
void take_north_mexico(int more) {
    int n,roll=rand_range(1,100);
    for (n=0;n<MEXICODEALS;n++) {
        roll-=mexico_deals[n].odds+more+(nation.lean==LEANSOUTH?mexico_deals[n].south:0);
        if (roll>0) { continue; }
        nation.happened[THINGNORTHMEXICO]|=mexico_deals[n].states;
        if (mexico_deals[n].states&(MEXSONORA|MEXCHIHUAHUA)) { nation.gila_mexico=0; }
        nation_say("Mexico",GOLD,1,mexico_deals[n].text,NULL,NULL,NULL);
        return;
    }
}
int mexican_cession() {
    nation.nueces=0;
    if (rand_range(1,100)<=((nation.lean==LEANNORTH||nation.lean==LEANFREESOIL)?40:((nation.lean==LEANMIDDLE)?22:6))) {
        change_owner(REGCA,OWNERUS);change_owner(REGNV,OWNERUS);change_owner(REGUT,OWNERUS);
        nation.status[REGCA]=STATUSTERRITORY;
        nation.happened[THINGCESSION]=1;
        return 1;
    }
    take_southwest();
    take_north_mexico(0);
    take_baja((nation.lean==LEANSOUTH)?36:((nation.lean==LEANMIDDLE)?22:12));
    if (nation.lean==LEANSOUTH&&rand_range(1,100)<=25) { nation.gila_mexico=0;return 2; }
    return 0;
}

void take_southwest() {
    change_owner(REGCA,OWNERUS);change_owner(REGNV,OWNERUS);change_owner(REGUT,OWNERUS);
    change_owner(REGAZ,OWNERUS);change_owner(REGNM,OWNERUS);
    nation.status[REGCA]=STATUSTERRITORY;
    nation.happened[THINGCESSION]=1;
}

void take_oregon(int all) {
    change_owner(REGOR,OWNERUS);
    change_owner(REGWA,all?OWNERUS:OWNERBRITAIN);
    change_owner(REGID,all?OWNERUS:OWNERBRITAIN);
    nation.happened[THINGOREGON]=1;
}

void civil_war_end(int slot,int year,int outcome);

/* a war comes out one way or the other */
void conflict_finish(int slot,int year,int outcome) {
    int kind=nation.conflict_kind[slot],n,roll;
    const struct conflict_info *info=&conflict_table[kind];
    const char *said;
    nation.conflict_end[slot]=year;
    nation.conflict_out[slot]=outcome;
    if (kind==CCIVIL) { civil_war_end(slot,year,outcome);return; }
    said=(outcome==OUTWON)?info->won:info->lost;
    switch (kind) {
        case CBRITAIN: {
            nation.britain=25;
            if (outcome==OUTDETROIT) { change_owner(REGMI,OWNERBRITAIN);said="The war with Britain is over. Britain kept Michigan."; }
            else if (outcome==OUTOREGON) { take_oregon(1);said="The war with Britain is over. Britain gave up its claim on Oregon."; }
            else if (outcome==OUTCANADA) { take_canada(year,rand_range(1,100)<=59);said="The war with Britain is over. The US won, and the Army is staying in Canada."; }
            else { said="The war with Britain is over. Nobody won any land, but everybody's glad it's done."; }
            /* New England usually comes back once the war's over */
            if (count_owned(OWNERNORTH)>0&&roll_pct(70)) {
                new_england_back();
                nation_say("New England",BLUE,1,"New England came back to the Union now that the war's over.",NULL,NULL,NULL);
            }
            break;
        }
        case CSEMINOLE1: { if (outcome==OUTWON) { native_end(kind,1); } else { native_end(kind,0); } break; }
        case CFLORIDA: { if (outcome==OUTWON) { change_owner(REGFL,OWNERUS);nation.happened[THINGFLORIDA]=year; } break; }
        case CMAINE: case CFRANCE: case CBARBARY: case CBARBARY2: { break; }
        case CSPAIN: {
            if (outcome==OUTWON) {
                nation.cuba=CUBAFREE;
                if (roll_pct(35)) {
                    nation.cuba=CUBAUS;
                    said="Spain ceded Cuba, Puerto Rico and the Philippines to the US. Congress voted to keep Cuba as a territory.";
                }
            }
            break;
        }
        case CUTAH: {
            if (outcome==OUTLOST&&rand_range(1,100)<=25) { deseret(year,"The Army gave up on Utah, and the Mormon settlers there say they don't answer to anybody now."); }
            break;
        }
        case COREGON: { take_oregon(outcome==OUTWON);break; }
        case CMEXICO: {
            nation.mexico=50;
            if (outcome==OUTWON) {
                roll=mexican_cession();
                if (!nation.baja&&!nation.happened[THINGNORTHMEXICO]&&roll_pct(30)) {
                    nation.nueces=1;
                    nation_say("Texas border",GOLD,1,"In return for California, the US accepted the Nueces River as the Texas border. Mexico keeps the strip down to the Rio Grande.",NULL,NULL,NULL);
                }
                if (roll==1) { said="Mexico lost. California, Nevada and Utah belong to the US now. Congress only wanted California and the trail to it, so Mexico kept Arizona and New Mexico."; }
                if (roll==2) { said="Mexico lost. California, Nevada, Utah, Arizona and New Mexico belong to the US now, and the desert south of the Gila River too."; }
                nation.tension+=10;
            } else if (nation.owner[REGTX]==OWNERUS&&rand_range(1,100)<=55) {
                nation.nueces=1;
                said="The war ended in a draw. Mexico kept everything west of Texas, and Texas south of the Nueces River too.";
            }
            break;
        }
        case CMEXICO2: { if (outcome==OUTWON) { take_southwest();nation.nueces=0;nation.gila_mexico=0;take_north_mexico(6);take_baja(25); } break; }
        case CTRENT: {
            nation.britain=40;
            if (nation.happened[THINGGULFPACT]) {
                said=outcome==OUTWON?"Britain abandoned its alliance after the Union victory.":"Britain recognized Confederate independence and secured access to Southern ports.";
            }
            break;
        }
        case CWORLDWAR: {
            /* the US coming in ends it. Prices come down slowly for a couple of years, then fast */
            nation.happened[THINGPEACE]=year;
            nation.war_slow=2;
            break;
        }
        case CCANADA: {
            if (outcome==OUTWON) {
                roll=rand_range(1,100);
                if (roll<=40) {
                    take_canada(year,roll<=12);
                    said="Britain withdrew from Canada under the peace treaty.";
                } else if (roll<=70&&!nation.happened[THINGQUEBEC]) {
                    quebec_free(year);
                    said="Britain recognized Quebec's independence and kept the rest of Canada.";
                }
            }
            break;
        }
        case CNULLIFY: {
            if (outcome==OUTWON) { nation.owner[REGSC]=OWNERUS; }
            break;
        }
        case CLOUISIANA: {
            if (outcome==OUTWON) {
                for (n=0;n<REGIONS;n++) {
                    if (n!=REGLA&&nation.owner[n]==OWNERLOUISIANA) { change_owner(n,OWNERUS); }
                }
            }
            break;
        }
        case CNORTHWAR: {
            if (outcome==OUTWON) {
                new_england_back();
            }
            break;
        }
        default: {
            if (info->kind==CONFLICTNATIVE) { native_end(kind,outcome==OUTWON); }
            break;
        }
    }
    nation_say(conflict_title(slot),(outcome==OUTWON)?GREEN:YELLOW,1,said,NULL,NULL,NULL);
}

/* one more year of a war. Returns how it came out, or OUTGOING */
int conflict_turn(int slot,int year) {
    int kind=nation.conflict_kind[slot],years=year-nation.conflict_start[slot];
    const struct conflict_info *info=&conflict_table[kind];
    int roll,take;
    if (kind==CCIVIL) { return OUTGOING; } /* civil_war_turn does that one */
    if (kind==CTRENT&&nation.happened[THINGGULFPACT]) { return OUTGOING; }
    if (years<info->min_years) { return OUTGOING; }
    if (years<info->max_years&&rand_range(1,100)>40) { return OUTGOING; }
    if (kind==CBRITAIN) {
        roll=rand_range(1,100);
        /* Sometimes the Army takes Canada and keeps it. More likely the longer the war's gone and the angrier
        everybody is, and less if the South runs Congress, since it doesn't want all that free land up north */
        take=6+((years>=3)?1:0)+((nation.britain>=60)?2:0)-((nation.lean==LEANSOUTH)?1:0);
        if (roll<=take) { return OUTCANADA; }
        if (roll<=70) { return OUTDRAW; }
        return (roll<=85||french_land(REGIA))?OUTDETROIT:OUTOREGON;
    }
    return (rand_range(1,100)<=info->win)?OUTWON:OUTLOST;
}

/* ─── the South (or the North) leaving ──────────────────────────── */

/* how strong each side is a year. The South fights at home, so each of its states counts for more */
int civil_gap() {
    return (states_paying()*10-count_owned(OWNERSOUTH)*14)/5;
}

/* the western counties of Virginia stay loyal and break off */
void west_virginia(int year) {
    nation.part_of[REGWV]=NOREGION;nation.joined[REGWV]=year;nation.happened[THINGWV]=year;
    nation.owner[REGWV]=OWNERUS;nation.slave[REGWV]=0;
    nation_say("West Virginia",BLUE,0,"The western counties of Virginia stayed loyal and became West Virginia.",NULL,NULL,NULL);
}

/* Virginia's Eastern Shore is across the bay from the rest of it, and the Union navy holds the bay */
void eastern_shore(int odds) {
    if (nation.shore_to!=REGVA||rand_range(1,100)>odds) { return; }
    nation.shore_to=REGMD;
    nation_say("Eastern Shore",BLUE,0,"Virginia's Eastern Shore, across the bay, stayed with the Union and is part of Maryland now.",NULL,NULL,NULL);
}

void civil_war_end(int slot,int year,int outcome) {
    int n,virginia_left=(nation.owner[REGVA]==OWNERSOUTH);
    n=war_going(CTRENT);
    if (n>=0&&nation.happened[THINGGULFPACT]) { conflict_finish(n,year,outcome==OUTWON?OUTWON:OUTLOST); }
    if (outcome==OUTWON) {
        for (n=0;n<REGIONS;n++) {
            if (nation.owner[n]==OWNERSOUTH) { nation.owner[n]=OWNERUS; }
            nation.slave[n]=0;
        }
        nation.happened[THINGFREEDOM]=year;
        nation_say("Civil War",GREEN,1,"The Civil War is over. The Union won, and slavery is over everywhere in the country.",NULL,NULL,NULL);
        /* the western counties of Virginia might still want out, now that it's over */
        if (virginia_left&&nation.part_of[REGWV]==REGVA&&roll_pct(50)) { west_virginia(year); }
        if (virginia_left) { eastern_shore(6); }
        nation.tension=30;
    } else {
        /* the South keeps Virginia, but maybe not the parts the Union army and navy held */
        if (virginia_left&&nation.part_of[REGWV]==REGVA&&nation.conflict_front[slot]>=0&&rand_range(1,100)<=40) { west_virginia(year); }
        if (virginia_left) { eastern_shore(35); }
        if (outcome==OUTPEACE) {
            nation_say("Civil War",YELLOW,1,"The Civil War is over. Both sides were worn out, so the Union let the South go. Slavery goes on there.",NULL,NULL,NULL);
        } else {
            nation_say("Civil War",YELLOW,1,"The Civil War is over. The South won, and the Confederate States are their own country now. Slavery goes on there.",NULL,NULL,NULL);
        }
        nation.tension=40;
    }
    nation.conflict_out[slot]=outcome;
}

/* every year of the Civil War the armies push the front one way or the other */
int civil_war_turn(int slot,int year) {
    int n,years=year-nation.conflict_start[slot],south=count_owned(OWNERSOUTH),gap=civil_gap();
    /* the western counties of Virginia break off while the Union army can hold them */
    if (nation.part_of[REGWV]==REGVA&&nation.owner[REGVA]==OWNERSOUTH&&nation.conflict_front[slot]>=-10&&roll_pct(40)) {
        west_virginia(year);
    }
    /* the South winning pulls a border state over to it now and then */
    if (nation.conflict_front[slot]<=-25) {
        for (n=0;n<REGIONS;n++) {
            if (!is_state(n)||!nation.slave[n]||region_table[n].section!=SECBORDER||rand_range(1,100)>4) { continue; }
            nation.owner[n]=OWNERSOUTH;
            nation_say(region_name(n),RED,0,region_name(n)," joined the Confederate States, now that the South is winning.",NULL,NULL);
        }
        if (nation.owner[REGUT]==OWNERUS&&!is_state(REGUT)&&rand_range(1,100)<=1) {
            deseret(year,"With the Union losing the war, the Mormon settlers in Utah said they're on their own now.");
        }
    }
    if (war_going(CTRENT)>=0) { gap-=15; }
    nation.conflict_front[slot]+=gap+rand_range(-25,25);
    if (nation.conflict_front[slot]>=20+3*south) { return OUTWON; }
    if (nation.conflict_front[slot]<=-50) { return OUTLOST; }
    /* a long war wears the North out, and it might let the South go */
    if (years>=2&&nation.conflict_front[slot]<15&&rand_range(1,100)<=12) { return OUTPEACE; }
    if (years>=conflict_table[CCIVIL].max_years) { return (nation.conflict_front[slot]>=0)?OUTWON:OUTPEACE; }
    return OUTGOING;
}

int next_to(int a,int b) {
    return a!=b&&abs_val(region_table[a].col-region_table[b].col)<=1&&abs_val(region_table[a].row-region_table[b].row)<=1;
}

/* how likely a slave state is to leave. The Deep South almost always goes, the upper South if it's bad, the border states
hardly ever. It goes up with the tension and the tariff and with a North that keeps winning elections, and every neighbor
that already left pulls it along */
int secede_odds(int region,int war) {
    int n,odds,gone=0;
    for (n=0;n<REGIONS;n++) { if (next_to(region,n)&&nation.owner[n]==OWNERSOUTH) { gone++; } }
    gone=smaller(gone,3);
    switch (region_table[region].section) {
        case SECDEEP: { odds=80;break; }
        case SECUPPER: { odds=war?55:(nation.tension-75)*2;break; }
        default: {
            /* the border states mostly stay, but a bad enough year with the neighbors gone can pull them out */
            return keep_between(2+gone*(war?4:2)+((nation.lean==LEANNORTH)?4:0)+(nation.tension-80)/3,0,30);
        }
    }
    odds+=(nation.tension-70)/3+(nation.tariff-20)/3+gone*(war?8:5);
    if (nation.lean==LEANNORTH||nation.lean==LEANFREESOIL) { odds+=8; }
    if (nation.lean==LEANSOUTH) { odds-=15; }
    if (region==REGSC) { odds=100; }
    return keep_between(odds,0,97);
}

/* the states that leave: the Deep South first, then the upper South, then the border, so neighbors can follow */
int pick_seceders(int war) {
    int n,pass,section,count=0;
    for (pass=0;pass<3;pass++) {
        for (n=0;n<REGIONS;n++) {
            if (!is_state(n)||!nation.slave[n]) { continue; }
            section=region_table[n].section;
            if (pass!=((section==SECDEEP)?0:((section==SECUPPER)?1:2))) { continue; }
            if (roll_pct(secede_odds(n,war))) {
                nation.owner[n]=OWNERSOUTH;
                count++;
            }
        }
    }
    /* a state that's all alone on the other side of the line thinks again */
    for (n=0;n<REGIONS;n++) {
        int left=0,stayed=0,k;
        if (!is_state(n)||!nation.slave[n]) { continue; }
        for (k=0;k<REGIONS;k++) { if (next_to(n,k)&&is_state(k)&&(nation.owner[k]==OWNERUS||nation.owner[k]==OWNERSOUTH)) { if (nation.owner[k]==OWNERSOUTH) { left++; } else { stayed++; } } }
        if (nation.owner[n]==OWNERSOUTH&&!left&&n!=REGSC) { nation.owner[n]=OWNERUS;count--; }
        else if (nation.owner[n]==OWNERUS&&!stayed&&left&&n!=home_region()) { nation.owner[n]=OWNERSOUTH;count++; }
    }
    return count;
}

/* what the free states call themselves when it's them that leaves. The first two are for when it's only New England */
#define SPLITNAMES 6
const char* split_names[SPLITNAMES]={ "New England Republic","Yankee Republic","Panfederate States","Free States","Panfederate States","Republic of Columbia" };
/* who has a piece of the map, by name */
const char* owner_name(int owner) { return owner==OWNERNORTH?split_names[keep_between(nation.happened[THINGNORTHNAME],0,SPLITNAMES-1)]:owner_names[owner]; }

/* the free states, from the ocean to the plains. They leave in this order and nobody gets skipped, so the new country is
all in one piece and the line around it is one that's already there */
#define LEAVERS 17
const int leave_order[LEAVERS]={ REGMA,REGCT,REGRI,REGNH,REGVT,REGME,REGNY,REGNJ,REGPA,REGOH,REGMI,REGIN,REGIL,REGWI,REGMN,REGIA,NOREGION };
const int leave_stops[6]={ 6,8,9,11,12,16 }; /* where it can end: New England, New York and New Jersey, Pennsylvania... */
int free_states_leave(int stop) {
    int n,at,count=0;
    for (n=0;n<leave_stops[stop];n++) {
        at=leave_order[n];
        if (at==home_region()||(n>=6&&(!is_state(at)||nation.owner[at]!=OWNERUS||nation.slave[at]))) { break; }
        if (nation.owner[at]==OWNERUS&&is_state(at)&&nation.part_of[at]==NOREGION) { nation.owner[at]=OWNERNORTH;count++; }
    }
    /* Michigan goes with Ohio or not at all, and the Upper Peninsula goes with Michigan */
    if (nation.owner[REGMI]==OWNERNORTH&&nation.owner[REGOH]!=OWNERNORTH) { nation.owner[REGMI]=OWNERUS;count--; }
    nation.happened[THINGNORTHNAME]=n<=6?rand_range(0,1):rand_range(2,SPLITNAMES-1);
    return count;
}

void secession(int year) {
    int count,roll;
    char num_buf[12];
    nation.happened[THINGSECESSION]=year;
    /* now and then it's New England that's had enough, and leaves over slavery */
    if (nation.lean==LEANSOUTH&&rand_range(1,100)<=13) {
        nation.split=SPLITNORTH;
        free_states_leave(0);
        nation_say("Secession",BLUE,1,"New England left the Union over slavery and started its own country.",NULL,NULL,NULL);
        if (rand_range(1,100)<=22) { conflict_start(CNORTHWAR,year); }
        nation.tension=50;
        return;
    }
    count=pick_seceders(0);
    int_to_str(count,num_buf);
    nation_say("Secession",RED,1,num_buf," ","Southern states left the Union and started the Confederate States.",NULL);
    roll=rand_range(1,100);
    if (roll<=87) { nation.happened[THINGHOMESTEAD]=year; } /* the South isn't in Congress to vote it down */
    if (roll<=68) {
        nation.split=SPLITWAR;
        count+=pick_seceders(1);
        int_to_str(count,num_buf);
        conflict_start(CCIVIL,year);
        if (nation.canada==CANADABRITISH&&roll_pct(16)) {
            nation.happened[THINGGULFPACT]=year;
            conflict_start(CTRENT,year);
        }
        nation_say("Civil War",RED,1,"The Civil War has started. ",num_buf," states are fighting the Union. The armies need food, lots of farm workers left to fight, and taxes went way up.",NULL);
    } else if (roll<=87) {
        nation.split=SPLITPEACE;
        nation.happened[THINGHOMESTEAD]=1;
        nation_say("Secession",YELLOW,1,"The Union let them go without a fight. There are two countries now.",NULL,NULL,NULL);
        /* the western counties of Virginia and its Eastern Shore can vote to stay */
        if (nation.owner[REGVA]==OWNERSOUTH&&nation.part_of[REGWV]==REGVA&&rand_range(1,100)<=35) { west_virginia(year); }
        if (nation.owner[REGVA]==OWNERSOUTH) { eastern_shore(15); }
        nation.tension=40;
    } else {
        int n;
        nation.split=SPLITDEAL;
        for (n=0;n<REGIONS;n++) { if (nation.owner[n]==OWNERSOUTH) { nation.owner[n]=OWNERUS; } }
        nation_say("Secession",GREEN,1,"Congress made a last-minute deal, and the Southern states came back. Slavery is safe for now.",NULL,NULL,NULL);
        nation.tension=55;
    }
}

/* the South ran the country so long that the North left instead. It's rare. Your farm's state always stays */
void north_secession(int year) {
    int count;
    char num_buf[12],text[200];
    nation.happened[THINGSECESSION]=year;
    nation.split=SPLITNORTH;
    count=free_states_leave(rand_range(1,5));
    int_to_str(count,num_buf);
    text[0]='\0';text_add(text,"free states are sick of the South running everything, so they left the Union. They call it the ");text_add(text,owner_name(OWNERNORTH));text_add(text,count>5?" of America":"");
    nation_say("Secession",BLUE,1,num_buf," ",text,". Your state stayed in, so your farm is still in the US.");
    if (rand_range(1,100)<=22) { conflict_start(CNORTHWAR,year); }
    else { nation_say("Peaceful Split",YELLOW,1,"The Union let the ",owner_name(OWNERNORTH)," go without a fight. There are two countries now.",NULL); }
    nation.tension=30;
}

/* the South keeps winning the Presidency. Up north they call it the Slave Power, and once in a long while the North leaves */
void slave_power(int year) {
    int run=nation.happened[THINGSOUTHRUN];
    if (run==3) {
        nation.tension+=4;
        nation_say("Slave Power",ORANGE,0,"The South won three elections in a row. Up north they call it the Slave Power.",NULL,NULL,NULL);
    }
    if (run>=4&&!nation.happened[THINGSECESSION]&&count_states(0)>=4&&roll_pct(32)) { north_secession(year); }
}

/* ─── a year of it ──────────────────────────────────────────────── */

/* buying land, treaties and countries breaking away */
void nation_lands(int year) {
    int n;
    /* Of 100 campaigns, about 7 buy only the interior, 13 start with a large
       republic, 7 keep the colony and the other 73 negotiate the full sale. */
    if (year==1802&&roll_pct(27)) {
        int terms=rand_range(1,27);
        nation.happened[THINGLOUISIANA]=1;
        for (n=0;n<REGIONS;n++) {
            if (nation.owner[n]!=OWNERFRANCE) { continue; }
            nation.slave[n]=0;
            if (terms<=7&&n!=REGLA) { change_owner(n,OWNERUS); }
            else if (terms<=20) { change_owner(n,OWNERLOUISIANA); }
        }
        nation.status[REGLA]=STATUSTERRITORY;
        if (terms<=20) { nation.happened[THINGLOUISIANAFREE]=year; }
        if (terms<=7) {
            nation_say("Louisiana Treaty",GOLD,1,"The US bought the interior from France. New Orleans and the delta formed an independent Republic of Louisiana.",NULL,NULL,NULL);
        } else if (terms<=20) {
            nation_say("Louisiana",GOLD,1,"Delegates in New Orleans declared an independent, French-speaking republic stretching from the Gulf to the northern plains. France recognized it.",NULL,NULL,NULL);
        } else {
            nation_say("French Louisiana",GOLD,1,"Congress declined to bid. Louisiana remains a French colony and bans slavery.",NULL,NULL,NULL);
        }
    }
    if (year==1825&&nation.owner[REGIA]==OWNERLOUISIANA) {
        if (roll_pct(76)) { conflict_start(CLOUISIANA,year); }
        else { nation_say("Mississippi Treaty",GOLD,1,"Congress voted to stay out of Louisiana. Both republics guaranteed free passage for grain boats on the Mississippi.",NULL,NULL,NULL); }
    }
    if (year==1848&&nation.slave[REGMS]&&nation.slave[REGAL]&&roll_pct(2)) {
        nation.happened[THINGNEWAFRICA]=year;
        nation.owner[REGMS]=nation.owner[REGAL]=OWNERAFRICA;
        nation.slave[REGMS]=nation.slave[REGAL]=0;
        nation.tension+=10;
        nation_say("New Africa",GOLD,1,"Enslaved people rose up across Mississippi and Alabama. Black delegates met in Jackson, abolished slavery and founded the independent Republic of New Africa.",NULL,NULL,NULL);
    }
    if (!nation.happened[THINGLOUISIANA]&&year>=1802&&roll_pct((year<=1810)?45:25)) {
        nation.happened[THINGLOUISIANA]=year;
        for (n=0;n<REGIONS;n++) { if (nation.owner[n]==OWNERFRANCE) { change_owner(n,OWNERUS); } }
        nation_say("Louisiana Purchase",GREEN,1,"France sold Louisiana to the US. The country just got twice as big.",NULL,NULL,NULL);
    }
    if (!nation.happened[THINGMEXICO]&&year>=1821) {
        nation.happened[THINGMEXICO]=year;
        for (n=0;n<REGIONS;n++) { if (nation.owner[n]==OWNERSPAIN&&n!=REGFL) { nation.owner[n]=OWNERMEXICO; } }
        nation_say("Mexico",GREEN,0,"Mexico won its independence from Spain. Texas and the Southwest are Mexican now.",NULL,NULL,NULL);
    }
    if (nation.owner[REGFL]==OWNERSPAIN&&year>=1818&&year<=1821&&war_going(CFLORIDA)<0
        &&roll_pct(nation.tried[CSEMINOLE1]?60:40)) {
        nation.happened[THINGFLORIDA]=year;
        change_owner(REGFL,OWNERUS);
        nation_say("Florida",GREEN,1,"Spain sold Florida to the US.",NULL,NULL,NULL);
    }
    /* Texas */
    if (nation.owner[REGTX]==OWNERMEXICO&&!nation.happened[THINGTEXAS]&&year>=1835&&year<=1845&&roll_pct(40)) {
        nation.happened[THINGTEXAS]=year;
        nation.owner[REGTX]=OWNERTEXAS;
        nation_say("Texas",ORANGE,1,"Texas broke away from Mexico and is its own country now.",NULL,NULL,NULL);
    }
    if (nation.owner[REGTX]==OWNERTEXAS&&year>=1844&&roll_pct((year<=1850)?35:5)) {
        nation.happened[THINGANNEX]=year;
        nation.owner[REGTX]=OWNERUS;nation.status[REGTX]=STATUSSTATE;nation.slave[REGTX]=1;nation.joined[REGTX]=year;
        nation.mexico=80;
        nation.tension+=8;
        nation_say("Texas",ORANGE,1,"Texas joined the US as a slave state. Mexico is furious.",NULL,NULL,NULL);
    }
    /* the desert south of the Gila River, for a railroad to California along the bottom of the country. The South wants it */
    if (nation.gila_mexico&&nation.owner[REGAZ]==OWNERUS&&nation.owner[REGNM]==OWNERUS&&year>=1850
        &&roll_pct((year>1860)?3:((nation.lean==LEANSOUTH)?40:((nation.lean==LEANMIDDLE)?20:8)))) {
        nation.gila_mexico=0;nation.debt+=10;
        nation_say("Gila Purchase",GREEN,0,"The US bought the desert south of the Gila River from Mexico, for a railroad to California.",NULL,NULL,NULL);
    }
    /* they're close to Texas and far from Mexico City, and they've got their own flag already */
    if (year>=1840&&year<=1880&&nation.owner[REGTX]==OWNERUS&&!nation.happened[THINGNORTHMEXICO]&&!nation.happened[THINGTAMAULIPAS]&&!nation.nueces&&war_going(CMEXICO)<0&&war_going(CMEXICO2)<0&&rand_range(1,1000)<=3) {
        nation.happened[THINGNORTHMEXICO]=MEXCOAHUILA|MEXNUEVOLEON|MEXTAMAULIPAS;
        nation_say("Rio Grande Republic",GOLD,1,"Three states in the north of Mexico broke away, ran out of money in a week, and asked to join the US. Congress said yes before anybody could ask what they owed.",NULL,NULL,NULL);
    }
    /* the Mormon settlers out in Utah, if Mexico still has it, might not answer to anybody */
    if (nation.owner[REGUT]==OWNERMEXICO&&year>=1849&&year<=1860&&roll_pct(1)&&rand_range(1,2)==1) {
        deseret(year,"The Mormon settlers around the Great Salt Lake said they don't answer to Mexico anymore.");
    }
    if (count_owned(OWNERDESERET)>0&&year>=nation.happened[THINGDESERET]+20&&war_going(CCIVIL)<0&&roll_pct(3)) {
        for (n=0;n<REGIONS;n++) {
            if (nation.owner[n]==OWNERDESERET) { change_owner(n,OWNERUS);nation.status[n]=STATUSTERRITORY; }
        }
        nation_say("Deseret",GOLD,1,"Deseret gave up on being its own country and joined the US. Utah is a territory now.",NULL,NULL,NULL);
    }
    /* the rebellion in Quebec. Once in a long while it wins, more likely if Americans are angry at Britain and help out */
    if (!nation.happened[THINGQUEBEC]&&nation.canada==CANADABRITISH&&year>=1837&&year<=1838&&roll_pct((nation.britain>=60)?4:2)) {
        quebec_free(year);
    }
    if (year==1867&&nation.canada==CANADABRITISH&&roll_pct(2)) {
        nation.canada=CANADAFREE;nation.happened[THINGCANADAFREE]=year;
        for (n=0;n<REGIONS;n++) { if (nation.owner[n]==OWNERBRITAIN) { nation.owner[n]=OWNERCANADA; } }
        nation_say("Canadian independence",GOLD,1,"Britain ratified a peaceful separation treaty. Canada now sets its own borders, tariffs and foreign policy.",NULL,NULL,NULL);
    }
    if (year==1875&&nation.canada==CANADABRITISH&&!nation.happened[THINGQUEBEC]&&roll_pct(5)) {
        nation.happened[THINGQUEBEC]=nation.happened[THINGQUEBECVOTE]=year;
        nation_say("Quebec referendum",GOLD,1,"Quebec voted for independence. Britain accepted the result and kept the rest of Canada. Quebec's wheat tariff cuts eastern prices by 1%.",NULL,NULL,NULL);
    }
    /* with Quebec gone, the rest of British North America is cut in two, and Britain might just sell it */
    if (nation.happened[THINGQUEBEC]&&!nation.happened[THINGQUEBECVOTE]&&nation.canada==CANADABRITISH&&year>=nation.happened[THINGQUEBEC]+3&&war_going(CCIVIL)<0
        &&war_going(CBRITAIN)<0&&war_going(CMAINE)<0&&war_going(COREGON)<0&&war_going(CCANADA)<0&&roll_pct((nation.britain<=30)?7:3)) {
        canada_purchase();
    }
    /* Oregon gets split with Britain */
    if (!french_land(REGIA)&&nation.owner[REGOR]==OWNEROREGON&&year>=1842&&war_going(COREGON)<0&&roll_pct(40)) {
        if (roll_pct(9)) {
            take_oregon(1);
            nation.happened[THINGOREGONNORTH]=year;
            nation_say("Oregon Treaty",GOLD,1,"Britain kept trading rights on the Columbia. In exchange, the US gained the whole Oregon claim north to 54 degrees 40 minutes without a war.",NULL,NULL,NULL);
        } else if (roll_pct(22)) {
            take_oregon(0);
            nation_say("Oregon",GOLD,1,"Britain agreed to leave Oregon to the US in exchange for Washington and Idaho.",NULL,NULL,NULL);
        } else {
            take_oregon(1);
            nation_say("Oregon",GREEN,1,"The US and Britain split Oregon Country. Oregon, Washington and Idaho are American now.",NULL,NULL,NULL);
        }
        nation.happened[THINGOREGON]=year;
    }
    /* A single treaty conference, not a fresh chance to undo the border every year. */
    if (year==1822&&nation.owner[REGMI]==OWNERBRITAIN&&roll_pct(35)) {
        change_owner(REGMI,OWNERUS);
        nation_say("Michigan",GREEN,1,"Britain gave Michigan back in a new treaty.",NULL,NULL,NULL);
    }
    if (nation.happened[THINGGULFPACT]&&count_owned(OWNERSOUTH)>0&&war_going(CCIVIL)<0) {
        int since=year-nation.happened[THINGGULFPACT];
        if (since==9&&nation.cuba==CUBASPAIN&&war_going(CSPAIN)<0&&roll_pct(60)) {
            nation.cuba=CUBACSA;
            nation_say("Havana Treaty",GOLD,1,"British lenders financed a Confederate purchase of Cuba from Spain. British ships now have guaranteed access to Havana.",NULL,NULL,NULL);
        }
        if (since==12&&nation.owner[REGTX]==OWNERSOUTH&&!nation.happened[THINGNORTHMEXICO]&&roll_pct(65)) {
            nation.happened[THINGTAMAULIPAS]=year;
            nation_say("Gulf frontier",GOLD,1,"With British warships offshore, Mexico ceded Tamaulipas to the Confederacy. Southern customs officers now collect duties at Tampico.",NULL,NULL,NULL);
        }
        if (since==16&&nation.happened[THINGTAMAULIPAS]&&roll_pct(45)) {
            nation.happened[THINGMONTERREY]=year;
            nation_say("Monterrey Treaty",GOLD,1,"Mexico surrendered Nuevo Leon and Coahuila after a second border crisis. Britain secured rail concessions through the new Confederate territory.",NULL,NULL,NULL);
        }
    }
    if (year==1894&&count_owned(OWNERSOUTH)>0&&war_going(CCIVIL)<0&&nation.cuba==CUBASPAIN&&roll_pct(29)) {
        nation.cuba=CUBACSA;
        nation_say("Cuba",GOLD,1,"Confederate sugar merchants financed a treaty with Spain. Cuba is now a Confederate territory.",NULL,NULL,NULL);
    }
    if (year>=1902&&nation.cuba==CUBASPAIN&&war_going(CSPAIN)<0&&roll_pct(20)) {
        nation.cuba=CUBAFREE;
        nation_say("Cuba",GOLD,1,"Spain withdrew its garrison from Havana. Cuba is independent.",NULL,NULL,NULL);
    }
    /* if Mexico kept the Southwest, California might break away, and Mexico might sell */
    if (nation.owner[REGCA]==OWNERMEXICO&&year>=1848&&roll_pct(10)) {
        nation.owner[REGCA]=OWNERCALIFORNIA;nation.happened[THINGCALIFORNIA]=year;
        nation_say("California",GOLD,1,"California broke away from Mexico and is its own country now.",NULL,NULL,NULL);
    } else if (nation.owner[REGCA]==OWNERCALIFORNIA&&roll_pct(20)) {
        change_owner(REGCA,OWNERUS);nation.status[REGCA]=STATUSTERRITORY;
        nation_say("California",GOLD,1,"California joined the US.",NULL,NULL,NULL);
    }
    if (nation.owner[REGNM]==OWNERMEXICO&&nation.owner[REGTX]==OWNERUS&&year>=1855&&war_going(CMEXICO2)<0&&roll_pct(6)) {
        if (nation.owner[REGCA]==OWNERMEXICO) { change_owner(REGCA,OWNERUS); }
        change_owner(REGNV,OWNERUS);change_owner(REGUT,OWNERUS);change_owner(REGAZ,OWNERUS);change_owner(REGNM,OWNERUS);
        nation.gila_mexico=0;
        nation_say("Mexico",GREEN,1,"Mexico sold the Southwest to the US.",NULL,NULL,NULL);
    }
    /* countries that broke away coming back */
    if (count_owned(OWNERNORTH)>0&&war_going(CNORTHWAR)<0&&war_going(CBRITAIN)<0&&nation.split!=SPLITNORTH&&roll_pct(30)) {
        new_england_back();
        nation_say("New England",BLUE,1,"New England came back to the Union.",NULL,NULL,NULL);
    }
    if (nation.happened[THINGPACIFIC]&&!nation.happened[THINGPACIFICVOTE]&&war_going(CCIVIL)<0) {
        nation.happened[THINGPACIFICVOTE]=year;
        if (roll_pct(50)) {
            for (n=0;n<REGIONS;n++) { if (nation.owner[n]==OWNERPACIFIC) { nation.owner[n]=OWNERUS; } }
            nation_say("Pacific vote",GOLD,1,"The Pacific Republic voted to rejoin the Union in return for federal help building a transcontinental railroad.",NULL,NULL,NULL);
        } else {
            nation_say("Pacific vote",GOLD,1,"Voters on the Pacific coast chose independence. The Union recognized the Pacific Republic.",NULL,NULL,NULL);
        }
    }
}

/* a free or slave state coming in. Coming in uneven makes the side that's behind angry */
/* Congress cuts California in two at 36 30', the old Missouri Compromise line, so the south half can vote on slavery.
The South wanted it */
void california_split() {
    int odds;
    if (nation.part_of[REGSO]!=REGCA) { return; }
    switch (nation.lean) {
        case LEANSOUTH: { odds=25;break; }
        case LEANMIDDLE: { odds=9;break; }
        default: { odds=3;break; }
    }
    if (rand_range(1,100)>odds) { return; }
    nation.part_of[REGSO]=NOREGION;
    nation.owner[REGSO]=nation.owner[REGCA];nation.status[REGSO]=STATUSTERRITORY;
    nation.slave[REGSO]=(nation.lean==LEANSOUTH&&!nation.happened[THINGFREEDOM]);
    nation.tension+=4;
    nation_say("South California",ORANGE,0,"Congress cut California in two at the old Missouri Compromise line. South California is a territory of its own, and it can vote on slavery.",NULL,NULL,NULL);
}

/* Utah comes out a perfect rectangle if it keeps its northeast corner. Congress mostly gave it to Wyoming, and gives it
for sure if the Mormons gave it trouble. It's decided when Wyoming is organized or one of them is a state */
void utah_corner() {
    int odds=is_state(REGUT)?75:35;
    if (nation.notch_to!=NOREGION) { return; }
    if (nation.tried[CUTAH]||nation.happened[THINGDESERET]) { odds=5; }
    nation.notch_to=(nation.owner[REGUT]==OWNERUS&&rand_range(1,100)<=odds)?REGUT:REGWY;
}

void admit(int region,int year) {
    int free_before=count_states(0),slave_before=count_states(1),gap_before,gap_after;
    int slave=region_table[region].slave;
    if (slave==SLAVEEITHER) {
        /* under the Missouri Compromise line the Plains are free. Otherwise the settlers vote, and mostly vote free */
        if (nation.happened[THINGLINE]&&!nation.happened[THINGKANSAS]&&region_table[region].section==SECPLAINS&&region!=REGOK) { slave=SLAVEFREE; }
        else { slave=roll_pct(25)?SLAVEYES:SLAVEFREE; }
        if (region==home_region()) { slave=SLAVEFREE; } /* your neighbors vote free */
        if (region==REGKS) {
            nation_say("Kansas",ORANGE,0,(slave==SLAVEYES)?"Kansas voted to come in with slavery.":"Kansas voted to come in free.",NULL,NULL,NULL);
        }
    }
    if (nation.happened[THINGFREEDOM]) { slave=SLAVEFREE; }
    if (region==REGCA) { california_split(); }
    if (region==REGUT||region==REGWY) { utah_corner(); }
    nation.status[region]=STATUSSTATE;
    nation.slave[region]=(slave==SLAVEYES);
    nation.joined[region]=year;
    gap_before=abs_val(free_before-slave_before);
    gap_after=abs_val(count_states(0)-count_states(1));
    if (gap_after>gap_before&&gap_after>=2&&!nation.happened[THINGFREEDOM]) { nation.tension+=6; }
    /* if nobody fought over Toledo, nobody had to make it up to Michigan with the Upper Peninsula. Coming in early, there's
    no Wisconsin yet to want it */
    if (region==REGMI&&!nation.happened[THINGTOLEDO]) { nation.up_to=roll_pct((year<1830)?85:45)?REGMI:REGWI; }
    if (region==home_region()) {
        nation_say(region_name(region),YELLOW,1,region_name(region)," is a state now! Your farm gets to vote for Congress.",NULL,NULL);
    } else {
        nation_say(region_name(region),BLUE,0,region_name(region),nation.slave[region]?" joined the Union as a slave state.":" joined the Union as a free state.",NULL,NULL);
    }
}

/* Missouri wants in as a slave state */
void missouri(int year) {
    nation.happened[THINGMISSOURI]=year;
    if (roll_pct(75)) {
        nation.happened[THINGLINE]=year;
        nation.part_of[REGME]=NOREGION;nation.joined[REGME]=year;
        nation.tension+=2;
        nation_say("Missouri Compromise",GREEN,1,"Missouri came in as a slave state, and Maine split off from Massachusetts as a free state to keep things even. Slavery stays out of the Plains.",NULL,NULL,NULL);
    } else {
        nation.tension+=15;
        nation_say("Missouri",RED,1,"Missouri came in as a slave state with nothing to even it out. The North is furious.",NULL,NULL,NULL);
    }
}

/* Dakota coming in as one state or two. Whoever runs Congress wants two, for two more Senators of its own, and the
North expects to win them. Returns 1 if it came in whole */
int dakota_whole(int region,int year) {
    int other=(region==REGND)?REGSD:REGND,odds,keep;
    if (is_state(other)||nation.owner[other]!=OWNERUS||nation.status[other]!=STATUSTERRITORY) { return 0; }
    switch (nation.lean) {
        case LEANNORTH: case LEANFREESOIL: { odds=15;break; }
        case LEANMIDDLE: { odds=45;break; }
        default: { odds=70;break; }
    }
    if (rand_range(1,100)>odds) { return 0; }
    keep=(other==home_region())?other:region; /* it's named for the half with your farm in it, if it has one */
    nation.part_of[(keep==region)?other:region]=keep;
    nation.status[(keep==region)?other:region]=STATUSSTATE;
    admit(keep,year);
    return 1;
}

/* territories getting organized and states joining */
void nation_states(int year) {
    int n;
    for (n=0;n<REGIONS;n++) {
        if (nation.owner[n]!=OWNERUS||nation.part_of[n]!=NOREGION) { continue; }
        if (nation.fighting[n]) { continue; }
        /* Ohio comes in in 1803 like it really did */
        if (n==REGOH) {
            if (nation.status[n]!=STATUSSTATE&&year>=1803) { admit(n,year); }
            continue;
        }
        if (nation.status[n]==STATUSNATIVE&&region_table[n].organize>0&&year>=when(region_table[n].organize,n)
            &&roll_pct(35)) {
            nation.status[n]=STATUSTERRITORY;
            nation.slave[n]=(region_table[n].slave==SLAVEYES&&!nation.happened[THINGFREEDOM]);
            if (n==REGWY) { utah_corner(); }
            nation_say(region_table[n].name,CYAN,0,region_table[n].name," is a territory now.",NULL,NULL);
        } else if (nation.status[n]==STATUSTERRITORY&&year>=when(region_table[n].statehood,n)
            &&roll_pct(40)) {
            if (n==REGMO&&!nation.happened[THINGMISSOURI]) { missouri(year); }
            if ((n==REGND||n==REGSD)&&dakota_whole(n,year)) { continue; }
            admit(n,year);
        }
    }
    /* Maine splits off on its own if the Missouri Compromise didn't do it */
    if (nation.part_of[REGME]==REGMA&&year>=1830&&roll_pct(10)) {
        nation.part_of[REGME]=NOREGION;nation.joined[REGME]=year;
        nation_say("Maine",BLUE,0,"Maine split off from Massachusetts and became a state.",NULL,NULL,NULL);
    }
}

/* in the Compromise of 1850 Texas can give up some of what it claims to New Mexico, for the US paying off its debts. The
North pushes for it, since less of Texas means less slave land */
void texas_smaller() {
    int odds;
    if (nation.texas_cut||nation.owner[REGTX]!=OWNERUS||nation.owner[REGNM]!=OWNERUS) { return; }
    switch (nation.lean) {
        case LEANNORTH: case LEANFREESOIL: { odds=40;break; }
        case LEANMIDDLE: { odds=18;break; }
        default: { odds=4;break; }
    }
    if (rand_range(1,100)>odds) { return; }
    nation.texas_cut=1+(rand_range(1,100)<=35?2:0);
    nation.debt+=5;nation.tension+=3;
    nation_say("Texas",ORANGE,0,(nation.texas_cut==3)?"Texas gave New Mexico everything west of the Pecos River and the Panhandle too, and the US paid off Texas's old debts for it.":"Texas gave New Mexico everything west of the Pecos River, and the US paid off Texas's old debts for it.",NULL,NULL,NULL);
}

/* the tariff, every few years when Congress fights about it */
#define TARIFFS 15
const int tariff_years[TARIFFS]={ 1816,1824,1828,1833,1842,1846,1857,1861,1872,1890,1894,1897,1909,1913,1921 };

void nation_tariff(int year) {
    int n,target,old=nation.tariff;
    char num_buf[12];
    for (n=0;n<TARIFFS;n++) {
        if (tariff_years[n]!=year||!roll_pct(75)) { continue; }
        /* the North wants it high to protect its workshops, the South low so what it buys is cheap */
        target=10+count_states(0)*30/bigger(count_states(0)+count_states(1),1)+((nation.split==SPLITWAR||nation.split==SPLITPEACE)?10:0)+wars_going()*5;
        /* with an income tax the country doesn't need the tariff money as much */
        if (nation.happened[THINGINCOME]) { target-=10; }
        nation.tariff=keep_between((old+target)/2+rand_range(-6,6),5,50);
        int_to_str(nation.tariff,num_buf);
        if (nation.tariff>old) {
            nation_say("Tariff",ORANGE,0,"Congress raised the tariff to ",num_buf,"%. The workshops in town can charge more.",NULL);
            if (nation.tariff>=40) { nation.tension+=3; }
        } else if (nation.tariff<old) {
            nation_say("Tariff",ORANGE,0,"Congress lowered the tariff to ",num_buf,"%. Things from back east are cheaper.",NULL);
        }
    }
}

/* a President every 4 years */
void nation_election(int year) {
    int north=count_states(0),south=count_states(1),odds,roll,run=nation.happened[THINGSOUTHRUN];
    if (year%4!=0||year==1800) { return; }
    nation.happened[THINGSOUTHRUN]=0;
    if (year>=1848&&!nation.happened[THINGFREEDOM]&&(nation.split==SPLITNONE||nation.split==SPLITDEAL)) {
        odds=keep_between((north-south)*5+(year>=1856?20:5),5,80);
        if (roll_pct(odds)) {
            nation.lean=LEANFREESOIL;
            nation.tension+=12;
            nation_say("Election",YELLOW,0,"The new President wants to keep slavery out of the West. The South is furious.",NULL,NULL,NULL);
            if (nation.tension>=80&&!nation.happened[THINGSECESSION]&&roll_pct(80)) { nation.happened[THINGCRISIS]=year; }
            return;
        }
    }
    roll=rand_range(0,2);
    if (roll==0&&south>0&&!nation.happened[THINGFREEDOM]) {
        nation.lean=LEANSOUTH;nation.tension+=2;
        nation_say("Election",YELLOW,0,"The new President promised the South its slavery is safe. The North is grumbling.",NULL,NULL,NULL);
        nation.happened[THINGSOUTHRUN]=run+1;
        slave_power(year);
    } else if (roll==2) {
        nation.lean=LEANNORTH;
        nation_say("Election",YELLOW,0,"The new President wants higher tariffs and roads and canals for the North.",NULL,NULL,NULL);
    } else {
        nation.lean=LEANMIDDLE;nation.tension-=3;
        nation_say("Election",YELLOW,0,"The new President wants everybody to calm down and get back to work.",NULL,NULL,NULL);
    }
}

/* everything that makes the North and the South angrier at each other, or calms them down */
void nation_tension(int year,int cotton_pct) {
    int n,waiting=0;
    if (nation.happened[THINGFREEDOM]||nation.split==SPLITWAR||nation.split==SPLITPEACE) {
        nation.tension=bigger(nation.tension-2,10);
        return;
    }
    if (year>=1830&&roll_pct(60)) { nation.tension+=1; } /* the abolition movement growing */
    if (cotton_pct>=120) { nation.tension+=1; }
    if (nation.happened[THINGCOMP1850]&&roll_pct(50)) { nation.tension+=1; } /* the Fugitive Slave Act */
    /* territories in the West waiting to vote on slavery */
    for (n=0;n<REGIONS;n++) {
        if (nation.owner[n]==OWNERUS&&nation.status[n]==STATUSTERRITORY&&region_table[n].slave==SLAVEEITHER) { waiting++; }
    }
    if (year>=1850&&waiting>0) { nation.tension+=1; }
    /* Bleeding Kansas */
    if (nation.happened[THINGKANSAS]&&(nation.status[REGKS]==STATUSTERRITORY||nation.status[REGNE]==STATUSTERRITORY)) {
        nation.tension+=3;
        if (nation.status[REGKS]==STATUSTERRITORY&&nation.happened[THINGKANSAS]&&roll_pct(50)) {
            nation_say("Bleeding Kansas",RED,0,"Settlers from the North and the South are shooting each other in Kansas over slavery.",NULL,NULL,NULL);
        }
    }
    /* compromises */
    if (!nation.happened[THINGCOMP1850]&&nation.happened[THINGCESSION]&&nation.tension>=60&&year<=1853&&roll_pct(70)) {
        nation.happened[THINGCOMP1850]=year;
        nation.tension-=15;
        if (nation.owner[REGCA]==OWNERUS&&nation.status[REGCA]!=STATUSSTATE) { nation.status[REGCA]=STATUSTERRITORY;admit(REGCA,year); }
        nation_say("Compromise of 1850",GREEN,1,"California came in free, and a new law makes the North send back people who escaped slavery. Nobody's happy.",NULL,NULL,NULL);
        texas_smaller();
    }
    if (nation.happened[THINGLINE]&&!nation.happened[THINGKANSAS]&&year>=1852&&roll_pct(30)) {
        nation.happened[THINGKANSAS]=year;
        nation.tension+=8;
        if (nation.owner[REGKS]==OWNERUS&&nation.status[REGKS]==STATUSNATIVE) { nation.status[REGKS]=STATUSTERRITORY; }
        if (nation.owner[REGNE]==OWNERUS&&nation.status[REGNE]==STATUSNATIVE) { nation.status[REGNE]=STATUSTERRITORY; }
        nation_say("Kansas-Nebraska Act",RED,1,"Congress let Kansas and Nebraska vote on slavery. Settlers from both sides are pouring in to fight over it.",NULL,NULL,NULL);
    }
    if (!nation.happened[THINGRAID]&&year>=1855&&nation.tension>=60&&roll_pct(15)) {
        nation.happened[THINGRAID]=year;
        nation.tension+=5;
        nation_say("Raid",RED,1,"An abolitionist raided an armory in Virginia to start an uprising against slavery. He was hanged, and the South is scared and angry.",NULL,NULL,NULL);
    }
    /* when it gets really bad, Congress might patch it up again */
    if (nation.tension>=85&&year>=1850&&!nation.happened[THINGSECESSION]&&roll_pct(12)) {
        nation.tension-=20;
        nation_say("Compromise",GREEN,1,"Congress worked out another compromise over slavery in the West. Everybody calmed down a little.",NULL,NULL,NULL);
    }
    /* Nullification: South Carolina against a high tariff */
    if (!nation.happened[THINGNULLIFY]&&nation.tariff>=40&&nation.tension>=30&&year>=1828&&year<=1836&&roll_pct(30)) {
        nation.happened[THINGNULLIFY]=year;
        nation.tension+=5;
        n=rand_range(1,100);
        if (n<=80) {
            nation.tariff=bigger(nation.tariff-12,15);
            nation_say("Nullification",ORANGE,1,"South Carolina said it doesn't have to follow the tariff law. Congress lowered the tariff, and South Carolina backed down.",NULL,NULL,NULL);
        } else if (n<=95) {
            nation_say("Nullification",ORANGE,1,"South Carolina said it doesn't have to follow the tariff law. The President threatened to march in, and it backed down.",NULL,NULL,NULL);
        } else {
            nation.owner[REGSC]=OWNERSOUTH;
            conflict_start(CNULLIFY,year);
        }
    }
    nation.tension=keep_between(nation.tension,0,100);
    if (nation.tension>=70&&nation.happened[THINGTOLD]<70) {
        nation.happened[THINGTOLD]=70;
        nation_say("Tension",RED,0,"People are talking about the South leaving the Union.",NULL,NULL,NULL);
    } else if (nation.tension>=50&&nation.happened[THINGTOLD]<50) {
        nation.happened[THINGTOLD]=50;
        nation_say("Tension",ORANGE,0,"The North and the South are getting angrier at each other over slavery.",NULL,NULL,NULL);
    }
}

/* slavery: the import ban, and how it ends */
void nation_slavery(int year) {
    if (!nation.happened[THINGIMPORTS]&&year==1808) {
        if (roll_pct(85)) {
            nation.happened[THINGIMPORTS]=year;
            nation_say("Slave Trade",GRAY,1,"Congress banned bringing enslaved people into the country from abroad. Slavery itself goes on.",NULL,NULL,NULL);
        }
    } else if (!nation.happened[THINGIMPORTS]&&year>1808&&roll_pct(10)) {
        nation.happened[THINGIMPORTS]=year;
        nation_say("Slave Trade",GRAY,1,"Congress finally banned bringing enslaved people into the country from abroad.",NULL,NULL,NULL);
    }
    /* with no war to end it, Congress might buy it out */
    if (!nation.happened[THINGFREEDOM]&&(nation.split==SPLITDEAL||nation.split==SPLITNONE||nation.split==SPLITNORTH)&&year>=1870&&roll_pct(4)) {
        nation.happened[THINGFREEDOM]=year;
        end_slavery(OWNERUS);
        nation_say("Emancipation",GREEN,1,"Congress passed a law ending slavery everywhere in the country, and paid slaveholders for it.",NULL,NULL,NULL);
    }
    /* the Union's own border states, once the South is gone */
    if (!nation.happened[THINGFREEDOM]&&(nation.split==SPLITPEACE||(nation.split==SPLITWAR&&war_going(CCIVIL)<0))&&roll_pct(20)) {
        nation.happened[THINGFREEDOM]=year;
        end_slavery(OWNERUS);
        nation_say("Emancipation",GREEN,1,"The Union ended slavery in the states it has left.",NULL,NULL,NULL);
    }
    if (count_owned(OWNERSOUTH)>0&&war_going(CCIVIL)<0&&!nation.happened[THINGSOUTHFREE]&&year>=1880&&roll_pct(3)) {
        nation.happened[THINGSOUTHFREE]=year;
        end_slavery(OWNERSOUTH);
        nation_say("Emancipation",GREEN,1,"The Confederate States finally ended slavery.",NULL,NULL,NULL);
    }
}

/* the Removal Act, and the Trail of Tears */
void nation_removal(int year) {
    if (!nation.happened[THINGREMOVAL]&&year>=1828&&year<=1840&&roll_pct(30)) {
        nation.happened[THINGREMOVAL]=year;
        if (nation.owner[REGAL]==OWNERUS&&nation.status[REGAL]==STATUSNATIVE) { nation.status[REGAL]=STATUSTERRITORY; }
        nation.slip[REGFL]-=2;nation.slip[REGMS]-=2;nation.slip[REGAL]-=2;
        nation.tension+=2;
        nation_say("Indian Removal Act",GRAY,1,"Congress passed the Indian Removal Act. The Cherokee, Creek, Choctaw, Chickasaw and Seminole are being forced out of the South to Indian Territory.",NULL,NULL,NULL);
    }
    if (nation.happened[THINGREMOVAL]&&!nation.happened[THINGTEARS]&&year>=nation.happened[THINGREMOVAL]+5&&roll_pct(40)) {
        nation.happened[THINGTEARS]=year;
        nation_say("Trail of Tears",GRAY,1,"The Army marched the Cherokee out of Georgia at gunpoint. Thousands of them died on the way west.",NULL,NULL,NULL);
    }
}

/* little fights between states over where the line is. Nobody gets hurt, mostly */
void nation_borders(struct effect** effects,int year) {
    int a,b,tries;
    if (!nation.happened[THINGTOLEDO]&&year>=1833&&year<=1837&&nation.owner[REGMI]==OWNERUS&&nation.status[REGMI]==STATUSTERRITORY&&roll_pct(40)) {
        nation.happened[THINGTOLEDO]=year;
        a=roll_pct(80); /* 1 if Ohio gets it */
        /* Michigan losing Toledo got the Upper Peninsula to make up for it. Keeping Toledo, the Upper Peninsula mostly goes to
        Wisconsin */
        nation.up_to=(a||roll_pct(25))?REGMI:REGWI;
        b=(home_region()==REGOH)?a:((home_region()==REGMI)?!a:-1); /* 1 if your state got it, -1 if it's not yours */
        nation_say("Toledo War",YELLOW,1,"Ohio and Michigan sent their militias to fight over Toledo. The only one hurt was a sheriff poked with a penknife.",
            a?" Ohio got it.":" Michigan got it.",(b==1)?" Land around here is worth more.":((b==0)?" Land around here is worth a little less.":NULL),
            a?" Congress gave Michigan the Upper Peninsula to make up for it.":NULL);
        if (effects!=NULL&&b>=0) { *effects=add_effect(*effects,EFFECTLANDPRICE,5,b?town_dollars(5):-town_dollars(3),ALLTARGETS,"Toledo War"); }
    }
    if (!nation.happened[THINGHONEY]&&year>=1837&&year<=1842&&is_state(REGMO)&&nation.owner[REGIA]==OWNERUS&&roll_pct(30)) {
        nation.happened[THINGHONEY]=year;
        nation_say("Honey War",YELLOW,0,"Missouri and Iowa almost went to war over a strip of land with beehives on it.",NULL,NULL,NULL);
    }
    if (!nation.happened[THINGAROOSTOOK]&&year>=1837&&year<=1842&&is_state(REGME)&&!nation.tried[CMAINE]&&nation.canada==CANADABRITISH&&roll_pct(30)) {
        nation.happened[THINGAROOSTOOK]=year;
        nation_say("Aroostook War",YELLOW,0,"Lumberjacks from Maine and New Brunswick are brawling over the border. Nobody died.",NULL,NULL,NULL);
        nation.britain+=10;
    }
    if (!nation.happened[THINGPIG]&&year>=1856&&year<=1862&&nation.owner[REGWA]==OWNERUS&&nation.canada==CANADABRITISH&&roll_pct(25)) {
        nation.happened[THINGPIG]=year;
        nation_say("Pig War",YELLOW,0,"An American shot a British pig near Washington. Both sides sent soldiers. Only the pig died.",NULL,NULL,NULL);
    }
    /* two states next to each other argue over a creek */
    if (rand_range(1,100)<=3) {
        for (tries=0;tries<20;tries++) {
            a=rand_range(0,REGIONS-1);b=rand_range(0,REGIONS-1);
            if (a==b||!is_state(a)||!is_state(b)) { continue; }
            if (abs_val(region_table[a].col-region_table[b].col)>1||abs_val(region_table[a].row-region_table[b].row)>1) { continue; }
            nation_say("Border Fight",YELLOW,0,"Posses from ",region_table[a].name," and ",region_table[b].name);
            if (tell_count>0) { text_add(tells[tell_count-1].text,tr(" argued over a creek. A surveyor settled it.")); }
            break;
        }
    }
}

/* how angry Britain and Mexico are, and the embargo */
/* the big war in Europe. Their farmers go off to fight, so they buy American food. The US might get pulled in */
void nation_europe(int year) {
    int start=nation.happened[THINGEUROPE];
    if (!start&&year>=1908&&year<=1918&&roll_pct(10)) {
        nation.happened[THINGEUROPE]=year;
        nation_say("War in Europe",RED,1,"A huge war broke out in Europe. Their farmers went off to fight, so they're buying American food. Crops sell for more back east.",NULL,NULL,NULL);
        return;
    }
    if (!europe_at_war()||war_going(CWORLDWAR)>=0) { return; }
    /* without the US, they wear each other out sooner or later */
    if (year-start>=7||(year-start>=3&&roll_pct(30))) {
        nation.happened[THINGPEACE]=year;
        nation.war_slow=2;
        nation_say("Peace in Europe",GREEN,1,"The war in Europe is over without the US. Europe will grow its own food again, so crops are going to sell for less back east.",NULL,NULL,NULL);
        return;
    }
    /* the US joins, unless it's busy fighting Britain in Canada */
    if (!nation.tried[CWORLDWAR]&&!nation.tried[CCANADA]&&year-start>=1&&roll_pct(25)) { conflict_start(CWORLDWAR,year); }
}

void nation_abroad(int year) {
    if (year>=1803&&year<=1812&&war_going(CBRITAIN)<0&&!nation.tried[CBRITAIN]) { nation.britain+=rand_range(2,9); }
    if (year>1815&&war_going(CBRITAIN)<0) { nation.britain-=3; }
    nation.britain=keep_between(nation.britain,10,100);
    if (nation.britain>=60&&nation.happened[THINGHOSTILE]<year-6&&war_going(CBRITAIN)<0) {
        nation.happened[THINGHOSTILE]=year;
        nation_say("Britain",ORANGE,0,"Britain's navy keeps grabbing American sailors. People are talking about war.",NULL,NULL,NULL);
    }
    if (!nation.happened[THINGEMBARGO]&&year>=1806&&year<=1810&&nation.britain>=50&&roll_pct(30)) {
        nation.happened[THINGEMBARGO]=year;
        nation.embargo=rand_range(1,2);
        nation_say("Embargo",ORANGE,1,"Congress stopped all trade with Europe to stay out of its wars. Crops sell for less back east.",NULL,NULL,NULL);
    }
    if (nation.owner[REGTX]==OWNERUS&&nation.owner[REGCA]==OWNERMEXICO) { nation.mexico=bigger(nation.mexico,70); }
    else { nation.mexico=bigger(nation.mexico-5,20); }
    nation_europe(year);
}

/* starting, fighting and ending wars */
void nation_wars(int year) {
    int n,kind,outcome,count=nation.conflict_count,odds;
    const struct conflict_info *info;
    for (n=0;n<REGIONS;n++) { nation.fighting[n]=0; }
    /* the ones already going */
    for (n=0;n<count;n++) {
        if (nation.conflict_end[n]!=0) { continue; }
        outcome=(nation.conflict_kind[n]==CCIVIL)?civil_war_turn(n,year):conflict_turn(n,year);
        if (outcome!=OUTGOING) { conflict_finish(n,year,outcome); }
    }
    /* New England, fed up with a long war with Britain */
    n=war_going(CBRITAIN);
    if (n>=0&&year-nation.conflict_start[n]>=2&&!nation.happened[THINGNEWENGLAND]&&roll_pct(6)) {
        nation.happened[THINGNEWENGLAND]=year;
        free_states_leave(0);
        nation_say("New England",BLUE,1,"New England is fed up with the war and left the Union.",NULL,NULL,NULL);
    }
    /* the far West, while the East is busy */
    n=war_going(CCIVIL);
    if (n>=0&&!nation.happened[THINGPACIFIC]&&(is_state(REGCA)||is_state(REGOR))&&roll_pct(7)) {
        nation.happened[THINGPACIFIC]=year;
        if (is_state(REGCA)) { nation.owner[REGCA]=OWNERPACIFIC; }
        if (is_state(REGOR)) { nation.owner[REGOR]=OWNERPACIFIC; }
        nation_say("Pacific Republic",GOLD,1,"While the eastern armies are fighting, delegates on the West Coast declared a Pacific Republic.",NULL,NULL,NULL);
    }
    /* new ones */
    for (kind=0;kind<CONFLICTKINDS;kind++) {
        info=&conflict_table[kind];
        if (!conflict_possible(kind,year)) { continue; }
        odds=info->odds;
        if (kind==CBRITAIN) { odds=year==1812?65:year<1812?6:15; }
        if (kind==CSEMINOLE2&&nation.happened[THINGREMOVAL]) { odds+=20; }
        if (roll_pct(odds)) { conflict_start(kind,year); }
    }
    /* the South leaving */
    if (!nation.happened[THINGSECESSION]&&count_states(1)>0&&!nation.happened[THINGFREEDOM]) {
        if (year>=1845&&((nation.tension>=95&&rand_range(1,100)<=15)||(nation.happened[THINGCRISIS]&&nation.happened[THINGCRISIS]<year))) {
            secession(year);
        }
    }
    /* where the fighting is this year */
    for (n=0;n<nation.conflict_count;n++) {
        if (nation.conflict_end[n]!=0) { continue; }
        info=&conflict_table[nation.conflict_kind[n]];
        if (info->region_1!=NOREGION) { nation.fighting[info->region_1]=1; }
        if (info->region_2!=NOREGION) { nation.fighting[info->region_2]=1; }
        if (nation.conflict_kind[n]==CCIVIL) { nation.fighting[REGVA]=1;nation.fighting[REGTN]=1;nation.fighting[REGMD]=1; }
    }
}

/* prices back east, the debt and the tax every farm pays */
void nation_money(int year) {
    int n,push=0,cost=0,need,index=year-1800;
    for (n=0;n<nation.conflict_count;n++) {
        if (nation.conflict_end[n]!=0) { continue; }
        /* after 4 years everybody's used to paper money, and prices go up slower */
        push+=conflict_table[nation.conflict_kind[n]].push/((year-nation.conflict_start[n]>=4)?2:1);
        cost+=conflict_table[nation.conflict_kind[n]].cost;
        if (nation.conflict_kind[n]==CCIVIL) { nation.war_slow=14; } /* paper money, until the country goes back to gold */
    }
    /* Europe buying everything it can in its war pushes prices up here too */
    if (europe_at_war()) { push+=6; }
    if (push>0) {
        nation.war_extra=part_of(1000+nation.war_extra,100+push,100)-1000;
    } else if (nation.war_slow>0) {
        nation.war_extra-=nation.war_extra/10+5;
        nation.war_slow--;
    } else {
        nation.war_extra-=nation.war_extra/4+10;
    }
    nation.war_extra=keep_between(nation.war_extra,0,1600);
    nation.tension=keep_between(nation.tension,0,100);
    /* half of what a war costs gets borrowed. A tenth of the debt gets paid back every year */
    nation.debt+=cost/2;
    need=30+12*count_frontier()+cost-cost/2+nation.debt/10;
    nation.debt-=nation.debt/10;
    nation.tax=need/bigger(states_paying(),1);
    if (nation.happened[THINGINCOME]) { nation.tax/=2; }
    if (nation.embargo>0) { nation.embargo--; }
    if (index>=0&&index<NATIONYEARS) {
        nation.past_tension[index]=nation.tension;
        nation.past_tariff[index]=nation.tariff;
        nation.past_free[index]=count_states(0);
        nation.past_slave[index]=count_states(1);
        nation.past_tax[index]=nation.tax;
        nation.past_war[index]=nation.war_extra;
    }
}

/* what the country does to prices in town, after the country's year. county.c and county.c go by these */
void nation_prices(int year) {
    int good,peace=nation.happened[THINGPEACE];
    war_level=1000+nation.war_extra;
    tariff_pct=nation.tariff/2;
    for (good=0;good<GOODCOUNT;good++) {
        east_extra[good]=0;
        if (!good_table[good].is_crop) { continue; }
        if (nation.embargo>0) { east_extra[good]=-20; }
        /* Europe buys American food in its war, and needs a lot less for a few years after */
        if (europe_at_war()) { east_extra[good]+=25; }
        else if (peace>0&&year>peace&&year<=peace+GLUTYEARS) { east_extra[good]-=20; }
    }
    if (nation.happened[THINGQUEBEC]) { east_extra[GOODWHEAT]-=1; }
    if (american_canada()&&year>=1880) { east_extra[GOODWHEAT]-=2; } /* the Canadian prairies grow wheat for the US */
    dry_pct=nation.happened[THINGDRY]?15:100;
    reserve_on=nation.happened[THINGRESERVE]>0;
    if (war_going(CCIVIL)>=0) { east_extra[GOODCOTTON]+=100;east_extra[GOODTOBACCO]+=60; }
    else if (count_owned(OWNERSOUTH)>0) { east_extra[GOODCOTTON]+=30;east_extra[GOODTOBACCO]+=20; }
    coin=watching?COINDOLLARS:home_coin(year);
    homestead_ok=home_foreign()?year>=1872:nation.happened[THINGHOMESTEAD];homestead_north=home_foreign();
    mint_prices();
    weather_prices();
}

/* how many parts of the Plains are American states or territories, where farms can break the sod */
int plains_settled() {
    int n,count=0;
    for (n=0;n<REGIONS;n++) {
        if (region_table[n].section==SECPLAINS&&nation.owner[n]==OWNERUS&&nation.status[n]!=STATUSNATIVE) { count++; }
    }
    return count;
}

/* new laws in the 1900s */
void nation_reforms(int year) {
    if (!nation.happened[THINGINCOME]&&year>=1905&&roll_pct(12)) {
        nation.happened[THINGINCOME]=year;
        nation_say("Income Tax",ORANGE,1,"Congress passed an income tax. People who make a lot pay most of what the country spends now, so the tax on every farm got cut in half. If you make a lot, you pay some too.",NULL,NULL,NULL);
    }
    if (!nation.happened[THINGRESERVE]&&year>=1908&&roll_pct(15)) {
        nation.happened[THINGRESERVE]=year;
        nation_say("Federal Reserve",GOLD,1,"Congress set up the Federal Reserve, a bank for the banks. When people line up to get their money out, it lends the bank cash, so a panic can't sink it.",NULL,NULL,NULL);
    }
    if (!nation.happened[THINGDRY]&&year>=1910&&roll_pct((war_going(CWORLDWAR)>=0)?25:6)) {
        nation.happened[THINGDRY]=year;
        nation_say("Prohibition",MAGENTA,1,"Prohibition! Making and selling whiskey is against the law now. The moonshiners in town need a lot less Corn, and the ones still at it are hiding in the woods.",NULL,NULL,NULL);
    }
    /* once in a long while, Quebec just goes */
    if (!nation.happened[THINGQUEBEC]&&year>=1900&&roll_pct(1)&&rand_range(1,8)==1) { quebec_free(year); }
    if (!nation.happened[THINGVOTE]&&year>=1910&&roll_pct(10)) {
        nation.happened[THINGVOTE]=year;
        nation_say("Women Vote",CYAN,0,"Women can vote everywhere in the country now. Grandma has opinions about the tariff.",NULL,NULL,NULL);
    }
}

/* the first year: whose land your farm is on */
void home_news() {
    int home=home_region();
    const char* name=home_canada()?my_home()->name:region_table[home].name;
    if (home_ontario()) { nation_say(name,YELLOW,0,"Your farm is in Upper Canada, which is what they call Ontario. It belongs to Britain. Half the neighbors left the US so they could keep the King.",NULL,NULL,NULL); }
    else if (home_canada()) { nation_say(name,YELLOW,0,"Your farm is in ",name,", on what Britain calls Rupert's Land. The fur traders run the store, the tribes live on it, and nobody collects taxes this far out.",NULL); }
    else if (home==REGOH) { nation_say(name,YELLOW,0,"Ohio is still part of the Northwest Territory. It could be a state any year now.",NULL,NULL,NULL); }
    else if (nation.owner[home]!=OWNERUS) {
        nation_say(name,YELLOW,0,"Your farm is in ",name,", out past the Mississippi. France claims it, the tribes live on it, and nobody collects taxes this far out.",NULL);
    } else if (nation.status[home]==STATUSTERRITORY) {
        nation_say(name,YELLOW,0,"Your farm is in ",name,". It's a territory for now, and it could be a state in a few years.",NULL);
    } else {
        nation_say(name,YELLOW,0,"Your farm is in ",name,". It's still the tribes' land at the far edge of the country. It'll be a territory first, then a state.",NULL);
    }
    if (circle) {
        char had[120];
        int n,count=0;
        had[0]='\0';
        for (n=BORNDEAF;n<=BORNFRAIL;n++) { if (born_with(&life.self,n)) { text_add(had,count++?", ":"");text_add(had,born_table[n].name); } }
if (count) { nation_say("The family Bible",ORANGE,0,"What you were born with: ",had,".",NULL); }
    }
}

/* a year of the country, with nothing happening to the farm yet */
/* South California goes wherever California goes while it's still part of it */
void south_california_follows() {
    if (nation.part_of[REGSO]==REGCA) { nation.owner[REGSO]=nation.owner[REGCA];nation.status[REGSO]=nation.status[REGCA]; }
}

/* what's going on up north, for when your farm is there */
void canada_news(int year) {
    const char* name=my_home()->name;
    if (!home_foreign()) { return; }
    switch (year) {
        case 1841: { if (home_ontario()) { nation_say("Canada West",CYAN,0,"Upper Canada is called Canada West now. Nothing moved.",NULL,NULL,NULL); } break; }
        case 1867: { nation_say("Dominion of Canada",GOLD,1,"The provinces joined up into one country called Canada. ",home_ontario()?"Canada West is Ontario now, and your farm gets to vote for Parliament.":"It wants the prairies next, and your farm is on them.",NULL,NULL); break; }
        case 1870: { if (!home_ontario()) { nation_say("Rupert's Land",GOLD,1,"Canada bought the prairies from the fur company. ",same_text(name,"Manitoba")?"Manitoba is a province now, about the size of a stamp.":"Saskatchewan is part of the Northwest Territories now."," There are taxes.",NULL); } break; }
        case 1873: { if (!home_ontario()) { nation_say("Mounted Police",RED,0,"Canada sent police on horses out to the prairies. Their coats are very red.",NULL,NULL,NULL); } break; }
        case 1885: { nation_say("Railroad to the Pacific",GREEN,0,"Canada finished a railroad all the way across. Somebody important hit the last spike and bent it.",NULL,NULL,NULL); break; }
        case 1905: { if (same_text(name,"Saskatchewan")) { nation_say(name,GOLD,1,"Saskatchewan is a province now! Your farm gets to vote for Parliament.",NULL,NULL,NULL); } break; }
        case 1912: { if (same_text(name,"Manitoba")) { nation_say(name,CYAN,0,"Manitoba got a lot bigger and goes all the way up to Hudson Bay. It's mostly bears.",NULL,NULL,NULL); } break; }
        case 1917: { nation_say("Income Tax",ORANGE,1,"Canada has an income tax now to pay for the war in Europe. They say it's only for a little while.",NULL,NULL,NULL); break; }
    }
}

/* ═══ gold, silver and paper ════════════════════════════════════════════ */

/*
What a dollar is made of, and what the country sells to other countries.
- The money law says if a dollar is gold, gold or silver, or only paper. Every few years people vote on it. Gold only is
  how it mostly went, so world_levels in county.c already has that in it, and everything here is what's different from that.
- With silver, the mint pays 16 ounces of silver for one of gold. Once silver is cheaper than that, everybody brings in
  silver and keeps their gold, so there's more money and prices go up.
- With paper there's more of it every year, until people have had enough and vote for something else.
- While a dollar is worth a set amount of gold, a pound always costs about $4.86, and gold goes on a boat when the country
  buys more than it sells. When it isn't, the price of a pound moves instead.
- Other countries put a tax on American crops when the tariff makes them mad.
*/

#define MONEYGOLD 0
#define MONEYSILVER 1
#define MONEYPAPER 2
#define PARTNERS 6
#define PARBRITAIN 0
#define PARFRANCE 1
#define PARGERMANY 2
#define PARCANADA 3
#define PARMEXICO 4
#define PARCUBA 5
#define POUNDPAR 486    /* cents for a pound when a dollar is gold */
#define COINMAX 20

const char* money_laws[3]={ "Gold only","Gold and silver","Paper" };

struct partner_info {
    const char* name;
    int buys[3];        /* the crops it buys the most of */
    int share;          /* percent of what the country sells */
    int plain;          /* the tax it puts on crops when nobody's mad */
    int temper;         /* how much of a high tariff it gives right back, in tenths */
    unsigned int color;
};
/* Begin comma spacing override so lots of rows fit on a line */
const struct partner_info partner_table[PARTNERS]={
    { "Britain", { GOODCOTTON,GOODWHEAT,GOODTOBACCO },48,8,6,RED },
    { "France", { GOODCOTTON,GOODTOBACCO,GOODWHEAT },14,12,11,CYAN },
    { "Germany", { GOODWHEAT,GOODTOBACCO,GOODCORN },13,9,13,GOLD },
    { "Canada", { GOODCORN,GOODCOTTON,GOODPOTATOES },12,7,10,GREEN },
    { "Mexico", { GOODCORN,GOODCOTTON,GOODBEANS },6,14,8,ORANGE },
    { "Cuba", { GOODWHEAT,GOODCORN,GOODBEANS },7,16,7,MAGENTA }
};
/* End comma spacing override */

struct mint {
    int law,since;
    int extra;              /* prices next to how they'd be with gold only, out of 1000 */
    int gold;               /* how much gold the country has next to what it needs, 1000 is enough */
    int silver;             /* tenths of an ounce of silver for an ounce of gold. The mint says 16 */
    int backing;            /* percent of the paper money there's a coin for */
    int pound;              /* cents for a pound */
    int sold,bought;        /* what the country sold and bought abroad, 1000 is a normal year */
    int corn_law;           /* the year Britain quit taxing wheat, or 0 */
    int scare;              /* 1 when the Treasury almost ran out this year */
    int duty[PARTNERS],mad[PARTNERS]; /* the tax on American crops in percent, and the year they last got mad */
    int past_extra[NATIONYEARS],past_pound[NATIONYEARS],past_silver[NATIONYEARS],past_law[NATIONYEARS];
    int past_sold[NATIONYEARS],past_bought[NATIONYEARS],past_duty[NATIONYEARS],past_gold[NATIONYEARS];
};
struct mint mint;

void mint_start(void) {
    int n;
    mem_set(&mint,0,sizeof(mint));
    mint.law=MONEYSILVER;mint.since=1792;mint.gold=1000;mint.silver=155;mint.backing=70;mint.pound=POUNDPAR;mint.sold=mint.bought=1000;
    for (n=0;n<PARTNERS;n++) { mint.duty[n]=partner_table[n].plain; }
    mint.duty[PARBRITAIN]=28;mint_extra=0;
}

/* 1 when nobody will give you gold for a dollar, so the price of a pound moves */
int paper_now(void) { return mint.law==MONEYPAPER||nation.war_extra>=150||mint.backing<25; }
/* percent more than $10 a $10 gold coin goes for */
int gold_premium(void) { return paper_now()?bigger((nation.war_extra+mint.extra)/10,0):0; }
int coin_price(void) { return bigger(10*(100+gold_premium())/100,1); }

/* in millions of dollars, what a normal year of trade was worth */
int trade_millions(int year) {
    const int years[9]={ 1800,1820,1840,1860,1880,1900,1913,1919,1922 },worth[9]={ 70,70,125,330,830,1400,2450,5200,4100 };
    int n;
    for (n=1;n<9;n++) { if (year<=years[n]) { return worth[n-1]+(worth[n]-worth[n-1])*(year-years[n-1])/(years[n]-years[n-1]); } }
    return worth[8];
}

/* what the countries that buy a crop take for letting it in, in percent */
int crop_duty(int good) {
    int n,i,sum=0,weight=0,part;
    for (n=0;n<PARTNERS;n++) {
        for (i=0;i<3;i++) { if (partner_table[n].buys[i]==good) { part=partner_table[n].share*(3-i);sum+=mint.duty[n]*part;weight+=part; } }
    }
    return weight?sum/weight:12;
}
int partner_duty(int place) { return place==1?mint.duty[PARCUBA]:place==2?mint.duty[PARCANADA]:place==3?mint.duty[PARMEXICO]:(mint.duty[PARBRITAIN]*2+mint.duty[PARFRANCE]+mint.duty[PARGERMANY])/4; }
int duty_total(void) { int n,sum=0;for (n=0;n<PARTNERS;n++) { sum+=mint.duty[n]*partner_table[n].share; } return sum/100; }

/* how many people want each kind of money. Rising prices make people want gold, and falling ones make them want anything else */
void money_sides(int rate,int* side) {
    int early=history_year<1861?6:0; /* the last paper money is still in everybody's trunk, and it's worth nothing */
    side[0]=keep_between(38+early+rate*2+(mint.law==MONEYPAPER?8:0),6,84);
    side[1]=keep_between(30+early+(mint.silver>=180?6:0)-(rate>0?rate:0),6,94-side[0]);
    side[2]=100-side[0]-side[1];
}

int money_vote_due(int year,int rate) {
    if (year%4||year<1804||year-mint.since<6) { return 0; }
    return rand_range(1,100)<=18+abs_val(rate)*3+(year>=1872&&year<=1900?30:0)+(mint.law==MONEYPAPER?20:0);
}

/* push is how much you helped side along. Returns the law that won */
int money_vote_count(int year,int rate,int side,int push) {
    int share[3],odds[3],n,roll;
    const char* told[3]={
        "Gold won. Only gold is money now. There's less of it around, so prices go down and what you owe gets harder to pay.",
        "Silver won. The mint makes a US dollar out of silver for anybody who brings it 16 ounces for one of gold. More money, and prices go up some.",
        "Paper won. The government is printing US dollars with nothing behind them. Prices go up every year, and so does what you get for crops."
    };
    money_sides(rate,share);
    if (side>=0) { share[side]+=push; }
    for (n=0,roll=0;n<3;n++) { odds[n]=share[n]*share[n];roll+=odds[n]; }
    roll=rand_range(1,roll);
    for (n=0;n<2&&roll>odds[n];n++) { roll-=odds[n]; }
    if (n==mint.law) { nation_say("The money vote",GOLD,0,"The money vote changed nothing. A US dollar is still ",mint.law==MONEYGOLD?"gold":mint.law==MONEYSILVER?"gold or silver":"paper",".",NULL);return n; }
    mint.law=n;mint.since=year;
    nation_say("The money vote",GOLD,1,told[n],NULL,NULL,NULL);
    return n;
}

void partners_year(int year) {
    int n,target,high=bigger(nation.tariff-20,0);
    char num[12];
    if (!mint.corn_law&&year>=1838&&rand_range(1,100)<=(year>=1846?35:9)) {
        mint.corn_law=year;
        nation_say("Cheap bread in London",GREEN,0,"Britain quit taxing wheat. Every loaf in London wants American flour now.",NULL,NULL,NULL);
    }
    for (n=0;n<PARTNERS;n++) {
        target=partner_table[n].plain+high*partner_table[n].temper/10+(n==PARBRITAIN&&!mint.corn_law?20:0)+(n==PARBRITAIN&&mint.corn_law?-4:0);
        if (n==PARCANADA&&american_canada()) { target=0; }
        if (n==PARCUBA&&nation.cuba==2) { target=0; }
        if (nation.tariff>nation.past_tariff[keep_between(year-1801,0,NATIONYEARS-1)]+3&&high>4&&target>mint.duty[n]+7&&year-mint.mad[n]>8&&rand_range(1,100)<=30) {
            mint.duty[n]=target+rand_range(3,9);mint.mad[n]=year;
            int_to_str(mint.duty[n],num);
            nation_say("Mad about the tariff",ORANGE,0,partner_table[n].name," put a ",num,"% tax on American crops. They say Congress started it.");
        } else { mint.duty[n]+=(target-mint.duty[n])/4+(target>mint.duty[n])-(target<mint.duty[n]); }
        mint.duty[n]=keep_between(mint.duty[n],0,75);
    }
}

/* one year of the country's money and trade */
void mint_year(int year) {
    int rel,edge,target,flow,index=year-1800,comp;
    partners_year(year);
    /* what silver costs. Mines out West and Germany selling its silver make it cheaper after 1873 */
    mint.silver+=rand_range(-2,2)+(year>=1873?(year<1900?7:2):0)+(mint.silver<152?2:0)-(year<1870&&mint.silver>158?2:0);
    mint.silver=keep_between(mint.silver,150,400);
    if (mint.law==MONEYGOLD) { target=year<1873?-45:0;mint.extra+=keep_between((target-mint.extra)/7,-55,30);mint.backing+=(85-mint.backing)/5; }
    else if (mint.law==MONEYSILVER) {
        target=mint.silver<=165?0:smaller((mint.silver-165)*2+20,420);
        mint.extra+=keep_between((target-mint.extra)/6,-55,45);mint.backing+=((mint.silver<=165?75:38)-mint.backing)/6;
    } else { mint.extra+=rand_range(14,50)+(year-mint.since>8?15:0);mint.backing-=mint.backing/6+1; }
    /* people dig up more of it some years */
    if ((year>=1849&&year<=1856)||(year>=1897&&year<=1903)) { mint.gold+=25; }
    rel=1000+nation.war_extra+mint.extra;
    edge=keep_between((mint.bought-mint.sold)/60,-6,6);
    if (paper_now()) { mint.pound+=(POUNDPAR*rel/1000-mint.pound)*6/10; } else { mint.pound+=(POUNDPAR+edge-mint.pound)*7/10; }
    /* how good a deal American things are for somebody with a pound */
    comp=mint.pound*1000/POUNDPAR*1000/bigger(rel,1);
    mint.sold=1000+(comp-1000)*12/10-(duty_total()-12)*9+(europe_at_war()?350:0)+rand_range(-70,70)-(nation.embargo>0?750:0);
    mint.bought=1000-(comp-1000)*12/10-(nation.tariff-22)*8+rand_range(-70,70)-(nation.embargo>0?650:0);
    mint.sold=keep_between(mint.sold,120,2200);mint.bought=keep_between(mint.bought,120,2200);
    /* what they didn't sell enough to pay for goes on a boat as gold, and money gets tight at home. London sends some of it back as loans */
    flow=(mint.sold-mint.bought)/(paper_now()?12:4)+rand_range(-15,25);
    mint.gold=keep_between(mint.gold+flow-(mint.gold-1000)/8,300,1900);
    if (mint.law!=MONEYPAPER) { mint.backing=keep_between(mint.backing+flow/20,5,100); }
    mint.backing=keep_between(mint.backing,2,100);
    mint.scare=0;
    if (mint.law!=MONEYPAPER&&nation.war_extra<150&&mint.backing<30&&rand_range(1,100)<=35) {
        mint.scare=1;mint.backing+=22;mint.gold+=90;
        nation_say("The gold ran low",RED,0,"The Treasury almost ran out of gold. A rich man named Barnaby Goldfinch lent it some, and he won't stop telling people.",NULL,NULL,NULL);
    }
    mint.extra=keep_between(mint.extra,-160,900);
    mint_extra=keep_between(mint.extra+(mint.gold-1000)/14,-200,950);
    if (index>=0&&index<NATIONYEARS) {
        mint.past_extra[index]=mint_extra;mint.past_pound[index]=mint.pound;mint.past_silver[index]=mint.silver;mint.past_law[index]=mint.law;
        mint.past_sold[index]=mint.sold;mint.past_bought[index]=mint.bought;mint.past_duty[index]=duty_total();mint.past_gold[index]=mint.gold;
    }
}

/* what taxes in other countries do to what crops go for back east */
void mint_prices(void) {
    int good;
    for (good=0;good<GOODCOUNT;good++) { if (good_table[good].is_crop) { east_extra[good]-=keep_between(crop_duty(good)-12,-9,36)/3; } }
}

/* ═══ the country ═══════════════════════════════════════════════════════ */

void nation_step(struct effect** effects,int year,int cotton_pct) {
    const char* coins[3]={ "US dollars","francs","pounds" };
    int old=coin;
    tell_count=0;
    if (year==1800&&!watching) { home_news(); }
    if (!watching) { canada_news(year); }
    if (year==1846) {
        int route=rand_range(1,100);
        if (route<=14) {
            nation.settlement_route=ROUTEWISCONSIN;
            nation_say("Wisconsin settlement",GOLD,1,"A group of Mormon families split from the westbound party and settled in Wisconsin.",NULL,NULL,NULL);
        } else if (route<=25) {
            nation.settlement_route=ROUTEMEXICO;
            nation_say("Chihuahua settlement",GOLD,1,"A party of Mormon families turned south. They founded a farming colony in northern Mexico.",NULL,NULL,NULL);
        }
    }
    nation_abroad(year);
    nation_lands(year);
    nation_wars(year);
    south_california_follows();
    nation_states(year);
    nation_removal(year);
    nation_tension(year,cotton_pct);
    nation_tariff(year);
    nation_election(year);
    nation_slavery(year);
    nation_reforms(year);
    nation_borders(effects,year);
    if (!nation.happened[THINGHOMESTEAD]&&year>=1868&&roll_pct(20)) { nation.happened[THINGHOMESTEAD]=year; }
    nation_money(year);
    mint_year(year);
    weather_plow(plains_settled(),europe_at_war());
    nation_prices(year);
    if (coin!=old&&year>1800&&!watching) {
        nation_say("New money",GOLD,1,"The store takes ",home_foreign()&&coin==COINDOLLARS?"Canadian money":coins[coin]," now. You swapped everything you had, coin for coin. The old ones are good for checkers.",NULL);
    }
}

/* ─── what it does to the farm ──────────────────────────────────── */

struct effect* effect_named(struct effect* effects,int category,const char* name) {
    for (;effects!=NULL;effects=effects->next_effect) {
        if (effects->category==category&&same_text(effects->name,name)) { return effects; }
    }
    return NULL;
}

/* every war that's going has its armies buying food and its hands gone, for as long as it goes. When it ends they're
over at the end of the year. A save from before politics might still have the old Civil War's effects, and those have
the same name, so the war's own only start once those run out */
void war_effects(struct game* game) {
    int n;
    const struct conflict_info *info;
    struct effect *effect;
    for (n=0;n<nation.conflict_count;n++) {
        info=&conflict_table[nation.conflict_kind[n]];
        if (nation.conflict_end[n]==0) {
            effect=effect_named(game->effects,EFFECTDEMAND,info->name);
            if (effect!=NULL&&effect->duration>=EFFECTWAR-1) { effect->duration=EFFECTWAR; }
            if (info->demand>0&&effect==NULL) {
                game->effects=add_effect(game->effects,EFFECTDEMAND,EFFECTWAR,info->demand,ALLTARGETS,info->name);
            }
            effect=effect_named(game->effects,EFFECTEXPENSES,info->name);
            if (effect!=NULL&&effect->duration>=EFFECTWAR-1) { effect->duration=EFFECTWAR; }
            if (info->hands>0&&effect==NULL) {
                game->effects=add_effect(game->effects,EFFECTEXPENSES,EFFECTWAR,info->hands,ALLTARGETS,info->name);
            }
        } else if (nation.conflict_end[n]==game->year) {
            effect=effect_named(game->effects,EFFECTDEMAND,info->name);
            if (effect!=NULL) { effect->duration=1; }
            effect=effect_named(game->effects,EFFECTEXPENSES,info->name);
            if (effect!=NULL) { effect->duration=1; }
        }
    }
}

/* ─── choices a war brings you ──────────────────────────────────── */

#define ASKBONDS 1
#define ASKDRAFT 2
#define ASKCONTRACT 4

const char* option_bonds[]={ "Buy the bonds","No thanks" };
const char* option_draft[]={ "Pay for a substitute","Let them go" };
const char* option_contract[]={ "Sign up","Stay out of it" };
const char* option_smugglers[]={ "Sell to the smugglers","Obey the embargo" };

void nation_event(struct event_info* shown,const char* name,unsigned int color) {
    shown->name=name;shown->icon='!';shown->color=color;shown->weight=0;
    shown->first_year=0;shown->last_year=0;shown->once=0;shown->needs=NEEDNOTHING;shown->happen=NULL;
}

/* "...the War of 1812. " in the current language */
void add_war_name(char* text,int slot) {
    text_add(text," ");text_add(text,tr(conflict_title(slot)));text_add(text,". ");
}

/* the government borrows from farmers too. You get a third more back once the war's over, but if prices go way up in
the war, a dollar back then buys less */
void ask_bonds(struct game* game,int slot,int* ans) {
    struct event_info shown;
    char text[EVENTTEXTLEN];
    int amount=town_dollars(40);
    if (game->money<amount||nation.bonds>0) { return; }
    nation_event(&shown,"War Bonds",GOLD);
    text[0]='\0';
    text_add(text,tr("The government is selling bonds to pay for the"));add_war_name(text,slot);
    text_add(text,tr("Put in $"));text_add_int(text,amount);text_add(text," ");
    text_add(text,tr("now and get back a third more once the war is over."));
    if (show_event(&shown,text,option_bonds,2,ans)==1) {
        game->money-=amount;
        nation.bonds=amount+amount/3;
        outcome_say("You own war bonds now. The government pays them back with a third more when the war ends.");
        nation.bond_war=slot+1;
        year_cost_add("War Bonds",amount);
    }
}

void ask_draft(struct game* game,int slot,int* ans) {
    struct event_info shown;
    char text[EVENTTEXTLEN];
    int amount=town_dollars(30),index=active_hand(labor.hired/10-1);
    if (index<0||labor.drafted>=30) { return; }
    nation_event(&shown,"The Draft",RED);
    text[0]='\0';
    text_add(text,tr("The army is drafting men for the"));add_war_name(text,slot);
    add_hand_name(text,roster.people[index].id);text_add(text," was picked. ");
    hand_in_event=index;
    if (game->money<amount) {
        text_add(text,tr("You can't afford a substitute. You'll be one worker short until the war ends."));
        roster.people[index].away=1;sync_hands();hand_in_event=-1;
        tell_event(&shown,text,ans);
        return;
    }
    text_add(text,tr("You can pay $"));text_add_int(text,amount);text_add(text," ");
    text_add(text,tr("to hire a substitute or be one worker short until the war ends."));
    if (show_event(&shown,text,option_draft,2,ans)==1) {
        game->money-=amount;
        town_pay(JOBFARMHANDS,amount);
        year_cost_add("Substitute",amount);
    } else {
        roster.people[index].away=1;sync_hands();
    }
    hand_in_event=-1;
}

void ask_contract(struct game* game,int slot,int* ans) {
    struct event_info shown;
    char text[EVENTTEXTLEN];
    int crop_n=random_crop(game);
    struct crop *crop=crop_at(game->crops,crop_n);
    if (crop==NULL) { return; }
    nation_event(&shown,"Army Supply",OLIVE);
    text[0]='\0';
    text_add(text,tr("An army quartermaster wants farms around here to sell"));text_add(text," ");text_add(text,crop->name);text_add(text," ");
    text_add(text,tr("to the troops in the"));add_war_name(text,slot);
    text_add(text,"Sign up and the army buys a lot more of it for 2 years. Hauling it to the fort costs $2 per farm.");
    if (show_event(&shown,text,option_contract,2,ans)==1) {
        game->effects=add_effect(game->effects,EFFECTDEMAND,2,150,crop_n,"Army Supply");
        game->effects=add_effect(game->effects,EFFECTEXPENSES,2,2,ALLTARGETS,"Hauling for the Army");
    }
}

void ask_smugglers(struct game* game,int* ans) {
    struct event_info shown;
    char text[EVENTTEXTLEN];
    int amount=town_dollars(30),fine=town_dollars(40);
    nation_event(&shown,"Smugglers",ORANGE);
    text[0]='\0';
    text_add(text,tr("With the embargo on, nothing can ship out. Some smugglers want to sneak your crops up to Canada for $"));
    text_add_int(text,amount);text_add(text,". ");
    text_add(text,tr("If the customs men catch them, you pay a fine of $"));text_add_int(text,fine);text_add(text,".");
    if (show_event(&shown,text,option_smugglers,2,ans)!=1) { return; }
    text[0]='\0';
    if (rand_range(1,100)<=70) {
        text_add(text,tr("The smugglers made it across the border."));
        get_paid(game,text,amount);
    } else {
        game->money-=fine;
        year_cost_add("Embargo Fine",fine);
        text_add(text,tr("The customs men caught the smugglers, and the smugglers gave you up. You paid the fine."));
    }
    tell_event(&shown,text,ans);
}

/* the wars the US had with Britain, so they're Canada's too */
int war_up_north(int kind) { return kind==CBRITAIN||kind==CMAINE||kind==COREGON||kind==CTRENT||kind==CCANADA; }

/* one choice a year at most, from the wars that are going */
void war_choices(struct game* game,int* ans) {
    struct event_info shown;
    const struct conflict_info *info;
    char text[EVENTTEXTLEN];
    int n;
    if (nation.bonds>0&&(nation.bond_war<1||nation.conflict_end[nation.bond_war-1]!=0)) {
        nation_event(&shown,"War Bonds",GOLD);
        text[0]='\0';
        text_add(text,tr("The war is over, and the government paid back your war bonds."));
        get_paid(game,text,nation.bonds);
        this_year.income+=nation.bonds;
        nation.bonds=0;nation.bond_war=0;
        tell_event(&shown,text,ans);
    }
    if (!home_foreign()&&nation.embargo>0&&!nation.happened[THINGSMUGGLERS]&&rand_range(1,100)<=60) {
        nation.happened[THINGSMUGGLERS]=game->year;
        ask_smugglers(game,ans);
        return;
    }
    for (n=0;n<nation.conflict_count;n++) {
        if (nation.conflict_end[n]!=0) { continue; }
        info=&conflict_table[nation.conflict_kind[n]];
        if (info->kind==CONFLICTNATIVE||(home_foreign()&&!war_up_north(nation.conflict_kind[n]))) { continue; }
        if (!(nation.asked[n]&ASKBONDS)&&info->cost>=60&&rand_range(1,100)<=50) {
            nation.asked[n]|=ASKBONDS;ask_bonds(game,n,ans);return;
        }
        if (labor.hired&&labor.drafted<30&&!(nation.asked[n]&ASKDRAFT)&&info->hands>=2&&game->year>nation.conflict_start[n]&&rand_range(1,100)<=50) {
            nation.asked[n]|=ASKDRAFT;ask_draft(game,n,ans);return;
        }
        if (!(nation.asked[n]&ASKCONTRACT)&&info->demand>0&&rand_range(1,100)<=35) {
            nation.asked[n]|=ASKCONTRACT;ask_contract(game,n,ans);return;
        }
    }
}

/* the year's politics: the country changes, then you hear about it */
void remember_home(const char* text,unsigned int color);
/* the country votes on what a dollar is, and you can stand on a stump about it */
void money_vote(struct game* game,int rate,int* ans) {
    struct event_info shown;
    const char* options[4]={ "Speak for gold","Speak for silver","Speak for paper","Stay out of it" };
    char text[EVENTTEXTLEN],name[24];
    int side[3],n,pick,push=town.mayor==TOWNYOU?14:town.standing>=55?9:5;
    nation_event(&shown,"The money vote",GOLD);
    money_sides(rate,side);
    copy_string(text,"The whole country is voting on what a dollar should be. ");
    for (n=0;n<3;n++) { name[0]='\0';text_add_int(name,side[n]);text_add(text,name);text_add(text,n==0?"% want only gold, which pulls prices down. ":n==1?"% want silver too, which means more money. ":"% want paper, which pushes prices up every year. "); }
    text_add(text,barn.debt>0||game->money<0?"You owe money, so higher prices would help you.":"You don't owe anybody, so higher prices would eat what you saved.");
    pick=show_event(&shown,text,options,4,ans);
    if (pick<4) {
        const char* said[3]={ "You stood on a crate and yelled about gold. Somebody threw a turnip.","You gave a speech about silver. The jeweler clapped.","You waved a paper dollar around and it blew away. People liked that." };
        remember_home(said[pick-1],CYAN);life.self.mood=smaller(100,life.self.mood+3);
    }
    money_vote_count(game->year,rate,pick<4?pick-1:-1,push);
}

void nation_year(struct game* game,int* ans) {
    struct event_info shown;
    struct county *county=&game->market->county;
    int n;
    nation_step(&game->effects,game->year,county->price[GOODCOTTON]*100/bigger(normal_price(GOODCOTTON),1));
    war_effects(game);
    n=keep_between(county->bank.inflation/10,-15,15);
    if (money_vote_due(game->year,n)) { if (watching||home_foreign()||coin!=COINDOLLARS) { money_vote_count(game->year,n,-1,0); } else { money_vote(game,n,ans); } }
    if (mint.scare) { county->bank.confidence=bigger(county->bank.confidence-12,40); }
    for (n=0;n<tell_count;n++) {
        if (watching) { add_early_news(tells[n].text);history_add(tells[n].color,tells[n].name);remember_event_text(tells[n].text); }
        else if (tells[n].big) {
            nation_event(&shown,tells[n].name,tells[n].color);
            tell_event(&shown,tells[n].text,ans);
        } else {
            add_early_news(tells[n].text);
        }
    }
    tell_count=0;
    if (!watching) { war_choices(game,ans);book_rest("The war");outcome_show(ans); }
}

/* what every farm pays the country this year. With an income tax you also pay INCOMERATE percent of what you made over
INCOMEFREE dollars at 1800 prices */
#define INCOMERATE 2
#define INCOMEFREE 100
int nation_taxes(struct game* game) {
    int tax=town_dollars(home_tax(game->year)*count_farms(game->farms))/10,income=0;
    if (!home_canada()&&nation.owner[home_region()]!=OWNERUS) { return 0; }
    if (home_foreign()?game->year>=1917:nation.happened[THINGINCOME]) {
        income=bigger(part_of(this_year.income-this_year.expenses-tax-town_dollars(INCOMEFREE),INCOMERATE,100),0);
    }
    if (tax>0) { year_cost_add("Taxes",tax); }
    if (income>0) { year_cost_add("Income Tax",income); }
    return tax+income;
}

#endif
