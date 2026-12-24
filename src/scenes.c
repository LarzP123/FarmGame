#ifndef SCENES
#define SCENES

/*
A little picture for every event. A picture is a background with up to five things on it, and the things are letters:
K black, W white, G and g gray, R red, r dark pink, P pink, O orange, Y yellow, D gold, L and l green, C and B and b blue,
M purple, N and n brown, T tan, S skin and o dust. The pictures of goods come from goods.c.
scene_table goes from top to bottom and stops at the first name that's in the event's name, so the general ones go last.
*/

void draw_icon_as(int thing,int x,int y,int scale,int faded,unsigned int color);

#define SCENESIZE 32
#define SCENETHINGS 5
#define SCENEGOOD 100 /* SCENEGOOD+GOODCORN is a picture of Corn */

#define SCENEDAY 0
#define SCENEDRY 1
#define SCENESNOW 2
#define SCENERAIN 3
#define SCENERIVER 4
#define SCENEROOM 5
#define SCENENIGHT 6
#define SCENEROAD 7
#define SCENERAILS 8
#define SCENEDUSTY 9

#define SPRNONE 0
#define SPRMAN 1
#define SPRBANDIT 2
#define SPRWOMAN 3
#define SPRKID 4
#define SPRSOLDIER 5
#define SPRSUIT 6
#define SPRCOW 7
#define SPRPIG 8
#define SPRHORSE 9
#define SPRDOG 10
#define SPRCROW 11
#define SPRBUG 12
#define SPRBEAVER 13
#define SPRCHICKEN 14
#define SPRBARN 15
#define SPRHOUSE 16
#define SPRCHURCH 17
#define SPRTENT 18
#define SPRBANK 19
#define SPRCAPITOL 20
#define SPRTREE 21
#define SPRPINE 22
#define SPRSCARECROW 23
#define SPRWAGON 24
#define SPRWHEEL 25
#define SPRTRAIN 26
#define SPRSTEAMBOAT 27
#define SPRFLATBOAT 28
#define SPRCAR 29
#define SPRTRACTOR 30
#define SPRPLANE 31
#define SPRFIRE 32
#define SPRMONEY 33
#define SPRCOINS 34
#define SPRCHEST 35
#define SPRCARDS 36
#define SPRBOTTLE 37
#define SPRORB 38
#define SPRMETEOR 39
#define SPRTORNADO 40
#define SPRFLAKE 41
#define SPRSUN 42
#define SPRCLOUD 43
#define SPRBOLT 44
#define SPRGHOST 45
#define SPRSIGN 46
#define SPRPAPER 47
#define SPRBOOK 48
#define SPRDERRICK 49
#define SPRHEART 50
#define SPRBED 51
#define SPRPLOW 52
#define SPRFENCE 53
#define SPRPHONE 54
#define SPRRADIO 55
#define SPRSCREEN 56
#define SPRFLAG 57
#define SPRGRAVE 58
#define SPRROCKS 59
#define SPRBRIDGE 60
#define SPRCRACK 61
#define SPRPICKET 62
#define SPRBOOM 63
#define SPRBABY 64
#define SPRLANTERN 65
#define SPRFIDDLE 66
#define SPRSTUMP 67
#define SPRROWS 68
#define SPRGUN 69
#define SPRBELL 70
#define SPRMASK 71
#define SPRBUNK 72
#define SPRSHOP 73
#define SPRDUST 74
#define SPRCAGE 75
#define SPRITES 76
#define SPRITEROWS 14

/* Begin comma spacing override so lots of rows fit on a line */
const char* sprite_rows[SPRITES][SPRITEROWS]={
    { NULL },
    /* man */ { "..nnnn",".nnnnnn","..SSSS","..SKSK","..SSSS",".BBBBBB","SBBBBBBS","S.BBBB.S","..nnnn","..n..n","..n..n",".KK..KK" },
    /* bandit */ { "..KKKK",".KKKKKK","..SSSS","..KWKW","..RRRR",".gggggg","SggggggS","SggggggK","..KKKK","..K..K","..K..K",".KK..KK" },
    /* woman */ { "..nnnn",".nnnnnn",".nSSSSn",".nSKSKn","..SSSS",".MMMMMM","SMMMMMMS","S.MMMM.S","..MMMM",".MMMMMM",".MMMMMM","..K..K" },
    /* kid */ { ".NNNN",".SSSS",".SKSK",".SSSS","SLLLLS",".LLLL",".nnnn",".n..n",".K..K" },
    /* soldier */ { "..bbbb..g","..bbbbb.g","..SSSS..g","..SKSK..g","..SSSS..N",".bbYYbb.N","SbbbbbbSS","S.bbbb..N","..CCCC","..C..C","..C..C",".KK..KK" },
    /* suit */ { "..KKKK","..KKKK",".KKKKKK","..SKSK","..SSSS",".KKWWKK","SKKRKKKS","SKKWKKKS","..KKKK","..K..K","..K..K",".KK..KK" },
    /* cow */ { ".WW","WWWW......W","KWWWWWWWWWWW","PPWWKKWWWWK","PPWWKKKWWWW","...WWWWWWWW","...WW...WW","...WW...WW","...KK...KK" },
    /* pig */ { ".P......PP","PPPPPPPPP","KPPPPPPPP","rrPPPPPPP",".PPPPPPPP","..PP..PP","..rr..rr" },
    /* horse */ { ".nN","NNNn","NKNNn","NNNNNNNNNNNn","N..NNNNNNNNn","...NNNNNNNNn","...NNNNNNNN","...NN...NN","...NN...NN","...KK...KK" },
    /* dog */ { ".nN","nNNN...N","KNNN..NN",".WNNNNNN","..NNNNN","..NN.NN","..NN.NN" },
    /* crow */ { "..KK","OKWK","..KKKKK","...KKKKK","....O" },
    /* bug */ { ".K....K","..K..K",".LLLLLL","KLlLlLlK",".LLLLLL","K.K..K.K" },
    /* beaver */ { ".nn","nnnnnn","KnnnnnnnKKK","WnnnnnnnKgK",".nnnnnnnKKK","..n...n" },
    /* chicken */ { "..RR","..WW...W","OWKW..WW",".RWWWWWW","..WWWWW","...WWW","...O.O" },
    /* barn */ { ".....RR","...RRRRRR","..RRRRRRRR",".RRRRWWRRRR","nRRRRWWRRRRn",".RRRRRRRRRR",".RRWWWWWWRR",".RRWRWWRWRR",".RRWWRRWWRR",".RRWWRRWWRR",".RRWRWWRWRR",".RRWWWWWWRR" },
    /* house */ { ".........gg","....nn...gg","..nnnnnn.gg",".nnnnnnnnnn","nnnnnnnnnnnn",".TTTTTTTTTT",".TYYTTTTYYT",".TYYTNNTYYT",".TTTTNNTTTT",".TTTTNNTTTT" },
    /* church */ { "....Y","...YYY","....Y","...WWW","..WWWWW","..WWKWW","..WWWWWnnn","..WWWWnnnn","..WWWWWWWW","..WWCWWCWW","..WWCWWCWW","..WNNWWWWW","..WNNWWWWW" },
    /* tent */ { "......Y",".....RRR","....RWRWR","...RRWRWRR","..RRWWRWWRR",".RRRWWRWWRRR","RRRWWRRRWWRRR",".RWWWRKRWWWR",".RWWWRKRWWWR",".RWWWKKKWWWR" },
    /* bank */ { ".....TT","...TTTTTT",".TTTTDDTTTT","TTTTTTTTTTTT",".T.TT..TT.T",".T.TT..TT.T",".T.TTnnTT.T",".T.TTnnTT.T","TTTTTTTTTTTT" },
    /* capitol */ { ".......Y","......WWW",".....WWWWW",".....WgWgW","....WWWWWWW",".WWWWWWWWWWWW","WWWWWWWWWWWWWW",".WgWgWgWgWgWg",".WgWgWKKWgWgW",".WgWgWKKWgWgW","WWWWWWWWWWWWWW" },
    /* tree */ { "...LLLL",".LLLLLLLL","LLLlLLLLLL","LLLLLLlLLL",".LLlLLLLL","..LLnnLL","....nn","....nn","....nn" },
    /* pine */ { "...l","..lll","..lll",".lllll","..lll",".lllll","lllllll","...n","...n" },
    /* scarecrow */ { "....nnn","..nnnnnnn","...DDDD","...DKDK","...DDDD","DBBBBBBBBD","D.BBRBBB.D","...BBBB","...NNNN","....NN","....NN","....NN" },
    /* wagon */ { "..WWWWWWWWW",".WWWWWWWWWWW",".WWTWWWTWWWW",".WWTWWWTWWWW","nnnnnnnnnnnnnn",".NNNNNNNNNNN",".nnn....nnn","n.n.n..n.n.n","nnnnn..nnnnn","n.n.n..n.n.n",".nnn....nnn" },
    /* wheel */ { "...nnnnn","..n..n..n",".n.n.n.n.n","n...nnn...n","nnnnnKnnnnn","n...nnn...n",".n.n.n.n.n","..n..n","...nnn...nn" },
    /* train */ { "..gg","..gg....KKKKK",".gggg...K.K.K","..KK....K.K.K",".KKKKKKKKKKKK","KKKKKKKKKKRRR","YKKKKKKKKKRRR","KKKKKKKKKKRRR",".gg.ggg.ggg",".ggggKgggKg","..g..ggg.ggg" },
    /* steamboat */ { "....K...K","....K...K","....K...K","..WWWWWWWWWW","..WCWCWCWCWW.RR",".WWWWWWWWWWWRYYR",".WCWCWCWCWCWYRRY","nnnnnnnnnnnnYRRY",".nnnnnnnnnn.RYYR",".............RR" },
    /* flatboat */ { ".......n",".TTTTT.n",".TnnTT.n.OOO","nTnnTTnnOOOOO","NNNNNNNNNNNNNN",".NNNNNNNNNNNN" },
    /* car */ { "....KKKKKK","...K..K..K","...K..K..K","KKKKKKKKKKKK","KKKKKKKKKKKKY",".ggg...ggg",".gKg...gKg",".ggg...ggg" },
    /* tractor */ { ".g",".g....KKKK","RRRRR.K..K","RRRRRRRRRR","RRRRRRRRR",".ggg.ggggg",".gKggg...gg",".ggg.g.K.g",".....g...g",".....ggggg" },
    /* plane */ { "g.RRRRRRRRR","g...K..K","gRRRRRRRRRRRRR","gRRRRRRRRRRRR","g..K..K","..RRRRRRRRR","...KK" },
    /* fire */ { "...R","...RR.R",".R.ORRR",".RROORRR","RROOOORR","RROYYOOR","ROOYYYOR",".OOYYYO" },
    /* money */ { "...TT","...nn","..TTTT",".TTllTT","TTlTTTTT","TTTllTTT","TTTTTlTT","TTTllTTT",".TTTTTT" },
    /* coins */ { "...DDD","..DYYYD","..DDDDD",".DDDDDDD","DYYYYDDD","DDDDDDDD","DDDDDDDD" },
    /* chest */ { "..nnnnnnn",".nNNNNNNNn","nnnnDDDnnnn","nDYDYDYDYDn","nNNNDKDNNNn","nNNNNNNNNNn","nnnnnnnnnnn" },
    /* cards */ { "WWWWW","WRWWWWWWW","WWRRWKWWW","WWRRWWWKW","WWWWWKKKW","WWWRWWKWW","WWWWWWWWW","....WWWKW" },
    /* bottle */ { "..nn","..LL","..LL",".LLLL","LLLLLL","LWWWWL","LWKKWL","LWWWWL","LLLLLL" },
    /* orb */ { "..CCCC",".CWWCCC","CWWCCMCC","CWCCMMCC","CCCMCCCC",".CCCCCC","..CCCC",".DDDDDD","DDDDDDDD" },
    /* meteor */ { "YY",".YOY","..OROO","...ORROO","....OggggO",".....gKggg",".....ggggK",".....ggKgg","......ggg" },
    /* tornado */ { "gggggggggggg",".GGGGGGGGGG",".gggggggggg","..GGGGGGGG","...ggggggg","...GGGGGG","....ggggg","....GGGG",".....ggg",".....GG","....gg","....G" },
    /* flake */ { "...W",".W.W.W","..WWW","WWWWWWW","..WWW",".W.W.W","...W" },
    /* sun */ { "Y..Y...Y","..YYYY",".YYYYYY","YYYYYYYY",".YYYYYY",".YYYYYY","..YYYY","Y..Y...Y" },
    /* cloud */ { "....GGGG","..GGGGGGGG",".GGGGGGGGGG","GGGGGGGGGGGG",".GGGGGGGGGG" },
    /* bolt */ { "...YY","..YY",".YY","YYYYY","..YY",".YY","YY","Y" },
    /* ghost */ { "..WWWW",".WWWWWW",".WKWWKW",".WKWWKW",".WWWWWW",".WWKKWW",".WWWWWW",".WWWWWW",".W.WW.W" },
    /* sign */ { "NNNNNNNNNN","NWWWWWWWWN","NWRRWRRRWN","NWWWWWWWWN","NWRRRRWWWN","NNNNNNNNNN","....nn","....nn","....nn" },
    /* paper */ { "WWWWWWWW","WKKKKKKW","WWWWWWWW","WGGGGGWW","WWWWWWWW","WGGGGGGW","WWWWWWWW","WGGGWRRW","WWWWWRRW" },
    /* book */ { ".bbbb.bbbb","bWWWWbWWWWb","bWGGWbWGGWb","bWWWWbWWWWb","bWGGWbWGGWb","bWWWWbWWWWb","bbbbbbbbbbb" },
    /* derrick */ { "...KKK","....K","...KKK","...K.K","...KKK","..K.K.K","..KKKKK","..K...K",".K.K.K.K",".KKKKKKK",".K.....K","K..KKK..K" },
    /* heart */ { ".RR.RR","RRRRRRR","RWRRRRR",".RRRRR","..RRR","...R" },
    /* bed */ { "n","n.SSS","nWSKS","nWSSSRRRRRRRRn","nWWWWRWRWRWRRn","nnnnnnnnnnnnnn","n............n" },
    /* plow */ { "n.........n",".n.......n","..nnnnnnn","...nn..n","gg..nnnn",".gggggn","..ggggg","...ggg" },
    /* fence */ { ".N...N...N","NNNNNNNNNNNN",".N...N...N",".N...N...N","NNNNNNNNNNNN",".N...N...N" },
    /* phone */ { ".nnnnnn",".nDnnDn",".nnnnnn","KnnKKnnK","KnnKKnnK",".nnnnnn",".nNNNNn",".nnnnnn" },
    /* radio */ { "...nnnn",".nnnnnnnn","nnNNNNNNnn","nnNnNnNNnn","nnNnNnNNnn","nnNNNNNNnn","nnnDnnDnnn","nnnnnnnnnn" },
    /* screen */ { "RWWWWWWWWWWWWR","RWWKKWWWWWWWWR","RWKKKKWWWKKWWR","RWWKKWWWKKKKWR","RWKKKKWWWKKWWR","RWWKKWWWKKKKWR","RWWWWWWWWWWWWR","nnnnnnnnnnnnnn" },
    /* flag */ { "n","nbbbbRRRRRR","nbWbWWWWWWW","nbbbbRRRRRR","nWWWWWWWWWW","nRRRRRRRRRR","n","n","n","n","n" },
    /* grave */ { "..GGGG",".GGGGGG","GGGKKGGG","GGKKKKGG","GGGKKGGG","GGGKKGGG","GGGGGGGG","GGGGGGGG" },
    /* rocks */ { "....ggg","..ggGGgg",".gGGGgggg","gGGgggGGGg","gggggGGgggg" },
    /* bridge */ { "RRRRR......RRRRR","nNNNn......nNNNn","nNNNnn....nnNNNn","nNNN........NNNn","nN............Nn","gg............gg" },
    /* crack */ { "nnnnn..nnnnnnn","nnnnnK.nnnnnnn","nnnnKK..nnnnnn","nnnnnKK.nnnnnn","nnnnnnK..nnnnn","nnnnnnnK.nnnnn" },
    /* picket */ { "RRRRRRRR","RWWRWWWR","RWRWWRWR","RRRRRRRR","...NN","...NN","...NN","...NN" },
    /* boom */ { ".....Y","R...YY...R",".RYYOOYYR",".YOOWWOOY","YYOWWWWOOYY",".OOWWWWOO",".YOOWWOOY",".RYYOOYYRR","R..YY.Y...R","...Y" },
    /* baby */ { ".SSSS",".SKSKWW",".SSSSWWW","WWWWWWWW","nNNNNNNn",".nNNNNn","n.nnnn.n" },
    /* lantern */ { "..nn",".n..n",".gggg",".YYYY",".YWWY",".YWWY",".YYYY",".gggg" },
    /* fiddle */ { "...n","...n","...K",".NNKNN",".NNKNN","..NKN",".NNKNN","NNNKNNN",".NNNNN" },
    /* stump */ { ".TTTTTT","nNNNNNNn","nnnnnnnn","nnnnnnnn" },
    /* rows */ { ".L..L..L..L..L","LLLLLLLLLLLLLLL",".l..l..l..l..l","nnnnnnnnnnnnnnn" },
    /* gun */ { "..........gggggg","NNNNgggggggggggg","NNNNNNNNNN","NNN..g","NN" },
    /* bell */ { "...DD","..DDDD","..DYDD",".DDYDDD",".DDYDDD","DDDDDDDD","...KK" },
    /* mask */ { "..PPPP",".WWWWWW",".LWWWWL",".WLLLLW",".WWWWWW","..WWWW" },
    /* bunk */ { "nnnnnnnnnnnn",".NNNNNNNNNN",".NYYNNNNYYN",".NYYNnnNYYN",".NNNNnnNNNN",".NNNNnnNNNN" },
    /* shop */ { "RWRWRWRWRWRW","RWRWRWRWRWRW",".TTTTTTTTTT",".TCCCTTnnTT",".TCCCTTnnTT",".TTTTTTnnTT" },
    /* dust */ { "..ooooooo","oooooooooooo",".ooooooooooooo","ooooooooooooo","..oooooooooooo","oooooooooooooo" },
    /* cage */ { "RRRRRRRRRRRR","Y.K.O.K..K.Y","Y.KOOOKO.K.Y","Y.KOKOKOOK.Y","Y.KOOOKOOK.Y","RRRRRRRRRRRR",".gg......gg",".gg......gg" }
};

struct scene { const char* name;int back;int things[SCENETHINGS*3]; }; /* things are what, x and y */
#define SCENECOUNT 373
const struct scene scene_table[SCENECOUNT]={
    { "Something for the wall",SCENEDAY, { SPRSIGN,4,10,SPRMAN,18,14 } },
    { "A man with a homemade badge",SCENEROAD, { SPRMAN,4,14,SPRFENCE,13,17,SPRSIGN,21,4 } },
    { "Tale of the sign",SCENEDAY, { SPRSIGN,3,11,SPRMAN,15,14,SPRWOMAN,22,14 } },
    { "Tale of the winter",SCENESNOW, { SPRMAN,4,13,SPRFLAKE,18,3,SPRFLAKE,24,9 } },
    { "Tale of the ghost",SCENENIGHT, { SPRHOUSE,3,14,SPRGHOST,19,11 } },
    { "Tale of the bell",SCENEDAY, { SPRBELL,4,8,SPRMAN,18,14 } },
    { "Tale of the bank",SCENEROAD, { SPRBANK,3,11,SPRMAN,22,15 } },
    { "Tale of the protest",SCENERAIN, { SPRPICKET,3,12,SPRMAN,13,14,SPRMAN,21,14 } },
    { "Tale of the dog",SCENERIVER, { SPRDOG,4,14,SPRMAN,18,13 } },
    { "Tale of the church",SCENEDAY, { SPRCHURCH,8,6 } },
    { "Tale of the door",SCENEROAD, { SPRHOUSE,3,13,SPRWOMAN,20,14 } },
    { "Tale of the leg",SCENEROOM, { SPRMAN,4,13,SPRSTUMP,18,18 } },
    { "Tale of the tavern",SCENEROOM, { SPRMAN,3,13,SPRBOTTLE,14,14,SPRMAN,21,13 } },
    { "Tale of the house",SCENEDAY, { SPRMAN,4,14,SPRHOUSE,16,13 } },
    { "Tale of the paper",SCENEROOM, { SPRPAPER,5,8,SPRMAN,18,13 } },
    { "Tale of the jail",SCENEROOM, { SPRCAGE,3,10,SPRMAN,21,14 } },
    { "Tale of the pantry",SCENEROOM, { SPRBOTTLE,4,14,SPRWOMAN,12,13,SPRKID,22,15 } },
    { "Tale of the hole",SCENEROAD, { SPRCRACK,4,20,SPRMAN,22,13 } },
    { "Tale of the cats",SCENEROOM, { SPRBED,3,14,SPRWOMAN,21,13 } },
    { "Sacks with holes in them",SCENENIGHT, { SPRBANDIT,3,14,SPRBANDIT,12,15,SPRHORSE,20,18 } },
    { "Sitting on the hill",SCENEDAY, { SPRMAN,3,14,SPRMAN,12,14,SPRPICKET,21,12 } },
    { "The bell at the mine",SCENENIGHT, { SPRBELL,3,6,SPRROCKS,12,19,SPRLANTERN,24,15 } },
    { "A box with noses",SCENEROAD, { SPRCHEST,4,18,SPRDOG,17,18 } },
    { "Two little holes",SCENEROOM, { SPRBED,3,16,SPRGHOST,21,4 } },
    { "Somebody's building something",SCENEDAY, { SPRMAN,3,14,SPRFENCE,14,8,SPRFENCE,14,15 } },
    { "The empty pantry",SCENEROOM, { SPRKID,3,15,SPRMAN,11,13,SPRBOTTLE,24,14 } },
    { "Somebody's got an idea",SCENEDAY, { SPRMAN,5,13,SPRSUN,20,2,SPRBOOK,17,17 } },
    { "A hat full of buttons",SCENEROOM, { SPRMAN,4,13,SPRCOINS,17,18,SPRPAPER,21,5 } },
    { "The snow's over the door",SCENESNOW, { SPRHOUSE,8,14,SPRFLAKE,2,3,SPRFLAKE,22,5 } },
    { "A wagon full of books",SCENEROAD, { SPRWAGON,2,16,SPRBOOK,18,18,SPRBOOK,4,9 } },
    { "The bridge is out",SCENERIVER, { SPRBRIDGE,8,12 } },
    { "The river came in",SCENERIVER, { SPRHOUSE,2,13,SPRHOUSE,18,15 } },
    { "The swamp",SCENERIVER, { SPRTREE,2,9,SPRSTUMP,18,18 } },
    { "A faucet in every kitchen",SCENEROOM, { SPRMAN,4,12,SPRWOMAN,20,14 } },
    { "Something in the coffee",SCENEROOM, { SPRBED,9,16,SPRBOTTLE,2,19 } },
    { "Bandits",SCENEDRY, { SPRBANDIT,2,15,SPRBANDIT,21,15,SPRMONEY,12,18 } },
    { "Pickpocket",SCENEROAD, { SPRSUIT,5,14,SPRBANDIT,13,15,SPRMONEY,23,19 } },
    { "Rich Uncle",SCENEDAY, { SPRSUIT,4,15,SPRMONEY,13,18,SPRMONEY,21,20 } },
    { "Buried Treasure",SCENEDRY, { SPRTREE,20,9,SPRCHEST,5,20 } },
    { "County Fair",SCENEDAY, { SPRTENT,2,13,SPRTENT,17,13 } },
    { "Tax Collector",SCENEROAD, { SPRSUIT,4,15,SPRPAPER,15,13,SPRCOINS,23,21 } },
    { "Loan Offer",SCENEROAD, { SPRBANK,2,15,SPRSUIT,18,15 } },
    { "Gypsy Camp",SCENEROAD, { SPRWAGON,1,17,SPRFIRE,15,20,SPRHORSE,21,16 } },
    { "Snake Oil",SCENEROAD, { SPRSUIT,3,15,SPRBOTTLE,14,18,SPRBOTTLE,22,18 } },
    { "Card Game",SCENEROOM, { SPRCARDS,4,9,SPRCARDS,16,13,SPRCOINS,11,22 } },
    { "Barn Fire",SCENENIGHT, { SPRBARN,5,15,SPRFIRE,3,10,SPRFIRE,13,8,SPRSCARECROW,21,17 } },
    { "Fence Dispute",SCENEDAY, { SPRFENCE,10,21,SPRMAN,1,16,SPRMAN,23,16 } },
    { "Bake Sale",SCENEROOM, { SCENEGOOD+GOODPIE,3,10,SCENEGOOD+GOODPIE,18,10,SCENEGOOD+GOODBREAD,10,20 } },
    { "Meteorite",SCENENIGHT, { SPRMETEOR,4,4,SPRTREE,21,17 } },
    { "Lost Cow",SCENEDAY, { SPRCOW,9,18,SPRTREE,21,9,SPRSIGN,1,7 } },
    { "Broken Plow",SCENEDRY, { SPRPLOW,4,18,SPRBOOM,17,8 } },
    { "Scarecrow Contest",SCENEDAY, { SPRSCARECROW,1,15,SPRSCARECROW,11,13,SPRSCARECROW,21,15 } },
    { "Fortune Teller",SCENEROOM, { SPRWOMAN,3,13,SPRORB,14,15,SPRCARDS,21,5 } },
    { "Mysterious Stranger",SCENENIGHT, { SPRSUIT,12,15,SPRLANTERN,23,17 } },
    { "Bank Panic",SCENERAIN, { SPRBANK,10,13,SPRMAN,1,16,SPRWOMAN,23,16 } },
    { "Drought",SCENEDRY, { SPRSUN,11,3,SPRCRACK,2,22,SPRCRACK,17,22 } },
    { "Flood",SCENERIVER, { SPRCLOUD,3,1,SPRCLOUD,17,3,SPRHOUSE,10,14 } },
    { "Hailstorm",SCENERAIN, { SPRCLOUD,3,2,SPRCLOUD,16,3,SPRROWS,8,24,SPRFLAKE,5,11,SPRFLAKE,19,13 } },
    { "Perfect Rain",SCENERAIN, { SPRCLOUD,10,2,SPRROWS,1,24,SPRROWS,16,24 } },
    { "Tornado",SCENEDRY, { SPRTORNADO,4,3,SPRBARN,19,16 } },
    { "Early Frost",SCENESNOW, { SPRFLAKE,3,4,SPRFLAKE,20,6,SPRROWS,9,23 } },
    { "Locusts",SCENEDRY, { SPRBUG,2,4,SPRBUG,20,3,SPRBUG,12,11,SPRBUG,3,17,SPRROWS,16,23 } },
    { "Grasshoppers",SCENEDRY, { SPRBUG,3,5,SPRBUG,21,10,SPRBUG,11,16,SPRROWS,9,25 } },
    { "Potato Blight",SCENERAIN, { SCENEGOOD+GOODPOTATOES,4,18,SCENEGOOD+GOODPOTATOES,18,19,SPRGRAVE,12,11 } },
    { "Bugs",SCENEDAY, { SPRBUG,4,7,SPRBUG,19,12,SPRROWS,1,23,SPRROWS,16,23 } },
    { "Boll Weevils",SCENEDRY, { SPRBUG,3,5,SPRBUG,21,7,SCENEGOOD+GOODCOTTON,11,16,SPRBUG,2,21 } },
    { "Worn Out Soil",SCENEDRY, { SPRCRACK,2,23,SPRCRACK,17,23,SPRMAN,12,12 } },
    { "Beaver Dam",SCENERIVER, { SPRBEAVER,10,16,SCENEGOOD+GOODTIMBER,1,18,SCENEGOOD+GOODTIMBER,21,18 } },
    { "Year Without Summer",SCENESNOW, { SPRSUN,11,2,SPRFLAKE,2,9,SPRFLAKE,22,9,SPRROWS,9,23 } },
    { "Earthquake",SCENEDRY, { SPRHOUSE,1,11,SPRCRACK,9,22,SPRTREE,21,12 } },
    { "Pig Escape",SCENEDAY, { SPRFENCE,0,19,SPRPIG,11,22,SPRPIG,20,14 } },
    { "A pig in the corn",SCENEDAY, { SCENEGOOD+GOODCORN,2,13,SCENEGOOD+GOODCORN,20,13,SPRPIG,11,21 } },
    { "Crows",SCENEDAY, { SPRCROW,3,5,SPRCROW,19,9,SPRCROW,9,12,SPRROWS,9,24 } },
    { "Land Boom",SCENEDAY, { SPRSIGN,3,15,SPRCOINS,14,22,SPRHOUSE,19,15 } },
    { "Land Bust",SCENEDRY, { SPRSIGN,3,15,SPRCRACK,16,24,SPRHOUSE,18,13 } },
    { "Oil!",SCENEDRY, { SPRDERRICK,12,12,SPRFIRE,1,19,SPRCOINS,23,22 } },
    { "The Oil Man Is Back",SCENEDRY, { SPRDERRICK,3,13,SPRSUIT,14,15,SPRMONEY,23,19 } },
    { "Railroad Survey",SCENEDAY, { SPRPAPER,3,8,SPRMAN,13,16,SPRFENCE,20,22 } },
    { "Homestead Act",SCENEDAY, { SPRHOUSE,4,15,SPRPAPER,20,10 } },
    { "Squatters",SCENENIGHT, { SPRWAGON,2,17,SPRMAN,18,16,SPRFIRE,24,20 } },
    { "Neighbors Moving West",SCENEDRY, { SPRWAGON,13,17,SPRHORSE,0,18 } },
    { "Haunted Barn",SCENENIGHT, { SPRBARN,3,16,SPRGHOST,18,9,SPRGHOST,24,19 } },
    { "Surveyor",SCENEDAY, { SPRPAPER,4,7,SPRSUIT,14,15,SPRFENCE,20,23 } },
    { "New Crop: Wheat",SCENEDAY, { SCENEGOOD+GOODWHEAT,2,12,SCENEGOOD+GOODWHEAT,11,14,SCENEGOOD+GOODWHEAT,20,12 } },
    { "New Crop: Tomatoes",SCENEDAY, { SCENEGOOD+GOODTOMATOES,2,15,SCENEGOOD+GOODTOMATOES,12,18,SCENEGOOD+GOODTOMATOES,21,14 } },
    { "New Crop: Cotton",SCENEDAY, { SCENEGOOD+GOODCOTTON,2,14,SCENEGOOD+GOODCOTTON,11,17,SCENEGOOD+GOODCOTTON,20,14 } },
    { "New Crop: Peanuts",SCENEDAY, { SCENEGOOD+GOODPEANUTS,2,15,SCENEGOOD+GOODPEANUTS,12,18,SCENEGOOD+GOODPEANUTS,21,14 } },
    { "New Crop: Pumpkins",SCENEDAY, { SCENEGOOD+GOODPUMPKINS,2,15,SCENEGOOD+GOODPUMPKINS,12,19,SCENEGOOD+GOODPUMPKINS,21,14 } },
    { "Cigar Craze",SCENEROOM, { SCENEGOOD+GOODTOBACCO,3,9,SCENEGOOD+GOODCIGARS,16,12,SPRSUIT,12,15 } },
    { "Cheap Imports",SCENERIVER, { SPRSTEAMBOAT,8,13,SPRSIGN,1,3 } },
    { "Army Contract",SCENEDAY, { SPRSOLDIER,2,15,SPRSOLDIER,21,15,SPRMONEY,12,18 } },
    { "Army Supply",SCENEDAY, { SPRWAGON,2,17,SPRSOLDIER,20,15 } },
    { "Fad",SCENEROAD, { SPRWOMAN,4,15,SPRHEART,13,6,SPRMAN,20,15 } },
    { "Health Scare",SCENEROOM, { SPRMASK,12,7,SPRBOTTLE,4,18,SCENEGOOD+GOODTOMATOES,18,18 } },
    { "Underground Railroad",SCENENIGHT, { SPRLANTERN,3,14,SPRMAN,11,15,SPRWOMAN,20,15 } },
    { "Railroad Comes to Town",SCENERAILS, { SPRTRAIN,9,16 } },
    { "Gold Rush",SCENEDRY, { SPRMAN,3,15,SPRROCKS,13,23,SPRCOINS,21,17 } },
    { "Wagon Train",SCENEDRY, { SPRWAGON,1,16,SPRWAGON,17,18 } },
    { "Smallpox",SCENEROOM, { SPRBED,9,16,SPRMASK,3,5,SPRBOTTLE,2,19 } },
    { "Measles",SCENEROOM, { SPRBED,9,16,SPRKID,2,17 } },
    { "Scarlet fever",SCENEROOM, { SPRBED,9,16,SPRLANTERN,2,16 } },
    { "Typhoid",SCENERIVER, { SPRHOUSE,2,13,SPRBOTTLE,20,17 } },
    { "The strangles",SCENEROOM, { SPRBED,9,16,SPRSUIT,1,12 } },
    { "The hiccups",SCENEDAY, { SPRMAN,6,14,SPRMAN,15,11,SPRMAN,24,14 } },
    { "The animal tent",SCENEDAY, { SPRTENT,1,13,SPRPIG,15,20,SPRSUIT,23,14 } },
    { "The money vote",SCENEDAY, { SPRBANK,1,14,SPRCOINS,18,6,SPRMAN,22,15 } },
    { "Land fever",SCENEROAD, { SPRSUIT,4,14,SPRPAPER,13,8,SPRSIGN,22,13 } },
    { "Cholera",SCENEROOM, { SPRBED,9,16,SPRBOTTLE,2,19,SPRMASK,14,6 } },
    { "Dysentery",SCENEROOM, { SPRBED,9,16,SPRBOTTLE,2,19 } },
    { "The Flu",SCENEROOM, { SPRBED,9,17,SPRMASK,4,5,SPRMASK,19,6 } },
    { "Erie Canal",SCENERIVER, { SPRFLATBOAT,11,15,SPRHORSE,0,10 } },
    { "Canal",SCENERIVER, { SPRFLATBOAT,9,15,SPRTREE,1,5 } },
    { "Grange",SCENEROOM, { SPRMAN,3,14,SPRWOMAN,12,14,SPRPICKET,22,9 } },
    { "Strike",SCENEROAD, { SPRMAN,3,16,SPRPICKET,12,6,SPRMAN,13,16,SPRPICKET,22,8 } },
    { "Circus",SCENEDAY, { SPRTENT,9,6,SPRCAGE,2,21,SPRKID,23,20 } },
    { "Wedding",SCENEDAY, { SPRCHURCH,1,11,SPRWOMAN,13,16,SPRSUIT,22,16,SPRHEART,17,6 } },
    { "Dry Creek",SCENEDRY, { SPRCRACK,2,22,SPRROCKS,17,23,SPRSUN,3,3 } },
    { "Traveling Salesman",SCENEROAD, { SPRWAGON,1,16,SPRSUIT,16,15,SPRBOTTLE,25,19 } },
    { "Tractor Trouble",SCENEDRY, { SPRTRACTOR,6,17,SPRBOOM,2,5 } },
    { "Puppies!",SCENEDAY, { SPRDOG,2,21,SPRDOG,12,17,SPRDOG,21,21,SPRHEART,13,6 } },
    { "Grain Dust Explosion",SCENENIGHT, { SPRBARN,3,16,SPRBOOM,9,5,SPRBOOM,19,11 } },
    { "The Scarecrow Walks",SCENENIGHT, { SPRSCARECROW,11,13,SPRROWS,1,25,SPRROWS,17,25 } },
    { "Mule Kick",SCENEDAY, { SPRHORSE,2,18,SPRMAN,21,12,SPRBOOM,14,5 } },
    { "Fertilizer Shortage",SCENEDRY, { SPRSHOP,2,20,SPRSIGN,18,13 } },
    { "The Almanac Was Wrong",SCENERAIN, { SPRBOOK,4,12,SPRCLOUD,17,3 } },
    { "Centennial Exposition",SCENEDAY, { SPRFLAG,3,11,SPRTENT,16,13 } },
    { "Patent Office Fire",SCENENIGHT, { SPRBANK,6,18,SPRFIRE,6,10,SPRFIRE,16,9 } },
    { "Mail-Order Catalog",SCENEROOM, { SPRBOOK,4,9,SCENEGOOD+GOODCLOTHES,18,9,SCENEGOOD+GOODFURNITURE,11,19 } },
    { "Party Line",SCENEROOM, { SPRPHONE,12,8,SPRWOMAN,2,14,SPRWOMAN,23,14 } },
    { "Picture Show",SCENEROOM, { SPRSCREEN,9,6,SPRMAN,4,18,SPRWOMAN,19,18 } },
    { "County Agent",SCENEDAY, { SPRSUIT,4,15,SPRBOOK,14,11,SPRROWS,14,24 } },
    { "Tractor Show",SCENEDAY, { SPRTRACTOR,2,17,SPRTRACTOR,17,15 } },
    { "Barnstormer",SCENEDAY, { SPRPLANE,6,4,SPRBARN,18,16,SPRKID,5,21 } },
    { "Bootlegger",SCENENIGHT, { SPRCAR,4,19,SCENEGOOD+GOODWHISKEY,20,18 } },
    { "Chautauqua",SCENEDAY, { SPRTENT,1,13,SPRSUIT,16,15,SPRBOOK,20,4 } },
    { "Tin Can Tourists",SCENEROAD, { SPRCAR,2,19,SPRTREE,19,11 } },
    { "Radio",SCENEROOM, { SPRRADIO,11,10,SPRKID,3,18,SPRKID,23,18 } },
    { "Corn Show",SCENEROOM, { SCENEGOOD+GOODCORN,2,9,SCENEGOOD+GOODCORN,12,13,SCENEGOOD+GOODCORN,21,9,SPRCOINS,13,23 } },
    { "Rainmaker",SCENEDRY, { SPRSUIT,4,15,SPRCLOUD,16,3,SPRWAGON,15,17 } },
    { "Black Blizzard",SCENEDUSTY, { SPRDUST,0,3,SPRDUST,15,5,SPRHOUSE,9,16 } },
    { "Dust Storm Family",SCENEDUSTY, { SPRMAN,3,15,SPRWOMAN,12,15,SPRKID,22,18,SPRDUST,14,3 } },
    { "Dry Farming",SCENEDRY, { SPRMAN,3,14,SPRROWS,13,23,SPRSUN,20,3 } },
    { "Clover",SCENEDAY, { SPRROWS,1,23,SPRROWS,16,23,SPRCOW,8,13 } },
    { "Windbreak",SCENEDAY, { SPRPINE,1,14,SPRPINE,9,12,SPRPINE,17,13,SPRPINE,24,14 } },
    { "Mud Season",SCENERAIN, { SPRWAGON,9,18,SPRCRACK,1,25,SPRCRACK,17,26 } },
    { "Late Planting",SCENERAIN, { SPRMAN,3,14,SPRPLOW,14,19,SPRCLOUD,16,3 } },
    { "Long Warm Fall",SCENEDAY, { SPRSUN,20,3,SCENEGOOD+GOODPUMPKINS,3,19,SCENEGOOD+GOODCORN,14,16,SPRTREE,21,14 } },
    { "Weather Bureau",SCENEDAY, { SPRFLAG,3,11,SPRHOUSE,15,13,SPRCLOUD,18,2 } },
    { "Dust on the Snow",SCENESNOW, { SPRDUST,1,3,SPRDUST,16,6,SPRHOUSE,9,14 } },
    { "Heat Wave",SCENEDRY, { SPRSUN,3,2,SPRSUN,20,2,SPRMAN,12,15 } },
    { "Praying for Rain",SCENEDRY, { SPRCHURCH,2,11,SPRMAN,14,16,SPRWOMAN,22,16 } },
    { "Railroad Jobs",SCENERAILS, { SPRMAN,4,13,SPRMAN,17,13,SCENEGOOD+GOODTOOLS,11,21 } },
    { "Hurt Worker",SCENEROOM, { SPRBED,9,16,SPRMAN,1,14 } },
    { "Harvest Dance",SCENENIGHT, { SPRFIDDLE,2,17,SPRMAN,12,15,SPRWOMAN,20,15,SPRLANTERN,14,3 } },
    { "Napping Workers",SCENEDAY, { SPRTREE,2,9,SPRMAN,14,16,SPRROWS,16,25 } },
    { "Bunkhouse",SCENEDAY, { SPRBUNK,4,17,SPRMAN,20,16 } },
    { "Sundays Off",SCENEDAY, { SPRCHURCH,3,11,SPRMAN,18,16 } },
    { "Newcomers",SCENEROAD, { SPRMAN,2,15,SPRWOMAN,12,15,SPRKID,22,18 } },
    { "Threshing Crew",SCENEDAY, { SPRTRACTOR,2,17,SCENEGOOD+GOODWHEAT,17,16,SPRMAN,24,16 } },
    { "Union",SCENEROAD, { SPRPICKET,3,8,SPRMAN,3,16,SPRPICKET,20,8,SPRMAN,20,16 } },
    { "Barn Raising",SCENEDAY, { SPRBARN,3,14,SPRMAN,16,16,SPRMAN,24,16 } },
    { "barn to raise",SCENEDAY, { SPRBARN,3,14,SPRMAN,17,16,SCENEGOOD+GOODTIMBER,22,6 } },
    { "Chicken Thief",SCENENIGHT, { SPRBANDIT,4,15,SPRCHICKEN,15,21,SPRCHICKEN,23,14 } },
    { "Singing Worker",SCENEDAY, { SPRMAN,4,15,SPRFIDDLE,15,16,SPRBELL,22,5 } },
    { "Rival Farmer",SCENEDAY, { SPRSUIT,3,15,SPRFENCE,11,22,SPRMAN,23,15 } },
    { "Fishing Day",SCENERIVER, { SCENEGOOD+GOODFISH,2,21,SCENEGOOD+GOODFISH,20,21,SPRFLATBOAT,9,14,SPRMAN,11,5 } },
    { "Horse Thief",SCENENIGHT, { SPRHORSE,2,17,SPRBANDIT,17,15 } },
    { "Broken Wheel",SCENEROAD, { SPRWHEEL,3,18,SPRWAGON,16,12 } },
    { "Tipped Over",SCENEROAD, { SPRWHEEL,3,18,SPRWAGON,15,17 } },
    { "Plank Road",SCENEROAD, { SCENEGOOD+GOODTIMBER,2,18,SCENEGOOD+GOODTIMBER,12,20,SCENEGOOD+GOODTIMBER,21,18 } },
    { "Bridge Out",SCENERIVER, { SPRBRIDGE,8,12 } },
    { "Snowed In",SCENESNOW, { SPRHOUSE,10,15,SPRFLAKE,2,5,SPRFLAKE,22,5 } },
    { "Low Water",SCENEDRY, { SPRFLATBOAT,9,18,SPRROCKS,1,24,SPRROCKS,20,24 } },
    { "River Frozen",SCENESNOW, { SPRSTEAMBOAT,8,14,SPRFLAKE,2,3,SPRFLAKE,23,4 } },
    { "Rate Hike",SCENERAILS, { SPRTRAIN,2,16,SPRMONEY,21,6 } },
    { "Train Hits Cow",SCENERAILS, { SPRTRAIN,15,16,SPRCOW,1,17 } },
    { "Sparks",SCENERAILS, { SPRTRAIN,2,16,SPRFIRE,19,17,SPRFIRE,24,10 } },
    { "Spooked Horses",SCENEROAD, { SPRHORSE,2,17,SPRCAR,17,19 } },
    { "Breakdown",SCENEROAD, { SPRCAR,8,18,SPRBOOM,1,7 } },
    { "Coal Strike",SCENEDRY, { SCENEGOOD+GOODCOAL,3,19,SPRMAN,14,15,SPRPICKET,22,9 } },
    { "Sick Team",SCENEDAY, { SPRHORSE,10,17,SPRBOTTLE,3,19 } },
    { "Car Salesman",SCENEROAD, { SPRCAR,2,19,SPRSUIT,19,15 } },
    { "Flat Tire",SCENEROAD, { SPRCAR,3,19,SPRWHEEL,19,19 } },
    { "Speed Trap",SCENEROAD, { SPRCAR,1,20,SPRSOLDIER,18,14 } },
    { "Snag",SCENERIVER, { SPRFLATBOAT,11,14,SPRTREE,0,12 } },
    { "River Pirates",SCENERIVER, { SPRFLATBOAT,9,17,SPRBANDIT,12,6 } },
    { "Glut in New Orleans",SCENERIVER, { SPRFLATBOAT,1,13,SPRFLATBOAT,16,17,SPRFLATBOAT,4,22 } },
    { "Boiler Explosion",SCENERIVER, { SPRSTEAMBOAT,8,14,SPRBOOM,7,3 } },
    { "Steamboat Race",SCENERIVER, { SPRSTEAMBOAT,1,10,SPRSTEAMBOAT,15,19 } },
    { "Muddy Towpath",SCENERIVER, { SPRHORSE,2,9,SPRFLATBOAT,15,17 } },
    { "Train Wreck",SCENERAILS, { SPRTRAIN,10,16,SPRBOOM,1,9,SPRFIRE,23,9 } },
    { "Commission Merchant",SCENEROAD, { SPRSHOP,1,17,SPRSUIT,15,15,SPRMONEY,24,19 } },
    { "Epizootic",SCENEROOM, { SPRHORSE,9,16,SPRMASK,2,8,SPRBOTTLE,24,19 } },
    { "Flatboats",SCENERIVER, { SPRFLATBOAT,9,16 } },
    { "Steamboats",SCENERIVER, { SPRSTEAMBOAT,8,14 } },
    { "Steam Wagon",SCENEROAD, { SPRTRACTOR,9,17 } },
    { "Motor Wagon",SCENEROAD, { SPRCAR,9,18 } },
    { "Refrigerator Cars",SCENERAILS, { SPRTRAIN,9,16,SPRFLAKE,3,4,SPRFLAKE,21,4 } },
    { "Railroad",SCENERAILS, { SPRTRAIN,9,16 } },
    { "Rate War",SCENERAILS, { SPRTRAIN,1,16,SPRTRAIN,17,16 } },
    { "Woods Cut Down",SCENEDRY, { SPRSTUMP,3,23,SPRSTUMP,13,20,SPRSTUMP,22,24 } },
    { "New Orleans Closed",SCENERIVER, { SPRFLATBOAT,9,17,SPRSIGN,11,4 } },
    { "River Closed",SCENERIVER, { SPRFLATBOAT,9,17,SPRSIGN,11,4 } },
    { "Road",SCENEROAD, { SPRWAGON,13,16,SPRHORSE,0,17 } },
    { "New at the General Store",SCENEROAD, { SPRSHOP,3,18,SPRSIGN,19,13 } },
    { "General Store",SCENEROAD, { SPRSHOP,3,18,SPRSIGN,19,13 } },
    { "Smugglers",SCENENIGHT, { SPRFLATBOAT,13,20,SPRBANDIT,3,15,SPRLANTERN,12,12 } },
    { "Draft",SCENEROAD, { SPRSOLDIER,3,15,SPRPAPER,14,11,SPRMAN,23,15 } },
    { "Called up",SCENEROAD, { SPRSOLDIER,3,15,SPRPAPER,14,11,SPRMAN,23,15 } },
    { "War Bonds",SCENEDAY, { SPRFLAG,3,10,SPRPAPER,15,12,SPRCOINS,23,21 } },
    { "letter from the war",SCENEROOM, { SPRPAPER,12,9,SPRSOLDIER,2,15 } },
    { "Home from the war",SCENEDAY, { SPRHOUSE,1,14,SPRSOLDIER,17,15,SPRHEART,23,6 } },
    { "Letter",SCENEROOM, { SPRPAPER,12,10,SPRHEART,22,8 } },
    { "letter",SCENEROOM, { SPRPAPER,12,10,SPRLANTERN,23,14 } },
    { "Sunday caller",SCENEDAY, { SPRHOUSE,1,14,SPRSUIT,15,15,SPRHEART,23,8 } },
    { "knock at the door",SCENEROAD, { SPRHOUSE,2,14,SPRWOMAN,16,15,SPRKID,25,18 } },
    { "High noon",SCENEDRY, { SPRSUN,12,2,SPRMAN,2,15,SPRBANDIT,22,15 } },
    { "visit from Father",SCENEDAY, { SPRHOUSE,1,14,SPRSUIT,14,15,SPRKID,24,18 } },
    { "Fined",SCENEROAD, { SPRSUIT,4,15,SPRPAPER,14,13,SPRCOINS,23,21 } },
    { "Looking for Work",SCENEROAD, { SPRMAN,2,15,SPRWOMAN,12,15,SPRKID,22,18 } },
    { "Exodusters",SCENEDRY, { SPRWAGON,1,16,SPRMAN,16,15,SPRWOMAN,24,15 } },
    { "Moving North",SCENEDRY, { SPRWAGON,1,16,SPRMAN,16,15,SPRWOMAN,24,15 } },
    { "Freedom",SCENEDAY, { SPRMAN,3,15,SPRWOMAN,13,15,SPRSUN,21,3 } },
    { "Fugitive Slave Act",SCENENIGHT, { SPRPAPER,4,10,SPRLANTERN,15,14,SPRSUIT,22,15 } },
    { "Sharecropping",SCENEDRY, { SPRROWS,1,24,SPRPAPER,4,8,SPRMAN,18,14 } },
    { "College",SCENEDAY, { SPRBANK,1,15,SPRBOOK,17,8,SPRKID,20,20 } },
    { "Grown Up",SCENEDAY, { SPRHOUSE,1,14,SPRMAN,17,15,SPRSIGN,22,4 } },
    { "Mischief",SCENEDAY, { SPRKID,4,20,SPRCHICKEN,13,21,SPRKID,23,16 } },
    { "A wedding",SCENEDAY, { SPRCHURCH,2,11,SPRSUIT,14,15,SPRWOMAN,22,15,SPRHEART,19,5 } },
    { "The wedding",SCENEROOM, { SPRSUIT,6,15,SPRWOMAN,15,15,SPRHEART,12,5,SPRFIDDLE,24,18 } },
    { "A funeral",SCENERAIN, { SPRGRAVE,3,19,SPRSUIT,13,14,SPRWOMAN,21,14 } },
    { "The will",SCENEROOM, { SPRPAPER,4,8,SPRSUIT,15,13,SPRCHEST,22,20 } },
    { "Stay the night",SCENENIGHT, { SPRHOUSE,3,14,SPRLANTERN,18,18,SPRHEART,24,6 } },
    { "A late supper",SCENEROOM, { SPRFIRE,2,16,SPRWOMAN,14,14,SPRMAN,23,14 } },
    { "Dad wants a job",SCENEDAY, { SPRBARN,2,14,SPRMAN,15,15,SPRPLOW,22,18 } },
    { "Room for one more",SCENEDAY, { SPRHOUSE,2,14,SPRWOMAN,16,15,SPRMAN,23,15 } },
    { "The farm is yours",SCENEDAY, { SPRBARN,2,14,SPRMAN,15,15,SPRPAPER,22,7 } },
    { "Hat in hand",SCENEDAY, { SPRHOUSE,2,14,SPRSUIT,18,16,SPRCOINS,23,6 } },
    { "The money comes back",SCENEROAD, { SPRWAGON,3,16,SPRMONEY,20,6 } },
    { "The fence line",SCENERIVER, { SPRFENCE,2,18,SPRMAN,17,14 } },
    { "Supper for two",SCENEROOM, { SPRMAN,2,14,SPRWOMAN,23,14,SPRBOLT,14,4 } },
    { "Christmas",SCENESNOW, { SPRPINE,3,12,SPRHOUSE,14,14,SPRFIDDLE,23,4 } },
    { "What you know",SCENEROOM, { SPRPAPER,4,8,SPRMAN,17,14,SPRMASK,23,5 } },
    { "It came out",SCENEROOM, { SPRBOTTLE,3,17,SPRMAN,12,12,SPRWOMAN,22,14 } },
    { "The heirloom",SCENEROOM, { SPRCHEST,3,18,SPRWOMAN,18,14 } },
    { "Somebody was in",SCENENIGHT, { SPRHOUSE,2,13,SPRBANDIT,18,16 } },
    { "The new preacher",SCENEDAY, { SPRTENT,1,13,SPRSUIT,18,15 } },
    { "Running away to sea",SCENERIVER, { SPRKID,4,17,SPRFLATBOAT,14,14 } },
    { "The brown jug",SCENEDAY, { SPRPIG,3,20,SPRBOTTLE,14,19,SPRKID,23,18 } },
    { "Not a farmer",SCENEDAY, { SPRKID,5,17,SPRCROW,16,5,SPRCROW,22,12,SPRPAPER,17,20 } },
    { "The good plate",SCENEROOM, { SPRKID,6,17,SPRCRACK,14,23 } },
    { "Home for good",SCENEDAY, { SPRHOUSE,2,14,SPRMAN,18,16,SPRCHEST,24,24 } },
    { "Who's getting",SCENEDAY, { SPRBARN,3,13,SPRMAN,19,15 } },
    { "The wrong bed",SCENENIGHT, { SPRBED,8,18,SPRBOLT,5,6 } },
    { "Her mother",SCENEROOM, { SPRWOMAN,5,14,SPRWOMAN,15,13,SPRBOLT,23,4 } },
    { "A letter you",SCENEROOM, { SPRPAPER,5,9,SPRWOMAN,18,14 } },
    { "Her cooking",SCENEROOM, { SPRWOMAN,4,14,SPRFIRE,14,20,SPRDOG,22,22 } },
    { "The old man's pipe",SCENEDAY, { SPRBARN,3,14,SPRFIRE,8,5,SPRMAN,20,15 } },
    { "Moving in",SCENEDAY, { SPRHOUSE,2,13,SPRWAGON,15,18 } },
    { "The recipe",SCENEROOM, { SPRBED,2,17,SPRWOMAN,20,14 } },
    { "Brother against",SCENEDAY, { SPRMAN,5,14,SPRMAN,17,14,SPRBOLT,12,3 } },
    { "A partner",SCENEROOM, { SPRSUIT,4,14,SPRPAPER,14,7,SPRMAN,21,14 } },
    { "The hat mill",SCENERIVER, { SPRWHEEL,3,14,SPRHOUSE,14,13 } },
    { "By the pond",SCENERIVER, { SPRMAN,6,13,SPRWOMAN,14,13,SPRHEART,12,3 } },
    { "The cousin from",SCENEDUSTY, { SPRHORSE,3,17,SPRMAN,17,14,SPRGUN,23,8 } },
    { "The letter with no",SCENEROOM, { SPRPAPER,5,9,SPRCARDS,17,17 } },
    { "The Bible with",SCENEROOM, { SPRBOOK,9,11,SPRLANTERN,23,16 } },
    { "Not speaking",SCENEDAY, { SPRHOUSE,2,13,SPRCLOUD,14,3,SPRMAN,20,15 } },
    { "They're building",SCENEDAY, { SPRFENCE,2,17,SPRFENCE,16,17,SPRMAN,12,6 } },
    { "The duel",SCENEDRY, { SPRMAN,2,15,SPRMAN,23,15,SPRGUN,12,14 } },
    { "The poison pen",SCENEROOM, { SPRPAPER,3,8,SPRPAPER,13,14,SPRMASK,22,6 } },
    { "The family picture",SCENEDAY, { SPRMAN,3,15,SPRWOMAN,11,15,SPRKID,19,19,SPRSCREEN,17,3 } },
    { "Out of the will",SCENEROOM, { SPRPAPER,4,8,SPRCRACK,14,16 } },
    { "The seance",SCENENIGHT, { SPRORB,11,17,SPRGHOST,12,3,SPRWOMAN,1,15,SPRWOMAN,24,15 } },
    { "News from the gold",SCENEDRY, { SPRCHEST,9,17,SPRCOINS,12,7 } },
    { "The snake oil",SCENEROAD, { SPRBOTTLE,4,16,SPRSUIT,14,13,SPRWAGON,19,20 } },
    { "The other side",SCENERAIN, { SPRSOLDIER,4,14,SPRPAPER,16,8,SPRDOG,20,22 } },
    { "The telephone",SCENEROOM, { SPRPHONE,5,9,SPRMAN,18,14 } },
    { "The car",SCENEROAD, { SPRCAR,8,18,SPRDUST,1,20 } },
    { "The reunion",SCENEDAY, { SPRTENT,1,12,SPRMAN,14,16,SPRWOMAN,20,16,SPRKID,27,20 } },
    { "The dog",SCENEDAY, { SPRDOG,10,20,SPRHOUSE,17,12 } },
    { "Who broke the wagon",SCENEDAY, { SPRWAGON,2,18,SPRTREE,18,9,SPRWHEEL,20,3 } },
    { "Baby",SCENEROOM, { SPRBABY,12,17,SPRHEART,13,7 } },
    { "School",SCENEDAY, { SPRHOUSE,3,14,SPRBELL,14,4,SPRKID,19,20 } },
    { "Sick Kid",SCENEROOM, { SPRBED,9,16,SPRBOTTLE,2,19 } },
    { "death in the family",SCENEDAY, { SPRGRAVE,12,18,SPRTREE,1,13,SPRCROW,22,5 } },
    { "loss at home",SCENEDAY, { SPRGRAVE,12,18,SPRTREE,1,13,SPRCROW,22,5 } },
    { "gun in the yard",SCENEDAY, { SPRMAN,3,15,SPRGUN,14,14,SPRHOUSE,19,18 } },
    { "neighbor needs money",SCENEROAD, { SPRMAN,4,15,SPRCOINS,15,21,SPRHOUSE,19,12 } },
    { "Your fence",SCENEDAY, { SPRFENCE,0,21,SPRFENCE,12,21,SPRMAN,21,13 } },
    { "Pick a side",SCENEDAY, { SPRHOUSE,10,8,SPRMAN,1,16,SPRMAN,23,16 } },
    { "Fire on the hill",SCENENIGHT, { SPRHOUSE,10,17,SPRFIRE,9,9,SPRFIRE,17,9 } },
    { "Somebody's mad at you",SCENEROAD, { SPRMAN,4,15,SPRBOLT,16,6,SPRSUIT,21,15 } },
    { "church roof",SCENERAIN, { SPRCHURCH,5,12,SPRMAN,20,16 } },
    { "paper wants a word",SCENEROOM, { SPRPAPER,4,9,SPRSUIT,15,14,SPRBOOK,20,3 } },
    { "mayor",SCENEROOM, { SPRSUIT,4,14,SPRPAPER,15,11,SPRBELL,23,8 } },
    { "Walking Off",SCENEROAD, { SPRMAN,3,15,SPRMAN,13,16,SPRMAN,23,17 } },
    { "Men with guns",SCENEDAY, { SPRSOLDIER,1,15,SPRSOLDIER,11,16,SPRSOLDIER,21,15 } },
    { "quartermaster",SCENEDAY, { SPRSOLDIER,2,15,SPRPAPER,13,13,SPRBARN,20,14 } },
    { "Riders at night",SCENENIGHT, { SPRHORSE,1,18,SPRHORSE,17,16,SPRLANTERN,12,8 } },
    { "Deserters",SCENEDAY, { SPRSOLDIER,3,15,SPRSOLDIER,19,15,SCENEGOOD+GOODCORN,11,17 } },
    { "militia",SCENEDAY, { SPRTENT,1,14,SPRSOLDIER,20,15 } },
    { "wagon and a flag",SCENEDAY, { SPRFLAG,1,9,SPRWAGON,14,17 } },
    { "Visitors at the crossing",SCENEDAY, { SPRTREE,1,11,SPRMAN,13,15,SPRWOMAN,22,15 } },
    { "Rebellion",SCENEDAY, { SPRFLAG,2,9,SPRSOLDIER,13,15,SPRSOLDIER,22,15 } },
    { "Invasion",SCENEDAY, { SPRFLAG,2,9,SPRSOLDIER,13,15,SPRSOLDIER,22,15 } },
    { "Wounded Knee",SCENESNOW, { SPRGRAVE,4,19,SPRGRAVE,20,19,SPRFLAKE,13,5 } },
    { "Emancipation",SCENEDAY, { SPRPAPER,3,8,SPRMAN,13,15,SPRWOMAN,22,15 } },
    { "Trail of Tears",SCENESNOW, { SPRMAN,1,15,SPRWOMAN,10,15,SPRKID,19,18,SPRPINE,25,13 } },
    { "Indian Removal",SCENEDAY, { SPRPAPER,3,8,SPRSOLDIER,20,15 } },
    { "Slave Trade",SCENENIGHT, { SPRPAPER,4,10,SPRLANTERN,15,14 } },
    { "Slave Power",SCENEDAY, { SPRCAPITOL,9,12,SPRBOLT,1,5,SPRBOLT,26,5 } },
    { "Embargo",SCENERIVER, { SPRSTEAMBOAT,1,14,SPRSIGN,21,5 } },
    { "Raid",SCENENIGHT, { SPRHORSE,1,18,SPRHORSE,17,16,SPRFIRE,13,9 } },
    { "Federal Reserve",SCENEDAY, { SPRBANK,3,14,SPRCOINS,19,21 } },
    { "Income Tax",SCENEROAD, { SPRSUIT,4,15,SPRPAPER,15,13,SPRCOINS,23,21 } },
    { "Peace in Europe",SCENEDAY, { SPRFLAG,2,9,SPRSOLDIER,14,15,SPRHEART,24,7 } },
    { "Bleeding Kansas",SCENEDRY, { SPRMAN,2,15,SPRBOOM,10,5,SPRMAN,22,15 } },
    { "Border Fight",SCENEDAY, { SPRMAN,2,15,SPRSIGN,11,13,SPRMAN,22,15 } },
    { "Treaty",SCENEROOM, { SPRSUIT,2,14,SPRPAPER,12,9,SPRSUIT,22,14 } },
    { "Compromise",SCENEROOM, { SPRSUIT,2,14,SPRPAPER,12,9,SPRSUIT,22,14 } },
    { "settlement",SCENEROOM, { SPRSUIT,2,14,SPRPAPER,12,9,SPRSUIT,22,14 } },
    { "Pact",SCENEROOM, { SPRSUIT,2,14,SPRPAPER,12,9,SPRSUIT,22,14 } },
    { "Nebraska Act",SCENEROOM, { SPRSUIT,2,14,SPRPAPER,12,9,SPRSUIT,22,14 } },
    { "Secession",SCENEDAY, { SPRFLAG,1,9,SPRCRACK,16,24,SPRCAPITOL,15,11 } },
    { "Peaceful Split",SCENEDAY, { SPRFLAG,1,9,SPRSUIT,14,15,SPRSUIT,23,15 } },
    { "vote",SCENEROAD, { SPRPAPER,3,8,SPRMAN,13,15,SPRWOMAN,22,15 } },
    { "Nitrogen Fertilizer",SCENEDAY, { SPRSHOP,2,19,SPRROWS,16,24 } },
    { "Peanut Butter",SCENEROOM, { SCENEGOOD+GOODPEANUTS,3,18,SCENEGOOD+GOODPEANUTS,19,18,SPRBOTTLE,13,10 } },
    { "War",SCENEDAY, { SPRSOLDIER,1,15,SPRSOLDIER,21,15,SPRBOOM,10,6 } },
    { "Purchase",SCENEROOM, { SPRPAPER,4,9,SPRSUIT,14,14,SPRMONEY,23,18 } },
    { "Election",SCENEDAY, { SPRCAPITOL,9,12,SPRFLAG,0,2 } },
    { "Gold",SCENEDRY, { SPRMAN,3,15,SPRCOINS,14,21 } },
    { "Tariff",SCENERIVER, { SPRSTEAMBOAT,8,14,SPRSIGN,1,3 } },
    { "Women Vote",SCENEROAD, { SPRWOMAN,2,15,SPRWOMAN,12,15,SPRPICKET,22,8 } },
    { "Prohibition",SCENEROOM, { SPRBOTTLE,5,12,SPRSIGN,15,10 } },
    { "Jury duty",SCENEROOM, { SPRMAN,2,15,SPRPAPER,13,9,SPRSUIT,22,14 } },
    { "The locked barn",SCENENIGHT, { SPRBARN,8,12,SPRLANTERN,2,18 } },
    { "Something in the corn",SCENENIGHT, { SPRROWS,2,24,SPRROWS,17,24,SPRDOG,9,14 } },
    { "A thing with a name",SCENEDAY, { SPRMAN,3,15,SPRCHEST,17,19 } },
    { "What people say",SCENEROOM, { SPRWOMAN,1,14,SPRMAN,12,14,SPRSUIT,22,14 } },
    { "On the fence",SCENEDAY, { SPRFENCE,2,20,SPRMAN,12,11 } },
    { "A club",SCENEROOM, { SPRMAN,1,14,SPRFLAG,11,5,SPRSUIT,22,14 } },
    { "The bell is gone",SCENENIGHT, { SPRCHURCH,2,6,SPRBELL,18,18,SPRBANDIT,23,15 } },
    { "The county seat",SCENEDAY, { SPRCAPITOL,2,12,SPRWAGON,19,18 } },
    { "The ball game",SCENEDAY, { SPRMAN,3,15,SPRPICKET,12,20,SPRSUIT,22,15 } },
    { "A town is dying",SCENEDUSTY, { SPRHOUSE,2,12,SPRSIGN,20,15 } },
    { "A road to the next",SCENEROAD, { SPRWAGON,3,16,SPRMAN,21,15 } },
    { "Fire in town",SCENENIGHT, { SPRHOUSE,1,11,SPRFIRE,4,6,SPRMAN,21,15 } },
    { "A shop went broke",SCENEDAY, { SPRSHOP,2,10,SPRMAN,21,15 } },
    { "Somebody from church",SCENEDAY, { SPRCHURCH,2,7,SPRSUIT,20,15 } },
    { "A song at the store",SCENEROOM, { SPRFIDDLE,4,14,SPRMAN,12,15,SPRWOMAN,22,15 } },
    { "A town holiday",SCENEDAY, { SPRFLAG,1,6,SPRMAN,9,15,SPRKID,18,18,SPRWOMAN,24,15 } },
    { "Behind the tavern",SCENENIGHT, { SPRMAN,5,15,SPRBOOM,13,10,SPRBANDIT,20,15 } },
    { "The empty town",SCENEDUSTY, { SPRHOUSE,2,12,SPRGHOST,20,13 } },
    { "Where it lives",SCENENIGHT, { SPRPINE,1,8,SPRMASK,12,12,SPRMAN,23,15 } },
    { "Down the river",SCENEDAY, { SPRFLATBOAT,3,16,SPRMAN,22,15 } },
    { "In the woods",SCENEDAY, { SPRPINE,1,8,SPRPINE,10,10,SPRMAN,22,15 } },
    { "On the road",SCENEROAD, { SPRWAGON,2,16,SPRHORSE,17,17 } },
    { "A town you don't know",SCENEDAY, { SPRSIGN,2,14,SPRSHOP,10,11,SPRWOMAN,25,15 } },
    { "You sat down in the",SCENEDRY, { SPRMAN,10,16,SPRCROW,2,18,SPRCROW,24,18 } },
    { "You had an idea",SCENENIGHT, { SPRBARN,2,10,SPRLANTERN,22,16 } },
    { "The newspaper came",SCENEROOM, { SPRPAPER,4,14,SPRSUIT,20,15 } },
    { "Somebody's still here",SCENENIGHT, { SPRHOUSE,2,12,SPRGHOST,19,13 } },
    { "Somebody has a plan",SCENENIGHT, { SPRBANDIT,3,15,SPRLANTERN,14,18,SPRMAN,22,15 } },
    { "A wagon full of",SCENEROAD, { SPRWAGON,2,16,SPRCROW,17,12,SPRMAN,23,15 } },
    { "The door under",SCENENIGHT, { SPRROCKS,3,18,SPRLANTERN,14,16,SPRMAN,21,15 } },
    { "Somebody's secret",SCENEDAY, { SPRHORSE,2,17,SPRMAN,20,15 } },
    { "The hissing jug",SCENEROOM, { SPRBOTTLE,13,12,SPRBOOM,12,3 } },
    { "A letter about gas",SCENEROOM, { SPRPAPER,4,9,SPRSUIT,18,14 } },
    { "The steel bottle",SCENENIGHT, { SPRBOTTLE,5,16,SPRMAN,17,15 } },
    { "The propane car",SCENEROAD, { SPRCAR,8,18,SPRBOTTLE,1,17 } },
    { "The oil company",SCENEDAY, { SPRSUIT,3,15,SPRCAR,14,18 } }
};
/* anything that isn't in the table is something Congress did */
const struct scene scene_other={ "",SCENEDAY, { SPRCAPITOL,9,13,SPRFLAG,0,3 } };
/* End comma spacing override */

unsigned int sprite_color(char dot) {
    switch (dot) {
        case 'K': { return COLRGB(34,30,40); }
        case 'W': { return COLRGB(240,240,236); }
        case 'G': { return COLRGB(168,168,176); }
        case 'g': { return COLRGB(98,98,108); }
        case 'R': { return COLRGB(200,48,44); }
        case 'r': { return COLRGB(206,110,116); }
        case 'P': { return COLRGB(244,160,164); }
        case 'O': { return COLRGB(240,136,36); }
        case 'Y': { return COLRGB(250,220,80); }
        case 'D': { return COLRGB(222,170,50); }
        case 'L': { return COLRGB(76,156,66); }
        case 'l': { return COLRGB(40,96,50); }
        case 'C': { return COLRGB(140,200,240); }
        case 'B': { return COLRGB(56,104,190); }
        case 'b': { return COLRGB(40,62,124); }
        case 'M': { return COLRGB(138,76,150); }
        case 'N': { return COLRGB(158,104,60); }
        case 'n': { return COLRGB(98,62,38); }
        case 'T': { return COLRGB(222,194,146); }
        case 'S': { return COLRGB(248,212,182); }
        case 'o': { return COLRGB(166,124,80); }
    }
    return BLACK;
}

/* the graphs give every good its own color, but in a picture a potato looks like a potato */
unsigned int good_paint(int good) {
    switch (good) {
        case GOODCORN: case GOODWHEAT: { return COLRGB(240,200,70); }
        case GOODPOTATOES: case GOODPEANUTS: { return COLRGB(186,136,84); }
        case GOODTOMATOES: { return COLRGB(206,50,42); }
        case GOODCOTTON: { return COLRGB(244,244,240); }
        case GOODPUMPKINS: { return COLRGB(232,120,30); }
        case GOODTOBACCO: { return COLRGB(76,136,60); }
        case GOODFISH: { return COLRGB(150,176,196); }
        case GOODTIMBER: case GOODFURNITURE: case GOODCIGARS: { return COLRGB(140,90,52); }
        case GOODCOAL: { return COLRGB(44,42,50); }
        case GOODCLOTHES: { return COLRGB(74,104,170); }
        case GOODBREAD: case GOODPIE: case GOODWHISKEY: { return COLRGB(206,146,70); }
    }
    return COLRGB(120,124,136);
}

void draw_sprite(int sprite,int x,int y,int scale) {
    int i,j;
    if (sprite>=SCENEGOOD) { draw_icon_as(sprite-SCENEGOOD,x,y,scale,0,good_paint(sprite-SCENEGOOD));return; }
    for (i=0;i<SPRITEROWS&&sprite_rows[sprite][i]!=NULL;i++) {
        for (j=0;sprite_rows[sprite][i][j]!='\0';j++) {
            if (sprite_rows[sprite][i][j]!='.') { gfx_rect_fill(x+j*scale,y+i*scale,scale,scale,sprite_color(sprite_rows[sprite][i][j])); }
        }
    }
}

/* the sky, the ground and whatever's falling. Everything stands on about row 20 to 27 */
void scene_back(int back,int x,int y,int scale) {
    const unsigned int skies[10]={ COLRGB(132,190,232),COLRGB(240,206,140),COLRGB(176,192,210),COLRGB(108,122,142),COLRGB(132,190,232),COLRGB(206,178,134),COLRGB(26,30,66),COLRGB(150,200,232),COLRGB(150,200,232),COLRGB(196,154,104) };
    const unsigned int grounds[10]={ COLRGB(92,168,76),COLRGB(190,146,86),COLRGB(236,240,246),COLRGB(82,120,66),COLRGB(48,104,176),COLRGB(142,102,66),COLRGB(36,62,48),COLRGB(178,148,104),COLRGB(140,160,90),COLRGB(140,102,64) };
    int n;
    gfx_rect_fill(x,y,SCENESIZE*scale,20*scale,skies[back]);
    gfx_rect_fill(x,y+20*scale,SCENESIZE*scale,12*scale,grounds[back]);
    if (back==SCENERAIN) { for (n=0;n<16;n++) { gfx_rect_fill(x+(n*7%31)*scale,y+(3+n*5%25)*scale,scale,2*scale,COLRGB(150,184,226)); } }
    if (back==SCENESNOW) { for (n=0;n<16;n++) { gfx_rect_fill(x+(n*7%31)*scale,y+(n*5%20)*scale,scale,scale,WHITE); } }
    if (back==SCENENIGHT) { gfx_rect_fill(x+25*scale,y+3*scale,4*scale,4*scale,COLRGB(236,232,200));for (n=0;n<9;n++) { gfx_rect_fill(x+(n*11%30)*scale,y+(n*5%14)*scale,scale,scale,WHITE); } }
    if (back==SCENERIVER) { for (n=0;n<9;n++) { gfx_rect_fill(x+(n*11%28)*scale,y+(22+n*4%10)*scale,3*scale,scale,COLRGB(120,170,226)); } }
    if (back==SCENERAILS) {
        for (n=0;n<8;n++) { gfx_rect_fill(x+(n*4+1)*scale,y+27*scale,2*scale,2*scale,COLRGB(98,62,38)); }
        gfx_rect_fill(x,y+27*scale,SCENESIZE*scale,scale,COLRGB(98,98,108));
    }
}

/* 1 if name has part in it */
int name_has(const char* name,const char* part) {
    int n;
    for (;*name;name++) {
        for (n=0;part[n]&&name[n]==part[n];n++) { }
        if (!part[n]) { return 1; }
    }
    return 0;
}

const struct scene* find_scene(const char* name) {
    int n;
    for (n=0;n<SCENECOUNT;n++) { if (name_has(name,scene_table[n].name)) { return &scene_table[n]; } }
    return &scene_other;
}

/* the picture for an event, SCENESIZE*scale dots wide and high. Things that go past the edge get their edge covered by whoever draws the frame */
void draw_scene(const char* name,int x,int y,int scale) {
    const struct scene *scene=find_scene(name);
    int n;
    scene_back(scene->back,x,y,scale);
    for (n=0;n<SCENETHINGS;n++) {
        if (scene->things[n*3]!=SPRNONE) { draw_sprite(scene->things[n*3],x+scene->things[n*3+1]*scale,y+scene->things[n*3+2]*scale,scale); }
    }
}

#endif
