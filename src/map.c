#ifndef MAP
#define MAP

#include "save.c"

/* The map of the country and everything drawn on it */

/* ═══ the shapes on the map ═════════════════════════════════════════════ */

/*
The map of the country, drawn like the graphs: points joined by straight lines, and the shapes they make filled in.
A script made these tables from the real borders, rivers and coasts in latitude and longitude, put on the kind of map
the US is usually drawn on, where every line of latitude is a gentle curve so nothing looks stretched.
- A piece is one shape of land. Most regions are one piece. Michigan, Virginia and New York have two: the Upper
  Peninsula, the Eastern Shore and Long Island. Texas has the land south of the Nueces River, the land west of the Pecos
  and the Panhandle, Arizona and New Mexico the desert south of the Gila, and Wyoming the northeast corner of Utah. Those
  can end up in the state next door or in Mexico, and Baja California can end up in California, so the map asks
  politics.c whose they are. South California is a region of its own that's part of California unless it splits off.
- A chain is a border or a piece of coast. It knows the pieces on each side of it, so the map only draws a line where
  something's different on each side.
- Canada is three parts: Ontario and the West, Quebec, and the Maritimes. They can end up with different owners. Canada
  and Mexico are cut into their provinces and states too, which the map draws like the lines between the states, and
  each one gets the rain of the US weather area next door.
- Canada and Mexico go on past the edge of the map. The lakes and the bays are just where no piece is.
*/

#define MAPW 418
#define MAPH 312
#define MAPSEA -1
#define MAPCANADA -2
#define MAPMEXICO -3
#define MAPQUEBEC -4
#define MAPMARITIMES -5

struct map_piece {
    int square; /* a region, or MAPCANADA, MAPMEXICO, MAPQUEBEC or MAPMARITIMES */
    int province; /* which province of Canada or state of Mexico it is, or -1 for the US */
    int first;  /* where its points start in map_ring */
    int count;
};

struct map_chain {
    int piece_1; /* the piece on each side, or -1 for the sea */
    int piece_2;
    int first;  /* where its points start in map_chain_points */
    int count;
};

#define MAPPOINTS 695
#define MAPPIECES 78
#define MAPRING 1209
#define MAPCHAINS 237
#define MAPCHAINPOINTS 1012
#define CANADASPOTX 265
#define CANADASPOTY 29
#define MEXICOSPOTX 131
#define MEXICOSPOTY 241
#define QUEBECSPOTX 351
#define QUEBECSPOTY 24
#define MAPUPPIECE 29 /* the Upper Peninsula */
#define MAPSHOREPIECE 41 /* the Eastern Shore of Virginia */
#define MAPNUECESPIECE 15 /* Texas between the Nueces and the Rio Grande */
#define MAPGILAAZPIECE 11 /* Arizona and New Mexico south of the Gila */
#define MAPGILANMPIECE 13
#define MAPNOTCHPIECE 75 /* the northeast corner of Utah, which Wyoming really got */
#define MAPWESTTEXASPIECE 76 /* Texas west of the Pecos River, and the Panhandle */
#define MAPPANHANDLEPIECE 77
#define MAPBAJAPIECE 62 /* Baja California, if the US takes it */
#define MAPBAJASURPIECE 63
#define PROVINCES 20
#define MAPSONORA 10 /* the provinces those last three go to when they are Mexico's */
#define MAPCHIHUAHUA 11
#define MAPTAMAULIPAS 16

/* where every point is, in pixels from the top left of the map */
const int map_xy[MAPPOINTS*2]={
    51,30,85,39,91,40,164,51,205,53,253,61,238,73,80,66,36,52,71,102,
    51,97,24,89,74,169,69,190,51,188,82,152,91,106,111,109,114,87,123,121,
    118,158,157,124,171,135,169,163,162,162,162,167,131,208,111,210,161,79,161,87,
    159,106,210,113,209,81,210,104,215,131,218,136,223,164,223,169,225,195,228,201,
    230,232,203,266,245,103,249,112,245,132,268,110,268,86,248,74,271,117,276,117,
    289,116,299,114,292,140,270,154,263,162,261,167,260,172,256,181,250,200,264,226,
    271,180,273,223,291,179,300,177,309,176,345,181,330,201,328,214,300,215,280,224,
    318,109,320,121,309,144,314,151,303,162,318,160,360,153,329,129,342,130,354,140,
    354,124,357,122,362,134,361,139,357,140,358,107,352,102,323,106,364,109,364,112,
    366,109,365,99,365,92,359,72,350,74,342,84,326,96,327,99,370,91,371,69,
    373,66,381,85,380,87,376,96,382,100,377,103,400,63,379,44,174,234,204,249,
    113,195,130,206,392,34,292,-77,287,71,290,76,304,102,300,111,285,78,365,113,
    103,42,127,47,180,52,218,53,97,-82,146,-76,184,-75,247,-75,411,50,414,44,
    68,192,117,211,155,237,182,249,197,300,127,293,99,255,69,199,76,236,66,234,
    110,251,148,256,120,262,132,290,154,274,141,293,170,278,174,283,164,299,192,300,
    180,291,25,143,62,152,183,186,160,185,151,208,170,231,222,56,229,56,236,59,
    244,60,248,60,245,66,241,71,242,73,246,71,246,74,254,71,264,65,261,71,
    268,73,275,71,283,70,255,57,262,52,272,53,282,58,284,65,289,73,288,76,
    285,77,281,76,276,78,274,80,271,79,269,83,264,80,260,79,257,77,265,92,
    272,84,269,92,268,99,267,106,270,116,272,118,274,117,279,111,279,105,276,99,
    277,92,278,87,280,84,281,87,284,82,284,79,287,79,292,81,295,84,295,91,
    294,98,299,93,302,98,296,73,306,73,316,78,318,83,314,86,306,80,309,87,
    307,94,308,99,303,107,301,108,305,112,308,108,312,104,320,103,319,102,325,99,
    320,97,323,93,330,88,337,87,341,84,344,82,347,78,376,61,377,54,385,43,
    389,44,392,54,395,57,397,60,352,70,344,72,334,70,323,68,317,59,309,21,
    383,39,387,36,325,103,321,107,311,115,308,116,304,117,302,116,344,89,342,91,
    335,94,331,94,406,39,402,33,395,34,396,30,401,27,405,22,393,22,402,10,
    440,-23,405,-101,3,-110,14,-59,23,-31,28,-11,29,4,41,16,49,27,80,62,
    67,63,63,62,54,63,44,61,43,55,37,45,37,36,38,32,45,37,49,38,
    51,35,24,81,30,72,33,63,81,71,78,75,75,79,75,83,74,85,44,124,
    76,176,71,184,25,142,26,141,25,139,23,133,24,130,21,125,19,117,18,103,
    21,98,23,91,80,160,75,160,75,167,89,49,92,56,97,64,94,72,103,85,
    112,85,109,119,78,190,85,190,90,189,95,191,101,194,108,195,129,202,119,201,
    95,208,118,207,115,82,171,126,184,252,187,261,194,265,200,267,179,233,183,237,
    189,241,195,243,198,248,62,221,57,212,56,208,53,195,219,140,223,144,225,179,
    256,167,255,172,213,125,212,118,196,108,204,110,210,87,208,75,207,63,237,79,
    234,87,234,92,240,96,253,118,250,122,248,126,243,130,245,136,248,140,253,145,
    254,148,257,154,260,160,228,196,228,211,232,220,231,228,223,236,219,239,210,243,
    202,258,254,186,251,192,250,197,252,207,249,214,247,219,262,218,262,222,266,228,
    269,235,266,237,261,235,256,237,251,233,243,232,234,231,269,223,272,209,277,224,
    276,221,275,224,279,217,296,198,298,201,298,207,323,216,301,217,329,218,333,227,
    338,233,342,242,345,248,346,257,344,262,338,264,332,258,329,253,324,246,321,241,
    321,234,317,230,314,226,307,223,306,224,298,227,295,223,288,222,283,223,329,206,
    310,180,312,182,318,188,320,189,324,194,328,201,333,197,337,193,341,187,315,173,
    324,173,327,175,335,174,349,180,350,177,359,172,365,164,364,159,257,180,258,176,
    316,163,315,165,310,169,306,172,303,173,283,164,271,165,271,166,270,155,268,159,
    267,161,273,140,273,146,272,149,271,151,289,144,286,149,285,151,280,152,274,152,
    305,142,300,143,297,142,294,140,320,127,319,131,315,134,314,138,311,140,311,148,
    312,154,309,157,341,132,337,132,334,136,329,141,327,147,323,152,320,153,329,133,
    334,129,338,128,340,128,321,130,349,139,346,137,347,135,347,133,345,132,343,130,
    358,149,357,150,356,149,355,147,355,144,355,137,353,134,352,131,352,130,353,126,
    352,126,350,129,351,132,351,134,352,137,354,140,360,143,358,148,358,144,357,135,
    361,131,358,128,356,124,355,122,358,121,360,118,356,115,356,111,355,104,323,108,
    364,113,363,114,365,114,366,121,364,125,362,130,359,127,357,124,365,111,365,111,
    367,112,372,110,378,105,375,105,372,108,367,109,366,111,365,112,366,106,363,85,
    361,81,369,86,370,79,372,74,378,89,376,75,378,81,383,79,386,76,389,71,
    393,69,398,65,382,89,381,92,384,95,385,96,388,96,386,93,388,94,389,96,
    387,98,385,99,383,99,379,96,379,97,381,98,380,101,373,104,371,105,369,107,
    213,-76,404,57,409,57,407,64,408,70,412,72,422,57,432,48,439,35,432,30,
    430,41,423,46,100,36,98,27,94,18,89,10,85,3,78,-7,181,-9,218,18,
    251,-18,137,215,142,220,146,230,151,234,176,240,200,275,198,286,201,309,208,320,
    212,328,228,336,245,332,256,330,261,321,265,308,292,303,289,315,283,331,289,370,
    213,373,208,358,177,348,155,336,137,325,130,311,132,303,123,287,114,273,103,262,
    95,248,91,239,83,227,79,214,76,204,65,205,72,226,79,242,85,256,91,274,
    93,286,91,280,77,267,71,246,58,233,112,220,111,233,152,245,136,259,114,256,
    128,275,131,284,150,268,148,282,144,289,162,275,177,255,173,261,173,270,168,292,
    142,302,148,308,158,301,173,308,188,307,184,258,186,267,183,279,177,288,183,296,
    50,183,44,175,42,171,36,166,30,164,29,156,24,145,35,146,48,149,124,111,
    184,168,219,193,209,194,202,192,194,191,188,189,158,209,157,235,162,230,168,230,
    154,214,159,215,163,218,167,221,171,186
};

/* every piece of land: whose it is, and where its points start in map_ring and how many */
const struct map_piece map_pieces[MAPPIECES]={
    { MAPQUEBEC,0,0,24 },
    { REGWA,-1,24,16 },
    { REGOR,-1,40,18 },
    { REGCA,-1,58,17 },
    { REGNV,-1,75,10 },
    { REGID,-1,85,19 },
    { REGMT,-1,104,14 },
    { REGWY,-1,118,8 },
    { REGUT,-1,126,6 },
    { REGCO,-1,132,7 },
    { REGAZ,-1,139,16 },
    { REGAZ,-1,155,11 },
    { REGNM,-1,166,10 },
    { REGNM,-1,176,8 },
    { REGTX,-1,184,32 },
    { REGTX,-1,216,15 },
    { REGOK,-1,231,14 },
    { REGKS,-1,245,6 },
    { REGNE,-1,251,11 },
    { REGSD,-1,262,9 },
    { REGND,-1,271,7 },
    { REGMN,-1,278,21 },
    { REGIA,-1,299,12 },
    { REGMO,-1,311,19 },
    { REGAR,-1,330,15 },
    { REGLA,-1,345,20 },
    { REGWI,-1,365,21 },
    { REGIL,-1,386,23 },
    { REGMI,-1,409,24 },
    { REGMI,-1,433,21 },
    { REGIN,-1,454,16 },
    { REGOH,-1,470,19 },
    { REGKY,-1,489,25 },
    { REGTN,-1,514,18 },
    { REGMS,-1,532,15 },
    { REGAL,-1,547,13 },
    { REGGA,-1,560,18 },
    { REGFL,-1,578,27 },
    { REGSC,-1,605,16 },
    { REGNC,-1,621,19 },
    { REGVA,-1,640,26 },
    { REGVA,-1,666,5 },
    { REGWV,-1,671,23 },
    { REGMD,-1,694,29 },
    { REGDE,-1,723,8 },
    { REGPA,-1,731,17 },
    { REGNJ,-1,748,16 },
    { REGNY,-1,764,27 },
    { REGNY,-1,791,9 },
    { REGCT,-1,800,8 },
    { REGRI,-1,808,7 },
    { REGMA,-1,815,21 },
    { REGVT,-1,836,9 },
    { REGNH,-1,845,11 },
    { REGME,-1,856,18 },
    { MAPCANADA,1,874,18 },
    { MAPCANADA,2,892,10 },
    { MAPCANADA,3,902,6 },
    { MAPCANADA,4,908,9 },
    { MAPCANADA,5,917,55 },
    { MAPMARITIMES,6,972,16 },
    { MAPMARITIMES,7,988,12 },
    { MAPMEXICO,8,1000,12 },
    { MAPMEXICO,9,1012,10 },
    { MAPMEXICO,10,1022,14 },
    { MAPMEXICO,11,1036,16 },
    { MAPMEXICO,12,1052,11 },
    { MAPMEXICO,13,1063,11 },
    { MAPMEXICO,14,1074,17 },
    { MAPMEXICO,15,1091,11 },
    { MAPMEXICO,16,1102,15 },
    { MAPMEXICO,17,1117,12 },
    { MAPMEXICO,18,1129,9 },
    { MAPMEXICO,19,1138,30 },
    { REGSO,-1,1168,16 },
    { REGWY,-1,1184,4 },
    { REGTX,-1,1188,16 },
    { REGTX,-1,1204,5 }
};
const int map_ring[MAPRING]={
    94,93,99,100,237,238,107,250,251,112,265,266,267,268,269,270,271,113,249,248,
    247,246,245,244,0,1,279,7,280,281,282,283,284,8,285,286,287,288,289,290,
    8,284,283,282,281,280,7,294,295,296,297,298,9,10,11,291,292,293,11,10,
    299,152,678,677,151,302,303,304,305,306,307,308,309,310,311,10,9,16,15,312,
    313,314,12,152,299,1,2,315,316,317,318,319,320,18,17,16,9,298,297,296,
    295,294,7,279,2,120,121,3,28,29,332,18,320,319,318,317,316,315,18,332,
    29,30,21,19,679,17,16,17,321,19,20,15,19,21,333,22,23,24,20,15,
    20,110,327,326,325,324,323,322,13,301,300,12,314,313,312,13,322,323,324,325,
    326,327,110,27,330,130,20,24,25,154,686,155,111,328,329,110,111,328,329,110,
    27,131,331,26,153,685,684,683,682,681,38,373,39,374,375,376,40,377,378,379,
    109,342,341,340,339,338,108,156,693,692,691,690,155,686,154,694,108,338,339,340,
    341,342,109,380,41,337,336,335,334,133,605,24,23,36,37,349,38,681,682,683,
    684,685,153,680,25,22,23,36,348,347,35,30,21,333,22,35,34,352,353,31,
    355,354,28,32,356,33,31,355,354,30,29,3,122,4,358,357,32,28,4,123,
    157,158,159,160,161,5,162,163,6,359,360,361,362,42,33,356,32,357,358,33,
    42,43,363,364,365,44,366,34,352,353,31,34,366,44,367,368,369,370,371,372,
    54,55,56,351,350,37,36,348,347,35,37,350,351,56,449,448,57,381,382,383,
    58,39,373,38,349,39,58,384,385,386,387,388,59,389,390,391,392,393,394,395,
    396,40,376,375,374,6,359,360,361,362,42,43,45,193,192,191,190,189,46,186,
    187,188,47,166,165,164,43,45,194,48,461,462,463,464,53,458,459,460,54,372,
    371,370,369,368,367,44,365,364,363,49,197,198,199,200,201,202,203,204,205,118,
    206,207,208,209,210,211,212,116,222,223,117,51,50,46,186,187,188,47,167,168,
    169,170,171,172,114,178,115,179,180,181,182,183,184,185,53,464,463,462,461,48,
    195,196,49,50,52,465,466,467,468,469,50,51,257,256,255,254,70,71,474,475,
    476,477,478,72,470,471,472,473,52,54,460,459,458,53,469,468,467,466,465,52,
    473,472,471,470,72,479,73,480,481,74,455,456,457,55,55,457,456,455,74,75,
    450,451,452,453,454,63,62,60,57,448,449,56,57,60,398,61,397,59,388,387,
    386,385,384,58,383,382,381,60,62,403,404,405,68,402,69,399,400,401,61,398,
    62,63,64,430,431,432,433,434,435,66,429,67,406,407,68,405,404,403,67,406,
    407,68,402,69,428,427,426,425,424,423,422,421,420,419,418,417,416,415,414,413,
    412,411,410,409,408,66,435,434,433,432,431,430,64,439,440,441,442,65,438,437,
    436,76,75,450,451,452,453,454,63,64,439,440,441,442,65,443,444,445,446,447,
    76,75,74,481,480,73,488,487,486,485,484,483,482,78,499,498,497,496,495,494,
    79,504,503,502,501,500,83,84,518,517,516,77,493,71,474,475,476,477,478,72,
    479,73,488,487,486,485,484,483,482,78,492,491,490,489,80,77,489,490,491,492,
    78,499,498,497,496,495,494,79,515,514,513,512,511,510,509,508,507,506,505,84,
    83,82,519,81,523,80,519,82,520,521,522,77,80,523,81,524,525,526,527,85,
    528,86,529,87,253,70,71,493,81,524,525,526,527,85,88,89,530,531,532,533,
    534,535,536,537,86,529,87,252,97,96,261,260,259,258,95,235,236,94,93,550,
    549,92,91,548,90,539,538,89,88,85,528,119,540,541,542,543,544,545,546,547,
    90,548,91,103,105,577,578,579,105,103,573,574,575,104,576,92,91,103,573,574,
    575,104,572,571,570,569,568,567,566,565,564,563,562,102,554,98,92,549,550,93,
    99,553,552,551,98,98,551,552,553,99,100,555,556,101,102,554,101,556,555,100,
    237,238,107,239,240,241,242,243,106,561,560,559,558,557,0,1,2,120,592,593,
    594,595,596,597,124,272,273,274,275,276,277,278,120,121,125,124,597,596,595,594,
    593,592,121,3,122,598,126,125,122,4,123,599,600,127,580,126,598,123,157,158,
    159,160,161,5,173,174,175,176,177,114,178,115,213,214,215,216,217,218,219,220,
    221,116,222,223,117,224,225,226,227,228,229,97,96,230,231,232,233,234,95,235,
    236,94,244,245,246,247,248,249,113,127,600,599,107,239,240,241,242,243,106,581,
    128,129,262,263,264,112,251,250,128,582,583,584,585,586,587,588,589,590,591,129,
    14,13,130,137,635,636,138,139,343,344,345,346,138,637,638,639,640,641,642,643,
    644,139,130,330,27,131,645,646,140,136,630,631,632,633,634,137,131,331,26,601,
    602,603,604,132,647,141,648,142,649,140,646,645,136,140,649,142,650,651,143,135,
    627,628,629,142,648,141,652,144,653,654,145,143,651,650,132,687,688,689,156,108,
    605,133,656,657,658,146,655,144,652,141,647,146,658,657,656,133,665,666,667,150,
    668,147,133,334,335,336,337,41,606,607,134,149,669,150,667,666,665,144,655,146,
    147,659,148,662,661,660,145,654,653,148,659,147,668,150,669,149,664,663,134,608,
    609,610,611,612,613,614,615,616,617,618,619,620,621,622,623,624,625,626,135,143,
    145,660,661,662,148,663,664,149,152,12,300,301,13,14,670,671,672,673,674,675,
    676,151,677,678,17,321,19,679,155,690,691,692,693,156,689,688,687,132,604,603,
    602,601,26,111,153,680,25,154,694
};

/* every border and piece of coast: the pieces on each side of it (-1 is the sea), and its points in map_chain_points */
const struct map_chain map_chains[MAPCHAINS]={
    { 1,55,0,2 },
    { 5,55,2,2 },
    { 6,57,4,2 },
    { 20,58,6,2 },
    { 21,59,8,7 },
    { 21,-1,15,4 },
    { 26,-1,19,5 },
    { 29,-1,24,8 },
    { 59,-1,32,7 },
    { 29,59,39,3 },
    { 29,-1,42,9 },
    { 26,29,51,5 },
    { 26,-1,56,7 },
    { 27,-1,63,3 },
    { 30,-1,66,4 },
    { 28,-1,70,11 },
    { 28,-1,81,9 },
    { 59,-1,90,11 },
    { 28,59,101,4 },
    { 28,-1,105,2 },
    { 59,-1,107,8 },
    { 47,59,115,2 },
    { 59,-1,117,7 },
    { 47,59,124,4 },
    { 0,47,128,2 },
    { 0,52,130,2 },
    { 0,53,132,2 },
    { 0,54,134,4 },
    { 54,60,138,7 },
    { 0,59,145,8 },
    { 0,60,153,4 },
    { 47,-1,157,3 },
    { 45,-1,160,3 },
    { 31,-1,163,6 },
    { 47,-1,169,6 },
    { 60,-1,175,5 },
    { 0,-1,180,9 },
    { 55,-1,189,9 },
    { 1,5,198,3 },
    { 1,2,201,7 },
    { 1,-1,208,8 },
    { 2,-1,216,5 },
    { 2,5,221,7 },
    { 2,4,228,2 },
    { 2,3,230,2 },
    { 3,4,232,3 },
    { 10,74,235,4 },
    { 62,74,239,2 },
    { 3,-1,241,12 },
    { 4,5,253,2 },
    { 4,8,255,2 },
    { 4,10,257,5 },
    { 5,6,262,8 },
    { 5,7,270,2 },
    { 5,8,272,2 },
    { 8,75,274,3 },
    { 8,9,277,2 },
    { 8,10,279,2 },
    { 10,12,281,2 },
    { 11,13,283,2 },
    { 10,11,285,8 },
    { 12,13,293,4 },
    { 9,12,297,2 },
    { 11,64,299,3 },
    { 13,65,302,3 },
    { 12,16,305,2 },
    { 13,76,307,2 },
    { 6,7,309,3 },
    { 6,20,312,2 },
    { 6,19,314,2 },
    { 7,19,316,2 },
    { 7,18,318,2 },
    { 7,9,320,2 },
    { 9,18,322,3 },
    { 9,17,325,2 },
    { 9,16,327,2 },
    { 14,68,329,2 },
    { 15,70,331,6 },
    { 14,15,337,7 },
    { 62,-1,344,6 },
    { 16,17,350,2 },
    { 17,18,352,2 },
    { 17,23,354,4 },
    { 16,23,358,2 },
    { 16,24,360,3 },
    { 23,24,363,4 },
    { 18,23,367,2 },
    { 18,22,369,4 },
    { 18,19,373,4 },
    { 19,22,377,2 },
    { 19,21,379,3 },
    { 19,20,382,2 },
    { 20,21,384,4 },
    { 21,22,388,2 },
    { 21,26,390,6 },
    { 22,26,396,2 },
    { 22,27,398,5 },
    { 22,23,403,3 },
    { 23,27,406,8 },
    { 26,27,414,2 },
    { 14,24,416,3 },
    { 14,25,419,5 },
    { 14,-1,424,5 },
    { 15,-1,429,3 },
    { 24,25,432,2 },
    { 24,34,434,5 },
    { 25,34,439,7 },
    { 25,-1,446,10 },
    { 34,-1,456,3 },
    { 34,35,459,3 },
    { 35,-1,462,5 },
    { 35,37,467,3 },
    { 35,36,470,5 },
    { 36,37,475,4 },
    { 37,-1,479,23 },
    { 36,-1,502,3 },
    { 36,38,505,8 },
    { 38,-1,513,5 },
    { 38,39,518,6 },
    { 36,39,524,2 },
    { 39,-1,526,7 },
    { 33,36,533,2 },
    { 33,35,535,2 },
    { 33,34,537,2 },
    { 24,33,539,4 },
    { 23,33,543,2 },
    { 33,39,545,7 },
    { 33,40,552,2 },
    { 39,40,554,2 },
    { 32,33,556,5 },
    { 23,32,561,2 },
    { 27,32,563,5 },
    { 27,30,568,6 },
    { 30,32,574,7 },
    { 30,31,581,2 },
    { 28,31,583,2 },
    { 28,30,585,2 },
    { 31,32,587,6 },
    { 31,42,593,7 },
    { 31,45,600,2 },
    { 32,42,602,3 },
    { 32,40,605,4 },
    { 40,42,609,9 },
    { 42,43,618,6 },
    { 42,45,624,3 },
    { 43,45,627,2 },
    { 40,43,629,8 },
    { 40,-1,637,7 },
    { 43,-1,644,13 },
    { 41,43,657,2 },
    { 41,-1,659,5 },
    { 43,-1,664,2 },
    { 43,44,666,3 },
    { 44,-1,669,5 },
    { 44,45,674,3 },
    { 45,46,677,6 },
    { 45,47,683,3 },
    { 45,47,686,3 },
    { 46,47,689,2 },
    { 46,47,691,2 },
    { 46,-1,693,10 },
    { 47,-1,703,4 },
    { 48,-1,707,10 },
    { 47,49,717,3 },
    { 49,51,720,2 },
    { 47,51,722,2 },
    { 47,52,724,4 },
    { 51,52,728,2 },
    { 52,53,730,5 },
    { 51,53,735,3 },
    { 53,54,738,4 },
    { 53,-1,742,2 },
    { 54,-1,744,7 },
    { 51,-1,751,13 },
    { 50,51,764,5 },
    { 50,-1,769,3 },
    { 49,50,772,2 },
    { 49,-1,774,5 },
    { 6,55,779,2 },
    { 6,56,781,2 },
    { 20,57,783,2 },
    { 21,58,785,2 },
    { 59,-1,787,2 },
    { 58,-1,789,3 },
    { 57,-1,792,2 },
    { 56,-1,794,2 },
    { 60,-1,796,3 },
    { 61,-1,799,12 },
    { 55,56,811,8 },
    { 56,57,819,2 },
    { 57,58,821,3 },
    { 58,59,824,4 },
    { 60,61,828,2 },
    { 11,62,830,2 },
    { 13,64,832,2 },
    { 65,76,834,6 },
    { 15,68,840,3 },
    { 70,-1,843,4 },
    { 73,-1,847,21 },
    { 66,-1,868,5 },
    { 64,-1,873,7 },
    { 62,-1,880,4 },
    { 63,-1,884,10 },
    { 62,64,894,2 },
    { 62,63,896,2 },
    { 64,65,898,4 },
    { 64,66,902,2 },
    { 65,68,904,3 },
    { 65,67,907,3 },
    { 65,66,910,3 },
    { 66,67,913,4 },
    { 66,73,917,2 },
    { 67,68,919,3 },
    { 67,71,922,4 },
    { 67,73,926,2 },
    { 68,71,928,3 },
    { 68,69,931,5 },
    { 69,71,936,2 },
    { 71,72,938,3 },
    { 71,73,941,5 },
    { 72,73,946,4 },
    { 69,70,950,5 },
    { 69,72,955,3 },
    { 70,72,958,3 },
    { 70,73,961,2 },
    { 74,-1,963,9 },
    { 4,74,972,2 },
    { 3,74,974,4 },
    { 7,75,978,3 },
    { 16,77,981,3 },
    { 14,16,984,7 },
    { 12,77,991,2 },
    { 12,76,993,2 },
    { 12,14,995,3 },
    { 68,76,998,5 },
    { 14,76,1003,6 },
    { 14,77,1009,3 }
};
const int map_chain_points[MAPCHAINPOINTS]={
    0,1,1,2,121,3,122,4,123,157,158,159,160,161,5,5,162,163,6,6,
    164,165,166,47,47,167,168,169,170,171,172,114,5,173,174,175,176,177,114,114,
    178,115,115,179,180,181,182,183,184,185,46,46,186,187,188,47,46,189,190,191,
    192,193,45,45,194,48,48,195,196,49,49,197,198,199,200,201,202,203,204,205,
    118,118,206,207,208,209,210,211,212,116,115,213,214,215,216,217,218,219,220,221,
    116,116,222,223,117,117,51,117,224,225,226,227,228,229,97,97,96,96,230,231,
    232,233,234,95,95,235,236,94,94,93,93,99,99,100,100,237,238,107,107,239,
    240,241,242,243,106,94,244,245,246,247,248,249,113,107,250,251,112,97,252,87,
    87,253,70,70,254,255,256,257,51,95,258,259,260,261,96,129,262,263,264,112,
    112,265,266,267,268,269,270,271,113,124,272,273,274,275,276,277,278,0,1,279,
    7,7,280,281,282,283,284,8,8,285,286,287,288,289,290,0,11,291,292,293,
    8,7,294,295,296,297,298,9,10,9,11,10,10,299,152,12,300,301,13,13,
    14,151,302,303,304,305,306,307,308,309,310,311,11,9,16,16,15,15,312,313,
    314,12,2,315,316,317,318,319,320,18,17,18,16,17,17,321,19,19,20,15,
    20,20,110,110,27,13,322,323,324,325,326,327,110,111,328,329,110,20,24,130,
    330,27,131,331,26,24,25,111,26,18,332,29,3,28,28,29,29,30,30,21,
    19,21,21,333,22,22,23,23,24,156,108,133,334,335,336,337,41,108,338,339,
    340,341,342,109,139,343,344,345,346,14,23,36,22,35,35,347,348,36,36,37,
    38,349,37,37,350,351,56,35,34,34,352,353,31,30,354,355,31,31,33,33,
    356,32,28,32,32,357,358,4,33,42,6,359,360,361,362,42,42,43,43,363,
    364,365,44,44,366,34,44,367,368,369,370,371,372,54,43,45,39,373,38,39,
    374,375,376,40,40,377,378,379,109,109,380,41,58,39,57,381,382,383,58,58,
    384,385,386,387,388,59,59,389,390,391,392,393,394,395,396,40,61,397,59,60,
    398,61,69,399,400,401,61,69,402,68,62,403,404,405,68,67,406,407,68,67,
    408,409,410,411,412,413,414,415,416,417,418,419,420,421,422,423,424,425,426,427,
    428,69,67,429,66,64,430,431,432,433,434,435,66,66,436,437,438,65,64,439,
    440,441,442,65,63,64,65,443,444,445,446,447,76,63,62,62,60,60,57,57,
    448,449,56,56,55,75,450,451,452,453,454,63,75,74,76,75,74,455,456,457,
    55,54,55,53,458,459,460,54,48,461,462,463,464,53,52,465,466,467,468,469,
    53,50,52,51,50,50,49,72,470,471,472,473,52,71,474,475,476,477,478,72,
    70,71,72,479,73,73,480,481,74,78,482,483,484,485,486,487,488,73,77,489,
    490,491,492,78,77,493,71,80,77,79,494,495,496,497,498,499,78,76,500,501,
    502,503,504,79,84,505,506,507,508,509,510,511,512,513,514,515,79,83,84,83,
    516,517,518,84,82,83,80,519,82,82,520,521,522,81,81,523,80,81,524,525,
    526,527,85,85,528,86,86,529,87,85,88,88,89,89,530,531,532,533,534,535,
    536,537,81,89,538,539,90,119,540,541,542,543,544,545,546,547,119,90,548,91,
    91,103,91,92,92,549,550,93,92,98,98,551,552,553,99,98,554,102,100,555,
    556,101,101,102,101,557,558,559,560,561,106,102,562,563,564,565,566,567,568,569,
    570,571,572,104,103,573,574,575,104,104,576,105,105,103,105,577,578,579,90,2,
    120,120,121,3,122,4,123,113,127,127,580,126,126,125,125,124,106,581,128,128,
    582,583,584,585,586,587,588,589,590,591,129,120,592,593,594,595,596,597,124,121,
    125,122,598,126,123,599,600,127,128,129,13,130,27,131,26,601,602,603,604,132,
    108,605,133,41,606,607,134,134,608,609,610,611,612,613,614,615,616,617,618,619,
    620,621,622,623,624,625,626,135,135,627,628,629,136,136,630,631,632,633,634,137,
    137,635,636,138,138,637,638,639,640,641,642,643,644,139,130,137,138,139,131,645,
    646,140,140,136,132,647,141,141,648,142,142,649,140,142,650,651,143,143,135,141,
    652,144,144,653,654,145,145,143,144,655,146,133,656,657,658,146,146,147,147,659,
    148,145,660,661,662,148,148,663,664,149,133,665,666,667,150,147,668,150,150,669,
    149,149,134,14,670,671,672,673,674,675,676,151,152,12,151,677,678,152,19,679,
    17,153,680,25,38,681,682,683,684,685,153,25,154,155,111,154,686,155,132,687,
    688,689,156,155,690,691,692,693,156,153,694,154
};

/* the US weather area next door that each province of Canada and state of Mexico gets its rain from: Quebec, British Columbia, Alberta, Saskatchewan, Manitoba, Ontario, New Brunswick, Nova Scotia, Baja California, Baja California Sur, Sonora, Chihuahua, Sinaloa, Durango, Coahuila, Nuevo Leon, Tamaulipas, Zacatecas, San Luis Potosi, the rest of Mexico */
const int province_areas[PROVINCES]={
    SECNEWENGLAND,SECWEST,SECWEST,SECPLAINS,SECPLAINS,SECNORTHWEST,SECNEWENGLAND,SECNEWENGLAND,SECWEST,SECWEST,
    SECWEST,SECWEST,SECWEST,SECWEST,SECDEEP,SECDEEP,SECDEEP,SECWEST,SECDEEP,SECDEEP
};

/* the spot in the middle of every region to write on, and how many pixels it covers */
const int map_spots[REGIONS*2]={
    385,61,251,89,365,76,374,84,60,47,88,90,116,63,192,66,222,71,259,133,
    288,105,354,92,374,93,56,80,66,121,140,103,182,93,235,116,281,130,303,129,
    335,116,360,111,369,101,378,99,33,107,102,136,142,141,189,121,238,152,296,152,
    321,139,339,145,346,128,358,132,97,172,137,181,197,149,239,182,294,170,345,166,
    330,184,208,178,239,210,260,197,284,203,312,202,201,218,331,241,57,169
};
const int map_areas[REGIONS]={
    578,987,181,153,1237,1482,2603,1244,1510,1007,1016,865,143,1709,2006,1776,1383,1010,619,742,
    822,145,89,25,1544,1512,1865,1380,1242,724,406,746,181,42,2052,2186,1454,946,756,958,
    563,1254,892,836,936,1052,4779,1076,1312
};

/* ═══ the Nation tab ════════════════════════════════════════════════════ */

void print_issues(int year);

/*
The Nation screens: the country your farm is in. The Town menu has a Nation button, and so do the tabs.
- Map: the real shape of the country and every state there is by 1912, with lines only where countries meet and where
  the states end. Indian land is darker, stripes mean slavery is legal there, and a red line means there's fighting.
- Tension: how angry the North and the South are, and how many free and slave states there are.
- Wars: every war so far, newest first, and how it came out.
- Taxes: the tariff, what wars did to prices back east, and the federal tax on every farm.
- Weather: the same map, colored by this year's rain, with who has what around the edges.
- Rain: the rain here and on the Plains every year, with the El Nino and La Nina years along the bottom.
- State Lines shows or hides the lines between the states on both maps. They're off to start.
*/

#define NATIONVIEWS 6
#define NATIONWEATHER 1
#define NATIONMAP 2
#define NATIONTENSION 3
#define NATIONWARS 4
#define NATIONTAXES 5
#define NATIONRAIN 6
#define NATIONSTATELINES (NATIONVIEWS+1) /* not a view: it shows or hides the lines between the states */
#define NATIONGOODS (NATIONVIEWS+2)      /* supply and demand on the map */
#define NATIONOPTIONS (NATIONVIEWS+3)
#define MAPCOLS 11
#define MAPROWS 8
#define WARROWS 26
#define WARNAMELEN 27   /* letters that fit between the years and how it came out */
#define WAROUTLEN 25    /* and from there to the edge of the screen */

const char* nation_labels[NATIONOPTIONS]={ "Back","Weather","Map","Public issues","Politics & wars","Taxes","Culture","State Lines","Supply & demand" };
int map_state_lines=0; /* 1 when the maps show where every state ends, not just the countries */

/* ─── words ─────────────────────────────────────────────────────── */

/* how many years the country has numbers for, from 1800 */
int nation_points(int year) {
    return keep_between(year-1800+1,1,NATIONYEARS);
}

/* how a war came out, the way the list says it */
const char* outcome_text(int slot) {
    int kind=nation.conflict_kind[slot],out=nation.conflict_out[slot];
    if (nation.conflict_end[slot]==0) { return "Still going"; }
    if (out==OUTDRAW) { return "Nobody won"; }
    if (out==OUTDETROIT) { return "Britain kept Michigan"; }
    if (out==OUTOREGON) { return "The US got Oregon"; }
    if (out==OUTPEACE) { return "The South left"; }
    if (kind==CWOUNDED) { return "A massacre"; }
    if (kind==CCIVIL) { return (out==OUTWON)?"The Union won":"The South won"; }
    if (kind==CNORTHWAR) { return (out==OUTWON)?"They came back":"They stayed gone"; }
    if (conflict_table[kind].kind==CONFLICTNATIVE) { return (out==OUTWON)?"Forced off their land":"Kept their land"; }
    return (out==OUTWON)?"The US won":"The US lost";
}

/* "1812-1815", "1861-" while it's going */
void war_years(char* text,int slot) {
    text[0]='\0';
    text_add_int(text,nation.conflict_start[slot]);
    if (nation.conflict_end[slot]==0) { text_add(text,"-");return; }
    if (nation.conflict_end[slot]!=nation.conflict_start[slot]) { text_add(text,"-");text_add_int(text,nation.conflict_end[slot]); }
}

/* "24 states: 14 free and 10 slave. 3 territories. 1 war going." */
void states_line(char* text) {
    int wars=wars_going();
    text[0]='\0';
    text_add_int(text,states_paying());text_add(text," ");text_add(text,tr("states"));text_add(text,": ");
    text_add_int(text,count_states(0));text_add(text," ");text_add(text,tr("free and"));text_add(text," ");
    text_add_int(text,count_states(1));text_add(text," ");text_add(text,tr("slave"));text_add(text,". ");
    text_add_int(text,count_frontier());text_add(text," ");text_add(text,tr("territories and Indian lands"));text_add(text,". ");
    text_add_int(text,wars);text_add(text," ");text_add(text,tr((wars==1)?"war going":"wars going"));text_add(text,".");
}

/* "Tension is 35 out of 100." and what happens next */
void tension_line(char* text) {
    text[0]='\0';
    text_add(text,tr("Tension is"));text_add(text," ");text_add_int(text,nation.tension);text_add(text," ");text_add(text,tr("out of 100."));
    text_add(text," ");
    if (nation.split==SPLITWAR||nation.split==SPLITPEACE) { text_add(text,tr("The South left the Union."));return; }
    if (nation.split==SPLITNORTH) { text_add(text,"The ");text_add(text,owner_name(OWNERNORTH));text_add(text," left the Union.");return; }
    if (nation.happened[THINGFREEDOM]) { text_add(text,tr("Slavery is over in the US."));return; }
    if (nation.tension>=80) { text_add(text,tr("The South could leave the Union any year now."));return; }
    if (nation.tension>=50) { text_add(text,tr("Congress can hardly agree on anything."));return; }
    text_add(text,tr("Things are calm for now."));
}

/* "Every farm pays $1.2 in federal taxes this year. The tariff is 25%." */
void tax_line(char* text) {
    text[0]='\0';
    text_add(text,tr(home_foreign()?"Every farm in the US pays US$":"Every farm pays $"));text_add_tenths(text,town_dollars(nation.tax));text_add(text," ");
    text_add(text,tr("in federal taxes this year."));text_add(text," ");
    if (town_dollars(nation.tax)!=nation.tax) {
        text_add(text,tr("With price changes taken out that's $"));text_add_tenths(text,nation.tax);text_add(text,". ");
    }
    text_add(text,tr("The tariff is"));text_add(text," ");text_add_int(text,nation.tariff);text_add(text,"%.");
    if (nation.war_extra>0) {
        text_add(text," ");text_add(text,tr("Wars have prices back east up"));text_add(text," ");
        text_add_int(text,nation.war_extra/10);text_add(text,"%.");
    }
}

const char* tension_about="Tension goes up when slave states and free states come in unevenly, when there's new land in the West to fight over, and around elections. Compromises bring it down.";
const char* taxes_about="More states to share the bill means each farm pays less. Wars, and the debt after them, mean it pays more. A high tariff makes things from other countries cost more.";
const char* wars_about="Wars push prices back east up, and they take years to come back down. Farm workers leave to fight, and the armies buy food.";

/* ─── terminal ──────────────────────────────────────────────────── */

int region_at(int col,int row) {
    int n;
    for (n=0;n<REGIONS;n++) { if (region_table[n].col==col&&region_table[n].row==row) { return n; } }
    return NOREGION;
}

/* a letter grid: OH# is a state, IN+ a territory, WI. Indian land, lowercase isn't in the US */
void print_nation_map() {
    char line[120],text[300];
    int row,col,region,look,owner,n,any;
    say("# state, + territory, . Indian land, s slavery legal, ! fighting, * your farm. Lowercase isn't in the US.\n");
    for (row=0;row<MAPROWS;row++) {
        line[0]='\0';
        for (col=0;col<MAPCOLS;col++) {
            region=region_at(col,row);
            if (region==NOREGION) { text_add(line,"      ");continue; }
            look=(nation.part_of[region]!=NOREGION)?nation.part_of[region]:region;
            text[0]=region_table[region].abbr[0];text[1]=region_table[region].abbr[1];
            if (nation.owner[look]!=OWNERUS) { text[0]=(char)(text[0]-'A'+'a');text[1]=(char)(text[1]-'A'+'a'); }
            text[2]=(nation.status[look]==STATUSSTATE)?'#':((nation.status[look]==STATUSTERRITORY)?'+':'.');
            text[3]=(nation.slave[look]&&nation.status[look]!=STATUSNATIVE)?'s':' ';
            text[4]=nation.fighting[region]?'!':((region==home_region())?'*':' ');
            text[5]=' ';text[6]='\0';
            text_add(line,text);
        }
        text_add(line,"\n");
        print_text(line);
    }
    for (owner=1;owner<OWNERS;owner++) {
        text[0]='\0';any=0;
        text_add(text,tr(owner_name(owner)));text_add(text,":");
        for (n=0;n<REGIONS;n++) {
            if (nation.owner[n]==owner&&nation.part_of[n]==NOREGION) { text_add(text," ");text_add(text,region_table[n].abbr);any=1; }
        }
        if (any) { text_add(text,"\n");print_text(text); }
    }
    states_line(text);print_text(text);say("\n");
}

void print_nation_tension(int year) {
    char text[300];
    int n,count=nation_points(year);
    tension_line(text);print_text(text);say("\n");
    for (n=bigger(count-10,0);n<count;n++) {
        text[0]='\0';text_add_int(text,1800+n);text_add(text,": ");
        text_add(text,tr("tension"));text_add(text," ");text_add_int(text,nation.past_tension[n]);text_add(text,", ");
        text_add_int(text,nation.past_free[n]);text_add(text," ");text_add(text,tr("free"));text_add(text,", ");
        text_add_int(text,nation.past_slave[n]);text_add(text," ");text_add(text,tr("slave"));text_add(text,"\n");
        print_text(text);
    }
    say(tension_about);say("\n");
}

void print_nation_wars() {
    char text[300];
    int n;
    if (nation.conflict_count==0) { say("No wars yet.\n");return; }
    for (n=nation.conflict_count-1;n>=0;n--) {
        war_years(text,n);text_add(text,"  ");text_add(text,tr(conflict_title(n)));
        text_add(text,": ");text_add(text,tr(outcome_text(n)));text_add(text,"\n");
        print_text(text);
    }
    say(wars_about);say("\n");
}

void print_nation_taxes(int year) {
    char text[300];
    int n,count=nation_points(year);
    tax_line(text);print_text(text);say("\n");
    for (n=bigger(count-10,0);n<count;n++) {
        text[0]='\0';text_add_int(text,1800+n);text_add(text,": ");
        text_add(text,tr("tariff"));text_add(text," ");text_add_int(text,nation.past_tariff[n]);text_add(text,"%, ");
        text_add(text,tr("war prices"));text_add(text," +");text_add_int(text,nation.past_war[n]/10);text_add(text,"%, ");
        text_add(text,tr("tax"));text_add(text," $");text_add_tenths(text,nation.past_tax[n]);text_add(text,"\n");
        print_text(text);
    }
    say(taxes_about);say("\n");
}

/* ─── weather ───────────────────────────────────────────────────── */

/* what this year's rain is like in one part of the country */
const char* rain_word(int area) {
    int rain=weather.rain[area];
    if (area==AREAPLAINS&&weather.dust>0) { return "Dust storms"; }
    if (rain<DROUGHTRAIN) { return "Drought"; }
    if (rain<92) { return "Dry"; }
    if (rain<=108) { return "Normal"; }
    if (rain<=FLOODRAIN) { return "Wet"; }
    return "Flood";
}

const char* rain_words[]={ "Dust storms","Drought","Dry","Normal","Wet","Flood" };
const unsigned int rain_colors[]={ BROWN,ORANGE,YELLOW,GREEN,CYAN,BLUE };

unsigned int rain_color(int area) {
    int n;
    for (n=0;n<5&&!same_text(rain_words[n],rain_word(area));n++) { }
    return rain_colors[n];
}

void weather_line(char* text,int year) {
    text[0]='\0';
    text_add_int(text,year);text_add(text,": ");
    if (weather.enso>=ENSOON) { text_add(text,tr("El Nino. The Pacific is warm.")); }
    else if (weather.enso<=-ENSOON) { text_add(text,tr("La Nina. The Pacific is cold.")); }
    else { text_add(text,tr("The Pacific is about normal.")); }
    text_add(text," ");text_add(text,tr("Rain here"));text_add(text,": ");text_add_int(text,weather.rain[home_area()]);text_add(text,"%. ");
    text_add(text,tr("The Plains"));text_add(text,": ");text_add_int(text,weather.rain[AREAPLAINS]);text_add(text,"%, ");
    text_add_int(text,weather.plowed);text_add(text,"% ");text_add(text,tr("plowed up"));text_add(text,".");
    if (weather.dust>0) { text_add(text," ");text_add(text,tr("Dust storms!")); }
}

void print_nation_weather(int year) {
    char text[300];
    int area;
    weather_line(text,year);print_text(text);say("\n");
    for (area=0;area<AREAS;area++) {
        text[0]='\0';
        text_add(text,tr(area_names[area]));text_add(text,": ");text_add_int(text,weather.rain[area]);text_add(text,"% ");
        text_add(text,tr(rain_word(area)));text_add(text,"\n");
        print_text(text);
    }
}

void print_trade_map(int year);
void print_nation_view(int view,int year) {
    switch (view) {
        case NATIONGOODS: { print_trade_map(year);break; }
        case NATIONMAP: { print_nation_map();break; }
        case NATIONWEATHER: { print_nation_weather(year);break; }
        case NATIONRAIN: { say("Settlement patterns are shown on the map.\n");break; }
        case NATIONTENSION: { print_nation_tension(year);print_issues(year);break; }
        case NATIONWARS: { print_nation_wars();break; }
        default: { print_nation_taxes(year);break; }
    }
}

/* ─── GUI ───────────────────────────────────────────────────────── */

/* one legend item, on the next line if it would go off the screen */
void legend_wrap(int* x,int* y,unsigned int color,const char* label) {
    if (*x+12+8*(int)my_strlen(tr(label))+16>SCREENW-8) { *x=GRAPHLEFT;*y+=14; }
    *x=legend_item(*x,*y,color,label);
}

/* text cut to fit a column */
void gui_cut(int x,int y,const char* text,int most,unsigned int color) {
    char cut[60];
    int n;
    text=tr(text);
    for (n=0;text[n]!='\0'&&n<most&&n<59;n++) { cut[n]=text[n]; }
    cut[n]='\0';
    gfx_draw_raw(x,y,cut,color);
}

/* ─── the map ───────────────────────────────────────────────────── */

/*
The map is one piece of green land on the sea, drawn from the shapes in map.c. There are no lines between the regions
unless something's different on each side:
- a black line where one country meets another, so new lines show up when a part of the country breaks off,
- a dashed line where the states end and the territories and Indian land start.
Indian land is a darker green, slave land has stripes, and a red line goes around the fighting.
*/

#define LANDGREEN COLRGB(70,150,60)
#define WILDGREEN COLRGB(40,100,45)
#define SLAVEGREEN COLRGB(25,70,30)
#define COASTGREEN COLRGB(25,65,30)
#define STATEGREEN COLRGB(45,110,45)
#define NODATA COLRGB(48,48,48)
#define BORDERWIDTH 1  /* how thick the line between two countries is */
#define MAPCUTS 128    /* the most times one row of pixels can go in and out of a shape */
#define MAPLINE 11     /* the most letters on one line of a name on the map */

/* a/b rounded down, for b above 0 */
int floor_div(int a,int b) {
    return (a>=0)?a/b:-((-a+b-1)/b);
}

int map_x(int point) { return map_xy[point*2]; }
int map_y(int point) { return map_xy[point*2+1]; }

/* one pixel, if it's on the map. Canada and Mexico go on past the edge */
void map_pixel(int x,int y,unsigned int color) {
    if (x>=0&&y>=0&&x<MAPW&&y<MAPH) { gfx_put_pixel(GRAPHLEFT+x,GRAPHTOP+y,color); }
}

/* fills a piece of land one row of pixels at a time. A pixel gets filled when its middle is inside, the same way for
every piece, so two pieces that share a border never leave a gap or overlap */
int overlay=0,overlay_year;
/* Interpolate regional readings between map centers. Compute a coarse grid
   once per draw instead of scanning the entire country for every pixel. */
#define RAINCOLS (MAPW/8+2)
#define RAINROWS (MAPH/8+2)
int rainfall_grid[RAINCOLS][RAINROWS];
void rainfall_surface(void) {
    int x,y,i,dx,dy,w,sum,weights;
    for(x=0;x<RAINCOLS;x++) { for(y=0;y<RAINROWS;y++) {
        sum=weights=0;
        for(i=0;i<REGIONS;i++) {
            dx=x*8-map_spots[2*i];dy=y*8-map_spots[2*i+1];
            w=100000/(80+dx*dx+dy*dy);
            sum+=w*weather.rain[region_table[i].section];weights+=w;
        }
        rainfall_grid[x][y]=sum/bigger(1,weights);
    } }
}
void map_polygon(const int* xy,const int* ring,int count,unsigned int color,int striped);
int map_line(int x_0,int y_0,int x_1,int y_1,int width,int dash,int step,unsigned int color);

/* ═══ what's drawn on the map ═══════════════════════════════════════════ */

/*
The Culture map, the cities, and the small islands.
- A settlement is an oval on the map that belongs to a group. It starts at one size, grows, and can shrink again later.
  The first one in the list that covers a spot wins, so French Louisiana comes before everything around it.
- Everywhere else is Indian land until the frontier gets there, and then it's British.
- Cities are circles. A bigger circle is more people. The numbers go by the real count every 30 years or so.
*/

#define GRPINDIAN 0
#define GRPGERMAN 1
#define GRPFRENCH 2
#define GRPSPANISH 3
#define GRPMORMON 4
#define GRPBRITISH 5
#define GRPIRISH 6
#define GRPAFRICAN 7
#define GRPNORDIC 8
#define GRPCHINESE 9
#define GROUPS 10
const unsigned int groups[GROUPS]={
    GOLD,BROWN,CYAN,ORANGE,MAGENTA,COLRGB(210,45,45),COLRGB(120,235,90),BLACK,COLRGB(170,190,255),YELLOW
};
const char* group_names[GROUPS]={ "Indian","German","French","Spanish","Mormon","British","Irish","African","Nordic","Chinese" };

struct settlement {
    int group;
    int x,y,wide,high;       /* the middle, and how far it goes each way */
    int start,grown;         /* the years it starts and stops growing */
    int size_1,size_2;       /* how big it is then, in percent */
    int fade,gone,size_3;    /* the years it starts and stops shrinking, and how big it is after that. fade 0 is never */
};

const struct settlement settlements[]={
    /* French: Louisiana, the posts up the river, and Quebec */
    { GRPFRENCH,247,218,25,13,1700,1800,60,100,1890,1920,80 },
    { GRPFRENCH,236,208,13,9,1720,1800,60,100,1840,1870,0 },
    { GRPFRENCH,252,149,11,10,1764,1800,70,100,1825,1850,0 },
    { GRPFRENCH,258,165,7,11,1700,1800,80,100,1815,1842,0 },
    { GRPFRENCH,257,181,6,10,1700,1800,80,100,1815,1842,0 },
    { GRPFRENCH,252,197,6,11,1700,1800,80,100,1815,1842,0 },
    { GRPFRENCH,273,146,6,5,1732,1800,80,100,1815,1835,0 },
    { GRPFRENCH,300,106,7,7,1701,1800,80,100,1820,1840,0 },
    { GRPFRENCH,262,92,7,7,1745,1800,80,100,1825,1845,0 },
    { GRPFRENCH,365,48,38,26,1700,1800,80,100,0,0,0 },
    { GRPFRENCH,375,66,9,9,1850,1900,30,100,0,0,0 },
    /* African: the plantation country, from the Chesapeake around to east Texas, but not Louisiana */
    { GRPAFRICAN,345,152,9,11,1700,1800,60,100,0,0,0 },
    { GRPAFRICAN,343,168,11,8,1720,1810,50,100,0,0,0 },
    { GRPAFRICAN,332,189,12,9,1700,1800,70,100,0,0,0 },
    { GRPAFRICAN,322,199,10,8,1750,1820,50,100,0,0,0 },
    { GRPAFRICAN,306,199,14,6,1795,1835,20,100,0,0,0 },
    { GRPAFRICAN,287,204,13,6,1812,1845,15,100,0,0,0 },
    { GRPAFRICAN,269,199,9,7,1812,1850,15,100,0,0,0 },
    { GRPAFRICAN,254,197,5,8,1795,1840,30,100,0,0,0 },
    { GRPAFRICAN,253,185,8,10,1825,1870,15,100,0,0,0 },
    { GRPAFRICAN,316,214,10,4,1825,1850,20,100,0,0,0 },
    { GRPAFRICAN,221,211,9,10,1830,1865,15,100,0,0,0 },
    /* Mormons, in Utah and wherever a second party went */
    { GRPMORMON,103,128,17,24,1847,1880,20,100,0,0,0 },
    /* Spanish: New Mexico, south Texas, the California missions and Florida */
    { GRPSPANISH,139,178,13,20,1700,1800,80,100,0,0,0 },
    { GRPSPANISH,186,246,14,13,1750,1800,70,100,0,0,0 },
    { GRPSPANISH,190,232,8,6,1720,1800,80,100,1840,1870,0 },
    { GRPSPANISH,97,206,10,9,1750,1800,60,90,0,0,0 },
    { GRPSPANISH,29,143,6,12,1770,1800,50,100,1848,1870,0 },
    { GRPSPANISH,45,170,12,10,1770,1800,60,100,1870,1895,40 },
    { GRPSPANISH,330,220,6,8,1700,1800,80,90,1819,1830,0 },
    /* Germans: Pennsylvania first, then the Ohio valley, the lakes, Missouri and Texas */
    { GRPGERMAN,346,119,11,8,1700,1800,60,100,0,0,0 },
    { GRPGERMAN,296,134,11,11,1815,1850,15,100,0,0,0 },
    { GRPGERMAN,263,101,12,13,1838,1865,15,100,0,0,0 },
    { GRPGERMAN,238,146,14,7,1834,1860,15,100,0,0,0 },
    { GRPGERMAN,246,121,16,10,1845,1875,15,100,0,0,0 },
    { GRPGERMAN,189,227,8,6,1844,1865,30,100,0,0,0 },
    { GRPGERMAN,198,122,17,11,1868,1890,15,100,0,0,0 },
    { GRPGERMAN,176,74,13,9,1875,1895,20,100,0,0,0 },
    /* Irish: the cities the ships went to, and the canals and railroads they dug */
    { GRPIRISH,378,94,10,8,1820,1855,20,100,0,0,0 },
    { GRPIRISH,363,108,6,8,1820,1855,20,100,0,0,0 },
    { GRPIRISH,345,97,16,5,1822,1855,20,100,0,0,0 },
    { GRPIRISH,270,118,7,6,1838,1860,30,100,0,0,0 },
    { GRPIRISH,113,72,6,6,1880,1895,30,100,0,0,0 },
    /* Swedes and Norwegians */
    { GRPNORDIC,226,84,18,16,1850,1885,10,100,0,0,0 },
    { GRPNORDIC,197,72,11,15,1870,1895,20,100,0,0,0 },
    { GRPCHINESE,29,130,8,7,1850,1870,30,100,1882,1915,50 },
    /* nations that kept some of their land after the frontier went by */
    { GRPINDIAN,207,177,18,10,1700,1800,100,100,1889,1910,60 },
    { GRPINDIAN,112,170,14,11,1700,1800,100,100,0,0,0 },
    { GRPINDIAN,172,92,16,9,1700,1800,150,150,1868,1890,80 },
    { GRPINDIAN,108,62,10,7,1700,1800,150,150,1880,1900,80 },
    { GRPINDIAN,292,190,20,12,1700,1800,120,110,1815,1839,0 },
    { GRPINDIAN,268,194,15,16,1700,1800,120,110,1815,1835,0 },
    { GRPINDIAN,337,240,16,26,1700,1800,100,100,1819,1845,20 },
    /* the far west fills in from the ocean */
    { GRPBRITISH,41,66,11,18,1842,1870,20,130,0,0,0 },
    { GRPBRITISH,37,125,17,40,1848,1875,20,120,0,0,0 },
    { GRPBRITISH,50,165,18,18,1868,1900,20,130,0,0,0 },
    { GRPBRITISH,147,137,10,13,1858,1880,20,120,0,0,0 },
    { GRPBRITISH,214,218,24,18,1822,1850,15,110,0,0,0 }
};
#define SETTLEMENTS ((int)(sizeof(settlements)/sizeof(settlements[0])))

/* how big a settlement is in a year, in percent */
int settlement_size(const struct settlement* s,int year) {
    int size;
    if (year<s->start) { return 0; }
    if (year>=s->grown) { size=s->size_2; }
    else { size=s->size_1+(s->size_2-s->size_1)*(year-s->start)/bigger(s->grown-s->start,1); }
    if (s->fade&&year>s->fade) { size+=(s->size_3-size)*(smaller(year,s->gone)-s->fade)/bigger(s->gone-s->fade,1); }
    return size;
}

/* up and down and up again, so the edges wander like real ones */
int wander(int at,int length,int most) {
    at=(at%(2*length)+2*length)%(2*length);
    return most*(at<length?at:2*length-at)/length-most/2;
}

int settlement_sizes[SETTLEMENTS]; /* worked out once a map */
void settle(int year) {
    int n;
    for (n=0;n<SETTLEMENTS;n++) { settlement_sizes[n]=settlement_size(&settlements[n],year); }
}

/* the group that lives at a spot on the map */
int group_at(int x,int y,int year) {
    int n,dx,dy,size,u,v,frontier;
    u=x+wander(y,7,4)+wander(y+3,17,5);v=y+wander(x,6,4)+wander(x+5,19,5);
    for (n=0;n<SETTLEMENTS;n++) {
        const struct settlement *s=&settlements[n];
        size=settlement_sizes[n];
        if (size<=0) { continue; }
        dx=(u-s->x)*100/s->wide;dy=(v-s->y)*100/s->high;
        if (dx*dx+dy*dy<=size*size) { return s->group; }
    }
    if (year>=1846&&nation.settlement_route==ROUTEWISCONSIN&&abs_val(u-245)+abs_val(v-100)<smaller(15,4+(year-1846)/3)) { return GRPMORMON; }
    if (year>=1846&&nation.settlement_route==ROUTEMEXICO&&abs_val(u-148)+abs_val(v-259)<smaller(18,5+(year-1846)/3)) { return GRPMORMON; }
    /* the plains fill in with French farmers if France or Louisiana kept them */
    if (french_land(REGIA)&&abs_val(u-215)+abs_val(v-150)<smaller(58,10+(year-1800)/2)) { return GRPFRENCH; }
    if (v>=211&&u<196) { return GRPSPANISH; }
    if (v>=232&&u<222) { return GRPSPANISH; }
    if (y>=270&&x>=300) { return GRPSPANISH; } /* Cuba */
    /* the frontier goes down the Ohio River first, and up north last */
    frontier=302-(year-1800)*2;
    if (v>138&&v<176) { frontier-=16; }
    if (v<118) { frontier+=keep_between((118-v)/3,0,14); }
    if (v<66) { frontier+=60; }
    frontier=bigger(frontier,70);
    return (u<frontier)?GRPINDIAN:GRPBRITISH;
}

/* ─── cities ────────────────────────────────────────────────────── */

#define CITYYEARS 5
#define CITIES 39
const int city_years[CITYYEARS]={ 1800,1830,1860,1890,1920 };
struct city { const char* name;int x,y,people[CITYYEARS]; }; /* thousands of people */
/* Begin comma spacing override so lots of rows fit on a line */
const struct city cities[CITIES]={
    { "New York",364,112, { 60,240,1170,2500,5620 } },
    { "Philadelphia",358,121, { 62,160,565,1050,1820 } },
    { "Boston",380,92, { 25,61,178,450,750 } },
    { "Baltimore",349,129, { 27,81,212,434,734 } },
    { "Charleston",336,193, { 19,30,41,55,68 } },
    { "New Orleans",260,228, { 8,46,169,242,387 } },
    { "Cincinnati",294,140, { 1,25,161,297,401 } },
    { "Louisville",286,149, { 0,10,68,161,235 } },
    { "St. Louis",254,148, { 1,6,161,452,773 } },
    { "Chicago",270,116, { 0,0,112,1100,2700 } },
    { "Detroit",301,108, { 1,2,46,206,994 } },
    { "Cleveland",311,115, { 0,1,43,261,797 } },
    { "Pittsburgh",324,123, { 2,15,78,344,588 } },
    { "Buffalo",328,99, { 0,9,81,256,507 } },
    { "Milwaukee",267,106, { 0,0,45,204,457 } },
    { "Minneapolis",231,90, { 0,0,6,298,615 } },
    { "Kansas City",223,144, { 0,0,4,171,425 } },
    { "Omaha",213,124, { 0,0,2,140,192 } },
    { "Denver",150,136, { 0,0,5,107,256 } },
    { "San Francisco",24,131, { 0,0,57,299,507 } },
    { "Los Angeles",46,172, { 0,1,4,50,577 } },
    { "Seattle",50,43, { 0,0,0,43,315 } },
    { "Portland",43,61, { 0,0,3,46,258 } },
    { "Salt Lake City",103,120, { 0,0,8,45,118 } },
    { "Atlanta",301,189, { 0,0,10,66,200 } },
    { "Memphis",257,180, { 0,1,23,64,162 } },
    { "Richmond",347,146, { 6,16,38,81,172 } },
    { "Savannah",328,201, { 5,7,22,43,83 } },
    { "Mobile",276,220, { 0,3,29,31,61 } },
    { "San Antonio",193,234, { 2,2,8,38,161 } },
    { "Houston",218,231, { 0,0,5,28,138 } },
    { "Santa Fe",139,172, { 5,5,5,6,7 } },
    { "Montreal",357,68, { 9,27,90,217,618 } },
    { "Quebec",368,53, { 8,20,51,63,95 } },
    { "Toronto",323,93, { 0,3,45,181,522 } },
    { "Havana",330,284, { 51,94,196,200,364 } },
    { "Washington",347,133, { 8,19,61,189,438 } },
    { "Nashville",281,169, { 0,6,17,76,118 } },
    { "Birmingham",283,193, { 0,0,0,26,179 } }
};
/* End comma spacing override */

/* thousands of people in a city in a year, on a line between the years it was counted */
int city_people(const struct city* city,int year) {
    int n;
    if (year<=city_years[0]) { return city->people[0]; }
    for (n=1;n<CITYYEARS;n++) {
        if (year<=city_years[n]) {
            return city->people[n-1]+(city->people[n]-city->people[n-1])*(year-city_years[n-1])/(city_years[n]-city_years[n-1]);
        }
    }
    return city->people[CITYYEARS-1];
}

int root(int value) {
    int n=0;
    while ((n+1)*(n+1)<=value) { n++; }
    return n;
}

int city_radius(int people) { return keep_between(1+root(people)/6,2,12); }

/* a name with a dark edge, so it can be read over any color */
void map_label(int x,int y,const char* text,unsigned int color,unsigned int edge) {
    gfx_draw_raw(x-1,y,text,edge);gfx_draw_raw(x+1,y,text,edge);
    gfx_draw_raw(x,y-1,text,edge);gfx_draw_raw(x,y+1,text,edge);
    gfx_draw_raw(x,y,text,color);
}

void draw_cities(int year) {
    int order[CITIES],n,i,swap,x,y,r,people,width;
    char text[80];
    for (n=0;n<CITIES;n++) {
        order[n]=n;
        for (i=n;i>0&&city_people(&cities[order[i-1]],year)<city_people(&cities[order[i]],year);i--) { swap=order[i];order[i]=order[i-1];order[i-1]=swap; }
    }
    for (n=0;n<CITIES;n++) {
        const struct city *city=&cities[order[n]];
        people=city_people(city,year);
        if (people<=0) { continue; }
        r=city_radius(people);x=GRAPHLEFT+city->x;y=GRAPHTOP+city->y;
        for (i=-r;i<=r;i++) { width=root(r*r-i*i);gfx_hline(x-width,x+width,y+i,WHITE); }
        gfx_circle(x,y,r,BLACK);gfx_circle(x,y,r+1,WHITE);
        text[0]='\0';text_add(text,"About ");text_add_int(text,people);text_add(text,",000 people in ");text_add_int(text,year);text_add(text,".");
        add_tip(x-r-3,y-r-3,2*r+7,2*r+7,city->name,text);
    }
}

/* ─── the ocean ─────────────────────────────────────────────────── */

/* small islands in map pixels, in coastline order. -1 ends one */
const int island_points[]={
    /* the Bahamas: Grand Bahama, Abaco, Andros, New Providence, Eleuthera, Exuma, Long Island and Inagua */
    357,244,362,244,364,246,358,247,-1,
    366,241,370,244,371,250,369,248,368,244,-1,
    363,259,367,261,369,266,370,271,366,270,364,265,-1,
    371,259,374,259,374,261,371,261,-1,
    375,253,377,254,379,259,381,262,379,261,376,257,-1,
    377,264,380,267,382,270,379,268,-1,
    384,262,386,264,389,268,386,266,-1,
    396,279,401,277,403,280,398,282,-1,
    /* the Florida Keys */
    333,270,336,269,336,271,333,272,-1,338,268,341,266,342,268,339,269,-1,343,264,345,262,346,264,344,265,-1,
    /* Vancouver Island, and the Channel Islands off California */
    24,6,28,8,34,18,40,26,45,33,42,34,36,30,29,20,25,13,-1,
    32,169,35,168,36,171,33,171,-1,41,177,45,177,45,180,42,179,-1,
    /* Guadalupe, off Baja California */
    33,215,36,216,36,220,34,220,-1,
    /* Nantucket and Martha's Vineyard */
    388,99,391,99,391,101,388,101,-1,383,100,386,99,386,101,383,102,-1
};

/* the British islands stay British, the Keys are Florida's and the rest go with the coast next door */
void draw_islands(int layer) {
    int first=0,n,i,j,count,total=(int)(sizeof(island_points)/sizeof(island_points[0])),number=0;
    unsigned int fill;
    for (n=0;n<total;n++) {
        if (island_points[n]!=-1) { continue; }
        count=(n-first)/2;
        fill=LANDGREEN;
        if (layer==2) { fill=groups[number<8?GRPAFRICAN:number==13?GRPSPANISH:group_at(island_points[first],island_points[first+1],overlay_year)]; }
        overlay=(layer==1||layer==3)?layer:0;
        map_polygon(island_points+first,NULL,count,fill,0);
        overlay=0;
        for (i=0;i<count;i++) {
            j=(i+1)%count;
            map_line(island_points[first+i*2],island_points[first+i*2+1],island_points[first+j*2],island_points[first+j*2+1],1,0,0,layer==2?WHITE:COASTGREEN);
        }
        first=n+1;number++;
    }
    add_tip(GRAPHLEFT+352,GRAPHTOP+238,56,46,"The Bahamas","British islands on the way to Cuba. Wreckers live off the ships that hit the reefs, and smugglers love a war.");
    gfx_draw_raw(GRAPHLEFT+353,GRAPHTOP+228,"Bahamas",GOLD);
}

/* a ship under sail, or a steamer once there are steamers */
void draw_ship(int x,int y,int steam) {
    x+=GRAPHLEFT;y+=GRAPHTOP;
    gfx_hline(x-5,x+5,y,WHITE);gfx_hline(x-4,x+4,y+1,BROWN);gfx_hline(x-3,x+3,y+2,BROWN);
    if (steam) { gfx_rect_fill(x-3,y-2,7,2,WHITE);gfx_rect_fill(x-1,y-6,3,4,RED);gfx_rect_fill(x-4,y-8,3,2,GRAY);gfx_rect_fill(x-7,y-10,3,2,GRAY);return; }
    gfx_vline(x,y-9,y-1,BROWN);
    gfx_line(x-1,y-8,x-5,y-2,WHITE);gfx_hline(x-5,x-1,y-2,WHITE);gfx_line(x+1,y-8,x+4,y-2,WHITE);gfx_hline(x+1,x+4,y-2,WHITE);
}

void draw_whale(int x,int y) {
    x+=GRAPHLEFT;y+=GRAPHTOP;
    gfx_rect_fill(x-5,y,9,3,GRAY);gfx_hline(x-4,x+2,y-1,GRAY);gfx_line(x+4,y+1,x+7,y-2,GRAY);gfx_line(x+7,y-2,x+9,y-1,GRAY);
    gfx_vline(x-3,y-5,y-2,CYAN);gfx_put_pixel(x-4,y-5,CYAN);gfx_put_pixel(x-2,y-5,CYAN);
    add_tip(x-7,y-7,18,12,"A whale","Whale oil lights the lamps until kerosene gets cheap.");
}

void draw_ocean(int year,int layer) {
    const unsigned int sea=COLRGB(95,125,205);
    draw_islands(layer);
    if (layer!=1) {
        gfx_draw_raw(GRAPHLEFT+4,GRAPHTOP+196,"Pacific",sea);gfx_draw_raw(GRAPHLEFT+4,GRAPHTOP+206,"Ocean",sea);
        gfx_draw_raw(GRAPHLEFT+350,GRAPHTOP+206,"Atlantic",sea);gfx_draw_raw(GRAPHLEFT+350,GRAPHTOP+216,"Ocean",sea);
        gfx_draw_raw(GRAPHLEFT+238,GRAPHTOP+248,"Gulf of",sea);gfx_draw_raw(GRAPHLEFT+238,GRAPHTOP+258,"Mexico",sea);
        draw_ship(12,150,year>=1850);draw_ship(399,150,year>=1838);draw_ship(306,258,year>=1845);draw_ship(380,190,year>=1870);
        if (year<1900) { draw_whale(14,240);draw_whale(405,118); }
    }
}

/* ═══ weather on the map ════════════════════════════════════════════════ */

/*
The picture under the weather map: the country cut open from the Pacific to the Atlantic, with how high and how warm
everything is. Air rains itself out going over the mountains and comes down dry on the Plains. A dry year is a hot one,
so the numbers move with this year's rain.
*/

#define SKYTOP 442
#define SKYBOTTOM 532
#define CUTW 412
#define SEALEVEL 522
#define CUTPOINTS 13
#define CUTROCK 17    /* anything this high is bare rock */
/* how far across and how high */
/* Begin comma spacing override so lots of rows fit on a line */
const int cut_points[CUTPOINTS][2]={
    { 0,-3 }, { 30,-3 }, { 42,5 }, { 58,5 }, { 82,40 }, { 100,14 }, { 134,14 }, { 171,56 }, { 204,16 }, { 262,4 }, { 312,6 }, { 345,26 }, { 380,-3 }
};
/* End comma spacing override */
#define CUTPLACES 10
struct cut_place { const char* name;int x;int area;int temp;const char* about; };
const struct cut_place cut_places[CUTPLACES]={
    { "Pacific",14,4,56,"The sea hardly changes, so the coast is mild all year." },
    { "Valley",54,4,62,"California's Central Valley. Warm and flat, with all its water coming down from the mountains." },
    { "Sierra",82,4,38,"The Sierra Nevada. Snow here is next summer's water in the valley." },
    { "Desert",122,4,52,"The Great Basin. The mountains on both sides take the rain." },
    { "Rockies",171,4,30,"The top of the country. Air cools about 4 degrees for every 1000 feet it climbs." },
    { "Plains",222,3,53,"The mountains wring the air out before it gets here, so the Plains are dry." },
    { "Prairie",264,2,54,"Wet air from the Gulf meets cold air from Canada here. That's where the storms and the good corn come from." },
    { "Ohio",306,2,53,"Plenty of rain and a long summer." },
    { "Hills",345,1,46,"The Appalachians. Low and green, and a few degrees cooler." },
    { "Atlantic",386,1,57,"The Gulf Stream brings warm water up the coast." }
};

/* degrees warmer than usual this year. Dry years are hot ones, and El Nino makes for a mild winter up north */
int warmer(int area) {
    int hot=(100-weather.rain[area])/8;
    if (weather.enso>=ENSOON&&area!=AREADEEP) { hot+=2; }
    if (weather.enso<=-ENSOON) { hot-=1; }
    return keep_between(hot,-6,9);
}

unsigned int temp_color(int temp) {
    if (temp<36) { return COLRGB(150,190,255); }
    if (temp<48) { return CYAN; }
    if (temp<56) { return WHITE; }
    if (temp<66) { return YELLOW; }
    if (temp<74) { return ORANGE; }
    return COLRGB(255,90,70);
}

int cut_height(int x) {
    int n,height;
    for (n=1;n<CUTPOINTS&&x>=cut_points[n][0];n++) { }
    if (n==CUTPOINTS) { return cut_points[CUTPOINTS-1][1]; }
    height=cut_points[n-1][1]+(cut_points[n][1]-cut_points[n-1][1])*(x-cut_points[n-1][0])/(cut_points[n][0]-cut_points[n-1][0]);
    return height;
}

/* straight lines through some points, 2 wide, with a point on the end */
void line_arrow(const int* xy,int count,unsigned int color) {
    int n,t,k,x=xy[2*count-2],y=xy[2*count-1],dx=x-xy[2*count-4],dy=y-xy[2*count-3];
    for (n=1;n<count;n++) {
        gfx_line(xy[2*n-2],xy[2*n-1],xy[2*n],xy[2*n+1],color);
        gfx_line(xy[2*n-2],xy[2*n-1]+1,xy[2*n],xy[2*n+1]+1,color);
    }
    /* the head points the way the last line was going */
    k=bigger(root(dx*dx+dy*dy),1);
    dx=dx*8/k;dy=dy*8/k;
    for (t=-4;t<=4;t++) { gfx_line(x,y,x-dx-dy*t/8,y-dy+dx*t/8,color); }
}

void temp_label(int x,int y,int temp) {
    char text[8];
    text[0]='\0';text_add_int(text,temp);text_add(text,"F");
    map_label(x-4*(int)my_strlen(text),y,text,temp_color(temp),BLACK);
}

void country_cut() {
    int x,h,n,left=GRAPHLEFT,area;
    char text[TIPTEXT];
    gfx_rect_fill(left,SKYTOP,CUTW,SKYBOTTOM-SKYTOP,NAVY);
    for (x=0;x<CUTW;x++) {
        h=cut_height(x);
        gfx_vline(left+x,SEALEVEL-h,SKYBOTTOM-1,h<0?BLUE:h>=CUTROCK&&x<240?GRAY:LANDGREEN);
    }
    gfx_rect(left-1,SKYTOP-1,CUTW+2,SKYBOTTOM-SKYTOP+2,GRAY);
    for (n=0;n<CUTPLACES;n++) {
        area=cut_places[n].area;x=cut_places[n].x;
        h=cut_height(x);
        temp_label(left+x,keep_between(SEALEVEL-h-12,SKYTOP+2,SKYBOTTOM-12),cut_places[n].temp+warmer(area));
        /* every other name goes a row down so they fit */
        gfx_draw_raw(left+keep_between(x-4*(int)my_strlen(cut_places[n].name),0,CUTW-8*(int)my_strlen(cut_places[n].name)),SKYBOTTOM+4+(n%2)*10,cut_places[n].name,WHITE);
        text[0]='\0';text_add(text,cut_places[n].about);text_add(text," This year ");text_add_int(text,cut_places[n].temp+warmer(area));
        text_add(text,"F, usually ");text_add_int(text,cut_places[n].temp);text_add(text,"F. Rain ");text_add_int(text,weather.rain[area]);text_add(text,"% of normal.");
        add_tip(left+x-18,SKYTOP,36,SKYBOTTOM-SKYTOP+22,cut_places[n].name,text);
    }
}

/* a few temperatures on the big map too: where, how warm in a normal year, and the weather area it goes with */
#define MAPTEMPS 19
/* Begin comma spacing override so lots of rows fit on a line */
const int map_temps[MAPTEMPS][4]={
    { 52,50,51,4 }, { 24,120,57,4 }, { 58,176,64,4 }, { 76,112,49,4 }, { 122,78,40,4 }, { 112,150,50,4 }, { 90,196,71,4 }, { 152,118,46,4 },
    { 180,62,41,3 }, { 186,112,49,3 }, { 190,168,59,3 }, { 196,216,68,3 }, { 238,82,43,2 }, { 252,128,52,2 }, { 252,204,66,7 }, { 308,178,61,7 },
    { 336,228,73,7 }, { 338,110,49,1 }, { 376,78,45,0 }
};
/* End comma spacing override */
void map_climate() {
    static const int westerly[]={ 2,82,78,74 };
    static const int dry[]={ 126,94,204,92 };
    static const int gulf_air[]={ 232,262,262,150 };
    static const int arctic_air[]={ 196,6,222,64 };
    static const int stream[]={ 352,238,360,176,408,128 };
    const int* arrows[5];
    int counts[5],n,i,path[6];
    unsigned int colors[5];
    arrows[0]=westerly;counts[0]=2;colors[0]=CYAN;arrows[1]=dry;counts[1]=2;colors[1]=GOLD;
    arrows[2]=gulf_air;counts[2]=2;colors[2]=ORANGE;arrows[3]=arctic_air;counts[3]=2;colors[3]=WHITE;arrows[4]=stream;counts[4]=3;colors[4]=ORANGE;
    for (n=0;n<5;n++) {
        /* a dark one under it so it shows up on every color */
        for (i=0;i<counts[n];i++) { path[2*i]=GRAPHLEFT+arrows[n][2*i]+1;path[2*i+1]=GRAPHTOP+arrows[n][2*i+1]+1; }
        line_arrow(path,counts[n],BLACK);
        for (i=0;i<counts[n];i++) { path[2*i]--;path[2*i+1]--; }
        line_arrow(path,counts[n],colors[n]);
    }
    add_tip(GRAPHLEFT+2,GRAPHTOP+68,78,20,"Wet Pacific air","It rains on the coast and in the mountains.");
    add_tip(GRAPHLEFT+126,GRAPHTOP+82,80,18,"Dry air","The mountains already took its rain.");
    add_tip(GRAPHLEFT+226,GRAPHTOP+150,34,112,"Warm Gulf air","It brings most of the Midwest's rain.");
    add_tip(GRAPHLEFT+196,GRAPHTOP+4,28,60,"Arctic air","Cold and dry, down from Canada. It makes blizzards in winter and storms in spring.");
    add_tip(GRAPHLEFT+346,GRAPHTOP+126,62,112,"The Gulf Stream","Warm water going up the coast. Ships ride it to Europe.");
    for (n=0;n<MAPTEMPS;n++) { temp_label(GRAPHLEFT+map_temps[n][0],GRAPHTOP+map_temps[n][1],map_temps[n][2]+warmer(map_temps[n][3])); }
}

/* ═══ the Nation tab ════════════════════════════════════════════════════ */

unsigned int trade_overlay(int x,int y);
unsigned int map_overlay(int x,int y) {
    int u=x+wander(y,31,14)+wander(y+x,9,6);
    int year=overlay_year,zone,i=x/8,j=y/8,a=x%8,b=y%8;
    if (overlay==2) {
        return groups[group_at(x,y,year)];
    }
    if (overlay==3) { return trade_overlay(x,y); }
    zone=((rainfall_grid[i][j]*(8-a)+rainfall_grid[i+1][j]*a)*(8-b)+
          (rainfall_grid[i][j+1]*(8-a)+rainfall_grid[i+1][j+1]*a)*b)/64;
    zone+=keep_between(19-abs_val(u-70),0,19)-keep_between(24-abs_val(u-123),0,24);
    return rain_colors[zone<55?0:zone<75?1:zone<90?2:zone<115?3:zone<135?4:5];
}
/* Land from the mainland tables uses an index ring. Small islands can
   supply their projected coordinates directly, in coastline order. */
void map_polygon(const int* xy,const int* ring,int count,unsigned int color,int striped) {
    int top=MAPH,bottom=0,n,next,cut[MAPCUTS],cuts,i,j,x,y,x_0,y_0,x_1,y_1,swap,left,right;
    for (n=0;n<count;n++) {
        y=xy[2*(ring?ring[n]:n)+1];top=smaller(top,y);bottom=bigger(bottom,y);
    }
    for (y=bigger(top,0);y<smaller(bottom,MAPH);y++) {
        cuts=0;
        for (n=0;n<count&&cuts<MAPCUTS;n++) {
            next=(n+1)%count;
            i=2*(ring?ring[n]:n);j=2*(ring?ring[next]:next);
            x_0=xy[i];y_0=xy[i+1];x_1=xy[j];y_1=xy[j+1];
            if (y_0>y_1) { swap=x_0;x_0=x_1;x_1=swap;swap=y_0;y_0=y_1;y_1=swap; }
            if (y<y_0||y>=y_1) { continue; }
            /* the first pixel whose middle is right of where this side crosses the middle of the row */
            cut[cuts++]=x_0+floor_div((x_1-x_0)*(2*(y-y_0)+1)+(y_1-y_0)-1,2*(y_1-y_0));
        }
        for (i=1;i<cuts;i++) { for (j=i;j>0&&cut[j-1]>cut[j];j--) { swap=cut[j];cut[j]=cut[j-1];cut[j-1]=swap; } }
        for (i=0;i+1<cuts;i+=2) {
            left=bigger(cut[i],0);right=smaller(cut[i+1],MAPW);
            if (overlay) { for(x=left;x<right;x++) { gfx_put_pixel(GRAPHLEFT+x,GRAPHTOP+y,map_overlay(x,y)); } }
            else if (right>left) { gfx_rect_fill(GRAPHLEFT+left,GRAPHTOP+y,right-left,1,color); }
            if (striped) { for (x=left;x<right;x++) { if ((x+y)%6==0) { gfx_put_pixel(GRAPHLEFT+x,GRAPHTOP+y,SLAVEGREEN); } } }
        }
    }
}

/* a straight line from point to point. dash is 0 for a whole line or how long the dashes are, and step keeps counting
along a chain so the dashes don't start over at every point. A line 2 wide gets a second line next to it */
int map_line(int x_0,int y_0,int x_1,int y_1,int width,int dash,int step,unsigned int color) {
    int delta_x=abs_val(x_1-x_0),delta_y=-abs_val(y_1-y_0);
    int step_x=(x_0<x_1)?1:-1,step_y=(y_0<y_1)?1:-1;
    int err=delta_x+delta_y,err_2,steep=delta_x<-delta_y;
    while (1) {
        if (dash==0||(step/dash)%2==0) {
            map_pixel(x_0,y_0,color);
            if (width>1) { map_pixel(x_0+(steep?1:0),y_0+(steep?0:1),color); }
        }
        if (x_0==x_1&&y_0==y_1) { break; }
        step++;
        err_2=2*err;
        if (err_2>=delta_y) { err+=delta_y;x_0+=step_x; }
        if (err_2<=delta_x) { err+=delta_x;y_0+=step_y; }
    }
    return step;
}

void map_chain_line(const struct map_chain* chain,int width,int dash,unsigned int color) {
    int n,step=0;
    const int* points=map_chain_points+chain->first;
    for (n=0;n+1<chain->count;n++) {
        step=map_line(map_x(points[n]),map_y(points[n]),map_x(points[n+1]),map_y(points[n+1]),width,dash,step,color);
    }
}

int map_look(int region) {
    return (nation.part_of[region]!=NOREGION)?nation.part_of[region]:region;
}

#define QUEBECOWNER OWNERS  /* not one of politics.c's owners: Quebec on its own */
#define MAPOWNERS (OWNERS+1)
#define MAPNORTHOREGON -6
#define MAPCSAMEXICO -7
#define MAPUSMEXICO -8
int piece_province(int piece);

/* the region a piece of land is in. The Upper Peninsula, the Eastern Shore, Utah's corner and west Texas can end up in the
state next door, south Texas and the desert south of the Gila in Mexico, and Baja California in the US */
int piece_square(int piece) {
    if (piece<0) { return MAPSEA; }
    if (nation.happened[THINGTAMAULIPAS]&&piece_province(piece)==MAPTAMAULIPAS) { return MAPCSAMEXICO; }
    if (nation.happened[THINGMONTERREY]&&(piece_province(piece)==14||piece_province(piece)==15)) { return MAPCSAMEXICO; }
    if (map_pieces[piece].square==MAPMEXICO&&piece_province(piece)>=0&&(nation.happened[THINGNORTHMEXICO]>>piece_province(piece)&1)) { return MAPUSMEXICO; }
    /* The visible Pacific slope of British Columbia lies within the northern claim. */
    if (nation.happened[THINGOREGONNORTH]&&map_pieces[piece].square==MAPCANADA&&map_pieces[piece].province==1) { return MAPNORTHOREGON; }
    if (piece==MAPUPPIECE) { return nation.up_to; }
    if (piece==MAPSHOREPIECE) { return nation.shore_to; }
    if (piece==MAPNUECESPIECE&&nation.nueces) { return MAPMEXICO; }
    if ((piece==MAPGILAAZPIECE||piece==MAPGILANMPIECE)&&nation.gila_mexico) { return MAPMEXICO; }
    if (piece==MAPNOTCHPIECE&&nation.notch_to==REGUT) { return REGUT; }
    if ((piece==MAPWESTTEXASPIECE&&(nation.texas_cut&1))||(piece==MAPPANHANDLEPIECE&&(nation.texas_cut&2))) { return REGNM; }
    if ((piece==MAPBAJAPIECE||piece==MAPBAJASURPIECE)&&nation.baja) { return REGSO; } /* South California, which is mostly part of California */
    return map_pieces[piece].square;
}

/* which province of Canada or state of Mexico a piece of land is, or -1 for the US. South Texas and the desert south of
the Gila go to the Mexican state next door when they're Mexico's */
int piece_province(int piece) {
    if (piece<0||((piece==MAPBAJAPIECE||piece==MAPBAJASURPIECE)&&nation.baja)) { return -1; }
    if (piece==MAPNUECESPIECE) { return nation.nueces?MAPTAMAULIPAS:-1; }
    if (piece==MAPGILAAZPIECE) { return nation.gila_mexico?MAPSONORA:-1; }
    if (piece==MAPGILANMPIECE) { return nation.gila_mexico?MAPCHIHUAHUA:-1; }
    return map_pieces[piece].province;
}

/* the place a piece of land is in, to know where to draw the inner lines: its state, or its province */
int piece_place(int piece) {
    if (piece<0) { return -1; }
    if (piece_province(piece)>=0) { return REGIONS+piece_province(piece); }
    return map_look(piece_square(piece));
}

/* the color of this year's rain on a piece of land. Nobody keeps the rain in Canada and Mexico, so they get the rain of
the part of the US next door */
unsigned int piece_rain_color(int piece) {
    if (piece_province(piece)>=0) { return rain_color(province_areas[piece_province(piece)]); }
    return (piece_square(piece)>=0)?rain_color(region_table[piece_square(piece)].section):NODATA;
}

int map_owner(int square,int year) {
    if (square==MAPCSAMEXICO) { return OWNERSOUTH; }
    if (square==MAPNORTHOREGON) { return OWNERUS; }
    if (square==MAPUSMEXICO) { return nation.owner[REGTX]==OWNERSOUTH&&(nation.happened[THINGNORTHMEXICO]&MEXTAMAULIPAS)?OWNERSOUTH:OWNERUS; }
    if (square==MAPCANADA||square==MAPMARITIMES) {
        return american_canada()?OWNERUS:(nation.canada==CANADAFREE?OWNERCANADA:OWNERBRITAIN);
    }
    if (square==MAPQUEBEC) {
        if (nation.happened[THINGQUEBEC]) { return QUEBECOWNER; }
        return map_owner(MAPCANADA,year);
    }
    if (square==MAPMEXICO) { return (year>=1821)?OWNERMEXICO:OWNERSPAIN; }
    if (square==MAPSEA) { return -1; }
    return nation.owner[map_look(square)];
}

int map_state(int square) {
    return square>=0&&nation.status[map_look(square)]==STATUSSTATE;
}

int map_fighting(int square) {
    return square>=0&&nation.fighting[square];
}

/* the coast and the lines between the states first, then where the states end, then the countries, then the fighting */
void map_lines(int year) {
    int n,pass,side_1,side_2;
    const struct map_chain* chain;
    for (pass=0;pass<4;pass++) {
        for (n=0;n<MAPCHAINS;n++) {
            chain=&map_chains[n];side_1=piece_square(chain->piece_1);side_2=piece_square(chain->piece_2);
            /* the Upper Peninsula, say, in Wisconsin */
            if (side_1==side_2&&piece_province(chain->piece_1)==piece_province(chain->piece_2)) { continue; }
            if (pass==0&&side_2==MAPSEA) { map_chain_line(chain,1,0,COASTGREEN); }
            /* the lines between the states, and the provinces of Canada and the states of Mexico, whoever has them */
            if (pass==0&&map_state_lines&&side_2!=MAPSEA&&piece_place(chain->piece_1)!=piece_place(chain->piece_2)) { map_chain_line(chain,1,0,STATEGREEN); }
            if (side_2==MAPSEA||map_owner(side_1,year)!=map_owner(side_2,year)) {
                if (pass==2&&side_2!=MAPSEA) { map_chain_line(chain,BORDERWIDTH,0,BLACK); }
            }
            else if (pass==1&&side_1>=0&&side_2>=0&&map_state(side_1)!=map_state(side_2)) { map_chain_line(chain,1,3,BLACK); }
            if (pass==3&&map_fighting(side_1)!=map_fighting(side_2)) { map_chain_line(chain,2,0,RED); }
        }
    }
}

/* a name on the map, centered on a spot, a few words to a line so long names stay near their land */
void map_words(int x_mid,int y_mid,const char* text,unsigned int color) {
    char lines[5][40];
    int count=1,length=0,n=0,word,line,y,lengths[5];
    lines[0][0]='\0';lengths[0]=0;
    while (text[n]!='\0') {
        while (text[n]==' ') { n++; }
        for (word=0;text[n+word]!='\0'&&text[n+word]!=' ';word++) { }
        if (word==0) { break; }
        if (length>0&&length+1+word>MAPLINE&&count<5) { count++;length=0;lines[count-1][0]='\0';lengths[count-1]=0; }
        if (length>0&&length<38) { lines[count-1][length++]=' '; }
        while (word>0) { if (length<39) { lines[count-1][length++]=text[n]; } n++;word--; }
        lines[count-1][length]='\0';lengths[count-1]=length;
    }
    y=keep_between(y_mid-count*5,2,MAPH-count*10-2);
    for (line=0;line<count;line++) {
        int x,top;
        length=lengths[line];
        x=GRAPHLEFT+keep_between(x_mid-length*4,2,MAPW-length*8-2);
        top=GRAPHTOP+y+line*10+1;
        /* Separate the lettering from rivers without hiding the whole area. */
        gfx_draw_raw(x-1,top,lines[line],LANDGREEN);
        gfx_draw_raw(x+1,top,lines[line],LANDGREEN);
        gfx_draw_raw(x,top-1,lines[line],LANDGREEN);
        gfx_draw_raw(x,top+1,lines[line],LANDGREEN);
        gfx_draw_raw(x,top,lines[line],color);
    }
}

/* where to write an owner's name: the middle of the region of theirs closest to the middle of all of it, not counting
your farm's. Canada gets its own spot, and so does Mexico if nothing else is theirs */
int map_owner_spot(int owner,int year,int* x,int* y) {
    int n,sum=0,sum_x=0,sum_y=0,best=-1,far,mid_x,mid_y;
    if (owner==QUEBECOWNER) { *x=QUEBECSPOTX;*y=QUEBECSPOTY;return 1; }
    if (owner==OWNERAFRICA) { *x=270;*y=204;return 1; }
    if (owner==OWNERLOUISIANA&&nation.owner[REGIA]!=OWNERLOUISIANA) { *x=240;*y=225;return 1; }
    if (owner==OWNERSOUTH&&nation.owner[REGMS]==OWNERAFRICA) {
        *x=nation.owner[REGGA]==OWNERSOUTH?320:220;*y=179;return 1;
    }
    if ((owner==OWNERBRITAIN||owner==OWNERCANADA)&&map_owner(MAPCANADA,year)==owner) { *x=CANADASPOTX;*y=CANADASPOTY;return 1; }
    for (n=0;n<REGIONS;n++) {
        if (map_owner(n,year)!=owner) { continue; }
        sum+=map_areas[n];sum_x+=map_spots[n*2]*map_areas[n];sum_y+=map_spots[n*2+1]*map_areas[n];
    }
    if (sum==0) {
        if (owner!=map_owner(MAPMEXICO,year)) { return 0; }
        *x=nation.happened[THINGNORTHMEXICO]?168:MEXICOSPOTX;*y=nation.happened[THINGNORTHMEXICO]?292:MEXICOSPOTY;return 1;
    }
    mid_x=sum_x/sum;mid_y=sum_y/sum;
    for (n=0;n<REGIONS;n++) {
        if (map_owner(n,year)!=owner||n==home_region()) { continue; }
        far=abs_val(map_spots[n*2]-mid_x)+abs_val(map_spots[n*2+1]-mid_y);
        if (best<0||far<best) { best=far;*x=map_spots[n*2];*y=map_spots[n*2+1]; }
    }
    return best>=0;
}

/* the Oregon Country wasn't a country, just land both Britain and the US said was theirs */
const char* map_owner_name(int owner) {
    if (owner==OWNERFRANCE&&nation.happened[THINGLOUISIANA]==1) { return "French Louisiana"; }
    if (owner==OWNERBRITAIN) { return "British North America"; }
    if (owner==OWNEROREGON) { return french_land(REGIA)?"Oregon Country":"Claimed by Britain and the US"; }
    if (owner==QUEBECOWNER) { return "Quebec"; }
    return owner_name(owner);
}

/* rain is 1 for the weather map, which shows this year's rain instead of what's settled */
/* Simplified paths in the same projection as map_xy. Shared endpoints
   keep tributaries joined and follow the existing river borders. */
#define RIVERBLUE COLRGB(83,173,255)
#define RIVERBANK COLRGB(15,61,144)
void map_rivers(void) {
    /* Begin comma spacing override so lots of rows fit on a line */
    static const short paths[][2]={
        /* Mississippi */
        { 218,67 }, { 223,65 }, { 229,69 }, { 225,74 }, { 225,80 }, { 232,85 }, { 234,92 },
        { 240,96 }, { 245,103 }, { 249,112 }, { 253,118 }, { 250,122 }, { 248,126 }, { 245,132 },
        { 245,136 }, { 248,140 }, { 253,145 }, { 254,148 }, { 257,154 }, { 260,160 }, { 263,162 },
        { 261,167 }, { 260,172 }, { 258,176 }, { 257,180 }, { 256,181 }, { 254,186 }, { 251,192 },
        { 250,197 }, { 250,200 }, { 252,207 }, { 249,214 }, { 247,219 }, { 253,219 }, { 255,224 },
        { 260,227 }, { 264,226 }, { 266,229 }, { 269,235 }, { -1,0 },
        /* Missouri */
        { 105,78 }, { 108,73 }, { 107,69 }, { 114,66 }, { 117,60 }, { 126,59 }, { 133,63 },
        { 144,62 }, { 151,58 }, { 161,60 }, { 170,59 }, { 177,62 }, { 181,71 }, { 180,76 },
        { 184,82 }, { 182,89 }, { 186,94 }, { 185,101 }, { 194,104 }, { 200,108 }, { 204,110 },
        { 210,113 }, { 212,118 }, { 213,125 }, { 215,131 }, { 218,136 }, { 219,140 }, { 223,144 },
        { 231,142 }, { 236,146 }, { 241,148 }, { 246,145 }, { 253,145 }, { -1,0 },
        /* Ohio, Allegheny and Monongahela */
        { 332,109 }, { 328,111 }, { 329,116 }, { 325,121 }, { 320,121 }, { 320,127 }, { 319,131 },
        { 315,134 }, { 314,138 }, { 311,140 }, { 309,144 }, { 305,142 }, { 300,143 }, { 297,142 },
        { 294,140 }, { 292,140 }, { 289,144 }, { 286,149 }, { 285,151 }, { 280,152 }, { 274,152 },
        { 270,154 }, { 268,159 }, { 267,161 }, { 263,162 }, { -1,0 },
        { 325,121 }, { 326,126 }, { 323,130 }, { -1,0 },
        /* Illinois, Wabash and Tennessee */
        { 268,116 }, { 264,121 }, { 259,122 }, { 258,128 }, { 254,133 }, { 253,138 }, { 250,142 }, { -1,0 },
        { 288,121 }, { 283,125 }, { 277,126 }, { 273,131 }, { 275,139 }, { 273,146 }, { 270,151 }, { 270,154 }, { -1,0 },
        { 313,163 }, { 308,166 }, { 303,168 }, { 299,175 }, { 293,181 }, { 282,182 }, { 276,180 },
        { 273,175 }, { 275,169 }, { 272,163 }, { 268,159 }, { -1,0 },
        /* Platte, Kansas, Arkansas and Red */
        { 141,107 }, { 149,110 }, { 154,116 }, { 166,119 }, { 178,124 }, { 189,125 }, { 198,121 }, { 212,118 }, { -1,0 },
        { 145,131 }, { 159,128 }, { 166,119 }, { -1,0 },
        { 175,139 }, { 188,142 }, { 197,139 }, { 206,143 }, { 214,142 }, { 223,144 }, { -1,0 },
        { 135,137 }, { 135,147 }, { 144,149 }, { 154,148 }, { 166,152 }, { 180,150 }, { 189,155 },
        { 192,161 }, { 198,165 }, { 205,169 }, { 212,169 }, { 218,175 }, { 225,179 }, { 232,180 },
        { 238,185 }, { 243,184 }, { 251,192 }, { -1,0 },
        { 159,174 }, { 172,178 }, { 183,186 }, { 188,189 }, { 194,191 }, { 202,192 }, { 209,194 },
        { 219,193 }, { 225,195 }, { 230,201 }, { 236,205 }, { 241,214 }, { 247,219 }, { -1,0 },
        /* Columbia and Snake */
        { 95,6 }, { 87,16 }, { 82,27 }, { 76,37 }, { 69,42 }, { 64,40 }, { 62,46 }, { 65,52 },
        { 70,56 }, { 67,63 }, { 63,62 }, { 54,63 }, { 44,61 }, { 43,55 }, { 36,52 }, { -1,0 },
        { 109,89 }, { 106,92 }, { 101,97 }, { 94,96 }, { 86,91 }, { 80,88 }, { 75,83 }, { 75,79 },
        { 78,75 }, { 81,71 }, { 80,66 }, { 75,62 }, { 67,63 }, { -1,0 },
        /* Colorado and Green */
        { 144,129 }, { 139,134 }, { 131,133 }, { 121,137 }, { 114,140 }, { 108,147 }, { 109,152 },
        { 104,158 }, { 100,162 }, { 94,160 }, { 88,164 }, { 81,160 }, { 75,160 }, { 75,167 },
        { 74,169 }, { 76,176 }, { 71,184 }, { 69,190 }, { 70,195 }, { -1,0 },
        { 119,98 }, { 116,109 }, { 118,119 }, { 113,125 }, { 115,131 }, { 114,140 }, { -1,0 },
        /* Rio Grande */
        { 132,151 }, { 138,154 }, { 138,165 }, { 135,172 }, { 132,178 }, { 130,187 }, { 133,195 },
        { 130,206 }, { 133,212 }, { 139,217 }, { 146,216 }, { 151,208 }, { 154,214 }, { 159,215 },
        { 163,218 }, { 167,221 }, { 170,231 }, { 174,234 }, { 179,233 }, { 183,237 }, { 189,241 },
        { 195,243 }, { 198,248 }, { 204,249 }, { -1,0 },
        /* Hudson and St Lawrence */
        { 356,83 }, { 360,87 }, { 359,94 }, { 362,100 }, { 361,106 }, { 364,112 }, { -1,0 },
        { 342,84 }, { 344,82 }, { 347,78 }, { 350,74 }, { 357,70 }, { 360,64 }, { 366,62 },
        { 371,53 }, { 381,45 }, { 387,38 }, { 398,33 }, { -1,0 },
        /* Sacramento and San Joaquin */
        { 34,104 }, { 33,112 }, { 36,119 }, { 35,128 }, { 31,135 }, { 25,139 }, { -1,0 },
        { 47,153 }, { 41,147 }, { 35,145 }, { 31,135 }
    };
    /* End comma spacing override */
    int i,pass;
    for(pass=0;pass<2;pass++) {
        for(i=1;i<(int)(sizeof(paths)/sizeof(paths[0]));i++) {
            if(paths[i-1][0]<0||paths[i][0]<0) { continue; }
            map_line(paths[i-1][0],paths[i-1][1],paths[i][0],paths[i][1],
                     pass?1:2,0,0,pass?RIVERBLUE:RIVERBANK);
        }
    }
}
void river_key(int x,int y) {
    gfx_rect_fill(x,y+3,16,4,RIVERBANK);
    gfx_rect_fill(x,y+3,16,2,RIVERBLUE);
    gfx_draw_raw(x+21,y+1,"Rivers",WHITE);
}

void draw_cuba(int layer) {
    /* Simplified from https://github.com/johan/world.geo.json/blob/master/countries/CUB.geo.json
       Projected at mainland scale, aligned to the Florida coastline. */
    static const int cuba[]={
        332,285,340,284,346,283,355,285,359,288,367,285,371,287,380,291,
        386,294,389,293,395,294,394,296,401,295,409,297,408,300,402,302,
        397,304,390,305,377,308,382,302,378,300,372,301,369,299,366,294,
        361,295,352,294,349,293,337,293,334,292,337,289,328,290,322,295,
        319,296,318,299,313,300,309,300,314,296,315,293,319,290,323,288,
        330,286
    };
    int i,j,count=(int)(sizeof(cuba)/sizeof(cuba[0])/2);
    unsigned int fill=layer==2?groups[3]:LANDGREEN;
    overlay=(layer==1||layer==3)?layer:0;
    map_polygon(cuba,NULL,count,fill,0);
    overlay=0;
    for(i=0;i<count;i++) {
        j=(i+1)%count;
        map_line(cuba[i*2],cuba[i*2+1],cuba[j*2],cuba[j*2+1],1,0,0,COASTGREEN);
    }
    gfx_rect_fill(GRAPHLEFT+327,GRAPHTOP+296,4,3,layer==1?rain_color(SECDEEP):layer==3?trade_overlay(329,297):fill);
    if (layer) { gfx_draw_raw(GRAPHLEFT+274,GRAPHTOP+294,"Cuba",GOLD); }
    else {
        const char* names[]={ "Cuba (Spain)","Free Cuba","Cuba (US)","Cuba (CSA)" };
        const char* name=names[nation.cuba];
        gfx_draw_raw(GRAPHLEFT+308-8*(int)my_strlen(name),GRAPHTOP+294,name,GOLD);
    }
}

void mountain_ranges(void) {
    /* The Rockies, the Cascades, the Sierra and the Appalachians */
    /* Begin comma spacing override so lots of rows fit on a line */
    static const int peaks[][2]={
        { 92,44 }, { 84,58 }, { 99,54 }, { 94,72 }, { 108,75 }, { 114,85 }, { 122,96 }, { 110,100 }, { 131,116 }, { 124,134 },
        { 135,139 }, { 128,152 }, { 141,161 }, { 52,46 }, { 47,69 }, { 44,82 }, { 40,98 }, { 44,112 }, { 52,136 }, { 57,148 },
        { 362,86 }, { 352,100 }, { 345,111 }, { 332,130 }, { 324,140 }, { 311,159 }, { 299,177 }
    };
    /* End comma spacing override */
    int i,j;
    for (i=0;i<(int)(sizeof(peaks)/sizeof(peaks[0]));i++) {
        for (j=0;j<9;j++) { gfx_hline(GRAPHLEFT+peaks[i][0]-j*2/3,GRAPHLEFT+peaks[i][0]+j*2/3,GRAPHTOP+peaks[i][1]-9+j,GRAY); }
    }
}

/* where you are, in a little box so nothing on the map hides it. In a Just Watch game it's the town you're watching */
void town_pin(int down) {
    const int north[6]={ 322,98,208,38,157,30 }; /* Ontario, Manitoba and Saskatchewan, down where the farms are */
    int spot=(home_pick-USHOMES)*2,x=GRAPHLEFT+(home_canada()?north[spot]:map_spots[home_region()*2]);
    int y=GRAPHTOP+down+(home_canada()?north[spot+1]:map_spots[home_region()*2+1]);
    gfx_rect_fill(x-6,y-6,12,12,BLACK);gfx_rect(x-6,y-6,12,12,GOLD);
    gfx_draw_raw(x-4,y-4,"*",GOLD);
}

void map_draw(int year,int rain) {
    int n,square;
    unsigned int color;
    overlay=rain;overlay_year=year;
    if (rain==1) { rainfall_surface(); }
    if (rain==2) { settle(year); }
    gfx_rect_fill(GRAPHLEFT,GRAPHTOP,MAPW,MAPH,NAVY);
    for (n=0;n<MAPPIECES;n++) {
        square=piece_square(n);
        if (rain) { color=piece_rain_color(n); }
        else { color=(square>=0&&nation.status[map_look(square)]==STATUSNATIVE)?WILDGREEN:LANDGREEN; }
        map_polygon(map_xy,map_ring+map_pieces[n].first,map_pieces[n].count,color,
            !rain&&square>=0&&nation.slave[map_look(square)]&&nation.status[map_look(square)]!=STATUSNATIVE);
    }
    if (rain) { map_lines(year); }
    overlay=0;
    if(rain!=2) { mountain_ranges(); }
    map_rivers();
    if (!rain) { map_lines(year); }
    draw_cuba(rain);
    draw_ocean(year,rain);
    if (rain==1) { map_climate(); }
    if (rain==2) { draw_cities(year); }
    if (rain!=3) { town_pin(rain==1?-17:0); }
}

/* the samples under the map */
int map_key_line(int x,int y,int kind,const char* label) {
    if (kind==0) { gfx_rect_fill(x-1,y,16,10,LANDGREEN);gfx_rect_fill(x-1,y+4,16,BORDERWIDTH+1,BLACK); }
    else if (kind==1) { gfx_rect_fill(x-1,y,16,10,LANDGREEN);gfx_rect_fill(x,y+5,3,1,BLACK);gfx_rect_fill(x+6,y+5,3,1,BLACK);gfx_rect_fill(x+12,y+5,3,1,BLACK); }
    else { gfx_rect(x,y,14,10,RED);gfx_rect(x+1,y+1,12,8,RED); }
    return gfx_draw_string(x+18,y+1,label,GRAY)+14;
}

int map_key_box(int x,int y,unsigned int color,int stripes,const char* label) {
    int i,j;
    gfx_rect_fill(x,y,14,10,color);
    if (stripes) { for (j=0;j<10;j++) { for (i=0;i<14;i++) { if ((i+j)%6==0) { gfx_put_pixel(x+i,y+j,SLAVEGREEN); } } } }
    return gfx_draw_string(x+18,y+1,label,GRAY)+14;
}

/* ═══ trade on the map ══════════════════════════════════════════════════ */

/*
Supply & demand on the map. The country is split in 16 parts. Every part makes some of a good and uses some of it, and
merchants haul it from where it's cheap to where it's dear for as long as the difference pays for the trip.
- What a part makes goes by how many people live there that year, what they're good at making, and for crops the rain.
- What it uses goes by its people, and by who makes things out of it: cotton goes where the mills are.
- A trip costs by the mile. It's a lot less by river or sea, it gets cheaper as boats and railroads get here, and a
  border with the Confederacy doubles it.
- Cuba, Canada, Mexico and Europe trade too. The tariff goes on top of whatever gets sold into the country, and an
  embargo or a war stops the ships.
- New York's price is what a good goes for back east everywhere else in the game, so the map never changes your prices.
  It shows where they come from.
*/

#define PLACES 21
#define PLACECUBA 16
#define PLACEPACIFIC 17
#define PLACECANADA 18
#define PLACEMEXICO 19
#define PLACEEUROPE 20
#define OCEANMILES 170    /* Europe is way off the map, so it counts as this many dots away from every port */
#define PLACEUNITS 4000 /* everything the country uses, cut up in this many pieces */
#define HAULSIZE 8      /* pieces a merchant hauls at a time */
#define HAULS 900
#define BARHIGH 58      /* pixels for the tallest bar */
#define MAPICONS 408    /* where the pictures under the map start */
#define MAPICONWIDE 26
#define FARMCAP 3000    /* thousands of people. Past that a part of the country fills up with cities instead of farms */

struct place {
    const char* name;
    int x;
    int y;
    int area;       /* for the rain */
    int people[4];  /* thousands in 1800, 1840, 1880 and 1920 */
    int water;      /* 1 on the sea, 2 on the rivers, 3 both, 4 on the lakes, which a canal joins to both in 1825 */
    int south;
};

/* Begin comma spacing override so lots of rows fit on a line */
const struct place places[PLACES]={
    { "New England",378,84,SECNEWENGLAND, { 1233,2235,4010,7401 },1,0 },
    { "New York",350,98,SECMIDDLE, { 800,2802,6214,13541 },1,0 },
    { "Pennsylvania",336,124,SECMIDDLE, { 1008,2272,5364,10393 },1,0 },
    { "Virginia",334,157,SECUPPER, { 1358,1993,2912,4868 },1,1 },
    { "Georgia and the Carolinas",313,196,SECDEEP, { 508,1340,2810,5548 },1,1 },
    { "Kentucky and Tennessee",287,170,SECUPPER, { 327,1609,3190,4754 },2,1 },
    { "Ohio Valley",300,136,SECNORTHWEST, { 50,2205,5176,8689 },2,0 },
    { "Great Lakes",270,97,SECNORTHWEST, { 5,350,4500,9500 },4,0 },
    { "Upper Mississippi",246,132,SECNORTHWEST, { 3,520,3200,5400 },2,0 },
    { "Missouri and Arkansas",238,172,SECUPPER, { 5,481,2970,5156 },2,1 },
    { "Gulf Coast",258,220,SECDEEP, { 60,1319,3333,5937 },3,1 },
    { "Texas",203,222,SECDEEP, { 3,60,1650,6691 },1,1 },
    { "Great Plains",190,128,SECPLAINS, { 0,1,1580,4344 },0,0 },
    { "Rocky Mountains",135,140,SECWEST, { 0,1,250,2200 },0,0 },
    { "California",52,160,SECWEST, { 1,5,870,3450 },1,0 },
    { "Oregon and Washington",64,72,SECWEST, { 0,1,300,2700 },1,0 },
    { "Cuba",372,298,SECDEEP, { 400,1008,1632,2889 },1,0 },
    { "British Columbia",66,20,SECWEST, { 0,1,50,525 },1,0 },
    { "Ontario and Quebec",322,64,SECNEWENGLAND, { 300,1500,3300,5300 },4,0 },
    { "Northern Mexico",150,262,SECWEST, { 600,900,1800,3200 },0,0 },
    { "Europe",397,166,SECNEWENGLAND, { 1800,4500,9000,9000 },1,0 } /* only the merchants who trade over here */
};
/* End comma spacing override */

/* how good every part of the country is at making a good, 0 to 9 */
const char* place_makes[GOODCOUNT]={
    /* Corn */ "124547949834701021381",
    /* Beans */ "343333373222345331481",
    /* Squash */ "444444555444425322461",
    /* Potatoes */ "785312484211453614825",
    /* Wheat */ "046413766503936803832",
    /* Tomatoes */ "246543533333118141372",
    /* Cotton */ "000195000399001010020",
    /* Peanuts */ "000982000134000020020",
    /* Pumpkins */ "455323767311313221531",
    /* Tobacco */ "202959410300000090230",
    /* Milk */ "896323696422334522824",
    /* Fish */ "954631152163015959524",
    /* Timber */ "655464393462034929922",
    /* Coal */ "009614605211130106118",
    /* Iron */ "138222491330020021337",
    /* Wool */ "654213764416395502635",
    /* Flour */ "266413669613624501633",
    /* Bread */ "555555555555555555555",
    /* Pie */ "555555555555555555555",
    /* Whiskey */ "238319616300001011725",
    /* Clothes */ "898332433311112111529",
    /* Furniture */ "465533694311112321525",
    /* Tools */ "968211765311112211418",
    /* Cigars */ "498552432321002090332",
    /* Canned */ "467411446221219618413",
    /* Brittle */ "134863222232001030131",
    /* Steel */ "239121883100031000309"
};
/* what a good gets made into, so it's wanted where that gets made */
const int place_uses[GOODCOUNT]={ 19,NOGOOD,NOGOOD,NOGOOD,16,24,20,25,NOGOOD,23,NOGOOD,NOGOOD,21,26,26,20,17,NOGOOD,NOGOOD,NOGOOD,NOGOOD,NOGOOD,NOGOOD,NOGOOD,NOGOOD,NOGOOD,22 };

int map_good=0;                         /* the good on the map */
int place_made[PLACES],place_used[PLACES],place_price[PLACES],place_moved[PLACES][PLACES];
int place_here[PLACES];                 /* 1 once enough people live there */
int trade_rate=30;                      /* cents to haul a load one dot on the map over land */
int trade_base=50;
int place_haul[PLACES][PLACES];         /* dollars to haul a load between two parts */
#define PLACENEWYORK 1
int trade_grid[MAPW/8+3][MAPH/8+3];     /* the price in percent of back east's, every 8 dots */
#define TRADESHADES 7
const unsigned int trade_shades[TRADESHADES]={ COLRGB(20,110,50),COLRGB(60,130,55),COLRGB(110,145,60),COLRGB(165,150,60),COLRGB(185,120,50),COLRGB(180,80,45),COLRGB(150,40,40) };

int place_people(int place,int year) {
    int step=smaller((year-1800)/40,2),from=1800+40*step;
    const int *people=places[place].people;
    return people[step]+(people[step+1]-people[step])*keep_between(year-from,0,40)/40;
}

int map_distance(int x_0,int y_0,int x_1,int y_1) { return root((x_1-x_0)*(x_1-x_0)+(y_1-y_0)*(y_1-y_0)); }

/* which country a part of the map trades with, 0 for the US */
int place_country(int n) {
    switch (n) {
        case PLACECUBA: { return (nation.cuba==2)?0:1; }
        case PLACEPACIFIC: case PLACECANADA: { return american_canada()?0:2; }
        case PLACEMEXICO: { return 3; }
        case PLACEEUROPE: { return 4; }
    }
    return 0;
}

/* in percent of the price. The country charges the tariff on what comes in, and other countries put their own tax on what we send them */
int border_tax(int from,int to) {
    int a=place_country(from),b=place_country(to);
    if (a==b) { return 0; }
    if (nation.embargo>0&&(a==0||b==0)) { return 400; }
    if ((a+b==2&&war_going(CBRITAIN)>=0)||((a==3||b==3)&&(war_going(CMEXICO)>=0||war_going(CMEXICO2)>=0))) { return 400; }
    return (b==0)?nation.tariff:partner_duty(b);
}

/* dollars to haul a load from one part of the country to another */
int haul_cost(int from,int to,int year) {
    int cost=map_distance(places[from].x,places[from].y,places[to].x,places[to].y)*trade_rate,a=places[from].water,b=places[to].water;
    if (a==4) { a=(year>=1825)?7:4; }
    if (b==4) { b=(year>=1825)?7:4; }
    if (from==PLACEEUROPE||to==PLACEEUROPE) { cost=(OCEANMILES+((a&b)?0:120))*trade_rate; }
    if (a&b) { cost=cost*45/100; }
    if (count_owned(OWNERSOUTH)>0&&places[from].south!=places[to].south) { cost*=2; }
    cost+=trade_base*border_tax(from,to);
    return bigger(cost/100,1);
}

int place_cost(int place,int stock) { return keep_between(trade_base*place_used[place]/bigger(stock,1),trade_base/4+1,trade_base*4); }

/* works out who makes a good, who uses it, and hauls it around until no trip pays */
void trade_run(int thing,int year) {
    int stock[PLACES],n,i,size,load=1,made=0,used=0,people,weight,good=is_machine(thing)?GOODTOOLS:thing,from=0,to=0,best,gain,trips;
    trade_rate=bigger(at_level(30,world_level)*cheapest_route(year)/bigger(cheapest_route(1800),1),1);
    for (n=0;n<PLACES;n++) {
        people=place_people(n,year);
        place_here[n]=people>=20;
        if (!place_here[n]) { people=0; }
        weight=is_machine(thing)?2+place_makes[GOODCORN][n]-'0'+place_makes[GOODWHEAT][n]-'0':place_uses[thing]==NOGOOD?6:2+place_makes[place_uses[thing]][n]-'0';
        place_used[n]=people*weight/8;
        if (!is_machine(thing)&&good_table[thing].is_crop) {
            people=smaller(people,FARMCAP)+bigger(people-FARMCAP,0)/8;
            people=people*keep_between(weather.rain[places[n].area],40,130)/100;
        }
        place_made[n]=people*(place_makes[good][n]-'0')/8;
        made+=place_made[n];used+=place_used[n];
        for (i=0;i<PLACES;i++) { place_moved[n][i]=0;place_haul[n][i]=(i==n)?0:haul_cost(n,i,year); }
    }
    for (n=0;n<PLACES;n++) {
        place_made[n]=place_made[n]*100/bigger(made*100/PLACEUNITS,1);
        place_used[n]=place_used[n]*100/bigger(used*100/PLACEUNITS,1);
        stock[n]=place_made[n];
    }
    for (trips=0;trips<HAULS;trips++) {
        best=0;
        for (n=0;n<PLACES;n++) {
            if (stock[n]<=1) { continue; }
            for (i=0;i<PLACES;i++) {
                if (i==n||place_used[i]<=0) { continue; }
                size=smaller(smaller(HAULSIZE,place_used[i]/4+1),stock[n]-1);
                /* what it goes for once the load is there, so nobody hauls it right back */
                gain=place_cost(i,stock[i]+size)-place_cost(n,stock[n]-size)-place_haul[n][i];
                if (gain>best) { best=gain;from=n;to=i;load=size; }
            }
        }
        if (best<=0) { break; }
        stock[from]-=load;stock[to]+=load;place_moved[from][to]+=load;
    }
    for (n=0;n<PLACES;n++) {
        place_price[n]=place_cost(n,stock[n]);
        for (i=0;i<n;i++) {
            load=smaller(place_moved[n][i],place_moved[i][n]);
            place_moved[n][i]-=load;place_moved[i][n]-=load;
        }
    }
}

/* the same, with the level of prices set so New York pays what a good goes for back east */
void trade_solve(int thing,int year) {
    int target=bigger(is_machine(thing)?machine_normal_price(thing-GOODCOUNT):world_price(thing),2),n,now;
    trade_base=target;
    for (n=0;n<4;n++) {
        trade_run(thing,year);
        now=bigger(place_price[PLACENEWYORK],1);
        if (now==target) { return; }
        if (n<3) { trade_base=bigger(part_of(trade_base,target,now),2); }
    }
    for (n=0;n<PLACES;n++) { place_price[n]=bigger(part_of(place_price[n],target,now),1); }
}

/* what it would cost at every spot: the cheapest part of the country to haul it from */
void trade_surface() {
    int i,j,n,price;
    for (i=0;i<MAPW/8+3;i++) {
        for (j=0;j<MAPH/8+3;j++) {
            price=trade_base*4;
            for (n=0;n<PLACES;n++) {
                if (place_here[n]&&n!=PLACEEUROPE) { price=smaller(price,place_price[n]+map_distance(i*8,j*8,places[n].x,places[n].y)*trade_rate/100); }
            }
            trade_grid[i][j]=price*100/trade_base;
        }
    }
}

int trade_shade(int percent) { return percent<65?0:percent<80?1:percent<95?2:percent<110?3:percent<135?4:percent<180?5:6; }

unsigned int trade_overlay(int x,int y) {
    int i=x/8,j=y/8,a=x%8,b=y%8;
    return trade_shades[trade_shade(((trade_grid[i][j]*(8-a)+trade_grid[i+1][j]*a)*(8-b)+(trade_grid[i][j+1]*(8-a)+trade_grid[i+1][j+1]*a)*b)/64)];
}

/* a bar with a side and a top, so it stands up off the map */
void trade_bar(int x,int y,int high,unsigned int color,unsigned int side) {
    int n;
    if (high<=0) { return; }
    gfx_rect_fill(x-1,y-high-1,9,high+2,BLACK);
    gfx_rect_fill(x,y-high,7,high,color);
    for (n=0;n<3;n++) { gfx_vline(x+7+n,y-high-n,y-1-n,side);gfx_hline(x+n,x+7+n,y-high-n,WHITE); }
}

void place_text(char* text,int place,int thing,int year) {
    int n,from=-1,to=-1;
    text[0]='\0';
    text_add(text,"Makes ");text_add_int(text,place_made[place]*100/PLACEUNITS);text_add(text,"% of all of it and uses ");
    text_add_int(text,place_used[place]*100/PLACEUNITS);text_add(text,"%. It costs about $");text_add_int(text,place_price[place]);
    text_add(text,is_machine(thing)?".":" a load.");
    for (n=0;n<PLACES;n++) {
        if (place_moved[n][place]>0&&(from<0||place_moved[n][place]>place_moved[from][place])) { from=n; }
        if (place_moved[place][n]>0&&(to<0||place_moved[place][n]>place_moved[place][to])) { to=n; }
    }
    if (from>=0) { text_add(text," Most of what it buys comes from ");text_add(text,places[from].name);text_add(text,", $");text_add_int(text,haul_cost(from,place,year));text_add(text," to haul."); }
    else if (to>=0) { text_add(text," Most of what it sells goes to ");text_add(text,places[to].name);text_add(text,", $");text_add_int(text,haul_cost(place,to,year));text_add(text," to haul."); }
}

#define TRADEARROWS 8
void trade_arrow(int from,int to,int amount,unsigned int color) {
    int path[4],wide=1+smaller(amount*100/PLACEUNITS/3,3),k;
    path[0]=GRAPHLEFT+places[from].x;path[1]=GRAPHTOP+places[from].y+3;
    path[2]=GRAPHLEFT+places[to].x;path[3]=GRAPHTOP+places[to].y+3;
    for (k=0;k<4;k++) { path[k]++; }
    line_arrow(path,2,BLACK);
    for (k=0;k<4;k++) { path[k]--; }
    for (k=0;k<wide;k++) { line_arrow(path,2,color);path[1]++;path[3]++; }
}

/* white is hauled around the country, and gold is trade with another one. Every other country gets its biggest one */
void trade_arrows() {
    int drawn[PLACES][PLACES],count,n,i,from=0,to=0,best,abroad;
    mem_set(drawn,0,sizeof(drawn));
    for (count=0;count<TRADEARROWS+5;count++) {
        abroad=count-TRADEARROWS+PLACECUBA;
        best=(count<TRADEARROWS)?PLACEUNITS/100:0;
        i=0;
        for (n=0;n<PLACES;n++) {
            for (i=0;i<PLACES;i++) {
                if (drawn[n][i]||place_moved[n][i]<=best||(count>=TRADEARROWS&&n!=abroad&&i!=abroad)) { continue; }
                best=place_moved[n][i];from=n;to=i;
            }
        }
        if (best<=0||(count<TRADEARROWS&&best<=PLACEUNITS/100)) { continue; }
        drawn[from][to]=1;
        trade_arrow(from,to,best,place_country(from)!=place_country(to)?GOLD:WHITE);
    }
}

/* how much gets sold to other countries and bought from them, in pieces */
void trade_abroad(int* out,int* in) {
    int n,i;
    *out=*in=0;
    for (n=0;n<PLACES;n++) {
        for (i=0;i<PLACES;i++) {
            if (!place_country(n)&&place_country(i)) { *out+=place_moved[n][i]; }
            if (place_country(n)&&!place_country(i)) { *in+=place_moved[n][i]; }
        }
    }
}

/* the pictures under the map, two rows of 16 */
void trade_icons(struct county* county) {
    int thing,x,y;
    char text[TIPTEXT];
    for (thing=0;thing<THINGCOUNT;thing++) {
        x=GRAPHLEFT+(thing%16)*MAPICONWIDE;y=MAPICONS+(thing/16)*MAPICONWIDE;
        add_hitbox(x,y,MAPICONWIDE-2,MAPICONWIDE-2,icon_code(thing));
        gfx_rect_fill(x,y,MAPICONWIDE-2,MAPICONWIDE-2,(thing==map_good)?COLRGB(70,64,20):COLRGB(16,20,44));
        gfx_rect(x,y,MAPICONWIDE-2,MAPICONWIDE-2,(thing==map_good)?YELLOW:NAVY);
        draw_icon(thing,x+2,y+2,2,0);
        thing_text(text,county,thing);
        add_tip(x,y,MAPICONWIDE-2,MAPICONWIDE-2,thing_name(thing),text);
    }
}

void trade_summary(char* text) {
    int n,maker=0,user=0,cheap=-1,dear=-1,out,in,made=0,used=0;
    for (n=0;n<PLACES;n++) {
        if (!place_here[n]) { continue; }
        if (place_made[n]>place_made[maker]) { maker=n; }
        if (place_used[n]>place_used[user]) { user=n; }
        if (cheap<0||place_price[n]<place_price[cheap]) { cheap=n; }
        if (dear<0||place_price[n]>place_price[dear]) { dear=n; }
    }
    trade_abroad(&out,&in);
    for (n=0;n<PLACES;n++) { if (!place_country(n)) { made+=place_made[n];used+=place_used[n]; } }
    text[0]='\0';
    if (nation.embargo>0) { text_add(text,"The embargo stopped trade with other countries. "); }
    else if (out>in) { text_add(text,"The country sells ");text_add_int(text,smaller(out*100/bigger(made,1),100));text_add(text,"% of what it makes abroad. "); }
    else if (in>0) { text_add(text,"The country buys ");text_add_int(text,smaller(in*100/bigger(used,1),100));text_add(text,"% of what it uses from abroad, with a ");text_add_int(text,nation.tariff);text_add(text,"% tariff. "); }
    text_add(text,"The most gets made in ");text_add(text,places[maker].name);text_add(text," and used in ");text_add(text,places[user].name);text_add(text,". It costs $");
    text_add_int(text,place_price[cheap]);text_add(text," in ");text_add(text,places[cheap].name);text_add(text," and $");
    text_add_int(text,place_price[dear]);text_add(text," in ");text_add(text,places[dear].name);
    text_add(text,". Hauling a load 500 miles over land costs about $");text_add_int(text,bigger(trade_rate*75/100,1));
    text_add(text,", and less than half that by water.");
}

void gui_trade_map(int year) {
    int n,x,y,most=1,thing=keep_between(map_good,0,THINGCOUNT-1);
    char text[TIPTEXT*2];
    map_good=thing;
    if (guess_market==NULL) { return; }
    trade_solve(thing,year);trade_surface();
    text[0]='\0';text_add(text,tr(thing_name(thing)));text_add(text,": who has it and what it costs");
    gfx_draw_raw(GRAPHLEFT,69,text,GOLD);
    map_draw(year,3);
    trade_arrows();
    for (n=0;n<PLACES;n++) { most=bigger(most,bigger(place_made[n],place_used[n])); }
    for (n=0;n<PLACES;n++) {
        if (!place_here[n]) { continue; }
        x=GRAPHLEFT+places[n].x;y=GRAPHTOP+places[n].y;
        trade_bar(x-11,y,place_made[n]*BARHIGH/most,ORANGE,COLRGB(150,80,0));
        trade_bar(x+1,y,place_used[n]*BARHIGH/most,CYAN,COLRGB(0,110,130));
    }
    town_pin(23);
    /* the prices go on last, so a neighbor's bars don't cover them */
    for (n=0;n<PLACES;n++) {
        if (!place_here[n]) { continue; }
        x=GRAPHLEFT+places[n].x;y=GRAPHTOP+places[n].y;
        text[0]='$';int_to_str(place_price[n],text+1);
        map_label(x-4*(int)my_strlen(text),y+3,text,WHITE,BLACK);
        place_text(text,n,thing,year);
        add_tip(x-16,y-BARHIGH/2,34,BARHIGH/2+14,places[n].name,text);
    }
    y=GRAPHTOP+MAPH;
    if (thing>=0) { gfx_draw_raw(GRAPHLEFT+places[PLACEEUROPE].x-26,GRAPHTOP+places[PLACEEUROPE].y+18,"Europe",GOLD); }
    x=legend_item(GRAPHLEFT,y+1,ORANGE,"Supply");x=legend_item(x,y+1,CYAN,"Demand");
    x=gfx_draw_raw(x,y+1,"Cheap ",GRAY);
    for (n=0;n<TRADESHADES;n++) { gfx_rect_fill(x+n*14,y,14,9,trade_shades[n]); }
    x=gfx_draw_raw(x+TRADESHADES*14+6,y+1,"Dear",GRAY);
    trade_icons(&guess_market->county);
    trade_summary(text);
    y=gfx_draw_wrapped(GRAPHLEFT,MAPICONS+2*MAPICONWIDE+6,52,text,WHITE)+3;
    if (!is_machine(thing)&&guess_market->county.have[thing]) {
        text[0]='\0';text_add(text,spot_town());text_add(text,", the *, pays $");text_add_int(text,guess_market->county.price[thing]);
        n=guess_market->county.price[thing]*100/bigger(world_price(thing),1);
        text_add(text,n>125?". It's short on it this year.":n<75?". It has more than it needs.":".");
        gfx_draw_raw(GRAPHLEFT,y,text,GOLD);
    }
}

/* ─── the tariff, all over the country ──────────────────────────── */

/* how the whole US would do with a good if Congress set the tariff at rate: the average price in tenths of a dollar, what
gets bought, made here and brought in. Quantities are out of what everybody makes. trade_solve has to go first */
void us_market(int thing,int year,int rate,struct cleared* out) {
    int n,i,real=nation.tariff,used=0,worth=0;
    nation.tariff=rate;trade_run(thing,year);nation.tariff=real;
    out->local=0;out->imports=0;
    for (n=0;n<PLACES;n++) {
        if (place_country(n)||!place_here[n]) { continue; }
        out->local+=place_made[n];used+=place_used[n];worth+=place_used[n]*place_price[n];
        for (i=0;i<PLACES;i++) {
            if (!place_country(i)) { continue; }
            out->imports+=place_moved[i][n];out->local-=place_moved[n][i];
        }
    }
    out->price=part_of(worth,10,bigger(used,1));
    out->buy=out->local+out->imports;
}

int tariff_now() { return nation.tariff; }

#define TAXPOINTS 17
#define TAXSTEP 5
/* what the tariff would bring in at every rate, and how much would still come in from other countries. Both are out of
1000: the most the tariff could make, and what would come in without one. It takes a while to work out, so it keeps
the last one. Returns 0 when nothing comes in anyway, like in an embargo */
int tariff_curve(int year,int* take,int* trade) {
    static int done_year=0,done_tariff=0,done_level=0,done_embargo=0,done_duty=0,done_take[TAXPOINTS],done_trade[TAXPOINTS];
    struct cleared us;
    int good,n,most=1,free_trade;
    if (done_year!=year||done_tariff!=nation.tariff||done_level!=world_level||done_embargo!=nation.embargo||done_duty!=duty_total()) {
        done_year=year;done_tariff=nation.tariff;done_level=world_level;done_embargo=nation.embargo;done_duty=duty_total();
        for (n=0;n<TAXPOINTS;n++) { done_take[n]=0;done_trade[n]=0; }
        for (good=0;good<GOODCOUNT;good++) {
            trade_solve(good,year);
            for (n=0;n<TAXPOINTS;n++) {
                us_market(good,year,n*TAXSTEP,&us);
                done_trade[n]+=us.imports*trade_base;
                done_take[n]+=us.imports*trade_base/100*n*TAXSTEP;
            }
        }
        for (n=0;n<TAXPOINTS;n++) { most=bigger(most,done_take[n]); }
        free_trade=bigger(done_trade[0],1);
        for (n=0;n<TAXPOINTS;n++) { done_take[n]=per_mille(done_take[n],most);done_trade[n]=per_mille(done_trade[n],free_trade); }
    }
    for (n=0;n<TAXPOINTS;n++) { take[n]=done_take[n];trade[n]=done_trade[n]; }
    return done_trade[0]>0;
}

/* ─── the curves somewhere else in the country ──────────────────── */

#define SPOTPOINTS 13
#define SPOTUNIT 4 /* pieces to one load out of every 1000 the country makes */
const int curve_places[CURVESPOTS]={ 0,PLACENEWYORK,7,10,12,14,PLACEEUROPE };

/* what a place would buy and what there'd be to sell there at a price. Supply is what it makes, plus what merchants would
haul in for that price, less what they'd haul off to somewhere that pays more */
#define HAULREAL 0
#define HAULNOTARIFF 1
#define HAULFREE 2 /* only the tariff's left */
int haul_as(int from,int to,int how) {
    int tax=trade_base*border_tax(from,to)/100;
    return how==HAULREAL?place_haul[from][to]:how==HAULFREE?bigger(tax,1):bigger(place_haul[from][to]-tax,1);
}

void place_curve_point(int place,int thing,int price,int* buy,int* sell,int how) {
    int n,i,level,before,stock[PLACES],here=0,now=0,give=is_machine(thing)?GIVESOME:good_table[thing].give,pass,at,amount,in,out;
    for (n=0;n<PLACES;n++) {
        stock[n]=place_made[n];
        for (i=0;i<PLACES;i++) { stock[n]+=place_moved[i][n]-place_moved[n][i]; }
    }
    for (pass=0;pass<2;pass++) {
        at=pass?price:place_price[place];amount=place_made[place];
        for (n=0;n<PLACES;n++) {
            if (n==place||!place_here[n]||place_used[n]<=0) { continue; }
            /* what they'd have over there if this place never traded with them */
            before=stock[n]+place_moved[n][place]-place_moved[place][n];
            in=haul_as(n,place,pass?how:HAULREAL);out=haul_as(place,n,pass?how:HAULREAL);
            if (at>in) {
                level=bigger(trade_base*place_used[n]/(at-in),1);
                amount+=bigger(before-level,0);
            }
            level=trade_base*place_used[n]/bigger(at+out,1);
            if (at+out<trade_base*4) { amount-=bigger(level-before,0); }
        }
        if (pass) { here=amount; } else { now=amount; }
    }
    *sell=bigger(stock[place]+here-now,0);
    *buy=part_of(stock[place],price_response(place_price[place],price,give),100);
}

/* the page for a place. The curves cross at what it costs there. Returns the y under it */
int gui_place_curves(struct county* county,int thing) {
    int prices[SPOTPOINTS],buy[SPOTPOINTS],sell[SPOTPOINTS],no_tariff[SPOTPOINTS],free_ship[SPOTPOINTS],n,x,y,place=curve_places[curve_spot],top,most=1,stock,town;
    char text[TIPTEXT*2],num_buf[16];
    trade_solve(thing,history_year);
    stock=place_made[place];
    for (n=0;n<PLACES;n++) { stock+=place_moved[n][place]-place_moved[place][n]; }
    top=bigger(place_price[place]*5/2,world_price(is_machine(thing)?GOODTOOLS:thing)/4);
    if (is_machine(thing)||!county->have[thing]) { town=0; } else { town=county->price[thing]; }
    top=bigger(top,town*6/5);
    for (n=0;n<SPOTPOINTS;n++) {
        prices[n]=bigger(top*(n+1)/SPOTPOINTS,1);
        place_curve_point(place,thing,prices[n],&buy[n],&no_tariff[n],HAULNOTARIFF);
        place_curve_point(place,thing,prices[n],&buy[n],&free_ship[n],HAULFREE);
        place_curve_point(place,thing,prices[n],&buy[n],&sell[n],HAULREAL);
    }
    most=curve_frame(bigger(stock,SPOTUNIT),SPOTUNIT,top,"in 1000");
    if (!place_here[place]) {
        text[0]='\0';text_add(text,"Hardly anybody lives in ");text_add(text,places[place].name);text_add(text," yet, so nobody trades there.");
        gfx_draw_wrapped(GRAPHLEFT+10,GRAPHTOP+10,50,text,GRAY);
    } else {
        if (town>0) {
            y=graph_y(town,0,top);
            for (x=GRAPHLEFT+1;x<GRAPHLEFT+GRAPHW-1;x+=8) { gfx_hline(x,smaller(x+4,GRAPHLEFT+GRAPHW-2),y,YELLOW); }
        }
        draw_dashes(free_ship,prices,SPOTPOINTS,most,top,GREEN);
        draw_dashes(no_tariff,prices,SPOTPOINTS,most,top,MAGENTA);
        draw_points(buy,prices,SPOTPOINTS,most,top,CYAN,3);
        /* leave out the ends that would run up the sides of the box */
        for (n=0;n<SPOTPOINTS-2&&sell[n+1]<=0;n++) { }
        for (x=n+1;x<SPOTPOINTS-1&&sell[x]<most;x++) { }
        draw_points(sell+n,prices+n,x-n+1,most,top,ORANGE,3);
        x=curve_x(stock,most);y=graph_y(place_price[place],0,top);
        gfx_rect_fill(x-3,y-3,7,7,WHITE);
        num_buf[0]='$';int_to_str(place_price[place],num_buf+1);gfx_draw_raw(x+6,y-12,num_buf,WHITE);
    }
    y=GRAPHTOP+CURVEHIGH+18;
    x=legend_item(GRAPHLEFT,y,CYAN,"Demand");
    x=legend_item(x,y,ORANGE,"Supply");
    x=legend_item(x,y,WHITE,"This year");
    if (town>0) { legend_item(x,y,YELLOW,spot_town()); }
    x=legend_item(GRIDLEFT,y+12,GREEN,"Free shipping");
    x=legend_item(x,y+12,MAGENTA,"No tariff");
    gfx_draw_raw(x,y+12,places[place].name,GOLD);
    gui_icon_grid(county,thing,icon_code(0),(ui_tab==TABHOME)?1:-1);
    y=LINKTOP;
    if (place_here[place]) {
        place_text(text,place,thing,history_year);
        if (town>0) { text_add(text," ");text_add(text,spot_town());text_add(text," pays $");text_add_int(text,town);text_add(text,"."); }
        y=gfx_draw_wrapped(LINKLEFT,y,58,text,WHITE)+3;
        n=curve_cross(prices,buy,sell,SPOTPOINTS);
        border_text(text,n,curve_cross(prices,buy,no_tariff,SPOTPOINTS),curve_cross(prices,buy,free_ship,SPOTPOINTS));
        if (y<UIHINTY-22) { y=gfx_draw_wrapped(LINKLEFT,y,58,text,GOLD); }
    }
    return y;
}

void print_place_curves(struct county* county,int thing) {
    char text[TIPTEXT*2];
    int n,buy,sell,price,place=curve_places[curve_spot];
    trade_solve(thing,history_year);
    print_text(places[place].name);print_text(", ");say(thing_name(thing));print_text("\n");
    if (!place_here[place]) { print_text("Hardly anybody lives there yet.\n");return; }
    print_column("Price",8);print_column("Demand",12);say("Supply\n");
    for (n=8;n>0;n--) {
        price=bigger(place_price[place]*n/4,1);
        place_curve_point(place,thing,price,&buy,&sell,HAULREAL);
        text[0]='$';int_to_str(price,text+1);print_raw_column(text,8);
        text[0]='\0';text_add_tenths(text,buy*10/SPOTUNIT);print_raw_column(text,12);
        text[0]='\0';text_add_tenths(text,sell*10/SPOTUNIT);print_text(text);print_text("\n");
    }
    print_text("Loads out of every 1000 in the country. ");
    place_text(text,place,thing,history_year);print_text(text);
    if (!is_machine(thing)&&county->have[thing]) { print_text(" ");print_text(spot_town());print_text(" pays $");print_int(county->price[thing]);print_text("."); }
    print_text("\n");
}

void print_trade_map(int year) {
    char text[TIPTEXT*2];
    int n;
    if (guess_market==NULL) { return; }
    trade_solve(map_good,year);
    print_text(thing_name(map_good));print_text("\n");
    for (n=0;n<PLACES;n++) {
        if (!place_here[n]) { continue; }
        text[0]='\0';text_add(text,places[n].name);text_add(text,": ");print_text(text);
        place_text(text,n,map_good,year);print_text(text);print_text("\n");
    }
    print_text("Type 100 for the first good, 101 for the next and so on.\n");
}

/* ═══ the Nation tab ════════════════════════════════════════════════════ */

int gui_nation_map(int year) {
    int n,k,x,y,shown[MAPOWNERS],at[MAPOWNERS][2],names=0;
    char text[300];
    gfx_draw_string(GRAPHLEFT,GRAPHTOP-15,"The country, and who has what",WHITE);
    map_draw(year,0);
    /* every country's name on its land */
    for (n=0;n<MAPOWNERS;n++) { shown[n]=0; }
    for (n=0;n<REGIONS;n++) { shown[nation.owner[n]]=1; }
    shown[map_owner(MAPCANADA,year)]=1;shown[map_owner(MAPQUEBEC,year)]=1;shown[map_owner(MAPMEXICO,year)]=1;
    for (n=0;n<MAPOWNERS;n++) {
        if (!shown[n]||!map_owner_spot(n,year,&x,&y)) { continue; }
        /* a small country next to another one gets its name a little lower */
        for (k=0;k<names;k++) { if (abs_val(x-at[k][0])<72&&abs_val(y-at[k][1])<24) { y=at[k][1]+(y<at[k][1]?-24:24); } }
        at[names][0]=x;at[names++][1]=y;map_words(x,y,tr(map_owner_name(n)),BLACK);
    }
    y=GRAPHTOP+MAPH+6;
    x=map_key_line(GRAPHLEFT,y,0,"Country border");
    map_key_line(x,y,1,"Territories");
    y+=14;
    x=map_key_box(GRAPHLEFT,y,LANDGREEN,0,"Settled");
    x=map_key_box(x,y,WILDGREEN,0,"Indian land");
    map_key_box(x,y,LANDGREEN,1,"Slavery is legal");
    y+=14;
    x=map_key_line(GRAPHLEFT,y,2,"Fighting");
    gfx_draw_string(x,y+1,watching?"* The town":"* Your farm",GOLD);
    river_key(GRAPHLEFT+323,y);
    y+=18;
    states_line(text);
    y=gfx_draw_wrapped(GRAPHLEFT,y,52,text,WHITE);
    text[0]='\0';
    if (nation.owner[REGLA]==OWNERFRANCE&&nation.happened[THINGLOUISIANA]==1) { text_add(text,"Louisiana remains French. "); }
    if (nation.owner[REGLA]==OWNERLOUISIANA) { text_add(text,nation.owner[REGIA]==OWNERLOUISIANA?"Louisiana holds the plains. ":"Louisiana holds the delta. "); }
    if (nation.happened[THINGOREGONNORTH]&&!american_canada()) { text_add(text,"Oregon reaches 54 deg 40' N. "); }
    if (nation.owner[REGMI]==OWNERBRITAIN) { text_add(text,"Britain holds Michigan. "); }
    if (nation.owner[REGWA]==OWNERBRITAIN) { text_add(text,"Britain holds Washington and Idaho. "); }
    if (nation.happened[THINGMONTERREY]) { text_add(text,"CSA holds northeast Mexico. "); }
    else if (nation.happened[THINGTAMAULIPAS]) { text_add(text,"CSA holds Tamaulipas. "); }
    if (nation.happened[THINGNORTHMEXICO]) { text_add(text,"Mexico lost some of its north. "); }
    else if (nation.nueces) { text_add(text,"Texas ends at the Nueces. "); }
    if (nation.baja) { text_add(text,"Baja belongs to California. "); }
    if (nation.split==SPLITPEACE&&count_owned(OWNERSOUTH)) { text_add(text,"The South left peacefully. "); }
    return text[0]?gfx_draw_wrapped(GRAPHLEFT,y+4,52,text,GOLD):y;
}

/* this year's rain over the same map, with the country lines on top */
void demographics(int year) {
    int n,x,y;
    gfx_draw_raw(GRAPHLEFT,69,"Culture",GOLD);map_draw(year,2);
    river_key(GRAPHLEFT+338,68);
    for(n=0;n<GROUPS;n++) {
        x=GRAPHLEFT+84*(n%5);y=405+(n/5)*18;
        map_key_box(x,y,groups[n],0,group_names[n]);gfx_rect(x,y,14,10,n==GRPAFRICAN?WHITE:groups[n]);
    }
    n=gfx_draw_wrapped(GRAPHLEFT,446,51,"Colors show who most of the people around there are. Families mix, and nobody counted everyone.",WHITE);
    gfx_draw_wrapped(GRAPHLEFT,n+4,51,"White circles are cities. A bigger circle is more people. Hover over one for its name. The star is where you are.",GRAY);
}
int gui_nation_weather(int year) {
    int x=GRAPHLEFT,y=401,n;
    char t[120];
    gfx_draw_raw(x,68,"Rain, wind and temperature",GOLD);map_draw(year,1);
    river_key(x+338,68);
    for(n=0;n<6;n++) { legend_wrap(&x,&y,rain_colors[n],rain_words[n]); }
    x=GRAPHLEFT;
    copy_string(t,"West to east  ");
    if (watching) { text_add(t,"* The town. Rain there ");text_add_int(t,weather.rain[home_area()]);text_add(t,"%"); }
    else { text_add(t,"Rain here ");text_add_int(t,weather.rain[home_area()]);text_add(t,"%  Farm A soil ");text_add_int(t,wetness[0]);text_add(t,"%"); }
    gfx_draw_raw(x,429,t,GOLD);
    country_cut();
    return 556;
}

/* a line across the graph, one point a year. top is what the top of the graph stands for. With gaps, the line stops at
every year that's 0 */
void year_series(const int* values,int count,int top,unsigned int color,int gaps) {
    int i,x,y,last_x=0,last_y=0,drawn=0;
    for (i=0;i<count;i++) {
        if (gaps&&values[i]<=0) { drawn=0;continue; }
        x=graph_x(i,count);
        y=graph_y(keep_between(values[i],0,top),0,bigger(top,1));
        if (drawn) { gfx_line(last_x,last_y,x,y,color); }
        if (count<=40||i==count-1) { gfx_rect_fill(x-1,y-1,3,3,color); }
        last_x=x;last_y=y;drawn=1;
    }
}

/* numbers up the right side for a second line, a nice step for every line across */
int right_axis(int steps,int top,unsigned int color,int dollars) {
    int n,y,tick=nice_step(bigger((top+steps-1)/steps,1));
    char text[20];
    /* tenths only fit up to 9.9, so past that it goes by whole dollars */
    if (dollars&&tick*steps>=100) { tick=(tick+9)/10*10; }
    for (n=0;n<=steps;n++) {
        y=GRAPHTOP+GRAPHH-1-n*(GRAPHH-1)/steps;
        gfx_hline(GRAPHLEFT+GRAPHW-1,GRAPHLEFT+GRAPHW+4,y,color);
        text[0]='\0';
        /* there's only room for 3 letters before the edge of the screen */
        if (dollars&&tick%10!=0) { text_add_tenths(text,n*tick); } else { text_add_int(text,dollars?n*tick/10:n*tick); }
        gfx_draw_raw(GRAPHLEFT+GRAPHW+6,y-4,text,color);
    }
    return tick*steps;
}

/* ═══ what people care about ════════════════════════════════════════════ */

/*
What the country argues about. Every issue has how much people care, and how many want each side.
The caring comes from what's going on: slavery goes by the tension between North and South, taxes by the tax, war by who's
mad at who. Every share is the percent of people who'd name it first, so they add up to 100.
*/

#define ISSUECOUNT 10
#define ISSUEROWS 6   /* only the biggest ones show */
#define ISSUESIDES 3

struct issue {
    const char* name;
    const char* sides[ISSUESIDES];
    int care;
    int share[ISSUESIDES]; /* percent on every side */
};

const unsigned int side_colors[ISSUESIDES]={ COLRGB(110,220,120),GOLD,COLRGB(235,100,90) };

/* the first two sides, and whoever's left is on the last one */
void take_sides(struct issue* issue,int first,int second) {
    issue->share[0]=keep_between(first,2,94);
    issue->share[1]=keep_between(second,2,96-issue->share[0]);
    issue->share[2]=100-issue->share[0]-issue->share[1];
}

void name_issue(struct issue* issue,const char* name,const char* a,const char* b,const char* c,int care) {
    issue->name=name;issue->sides[0]=a;issue->sides[1]=b;issue->sides[2]=c;issue->care=bigger(care,0);
}


/* percent prices went up this year. The town's bank keeps track */
int price_change_rate() { return (tab_game==NULL)?0: keep_between(tab_game->market->county.bank.inflation/10,-15,15); }

/* fills in every issue there is that year, the biggest first. Returns how many */
int public_issues(int year,struct issue* list) {
    int count=0,n,i,total=0,free_count=0,slave_count=0,native=0,south,sum;
    struct issue swap;
    for (n=0;n<REGIONS;n++) {
        if (nation.owner[n]!=OWNERUS) { continue; }
        if (nation.status[n]==STATUSNATIVE) { native++; }
        else if (nation.slave[n]) { slave_count++; }
        else { free_count++; }
    }
    south=100*slave_count/bigger(free_count+slave_count,1);

    if (!nation.happened[THINGFREEDOM]) {
        name_issue(&list[count],"Slavery","End it","Don't spread it","Keep it",12+nation.tension);
        take_sides(&list[count],6+(year-1800)/3+nation.tension/8,100-south-(6+(year-1800)/3+nation.tension/8)-6);count++;
    } else {
        n=year-nation.happened[THINGFREEDOM];
        name_issue(&list[count],"Equal rights","Equal by law","Go slowly","Against it",keep_between(60-n,14,60));
        take_sides(&list[count],n<12?42:26+(year-1880)/8,30);count++;
    }
    name_issue(&list[count],"The tariff","Raise it","Leave it","Cut it",8+nation.tariff/2+(nation.war_extra>0?6:0));
    take_sides(&list[count],58-south/2-nation.tariff/2,24);count++;

    n=bigger(nation.britain,nation.mexico);
    if (wars_going()) {
        name_issue(&list[count],"The war","Fight on","Make a deal","Stop now",70);
        take_sides(&list[count],56-nation.war_extra/20,24);
    } else {
        name_issue(&list[count],"Trouble abroad","Get ready","Talk it over","Stay out",4+n/2);
        take_sides(&list[count],10+n/2,45-n/5);
    }
    count++;
    name_issue(&list[count],"Taxes","Cut them","Fine as is","Pay the debt",6+nation.tax+smaller(nation.debt/4,20));
    take_sides(&list[count],34+nation.tax,42-nation.tax/2);count++;
    if (native>0) {
        name_issue(&list[count],"Western land","Free farms","Sell the land","Keep treaties",8+smaller(native,20)+(nation.happened[THINGHOMESTEAD]?0:6));
        take_sides(&list[count],34+(year-1800)/4,48-(year-1800)/4);count++;
    }
    name_issue(&list[count],"Money and banks","Gold only","Silver too","More paper",9+smaller(abs_val(price_change_rate())*2,24)+(year>=1873&&year<=1900?12:0));
    money_sides(price_change_rate(),list[count].share);count++;
    if (year>=1826) {
        n=nation.happened[THINGDRY];
        name_issue(&list[count],"Whiskey","Ban it","Let towns pick","Leave it be",n?18:7+(year-1826)/7);
        take_sides(&list[count],n?44-(year-n)*3:14+(year-1826)/3,30-(year-1826)/10);count++;
    }
    if (year>=1840) {
        name_issue(&list[count],"Newcomers","Let them come","Fewer","Close the door",8+(year<1860?10:0)+(year-1840)/6);
        take_sides(&list[count],56-(year-1840)/4,28);count++;
    }
    if (year>=1848&&!nation.happened[THINGVOTE]) {
        name_issue(&list[count],"Votes for women","Yes","Not yet","No",4+(year-1848)/3);
        take_sides(&list[count],10+(year-1848)*5/8,32-(year-1848)/8);count++;
    }
    if (year>=1868) {
        name_issue(&list[count],"Railroads, trusts","Break them up","Set rules","Leave them be",12+(year-1868)/2);
        take_sides(&list[count],20+(year-1868)/3,30+(year-1868)/4);count++;
    }
    for (n=0;n<count;n++) { total+=list[n].care; }
    for (n=0,sum=0;n<count;n++) { list[n].care=list[n].care*100/bigger(total,1);sum+=list[n].care; }
    for (n=1;n<count;n++) { for (i=n;i>0&&list[i-1].care<list[i].care;i--) { swap=list[i];list[i]=list[i-1];list[i-1]=swap; } }
    if (count>0) { list[0].care+=100-sum; } /* what the rounding left over */
    return count;
}

int gui_issues(int year) {
    struct issue list[ISSUECOUNT];
    int count=public_issues(year,list),shown=smaller(count,ISSUEROWS),n,i,x,y,other=0;
    char text[260];
    gfx_draw_raw(GRAPHLEFT,68,"What people care about most",GOLD);
    for (n=0;n<=shown;n++) {
        int care;
        if (n==shown) { for (i=shown;i<count;i++) { other+=list[i].care; } if (other==0) { break; } }
        care=(n==shown)?other:list[n].care;
        y=84+n*15;
        gfx_draw_raw(GRAPHLEFT,y,n==shown?"Everything else":list[n].name,n==shown?GRAY:WHITE);
        gfx_rect_fill(GRAPHLEFT+144,y-1,232,10,NAVY);
        gfx_rect_fill(GRAPHLEFT+144,y-1,232*smaller(care,60)/60,10,n==shown?GRAY:ORANGE);
        text[0]='\0';text_add_int(text,care);text_add(text,"%");gfx_draw_raw(GRAPHLEFT+382,y,text,WHITE);
    }
    gfx_draw_raw(GRAPHLEFT,196,"Which side they're on",GOLD);
    for (n=0;n<shown;n++) {
        x=GRAPHLEFT+(n%2)*212;y=214+(n/2)*98;
        gfx_pie(x+34,y+48,33,list[n].share,ISSUESIDES,side_colors);
        gfx_draw_raw(x,y,list[n].name,WHITE);
        for (i=0;i<ISSUESIDES;i++) {
            gfx_rect_fill(x+76,y+25+i*18,8,8,side_colors[i]);
            text[0]='\0';text_add_int(text,list[n].share[i]);text_add(text,"% ");
            gfx_draw_raw(x+88,y+25+i*18,text,side_colors[i]);
            gfx_draw_raw(x+88,y+34+i*18,list[n].sides[i],WHITE);
        }
    }
    tension_line(text);
    return gfx_draw_wrapped(GRAPHLEFT,514,52,text,GRAY);
}

void print_issues(int year) {
    struct issue list[ISSUECOUNT];
    int count=public_issues(year,list),n,i;
    for (n=0;n<count;n++) {
        say(list[n].name);say(" ");print_int(list[n].care);say("%:");
        for (i=0;i<ISSUESIDES;i++) { say(" ");say(list[n].sides[i]);say(" ");print_int(list[n].share[i]);say("%"); }
        say("\n");
    }
}

/* ═══ the Nation tab ════════════════════════════════════════════════════ */

int gui_nation_taxes(int year) {
    int count=nation_points(year),i,highest=50,low,high,tick,top,x,y,war_pct[NATIONYEARS];
    char text[300];
    for (i=0;i<count;i++) {
        war_pct[i]=nation.past_war[i]/10;
        highest=bigger(highest,bigger(war_pct[i],nation.past_tariff[i]));
    }
    nice_range(0,highest,&low,&high,&tick);
    gui_graph_frame(low,high,tick,"The tariff, war prices and federal taxes","",1800,count);
    top=0;
    for (i=0;i<count;i++) { top=bigger(top,nation.past_tax[i]); }
    top=right_axis(bigger((high-low)/bigger(tick,1),1),bigger(top,10),GOLD,1);
    year_series(nation.past_tax,count,top,GOLD,0);
    year_series(nation.past_tariff,count,high,CYAN,0);
    year_series(war_pct,count,high,ORANGE,0);
    y=GRAPHTOP+GRAPHH+20;
    x=GRAPHLEFT;
    legend_wrap(&x,&y,CYAN,"Tariff");
    legend_wrap(&x,&y,ORANGE,"War prices back east");
    legend_wrap(&x,&y,GOLD,"Tax a farm");
    y+=14;
    y=graph_note(y,"The tariff and war prices go by the percent on the left. Taxes go by the US dollars on the right, with price changes taken out.",GRAY)+4;
    tax_line(text);
    y=gfx_draw_wrapped(GRAPHLEFT,y,52,text,WHITE)+4;
    return graph_note(y,taxes_about,GRAY);
}

void gui_war_timeline(int y,int year); /* in tabs.c */
int gui_nation_wars() {
    int n,row=0,y=GRAPHTOP;
    unsigned int color;
    char text[40];
    gfx_draw_string(TABLEX,GRAPHTOP-15,"Politics and conflicts",WHITE);
    gfx_draw_raw(TABLEX,y,nation.owner[REGLA]==OWNERFRANCE?"Louisiana under French rule":
        nation.owner[REGLA]!=OWNERLOUISIANA?"Louisiana Purchase completed":
        nation.owner[REGIA]==OWNERLOUISIANA?"Republic of Louisiana from Gulf to plains":"Independent Louisiana on the lower Mississippi",GOLD);y+=16;
    gfx_draw_raw(TABLEX,y,nation.owner[REGUT]==OWNERDESERET?"Deseret declared independence":nation.owner[REGUT]==OWNERUS?"Utah under US rule":"Utah outside the Union",GOLD);y+=20;
    if (nation.conflict_count==0) { return gfx_draw_wrapped(TABLEX,y,61,"No wars yet.",GRAY); }
    for (n=nation.conflict_count-1;n>=0&&row<WARROWS-3;n--) {
        color=(nation.conflict_end[n]==0)?RED:WHITE;
        war_years(text,n);
        gfx_draw_raw(TABLEX,y,text,color);
        gui_cut(TABLEX+80,y,conflict_title(n),WARNAMELEN,color);
        gui_cut(TABLEX+80+8*WARNAMELEN+8,y,outcome_text(n),WAROUTLEN,(nation.conflict_end[n]==0)?RED:GRAY);
        y+=TABLEROW;row++;
    }
    y=gfx_draw_wrapped(TABLEX,y+8,61,wars_about,GRAY);
    gui_war_timeline(y+12,history_year);
    return y;
}

void gui_nation_view(int view,int year) {
    switch (view) {
        case NATIONMAP: { gui_nation_map(year);break; }
        case NATIONWEATHER: { gui_nation_weather(year);break; }
        case NATIONRAIN: { demographics(year);break; }
        case NATIONTENSION: { gui_issues(year);break; }
        case NATIONWARS: { gui_nation_wars();break; }
        case NATIONGOODS: { gui_trade_map(year);break; }
        default: { gui_nation_taxes(year);break; }
    }
}

/* the country in a few numbers, under the buttons */
void gui_nation_numbers(int y) {
    char text[100];
    text[0]='\0';text_add_int(text,states_paying());text_add(text," ");text_add(text,tr("states"));
    gfx_draw_raw(UILEFT,y,text,WHITE);y+=14;
    text[0]='\0';text_add(text,"North and South: ");text_add(text,count_owned(OWNERSOUTH)||count_owned(OWNERNORTH)?"two countries now":nation.tension<25?"getting along":nation.tension<50?"arguing":nation.tension<75?"yelling":"about to fight");
    gfx_draw_raw(UILEFT,y,text,(nation.tension>=80)?RED:WHITE);y+=14;
    text[0]='\0';text_add(text,tr("Tariff"));text_add(text," ");text_add_int(text,nation.tariff);text_add(text,"%");
    gfx_draw_raw(UILEFT,y,text,WHITE);y+=14;
    text[0]='\0';text_add(text,"Tax a year per farm $");text_add_tenths(text,town_dollars(home_tax(history_year)));text_add(text,"0");
    gfx_draw_raw(UILEFT,y,text,WHITE);y+=14;
    text[0]='\0';if (wars_going()) { text_add_int(text,wars_going()); } else { text_add(text,"No"); } text_add(text," ");text_add(text,tr((wars_going()==1)?"war going":"wars going"));
    gfx_draw_raw(UILEFT,y,text,(wars_going()>0)?RED:WHITE);
}

void gui_nation(int view,int year) {
    int n;
    if (!gfx_ready()) { return; }
    ui_screen("Nation",CYAN);
    for (n=0;n<NATIONOPTIONS;n++) { ui_button(UITOP,n,nation_labels[n],NULL,view==n||(n==NATIONSTATELINES&&map_state_lines)); }
    gui_nation_view(view,year);
    gui_nation_numbers(UITOP+NATIONOPTIONS*UIROW+8);
    ui_hint(view==NATIONGOODS?"Click a picture to see who makes it. Hover over a bar for the numbers.":view==NATIONWEATHER?"The temperatures are only there to look at. Rain and wet dirt are what grow your crops.":"Wars, new states and laws change prices, trade and taxes.");
}

/* the Nation, from the Town menu. You stay until you pick Back */
void nation_menu(struct game* game,int* ans) {
    char prompt[300];
    int view=NATIONWEATHER;

    say("\n=== ");say("Nation");say(" ===\n");
    print_nation_view(view,game->year);
    options_prompt(prompt,nation_labels,NATIONOPTIONS);
    gui_nation(view,game->year);
    say(prompt);
    *ans=0;
    while (*ans!=1) {
        ui_wait(ans);
        if (*ans==1) { break; }
        if (*ans>=ICONCODE&&*ans<ICONCODE+THINGCOUNT) { map_good=*ans-ICONCODE;*ans=NATIONGOODS+1; }
        if (*ans<1||*ans>NATIONOPTIONS) {
            feedback_update("That number isn't one of the choices.\n");
        } else {
            if (*ans-1==NATIONSTATELINES) {
                /* the lines go on both maps, so show the map if you're looking at something else */
                map_state_lines=!map_state_lines;
                say(tr(map_state_lines?"The maps show every state and province now.":"The maps show just the countries now."));say("\n");
                if (view!=NATIONWEATHER) { view=NATIONMAP; }
            } else {
                view=*ans-1;
            }
            print_nation_view(view,game->year);
            free_buttons();
            gui_basic_utils(game->money,game->year);
            gui_nation(view,game->year);
        }
        *ans=0;
        say(prompt);
    }
    free_buttons();
}

#endif
