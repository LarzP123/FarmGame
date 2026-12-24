#ifndef PORTRAITS
#define PORTRAITS
/* The same pixel portrait and badges appear before and after a hire. */
const char* eye_names[]={ "Blue eyes","Green eyes","Hazel eyes","Brown eyes" };
const char* hair_names[]={ "Blond hair","Red hair","Chestnut hair","Brown hair","Black hair" };
const unsigned int eyes[]={ COLRGB(52,123,222),COLRGB(27,141,83),COLRGB(155,118,40),COLRGB(91,49,27) };
const unsigned int hair_colors[]={ COLRGB(255,204,108),COLRGB(192,68,28),COLRGB(140,75,38),COLRGB(83,43,33),COLRGB(29,21,33) };
const unsigned int complexions[]={ 0xfff3eb,0xffeee3,0xffecdf,0xffe7da,0xffe6d5,0xffe1cf,0xffdfca };
const unsigned int coats[]={ COLRGB(181,65,41),COLRGB(46,133,81),COLRGB(180,107,22),COLRGB(110,74,156),COLRGB(42,94,154),COLRGB(160,48,88) };
const unsigned int black_skin[3]={ COLRGB(122,78,52),COLRGB(100,62,42),COLRGB(146,96,64) };
const unsigned int native_skin[3]={ COLRGB(176,116,78),COLRGB(160,102,66),COLRGB(188,130,90) };
unsigned int shade(unsigned int c) { return ((c&0xfcfcfc)>>2)*3; }

const char* build_label(const struct person* p) {
    int h=feature(p,HEIGHT);
    return h>=5?"Very tall":h>=4?"Tall":h<=1?"Petite":h==2?"Short":"Average height";
}
const char* face_label(const struct person* p) {
    if (p->scar) { return "Cheek scar"; }
    if (copies(p,FRECKLE)==2) { return "Freckles"; }
    return copies(p,DIMPLE)==2?"Dimples":(p->style&8)?"Arched brows":"Straight brows";
}
const char* sleep_label(const struct person* p) {
    return poor_sleep(p)?"Sleep apnea":(p->style&16)?"Early riser":"Night owl";
}
const char* hair_label(const struct person* p) {
    return copies(p,CURL)==2?"Curly hair":copies(p,CURL)?"Wavy hair":"Straight hair";
}

/* 17 by 19, drawn directly at integer scales in the game's own palette. */
/* what people have on their heads. A dot leaves whatever is there, and a space takes it away.
K is the hat, D its shadow, F feathers and lace, R ribbon, Y straw and G flowers. The men's hats are
k black, g gray, N and n brown, l green, u blue and t red */
#define WEARNOTHING -1
#define WEARPLUME 0
#define WEARFLOWERS 1
#define WEARSTRAW 2
#define WEARBONNET 3
#define WEARSCARF 4
#define WEARBOW 5
#define WEARTOP 6     /* the men's start here */
#define WEARWIDE 7
#define WEARFELT 8
#define WEARCAP 9
#define WEARBERET 10
#define WEARTOQUE 11
#define WEARKNIT 12
#define WEARFUR 13
#define WEARBOWLER 14
#define WEARCLOCHE 15
/* the 1600s and 1700s back in Europe */
#define WEARMOB 16
#define WEARPURITAN 17
#define WEARKOLPAK 18
#define WEARMITRE 19
#define WEARGLIB 20
#define WEARCOIF 21
#define WEARFONTANGE 22
#define WEARGOLDCAP 23
#define WEARWREATH 24
#define WEARHOOD 25
#define WEARGRAND 26  /* from here on they're 19 across, so they stick out past the picture */
#define WEARPICTURE 27
#define WEARTRICORNE 28
#define WEARTRIWIG 29
#define WEARWIG 30
#define WEARFULLWIG 31
#define WEARCAVALIER 32
#define WEARPOUF 33
#define WEARWINGBOW 34
#define WEARS 35
#define WEARROWS 19
const char* wear_rows[WEARS][WEARROWS]={
    { "    FFFF  FF     ",
      "   FFFFFFFFFF    ",
      "    KKFFFKKKK    ",
      "    RRRRRRRRR    ",
      "KKKKKKKKKKKKKKKKK",
      ".DDDhhhhhhhhhDDD." },
    { "        G GG     ",
      "    KKKGFGFGG    ",
      "   KKKKKGFGKKK   ",
      "   RRRRRRRRRRR   ",
      " KKKKKKKKKKKKKKK ",
      ".DDhhhhhhhhhhhDD." },
    { "                 ",
      "    YYYYYYYYY    ",
      "    YYYYYYYYY    ",
      "    RRRRRRRRR    ",
      " YYYYYYYYYYYYYYY ",
      "..hhhhhhhhhhhhh.." },
    { "     KKKKKKK     ",
      "   KKKKKKKKKKK   ",
      "  KKKKKKKKKKKKK  ",
      " KRRRRRRRRRRRRRK ",
      "KKFFFFFFFFFFFFFKK",
      "KF.............FK",
      "KF.............FK",
      "KF.............FK",
      "KF.............FK",
      " KF...........FK ",
      " KF...........FK ",
      "  K...........K  ",
      "  R...........R  ",
      "   R.........R   ",
      "   .R.......R.   ",
      "  ....RR.RR....  ",
      ".......RRR.......",
      "......R...R......" },
    { "      KKKKK      ",
      "    KKFKKKFKK    ",
      "   KKKKKFKKKKK   ",
      "  KKFKKKKKKKFKK  ",
      "  KKKKKFKKKFKKK  ",
      "  KDDDDDDDDDDDK  ",
      "..............KKK",
      "..............KK.",
      "...............KK" },
    { "..........RR.RR..",
      "..........RRDRR..",
      "..........RR.RR.." },
    { "    kkkkkkkkk    ",
      "    kkkkkkkkk    ",
      "    kkkkkkkkk    ",
      "    ggggggggg    ",
      " kkkkkkkkkkkkkkk " },
    { "                 ",
      "     NNNNNNN     ",
      "    NNNNNNNNN    ",
      "    nnnnnnnnn    ",
      "NNNNNNNNNNNNNNNNN" },
    { "           F     ",
      "     lllllFF     ",
      "    lllllllFl    ",
      "    SSSSSSSSS    ",
      "  lllllllllllll  " },
    { "                 ",
      "                 ",
      "     ggggggggg   ",
      "   gggggggggggg  ",
      "  ggggggggggggggg" },
    { "        k        ",
      "    kkkkkkkkkk   ",
      "  kkkkkkkkkkkkkk ",
      "   kkkkkkkkkkkk  ",
      "...kkkkkkkkkkk..." },
    { "  tt   ttt       ",
      "   tttttttttt    ",
      "   ttttttttttt   ",
      "  ttttttttttttt  ",
      "  FFFFFFFFFFFFF  " },
    { "       FFF       ",
      "     uuuuuuu     ",
      "    uuuuuuuuu    ",
      "   uuuuuuuuuuu   ",
      "  FuFuFuFuFuFuF  " },
    { "    nnnnnnnnn    ",
      "   nnnnnnnnnnn   ",
      "  nnnnnnnnnnnnn  ",
      "  nnnnnnnnnnnnn  ",
      "  NNNNNNNNNNNNN  " },
    { "                 ",
      "     kkkkkkk     ",
      "    kkkkkkkkk    ",
      "    ggggggggg    ",
      "  kkkkkkkkkkkkk  " },
    { "                 ",
      "    KKKKKKKKK    ",
      "   KKKKKKKKKKK   ",
      "  KKKKKKKKKGKKK  ",
      "  RRRRRRRRGGGRR  ",
      " KKKKKKKKKKGKKKK " },
    { "     FWFFFWF     ",
      "   FFFFFFFFFFF   ",
      "  FFFFFFFFFFFFF  ",
      " FFFFFFFFFFFFFFF ",
      " RRRRRRRRRRRRRRR ",
      "WxWxWxWxWxWxWxWxW",
      "xWx...........xWx",
      "WxW...........WxW",
      " x.............x " },
    { "     kkkkkkk     ",
      "     kkkkkkk     ",
      "    kkkkkkkkk    ",
      "    gggSwSggg    ",
      "kkkkkkkkkkkkkkkkk",
      ".kkkkkkkkkkkkkkk.",
      " hH...........Hh ",
      " Hh...........hH ",
      " hH...........Hh ",
      " Hh...........hH ",
      " hH...........Hh ",
      " Hh...........hH ",
      " hH...........Hh ",
      " Hh...........hH ",
      " hH...........Hh " },
    { "     tttttt  FF  ",
      "   ttttttttSFF   ",
      "  tttttttttSStt  ",
      " nNnnnNnnnNnnnNn ",
      "nnnNnnnNnnnNnnnNn",
      " nnNnnnNnnnNnnnN ",
      ".................",
      ".................",
      ".................",
      ".................",
      ".................",
      ".................",
      "....dddd.dddd....",
      "...dd.......dd...",
      "...d.........d..." },
    { "       RFR       ",
      "      SSSSS      ",
      "     SSStSSS     ",
      "    SSStwtSSS    ",
      "    SSSStSSSS    ",
      "   RRSRRSRRSRR   ",
      ".................",
      ".................",
      ".FF...........FF.",
      ".xx...........xx.",
      ".FF...........FF.",
      ".xx...........xx.",
      "....dddd.dddd...." },
    { "    hhhhhhhhh    ",
      "  hhhHhhhHhhhHh  ",
      " hhHhhhHhhhHhhhh ",
      " hHhhhHhhhHhhhHh ",
      "hhhhHhhhHhhhHhhhh",
      "hhHhhhHhhHhhhHhhh",
      "hHh.hh.h.hh.h.hHh",
      "hhH...........Hhh",
      "Hhh...........hhH",
      "hhH...........Hhh",
      "Hhh...........hhH",
      "hhH...........Hhh",
      "Hhh...........hhH",
      "hhH...........Hhh",
      "Hhh...........hhH",
      "hhH...........Hhh" },
    { "     FFFFFFF     ",
      "   FFFFFFFFFFF   ",
      "  FFFFFFFFFFFFF  ",
      " FFFFFFFFFFFFFFF ",
      " FFFxWxWxWxWxFFF ",
      " FFx.........xFF ",
      " FF...........FF ",
      " Fx...........xF ",
      " FF...........FF ",
      " Fx...........xF ",
      " FF...........FF ",
      " Fx...........xF ",
      "  xF.........Fx  ",
      "   xF.......Fx   ",
      "  .............  ",
      "  .............  " },
    { "  WxWxWxWxWxWxW  ",
      "  WxWxWxWxWxWxW  ",
      "  RWRWRWRWRWRWR  ",
      "  RRRRRRRRRRRRR  ",
      " hhhHhhhHhhhHhhh ",
      " hHhhh.....hhhHh ",
      " hHh.........hHh ",
      " Hhh.........hhH ",
      " hH...........Hh ",
      " Hh...........hH ",
      " hH...........Hh ",
      " Hh...........hH ",
      " hH...........Hh ",
      " Hh...........hH ",
      " hH...........Hh ",
      " Hh...........hH " },
    { "     SSSSSSS     ",
      "   SSYSSYSSYSS   ",
      "  SYSSYSSYSSYSS  ",
      " SSSYSSYSSYSSYSS ",
      " SYSSYSSYSSYSSYS ",
      " SSxWxWxWxWxWxSS ",
      " SS...........SS ",
      " SY...........YS ",
      " SS...........SS ",
      " YS...........SY ",
      " RR...........RR ",
      " R.............R ",
      "RR.............RR" },
    { "                 ",
      "   hhhhhhhhhhh   ",
      "  GlwlGlYlGlwlG  ",
      " lGGlYYlGGlYYlGl ",
      " .lGlwlGlwlGlwl. ",
      ".................",
      " tY.............t",
      " tY.............t",
      "tuY............tu",
      "tuY............tu",
      "tuY............tu",
      "tuY............tu",
      "tuY............tu",
      "tu..............u" },
    { "    KKKKKKKKK    ",
      "  KKKKKKKKKKKKK  ",
      " KKKKDDDDDDDKKKK ",
      " KKDhhhhhhhhhDKK ",
      "KKDhhhhh.hhhhhDKK",
      "KKD...........DKK",
      "KKK...........KKK",
      "KKD...........DKK",
      "KKK...........KKK",
      "KKD...........DKK",
      "KKK...........KKK",
      "KKD...........DKK",
      "KKK...........KKK",
      "KKD...........DKK",
      "KKKD.........DKKK",
      "KKKKD.......DKKKK",
      "KKKKKK.....KKKKKK" },
    { "    FFF GGG  FF    ",
      "   FFFFGGFGGFFFF   ",
      "  KFFFFFGGGFFFFKK  ",
      "  RRRRRRRRRRRRRRR  ",
      "KKKKKKKKKKKKKKKKKKK",
      "KKKKKKKKKKKKKKKKKKK",
      "..DD...........DD.." },
    { "      FFFFFFF      ",
      "    FFFFFFFFFFF    ",
      "   FFGFFFGFFFGFF   ",
      "  RRRRRRRRRRRRRRR  ",
      "FFFFFFFFFFFFFFFFFFF",
      "wFwFwFwFwFwFwFwFwFw",
      "..ww...........ww.." },
    { "      kkkkkkk      ",
      "  kkkkkkkkkkkkkkk  ",
      "kkkkkkkkkkkkkwtkkkk",
      "SSkkkkkkkkkkkkkkkSS",
      "..SSSkkkkkkkkkSSS..",
      ".....SSSkkkSSS.....",
      "........SSS........",
      "...................",
      "  hH...........Hh  ",
      "  Hh...........hH  ",
      "  hH...........Hh  ",
      "  Hh...........hH  ",
      "  hH...........Hh  ",
      "...................",
      "....kk.......kk....",
      "...kkkk.....kkkk..." },
    { "      kkkkkkk      ",
      "  kkkkkkkkkkkkkkk  ",
      "kkkkkkkkkkkkkwtkkkk",
      "SSkkkkkkkkkkkkkkkSS",
      "..SSSkkkkkkkkkSSS..",
      "  FFFSSSkkkSSSFFF  ",
      "  FFF...SSS...FFF  ",
      " xxx...........xxx ",
      " FFF...........FFF ",
      " xxx...........xxx ",
      " FFF...........FFF ",
      " xxx...........xxx ",
      "  FF...........FF  ",
      "...................",
      "....kk.......kk....",
      "...kkkk.....kkkk..." },
    { "      FFFFFFF      ",
      "    FFFxFFFxFFF    ",
      "   FFxFFFxFFFxFF   ",
      "  FFFFFFFFFFFFFFF  ",
      "  FFxFFF...FFFxFF  ",
      "  FFFF.......FFFF  ",
      " xxxx.........xxxx ",
      "FFFF...........FFFF",
      "FxxF...........FxxF",
      "xFFx...........xFFx",
      "FxxF...........FxxF",
      "xFFx...........xFFx",
      " xx.............xx ",
      "...................",
      "....kk.......kk....",
      "...kkkk.....kkkk..." },
    { "   hhHhhh hhhHhh   ",
      "  hHhhhHh hHhhhHh  ",
      " hhhHhhhHhHhhhHhhh ",
      "hHhhhHhhh hhhHhhhHh",
      "hhhHhhh.....hhhHhhh",
      "hHhhhh.......hhhhHh",
      "hhHh...........hHhh",
      "HhhH...........HhhH",
      "hhHh...........hHhh",
      "HhhH...........HhhH",
      "hhHh...........hHhh",
      "HhhH...........HhhH",
      "hhHh...........hHhh",
      "HhhH...........HhhH",
      "hhHh...........hHhh",
      "HhhH...........HhhH",
      "hHhhh.........hhhHh",
      ".HhhH.........HhhH.",
      "..hHh.........hHh.." },
    { "        KKKKK   FFF",
      "    KKKKKKKKK FFFF ",
      "    KKKKKKKKKFFFxF ",
      "    RRRRRRSRRFxF   ",
      "KKKKKKKKKKKKKKKKKKK",
      "DKKKKKKKKKKKKKKKKKD",
      " hHh...........hHh ",
      " Hhh...........hhH ",
      " hHh...........hHh ",
      " Hhh...........hhH ",
      " hHh...........hHh ",
      " Hhh...........hhH ",
      " hHh...........hHh ",
      " Hhh...........hhH ",
      " hHh...........hHh ",
      " Hhh...........hhH ",
      " hHh...........hHh " },
    { "    FFFFxFxFFFF    ",
      "  FFxFFFFRRRFFxFF  ",
      " FFFFxFFRRSRRFFFFF ",
      " FxFFFFFFRRRFFxFFF ",
      " FFFFxFFFFFFFFFFxF ",
      "  FFFFFF...FFFFFF  ",
      "  FFF.........FFF  ",
      "xxxx...........xxxx",
      "FFFF...........FFFF",
      "xxxx...........xxxx",
      " FF.............FF ",
      " xx...........FFxx ",
      " FF...........xx   ",
      " xx...........FF   ",
      "...............xx  ",
      "...............FF  ",
      "...............x.  " },
    { " kkkkkkk   kkkkkkk ",
      "kkkkkkkkk kkkkkkkkk",
      "kkgkkkkkkkkkkkkkgkk",
      "kkkgkkkkgkgkkkkgkkk",
      " kkkkhhhkkkhhhkkkk ",
      "  kk.hhhh.hhhh.kk  " }
};
const unsigned int wear_colors[7]={ COLRGB(60,70,120),COLRGB(120,50,60),COLRGB(50,46,54),COLRGB(214,200,170),COLRGB(70,110,80),COLRGB(140,90,130),COLRGB(178,120,60) };
const unsigned int ribbon_colors[5]={ COLRGB(200,60,60),COLRGB(80,130,210),COLRGB(240,200,80),COLRGB(236,236,236),COLRGB(130,70,150) };

/* what goes around the neck, from the chin down. W is white and x is the shadow in the folds */
#define NECKNOTHING -1
#define NECKRUFF 0
#define NECKLACE 1
#define NECKJABOT 2
#define NECKSTOCK 3
#define NECKMANTLE 4
#define NECKSCARF 5
#define NECKGOLD 6
#define NECKS 7
#define NECKTOP 14
#define NECKROWS 5
const char* neck_rows[NECKS][NECKROWS]={
    { ".xW...........Wx.",
      "xWxWx.......xWxWx",
      "WxWxWxWxWxWxWxWxW",
      ".WxWxWxWxWxWxWxW.",
      "................." },
    { ".................",
      "....WWW...WWW....",
      "..WWWWWWxWWWWWW..",
      ".WWWWWWWxWWWWWWW.",
      ".xWxWxW.x.WxWxWx." },
    { ".................",
      ".....WWWWWWW.....",
      ".....xWWxWWx.....",
      ".....WxWWWxW.....",
      "......xWxWx......" },
    { ".................",
      ".....kkkkkkk.....",
      ".....kkkkkkk.....",
      "......WxWxW......",
      ".......WWW......." },
    { "nNn...........nNn",
      "NnNnn.......nnNnN",
      "nNnNnNn...nNnNnNn",
      "NnNnNnNnSnNnNnNnN",
      "nNnNn.......nNnNn" },
    { ".................",
      ".....RRRRRRR.....",
      "....WWWsssWWW....",
      "..xWxWWWWWWWxWx..",
      "...xWxWWRWWxWx..." },
    { ".................",
      ".....SSSSSSS.....",
      ".......cSc.......",
      ".....SSSSSSS.....",
      ".......cSc......." }
};

/* somebody who was grown before the 1800s got going dresses like it was still going on, and like they never got off the
boat. Anybody born before 1690 is a 1600s person. Everybody else quits keeping up around 45. year is when you're looking
at them, and dress_year is the year their clothes are from */
#define OLDCENTURY 1690
int dress_year(const struct person* p,int year) { return smaller(year,p->born+45); }
int old_dress(const struct person* p,int year) { return p->born<OLDNAMEYEAR&&!is_native(p->origin)&&year-p->born>=4; }

int old_hat(const struct person* p,int age) {
    int pick=(p->style*7+p->side[0]%89)%100,first=p->born<OLDCENTURY,late=p->born>=1745;
    if (age<16) { return p->female?WEARMOB:pick<40?WEARTRICORNE:WEARNOTHING; }
    if (p->origin==BLACKFAMILY) { return p->female?WEARSCARF:WEARWIDE; }
    if (p->female) {
        switch (p->origin) {
            case GERMAN: { return first?(pick<50?WEARCOIF:WEARGOLDCAP):pick<42?WEARGOLDCAP:pick<76?WEARWINGBOW:WEARMOB; }
            case IRISH: { return pick<65?WEARHOOD:first?WEARCOIF:WEARMOB; }
            case FRENCH: { return first?WEARFONTANGE:pick<70?WEARPOUF:WEARMOB; }
            case SLAVIC: { return pick<55?WEARWREATH:pick<80?WEARSCARF:WEARCOIF; }
        }
        if (first) { return pick<35?WEARPURITAN:WEARCOIF; }
        return pick<(late?20:45)?WEARPOUF:WEARMOB;
    }
    switch (p->origin) {
        case GERMAN: { return first?(pick<60?WEARCAVALIER:WEARFULLWIG):pick<30?WEARTRICORNE:pick<55?WEARTRIWIG:pick<70?WEARMITRE:WEARWIG; }
        case IRISH: { return first?(pick<65?WEARGLIB:WEARCAVALIER):pick<30?WEARGLIB:pick<75?WEARTRICORNE:WEARWIG; }
        case FRENCH: { return first?(pick<60?WEARFULLWIG:WEARCAVALIER):pick<45?WEARTRIWIG:WEARWIG; }
        case SLAVIC: { return WEARKOLPAK; }
    }
    if (first) { return pick<45?WEARPURITAN:pick<75?WEARCAVALIER:WEARFULLWIG; }
    return pick<(late?50:25)?WEARTRICORNE:pick<65?WEARTRIWIG:WEARWIG;
}
int old_neck(const struct person* p) {
    int first=p->born<OLDCENTURY,wear=p->origin==BLACKFAMILY?WEARNOTHING:old_hat(p,40);
    if (wear==WEARHOOD) { return NECKNOTHING; }
    if (wear==WEARGLIB) { return NECKMANTLE; }
    if (p->origin==SLAVIC&&!p->female) { return NECKGOLD; }
    if (first) { return p->origin==GERMAN||p->style%4==0?NECKRUFF:NECKLACE; }
    return p->female?NECKSCARF:p->origin==GERMAN?NECKSTOCK:NECKJABOT;
}
/* gray for the Germans and red for the British, with gold down the front */
unsigned int old_clothes(const struct person* p,int i,int j) {
    const unsigned int cream=COLRGB(232,224,204),black=COLRGB(38,36,44);
    const unsigned int gown[4]={ COLRGB(150,96,92),COLRGB(92,112,136),COLRGB(126,130,88),COLRGB(140,110,66) };
    unsigned int c=COLRGB(96,80,64);
    switch (p->origin) {
        case LOCALFAMILY: { c=COLRGB(186,36,40);break; }
        case GERMAN: { c=COLRGB(116,120,128);break; }
        case IRISH: { c=COLRGB(36,100,60);break; }
        case FRENCH: { c=COLRGB(44,66,140);break; }
        case SLAVIC: { c=COLRGB(136,30,52);break; }
        case NORDIC: { c=COLRGB(48,92,132);break; }
    }
    if (p->female) {
        if (old_hat(p,40)==WEARHOOD) { return wear_colors[p->style%7]; }
        if (p->style%2) { c=gown[(p->style/2)%4]; }
        if (j>=7&&j<=9) { return i%2?ribbon_colors[(p->style/7)%5]:cream; }
        return j%4==0?shade(c):c;
    }
    if (p->born<OLDCENTURY) { return j==8?GOLD:p->style%3==0&&p->origin!=LOCALFAMILY?(j%3==0?c:black):j%3==0?cream:c; } /* slashes in the sleeves */
    if (p->origin==SLAVIC) { return i>=20?GOLD:j>=6&&j<=10&&i%2?GOLD:c; }
    if (j>=6&&j<=10) { return j==8&&i%2?GOLD:cream; } /* a long vest */
    if (j==5||j==11) { return GOLD; }
    return i%2&&(j==4||j==12)?GOLD:c;
}

/* families dress like the old country at first. Every year more of them buy the same clothes as everybody else. The
Germans hang on to their flannel the longest */
int dresses_plain(const struct person* p,int year) {
    int pick=(p->style*11+p->side[1]%83)%100,since=year-(p->origin==FRENCH?1845:p->origin==GERMAN?1895:1875);
    return p->origin==LOCALFAMILY||p->origin==BLACKFAMILY||pick<since*2;
}

/* Under half of the men bother with a hat */
int man_wear(const struct person* p,int year) {
    int pick=(p->style*7+p->side[0]%89)%100,age=year-p->born;
    if (is_native(p->origin)||age<4) { return WEARNOTHING; }
    year=dress_year(p,year);
    if (age<16) { return year>=1890&&pick<40?WEARCAP:WEARNOTHING; }
    if (dresses_plain(p,year)) {
        if (year<1850) { return pick<20?WEARTOP:pick<42?WEARWIDE:WEARNOTHING; }
        if (year<1885) { return pick<26?WEARWIDE:pick<34?WEARTOP:pick<44?WEARBOWLER:WEARNOTHING; }
        return pick<18?WEARWIDE:pick<34?WEARBOWLER:pick<44?WEARCAP:pick<50?WEARSTRAW:WEARNOTHING;
    }
    switch (p->origin) {
        case GERMAN: { return pick<34?WEARFELT:WEARNOTHING; }
        case IRISH: { return pick<40?WEARCAP:WEARNOTHING; }
        case FRENCH: { return pick<45?(year<1850?WEARTOQUE:WEARBERET):WEARNOTHING; }
        case NORDIC: { return pick<30?WEARKNIT:WEARNOTHING; }
        case SLAVIC: { return pick<36?WEARFUR:WEARNOTHING; }
    }
    return WEARNOTHING;
}
/* what everybody else wore, by the year. A tall white collar and a tailcoat, then a black coat and a vest, then a suit
and a skinny tie or a farmer's overalls. The women went from pale dresses to dark ones with a white collar to white
blouses with a bow */
unsigned int plain_clothes(const struct person* p,int year,int age,int i,int j,unsigned int c) {
    const unsigned int cream=COLRGB(232,224,204),black=COLRGB(38,36,44),denim=COLRGB(62,88,140);
    const unsigned int pale[4]={ COLRGB(226,214,190),COLRGB(198,212,226),COLRGB(230,200,204),COLRGB(206,220,190) };
    const unsigned int dark[4]={ COLRGB(92,48,58),COLRGB(48,62,96),COLRGB(66,82,58),COLRGB(94,72,52) };
    int middle=j>=7&&j<=9,look=p->style%3;
    if (p->female) {
        if (year<1832) { return i==18&&j>3&&j<13?coats[p->style%6]:pale[p->style%4]; }
        if (year<1886) { return i<=17&&j>=6&&j<=10?WHITE:(i+j*2)%5==0?shade(shade(dark[p->style%4])):dark[p->style%4]; }
        if (year<1916) { return i>=17&&i<=18&&(j==7||j==9||(j==8&&i==17))?ribbon_colors[(p->style/7)%5]:j%4==0&&i>=18?COLRGB(208,206,212):COLRGB(240,240,238); }
        return i<=18&&(j==5||j==11||j==6||j==10)?cream:(p->style%2)?pale[p->style%4]:coats[p->style%6];
    }
    if (age<14) { return year>=1890?(i==17&&j>=6&&j<=10?WHITE:c):c; }
    if (year<1840) { return middle?(i<=18?WHITE:c):look==0?black:look==1?COLRGB(74,56,44):COLRGB(44,58,92); }
    if (year<1890) {
        if (look==2) { return c; }
        if (look==0) { c=(p->style>>3)%2?COLRGB(44,48,72):COLRGB(74,56,44);return j==8?black:middle?WHITE:c; }
        return j==8?black:middle||j<4||j>12?cream:COLRGB(104,72,46);
    }
    if (look==2) { return j==4||j==5||j==11||j==12||i>=19?denim:(i+j)%3==0?COLRGB(196,188,170):cream; }
    c=look==0?COLRGB(64,66,76):(p->style>>3)%2?COLRGB(110,92,70):COLRGB(44,48,72);
    return j==8?ribbon_colors[(p->style/7)%5]:middle?WHITE:(p->style>>4)%2&&j%3==0?shade(c):c;
}

/* a dot of somebody's shirt. i and j are the row and column, and c is the coat they'd have had */
unsigned int shirt_color(const struct person* p,int year,int i,int j,unsigned int c) {
    const unsigned int cream=COLRGB(232,224,204),black=COLRGB(38,36,44),red=COLRGB(178,44,40);
    int middle=j>=7&&j<=9,look=p->style%3,age=year-p->born;
    if (age<4) { return c; }
    if (old_dress(p,year)) { return old_clothes(p,i,j); }
    year=dress_year(p,year);
    if (dresses_plain(p,year)) { return plain_clothes(p,year,age,i,j,c); }
    switch (p->origin) {
        case GERMAN: {
            /* flannel, with suspenders later on. The women have an apron over it, and then a white blouse */
            c=look==0?red:look==1?COLRGB(48,104,66):COLRGB(52,78,140);
            if (p->female&&j>=5&&j<=11&&i>16) { return year<1886?cream:j==8&&i==17?ribbon_colors[(p->style/7)%5]:COLRGB(240,240,238); }
            if (!p->female&&year>=1860&&(j==5||j==11)) { return black; }
            if (j%4==0&&i==17) { return black; }
            return (j%4==0||i==17)?shade(shade(c)):c;
        }
        case IRISH: {
            c=look==0?COLRGB(36,120,62):look==1?COLRGB(60,104,52):COLRGB(28,92,72);
            if (p->female) { return year>=1886&&j>=6&&j<=10?COLRGB(240,240,238):(i+j)%4==0?shade(c):c; } /* a wool shawl */
            if (year>=1860) { return j==8?c:middle||j<4||j>12?cream:COLRGB(92,70,50); } /* a brown vest and a green tie */
            return middle||j<4||j>12?cream:c;
        }
        case FRENCH: {
            if (i==16&&(!p->female||look==0)) { return red; } /* a neckerchief */
            if (year>=1835&&!p->female) { return j%3==0?COLRGB(50,78,130):COLRGB(74,106,166); } /* a blue work shirt */
            if (year>=1835) { return j%2?cream:COLRGB(96,122,176); }
            return i==17?COLRGB(40,58,120):cream;
        }
        case NORDIC: {
            c=look==0?COLRGB(60,92,150):look==1?COLRGB(150,46,52):COLRGB(96,104,116);
            if (year>=1895&&(j<5||j>11)) { return black; } /* a store coat over the sweater */
            return i==17&&j%2?WHITE:c;
        }
        case SLAVIC: {
            if (middle) { return (i+j)%2?red:cream; }
            if (year>=1900) { return COLRGB(58,56,66); }
            return j<4||j>12?cream:look==0?black:look==1?COLRGB(100,40,60):COLRGB(70,60,40);
        }
    }
    return c;
}

/* bonnets first, then little hats with feathers. From the 1890s they're as big as a wagon wheel with a garden on top, and
after the war in Europe they shrink again. A lot of women don't wear anything */
int head_wear(const struct person* p,int year) {
    int age=year-p->born,pick=(p->style*5+p->side[1]%97)%10,grand;
    if (old_dress(p,year)) { return old_hat(p,age); }
    if (!p->female) { return man_wear(p,year); }
    if (age<4||is_native(p->origin)) { return WEARNOTHING; }
    year=dress_year(p,year);grand=year>=1890&&year<1916;
    if (age<14) { return grand&&pick<4?WEARPICTURE:pick<4?WEARBOW:pick<6?(year<1890?WEARBONNET:WEARBOW):pick<7?WEARSTRAW:WEARNOTHING; }
    if (p->origin==SLAVIC&&pick<5&&!dresses_plain(p,year)) { return WEARSCARF; }
    if (grand) { return pick<4?WEARGRAND:pick==4?WEARPICTURE:pick==5?WEARSTRAW:pick==6?WEARBOW:pick==7&&age>=60?WEARBONNET:WEARNOTHING; }
    if (year>=1916) { return pick<4?WEARCLOCHE:pick==4?WEARSTRAW:pick==5?WEARFLOWERS:WEARNOTHING; }
    switch (pick) {
        case 0: case 1: { return year>=1870?WEARPLUME:WEARBONNET; }
        case 2: { return year>=1850?WEARFLOWERS:WEARBONNET; }
        case 3: { return year>=1840?WEARSTRAW:WEARBONNET; }
        case 4: { return year<1870?WEARBONNET:WEARFLOWERS; }
        case 5: { return WEARSCARF; }
        case 6: { return WEARBOW; }
    }
    return WEARNOTHING;
}

/* ─── mustaches ─────────────────────────────────────────────────── */

/* some men do something about theirs. Which one goes by the year and where their family is from. h is hair, H is darker
hair, d is a thin line and S is a gold ring */
#define STACHENONE 0
#define STACHEKAISER 1
#define STACHEGRENADIER 2
#define STACHEHANDLEBAR 3
#define STACHECURLS 4
#define STACHEWALRUS 5
#define STACHEDROOP 6
#define STACHEHORSESHOE 7
#define STACHEBRAIDS 8
#define STACHEPENCIL 9
#define STACHECHOPS 10
#define STACHEIMPERIAL 11
#define STACHES 12
#define STACHETOP 8
#define STACHEROWS 11
struct stache { const char* name;const char* about;const char* rows[STACHEROWS]; };
/* Begin comma spacing override so lots of rows fit on a line */
const struct stache stache_table[STACHES]={
    { "","", { NULL } },
    { "Kaiser mustache","The ends point straight up. There's wax in it, and a little pride.", {
        "h...............h","hh.............hh",".hh...........hh.","..hh.........hh..",
        "...hhhh.h.hhhh..." } },
    { "Grenadier mustache","It goes past his ears. In the old army they measured these.", {
        ".hh...........hh.","h..h.........h..h","h...............h","hhh...........hhh",
        ".hhhhhhhhhhhhhhh.","....hhh...hhh...." } },
    { "Handlebar mustache","He could hang a coat on it.", {
        ".................",".................","h...............h","hh.............hh",
        ".hhhhhh.h.hhhhhh." } },
    { "Curled mustache","Two perfect circles. He does it with a warm spoon.", {
        ".................",".hh...........hh.","h..h.........h..h","h...............h",
        ".hh.hhhh.hhhh.hh." } },
    { "Walrus mustache","Nobody has seen his mouth in years. There's soup in there.", {
        ".................",".................",".................","....hhhh.hhhh....",
        "...hhhhhhhhhhh...","...hhhhhhhhhhh...","....hhh...hhh...." } },
    { "Long Polish mustache","It hangs down past the chin, like his grandfather's and that man's horse's.", {
        ".................",".................",".................","......hhhhh......",
        "....hhhhhhhhh....","...hhh.....hhh...","...hh.......hh...","...hh.......hh...",
        "...hh.......hh...","....h.......h...." } },
    { "Horseshoe mustache","Down one side and down the other. For luck, he says.", {
        ".................",".................",".................","......hhhhh......",
        "....hhhhhhhhh....","....hh.....hh....","....hh.....hh....","....hh.....hh....",
        "....hh.....hh...." } },
    { "Braided mustache","Two braids with a ring on each. His mother does them on Sundays.", {
        ".................",".................",".................","......hhhhh......",
        "....hhhhhhhhh....","...hhh.....hhh...","...hh.......hh...","...HH.......HH...",
        "...hh.......hh...","...SS.......SS...","...hh.......hh..." } },
    { "Pencil mustache","It takes him an hour every morning, and you have to stand close to see it.", {
        ".................",".................",".................",".................",
        ".....ddd.ddd....." } },
    { "Mustache and sideburns","It starts at one ear, goes under his nose and ends at the other ear.", {
        "..hh.........hh..","..hhh.......hhh..","..hhh.......hhh..","..hhhhh.h.hhhhh..",
        "...hhhhhhhhhhh...","....hhh...hhh...." } },
    { "Imperial mustache","Waxed points and a tuft on the chin, like the emperor of France.", {
        ".................",".................","..h...........h..","...hh.......hh...",
        "....hhhhhhhhh....",".................","........h........",".......hhh.......",
        ".......hhh.......","........h........" } }
};
/* End comma spacing override */

/* what he does with it. 200 kinds of men, and most of them just have a mustache */
int stache_of(const struct person* p,int year) {
    int age=year-p->born,pick=(p->side[0]/7+p->style*13)%200,old=p->born<OLDNAMEYEAR;
    if (p->female||age<20||!gene_copies(p,GENEBEARD)||is_native(p->origin)) { return STACHENONE; }
    switch (p->origin) {
        case GERMAN: {
            if (old||year<1840) { return pick<(old?26:18)&&p->born>=OLDCENTURY?STACHEGRENADIER:STACHENONE; }
            if (year<1871) { return pick<12?STACHEGRENADIER:pick<30?STACHECHOPS:STACHENONE; }
            if (year<1919) { return pick<34?STACHEKAISER:pick<44?STACHEWALRUS:pick<50?STACHECHOPS:STACHENONE; }
            return pick<12?STACHEKAISER:pick<34?STACHECURLS:pick<44?STACHEPENCIL:STACHENONE;
        }
        case SLAVIC: {
            if (year<1900) { return pick<(old?70:45)?STACHEDROOP:STACHENONE; }
            return pick<22?STACHEDROOP:pick<36?STACHEWALRUS:year>=1915&&pick<50?STACHECURLS:STACHENONE;
        }
        case NORDIC: {
            if (year<1880) { return pick<20?STACHEBRAIDS:pick<30?STACHEWALRUS:STACHENONE; }
            return pick<8?STACHEBRAIDS:pick<36?STACHEWALRUS:year>=1915&&pick<48?STACHECURLS:STACHENONE;
        }
        case FRENCH: {
            if (old||year<1848) { return !old&&pick<12?STACHEIMPERIAL:STACHENONE; }
            if (year<1885) { return pick<46?STACHEIMPERIAL:STACHENONE; }
            return pick<(year<1915?34:42)?STACHECURLS:year>=1915&&pick<62?STACHEPENCIL:pick<48?STACHEIMPERIAL:STACHENONE;
        }
    }
    if (old||year<1850) { return STACHENONE; }
    if (year<1880) { return pick<22?STACHECHOPS:pick<36?STACHEWALRUS:pick<44?STACHEHORSESHOE:STACHENONE; }
    if (year<1914) { return pick<26?STACHEHANDLEBAR:pick<42?STACHEWALRUS:pick<48?STACHEHORSESHOE:STACHENONE; }
    return pick<28?STACHECURLS:pick<44?STACHEPENCIL:pick<50?STACHEHANDLEBAR:STACHENONE;
}

/* ─── what makes a face somebody's ──────────────────────────────── */

#define FACEROWS 21
#define FACECOLS 17
char face_grid[FACEROWS][FACECOLS+1];

/* the same skin with more blood in it */
unsigned int mix_red(unsigned int c) { return (c&0xff0000)|((((c&0xff00)*3)>>2)&0xff00)|((((c&0xff)*3)>>2)&0xff); }

/* a dot on the face. It only goes on skin, so hair and hats stay on top */
void face_dot(int i,int j,char dot) {
    char* at=&face_grid[i][j];
    if (*at=='s'||*at=='o'||*at=='m'||*at=='b') { *at=dot; }
}
/* the skin from j to last */
void face_line(int i,int j,int last,char dot) { for (;j<=last;j++) { face_dot(i,j,dot); } }

/* makes a row of the face wider on both sides, or narrower */
void face_widen(int i,int more) {
    char* row=face_grid[i];
    int left=0,right=FACECOLS-1,j;
    while (left<8&&row[left]==' ') { left++; }
    while (right>8&&row[right]==' ') { right--; }
    if (row[left]=='h'||row[right]=='h') { return; }
    if (more>0) {
        for (j=1;j<=more;j++) { if (left-j>=0) { row[left-j]='s'; } if (right+j<FACECOLS) { row[right+j]='s'; } }
        row[left]=row[right]='s';
    } else { for (j=0;j<-more;j++) { row[left+j]=row[right-j]=' '; } }
    row[bigger(left-more,0)]=row[smaller(right+more,FACECOLS-1)]='o';
}

/* eyes, brows, mouths, noses and everything age does. v is a number that stays the same all their life, and it's
different for everybody. How wide the face is, a big nose, heavy brows and a gap in the teeth come from their parents */
void face_details(const struct person* p,int year,int bond) {
    int age=year-p->born,v=p->side[0]%211+p->side[1]%197+p->style*3,mark=face_mark(p,year),i,j;
    int wide=hidden_copies(p,HIDFACE)+hidden_copies(p,HIDFACE+1)-2,look=v%5,brow=(v/5)%6,mouth=(v/7)%7,nose=(v/11)%4;
    int happy=bond>=3||p->mood>=MOODHIGH,cross=p->mood<MOODLOW;

    /* the jaw. Babies are all round */
    if (age<6) { wide=1; }
    if (mark==MARKROUND) { for (i=9;i<=14;i++) { face_widen(i,i==9?1:2); } }
    else if (wide>0) { for (i=wide>1?10:11;i<=14;i++) { face_widen(i,1); } }
    else if (wide<0) { for (i=wide<-1?10:12;i<=13;i++) { face_widen(i,-1); } }

    /* the nose */
    for (i=9;i<=11;i++) { face_line(i,7,10,'s'); }
    if (nose==0) { face_dot(10,9,'m');face_line(11,8,9,'m'); }
    if (nose==1) { face_line(11,7,9,'m'); }
    if (nose==2) { face_dot(9,8,'m');face_dot(10,8,'m');face_line(11,8,9,'m'); }
    if (nose==3) { face_dot(10,8,'m');face_line(11,7,8,'m'); }
    if (hidden_copies(p,HIDNOSE)&&age>=10) { face_dot(9,9,'m');face_line(10,8,9,'m');face_line(11,7,10,'m'); }

    /* where they're looking */
    if (look==1) { face_grid[8][5]=face_grid[8][10]='e';face_grid[8][6]=face_grid[8][11]='w';face_grid[9][5]=face_grid[9][10]='b';face_grid[9][6]=face_grid[9][11]='w'; }
    if (look==2) { face_grid[8][5]=face_grid[8][10]='w';face_grid[8][6]=face_grid[8][11]='e';face_grid[9][5]=face_grid[9][10]='w';face_grid[9][6]=face_grid[9][11]='b'; }
    if (look==3) { face_line(8,5,6,'o');face_line(8,10,11,'o');for (j=5;j<=11;j++) { if (face_grid[8][j]=='w'||face_grid[8][j]=='e') { face_grid[8][j]='o'; } } } /* half asleep */
    if (mark==MARKLAZY) { face_grid[8][5]='e';face_grid[8][6]='w';face_grid[9][5]='b';face_grid[9][6]='w';face_grid[8][10]='w';face_grid[8][11]='e';face_grid[9][10]='w';face_grid[9][11]='b'; }

    /* the brows go with the hair, and they don't have to match */
    face_line(6,4,12,'s');face_line(7,4,12,'s');
    if (cross) { brow=1; }
    if (brow==0) { face_line(6,5,6,'d');face_line(6,10,11,'d'); }
    if (brow==1) { face_dot(6,5,'d');face_dot(7,6,'d');face_dot(6,11,'d');face_dot(7,10,'d'); }
    if (brow==2) { face_dot(7,5,'d');face_dot(6,6,'d');face_dot(7,11,'d');face_dot(6,10,'d'); }
    if (brow==3) { face_line(7,5,6,'d');face_line(6,10,11,'d'); }
    if (brow==4) { face_line(6,4,6,'d');face_line(6,10,12,'d'); }
    if (brow==5) { face_line(6,5,6,'d');face_dot(6,10,'d');face_dot(7,11,'d'); }
    if (hidden_copies(p,HIDBROWS)==2&&age>=14) { face_line(6,4,6,'d');face_line(6,10,12,'d');face_line(7,5,6,'d');face_line(7,10,11,'d'); }
    if (mark==MARKUNIBROW) { face_line(6,5,11,'d');face_dot(7,8,'d'); }

    /* the mouth goes with their mood, and then with whatever face they always make */
    face_line(12,5,11,'s');face_line(13,6,10,'s');
    if (cross) { face_line(12,7,9,'b');face_dot(13,6,'b');face_dot(13,10,'b'); }
    else if (happy&&mouth<3) { face_line(12,6,10,'b');face_line(13,7,9,'w'); }
    else if (happy) { face_dot(12,6,'b');face_dot(12,10,'b');face_line(13,7,9,'b'); }
    else if (mouth==1) { face_dot(12,10,'b');face_line(13,7,9,'b'); }
    else if (mouth==2) { face_line(13,7,8,'b'); }
    else if (mouth==3) { face_line(13,6,10,'b'); }
    else if (mouth==4) { face_line(13,7,9,'b');face_dot(14,8,'m'); }
    else if (mouth==5) { face_dot(12,6,'b');face_line(13,7,9,'b'); }
    else if (mouth==6) { face_line(12,7,9,'P');face_line(13,7,9,'b'); }
    else { face_line(13,7,9,'b'); }
    if (hidden_copies(p,HIDGAP)==2&&age>=8&&!cross) { face_dot(13,8,'w'); }
    if (mark==MARKCROOKED) { face_line(12,5,11,'s');face_line(13,6,10,'s');face_line(12,9,10,'b');face_line(13,7,8,'b');face_dot(14,6,'b');face_dot(9,11,'o'); }
    if (mark==MARKTEETH) { face_line(12,6,10,'b');face_line(13,6,10,'b');face_dot(12,7,'w');face_dot(12,10,'w'); }

    /* red cheeks, a mole, and whatever the years did */
    if (age<14||(v/13)%5==0) { face_dot(11,4,'p');face_dot(11,12,'p'); }
    if (hidden_copies(p,HIDDRINK)==2&&age>=30) { face_line(11,8,9,'p'); }
    if ((v/17)%9==0) { face_dot(v%2?12:11,v%2?5:12,'n'); }
    if (!p->female&&!is_native(p->origin)&&age>=20&&(v/19)%4==0) { for (i=12;i<=14;i++) { for (j=4;j<=12;j++) { if ((i+j)%2&&face_grid[i][j]=='s') { face_dot(i,j,'o'); } } } }
    if (age>=45) { face_dot(10,5,'o');face_dot(10,11,'o'); }
    if (age>=55) { face_line(5,6,10,'o');face_dot(12,4,'o');face_dot(12,12,'o'); }
    if (age>=68) { face_dot(10,6,'o');face_dot(10,10,'o');face_dot(11,5,'o');face_dot(11,11,'o'); }

    j=v%2?10:5; /* which side */
    if (mark==MARKCLOUDY) { for (i=8;i<=9;i++) { face_grid[i][j]=face_grid[i][j+1]='y'; } }
    if (mark==MARKPATCH) {
        face_line(6,3,13,'k');
        for (i=7;i<=9;i++) { face_grid[i][j]=face_grid[i][j+1]='k'; }
        face_dot(8,j-1,'k');face_dot(8,j+2,'k');
    }
    if (mark==MARKRASH) { for (i=9;i<=14;i++) { for (j=3;j<=13;j++) { if ((i*7+j*5+v)%4==0&&face_grid[i][j]=='s') { face_dot(i,j,'p'); } } } }
    if (mark==MARKSTAIN) { for (i=5;i<=10;i++) { face_line(i,j-1+(i==5),j+2-(i==10),'q'); } }
}

int portrait_high=19; /* the big ones go 2 rows further down, so you can see the top of the shirt */
void portrait(int x,int y,int s,const struct person* p,int year,int bond) {
    const char* rows[]={
        "      hhhhh      ","    hhhhhhhhh    ","   hhhHHHHhhhh   ",
        "  hhhhhhhhhhhhh  ","  hhhhssssshhhh  ","  hhssssssssshh  ",
        "  hhssbbsssbssh  ","  hsssssssssssh  "," oshswesssewshso ",
        " ossswbsssbwssso ","  osssssmssssso  ","   ssssssmmsss   ",
        "   ossssssssso   ","    ossbbbssm    ","     osssssm     ",
        "      msssm      ","    ccwssswcc    ","  cccccwSwccccc  ",
        " cccCcccccccCccc ","cccCcccccccccCccc","cccCcccccccccCccc"};
    int i,j,age=year-p->born,h=hair_color(p),skin=feature(p,SKIN);
    unsigned int col,c=coats[p->style%6],hair=age>=gray_age(p)?COLRGB(196,188,166):hair_colors[h];
    int native=is_native(p->origin),black=p->origin==BLACKFAMILY,stache=stache_of(p,year),beard=!native&&!stache&&face_hair(p,age)==FACEBEARD,style=(p->style>>5)%3,bald=native?0:baldness(p,age),build=body_build(p,age);
    unsigned int face=native?native_skin[skin%3]:black?black_skin[skin%3]:complexions[skin],eye=eyes[eye_color(p)];
    int chops=p->origin==LOCALFAMILY&&!p->female&&age>=25&&year<1890&&p->born>=1745&&p->style%4==1&&face_hair(p,age)==FACEBARE&&!stache;
    int wear=head_wear(p,year),neck=old_dress(p,year)?old_neck(p):NECKNOTHING;
    int pointed=neck!=NECKNOTHING&&!p->female&&p->born<OLDCENTURY&&age>=20&&!stache&&p->style%4; /* a little beard like a king's */
    const char* under=build==0?" ccCcccccccccCcc ":"cccCcccccccccCccc"; /* more shirt, for as far down as it goes */
    if (native) {
        /* long black hair in two braids, a beaded band and beadwork on a hide shirt, or on a cloth one from the trading post later */
        c=year<1850?COLRGB(170,122,70):p->style%2?COLRGB(56,74,120):COLRGB(120,48,52);style=0;
        if (age<gray_age(p)) { hair=hair_colors[4]; }
    }
    if (hidden_copies(p,HIDEARS)==2) { rows[8]="osshswesssewshsso";rows[9]="osssswbsssbwsssso"; }
    if (copies(p,CURL)==2) { rows[1]="   hhHhhHhhHhh   ";rows[4]=" hhhshshshsshhh  "; }
    else if (!copies(p,CURL)) { rows[4]="  hhhssssssshhh  "; }
    if (p->female&&style==1) { rows[0]="    hhhh hhhh    ";rows[2]="  hhhhHH HHhhhh  ";rows[4]=" hhhhhhssshhhhhh "; }
    if (p->female&&style==2) { rows[0]="   hhhHHHhhh     ";rows[4]="  hhhhhhhssshhh  ";rows[5]="  hhhhssssssshh  "; }
    if (!p->female&&style==1&&age>40) { rows[1]="    hhhhhhhhh    ";rows[4]="  hhssssssssshh  "; }
    if (bald==1) { rows[0]="                 ";rows[1]="     sssssss     ";rows[2]="   hsssssssssh   ";rows[3]="  hhsssssssssh   "; }
    if (bald==2) { rows[0]=rows[1]="                 ";rows[2]="     sssssss     ";rows[3]="   sssssssssss   ";rows[4]="  sssssssssssss  "; }
    if (build==2) { rows[17]=" cccccwSwcccccc  ";rows[18]="cccCcccccccCccccc"; }
    if (build==0) { rows[17]="   ccccwSwcccc   ";rows[18]="  ccCcccccccCcc  "; }
    if (build==0) { rows[19]=rows[20]=" ccCcccccccccCcc "; }
    /* the shirt sits fuller on some women. You only see the top of it */
    if (figure(p,age)==1) { rows[19]="ccCcccccccccccCcc";rows[20]="ccCcccccCcccccCcc"; }
    if (figure(p,age)==2) { rows[19]="ccCcccccCcccccCcc";rows[20]="cCcccccCCCcccccCc"; }
    if (native) {
        rows[0]="       hhh       ";rows[1]="    hhhhhhhhh    ";rows[2]="   hhhhHhHhhhh   ";rows[3]="  hhhhhhHhhhhhh  ";
        rows[4]="  tBtBtBtBtBtBt  ";rows[5]="  hhssssssssshh  ";
        rows[16]="    ccBsssBcc    ";rows[17]="  ccccBtBtBcccc  ";
    }
    if (age<4) { rows[0]="                 ";rows[1]="      hhhhh      "; }
    for (i=0;i<FACEROWS;i++) { copy_string(face_grid[i],rows[i]); }
    face_details(p,year,bond);
    if (!native&&!stache&&face_hair(p,age)==FACEMUSTACHE) { for (j=5;j<=11;j++) { if (face_grid[12][j]!=' ') { face_grid[12][j]='h'; } } }
    for (i=0;i<portrait_high;i++) {
        for (j=-1;j<18;j++) {
            char q=(j<0||j>16)?' ':i<FACEROWS?face_grid[i][j]:under[j];
            if (native&&i>=6&&i<=17&&((j>=1&&j<3)||(j>13&&j<=15))) { q=i==15?'t':i==17&&(j==1||j==15)?' ':'h'; }
            if (!native&&p->female&&i>=7&&i<=(style==0?16:style==1?12:14)&&((j>=1&&j<3)||(j>13&&j<=15))) { q='h'; }
            if (p->female&&style==2&&i>=14&&i<=18&&(j==2||j==3)) { q=(i==17?'c':'h'); }
            if (p->female&&style==1&&i==11&&(j==2||j==14)) { q='w'; }
            if (beard&&i>=12&&i<=14&&(q=='o'||q=='m'||(i==14&&q=='s'))) { q='h'; }
            if (beard&&i==15&&j>=6&&j<=10) { q='h'; }
            if (beard&&i>=9&&i<=12&&(j==3||j==13)) { q='h'; }
            if (wear>=WEARGRAND) { if (i<WEARROWS&&wear_rows[wear][i]!=NULL&&wear_rows[wear][i][j+1]!='.') { q=wear_rows[wear][i][j+1]; } }
            else if (j>=0&&j<=16&&i<WEARROWS&&wear!=WEARNOTHING&&wear_rows[wear][i]!=NULL&&wear_rows[wear][i][j]!='.') { q=wear_rows[wear][i][j]; }
            if (neck!=NECKNOTHING&&j>=0&&j<=16&&i>=NECKTOP&&i<NECKTOP+NECKROWS&&neck_rows[neck][i-NECKTOP][j]!='.') { q=neck_rows[neck][i-NECKTOP][j]; }
            if (pointed&&((i==12&&j>=6&&j<=10)||(i==14&&j>=7&&j<=9)||(i==15&&j==8))) { q='h'; }
            if (stache&&j>=0&&j<=16&&i>=STACHETOP&&i<STACHETOP+STACHEROWS&&stache_table[stache].rows[i-STACHETOP]!=NULL&&stache_table[stache].rows[i-STACHETOP][j]!='.') { q=stache_table[stache].rows[i-STACHETOP][j];q=q=='h'?'j':q=='H'?'d':q; } /* a little darker than the hair, so you can see it */
            if (!p->female&&i>=16&&q=='c'&&(j%4==0||(style&&i==18))) { q='C'; }
            if (chops&&i>=8&&i<=11&&(j==3||j==13)) { q='h'; }
            if (p->scar&&i>=9&&i<=12&&j==22-i) { q='r'; }
            if (!p->scar&&copies(p,FRECKLE)==2&&i==11&&(j==4||j==6||j==10||j==12)) { q='f'; }
            if (p->origin==IRISH&&copies(p,FRECKLE)&&i==10&&(j==4||j==5||j==11||j==12)) { q='f'; }
            if (i==13&&copies(p,DIMPLE)==2&&(j==5||j==11)) { q='m'; }
            switch(q) {
                case 'h': col=hair;break;
                case 'H': col=age>=48?GRAY:shade(hair);break;
                case 'j': col=age>=gray_age(p)?COLRGB(150,142,124):shade(hair);break;
                case 's': col=face;break;
                case 'o': case 'm': col=shade(face);break;
                case 'w': col=WHITE;break;
                case 'e': col=eye;break;
                case 'K': col=wear_colors[p->style%7];break;
                case 'D': col=shade(wear_colors[p->style%7]);break;
                case 'F': col=COLRGB(240,234,220);break;
                case 'R': col=ribbon_colors[(p->style/7)%5];break;
                case 'Y': col=COLRGB(222,188,112);break;
                case 'G': col=COLRGB(226,96,120);break;
                case 't': col=RED;break;
                case 'B': col=CYAN;break;
                case 'r': col=COLRGB(174,64,53);break;
                case 'b': col=COLRGB(39,21,24);break;
                case 'f': col=COLRGB(214,140,96);break;
                case 'd': col=age>=gray_age(p)?COLRGB(120,112,100):shade(shade(hair));break;
                case 'p': col=mix_red(face);break;
                case 'q': col=COLRGB(168,84,98);break;
                case 'P': col=COLRGB(206,96,96);break;
                case 'y': col=COLRGB(206,216,222);break;
                case 'W': col=COLRGB(250,248,240);break;
                case 'x': col=COLRGB(158,164,180);break;
                case 'k': col=COLRGB(44,42,50);break;
                case 'g': col=COLRGB(120,116,108);break;
                case 'N': col=COLRGB(140,98,58);break;
                case 'n': col=COLRGB(92,62,38);break;
                case 'l': col=COLRGB(46,84,58);break;
                case 'u': col=COLRGB(50,80,150);break;
                case 'C': col=native?shade(c):i>=19&&figure(p,age)?shade(shirt_color(p,year,i,j,c)):shirt_color(p,year,i,j,shade(c));break;
                case 'c': col=native?c:shirt_color(p,year,i,j,c);break;
                case 'S': col=GOLD;break;
                default:continue;
            }
            gfx_rect_fill(x+s*j,y+s*i,s,s,col);
        }
    }
    if (age>=6&&born_with(p,BORNEYES)) {
        gfx_rect(x+4*s,y+7*s,4*s,3*s,GOLD);gfx_rect(x+9*s,y+7*s,4*s,3*s,GOLD);gfx_hline(x+8*s,x+9*s,y+8*s,GOLD);
    }
}

/* one with more of the shirt in it, 21 rows high */
void portrait_tall(int x,int y,int s,const struct person* p,int year,int bond) {
    portrait_high=21;portrait(x,y,s,p,year,bond);portrait_high=19;
}

/* how tall somebody is, in percent of a grown man. Kids shoot up, and everybody comes back down a little */
const int kid_height[19]={ 34,42,48,53,58,62,66,70,73,76,79,82,85,89,93,96,98,99,100 };
int stature(const struct person* p,int year) {
    int age=keep_between(year-p->born,0,120),tall=kid_height[smaller(age,18)],full=100;
    if (p->female) { full=93;if (age>=12&&age<18) { tall=smaller(tall+4,100); } }
    if (p->female&&age<12) { full=99; }
    if (age>=14) { full+=gene_sum(p,GENEMUSCLE)*2-5+p->style%5-2; }
    if (born_with(p,BORNSHORT)) { full=full*(age<6?92:80)/100; }
    if (age>60) { full-=smaller((age-60)/4,7); }
    return tall*full/100;
}
/* the same face, but standing on the floor as tall as they are. Kids are drawn smaller, and what's left over is more or
less shirt. mid is the middle of them, s is for a grown man and most is how many dots there's room for */
void portrait_stand(int mid,int floor,int s,int most,const struct person* p,int year,int bond) {
    int high=smaller(s*22*stature(p,year)/100,most),dot=bigger((high*20+215)/430,1);
    if (year-p->born<4) { dot=(high+16)/17; } /* babies are mostly head */
    if (dot>s) { dot=s; }
    portrait_high=bigger(high/dot,17);
    portrait(mid-17*dot/2,floor-portrait_high*dot,dot,p,year,bond);
    portrait_high=19;
}
const char* disposition(const struct person* p,int age,int bond) {
    if (age<3) { return "Still growing"; }
    if (bond>=4) { return "Trusting"; }
    if (age>=18&&p->style%7==1) { return "Flirtatious"; }
    return p->style%3==0?"Soft-spoken":p->style%3==1?"Bold":"Curious";
}
/* the main traits' pictures. What each one does is worked out from the same numbers the game uses */
#define MAINTRAITS (KIDTRAITS+3+FARMERTRAITS+3)
struct main_trait { const char* name;int icon;unsigned int color; };
/* Begin comma spacing override so lots of rows fit on a line */
const struct main_trait main_traits[MAINTRAITS]={
    { "Hard-working",ICONHAMMER,GREEN }, { "Lazy",ICONZZZ,ORANGE }, { "Clever",ICONCANDLE,YELLOW },
    { "Restless",ICONCOMPASS,CYAN }, { "Homebody",ICONHOUSE,GOLD }, { "Strong",ICONWEIGHT,GREEN },
    { "Bookish",ICONBOOK,WHITE }, { "Mischievous",ICONIMP,RED }, { "Charming",ICONFLOWER,MAGENTA },
    { "Ambitious",ICONARROW,GREEN }, { "Sociable",ICONPEOPLE,CYAN }, { "Steady",ICONANCHOR,GOLD },
    { "Kindly",ICONHEART,RED }, { "Stern",ICONFROWN,ORANGE }, { "Thrifty",ICONCOIN,GOLD },
    { "Jolly",ICONSMILE,YELLOW }, { "Stubborn",ICONROCK,GRAY }, { "Pious",ICONCROSS,WHITE },
    { "Spirited",ICONFLAME,ORANGE }, { "Musical",ICONNOTE,CYAN }, { "Quick-witted",ICONCANDLE,YELLOW }
};
/* End comma spacing override */
const char* crew_trait_text[3]={
    "Leading the crew, they ask for a raise every 3 years. Anybody else asks every 5.",
    "Leading the crew, a night at the tavern adds 16 morale. With anybody else it adds 10.",
    "Leading the crew, a raise you turn down costs 4 morale. With anybody else it costs 10."
};
const char* local_trait_text[3]={
    "Dancing with her builds your bond twice as fast.","Playing a tune with her builds your bond twice as fast.",
    "Playing cards with her builds your bond twice as fast."
};

void main_trait_text(char* text,int n) {
    text[0]='\0';
    if (n<KIDTRAITS) {
        text_add(text,kid_traits[n].about);text_add(text,".");
        if (kid_traits[n].work) {
            text_add(text," Does ");text_add_tenths(text,abs_val(kid_traits[n].work));
            text_add(text,kid_traits[n].work>0?" of a job more than other kids.":" of a job less than other kids.");
        }
        if (n==TRAITBOOKISH) { text_add(text," Four years of school add 3% to the harvest, not 1%."); }
        if (n==TRAITCHARMING) { text_add(text," +4 crew morale from age 13."); }
        if (n==TRAITMISCHIEF) { text_add(text," Pranks cost you a little money some years."); }
        text_add(text," Once grown, a ");text_add_int(text,kid_traits[n].leave);text_add(text,"% chance each year to leave home.");
        return;
    }
    n-=KIDTRAITS;
    if (n<3) { text_add(text,crew_trait_text[n]);return; }
    n-=3;
    if (n<FARMERTRAITS) {
        text_add(text,farmer_traits[n].about);
        text_add_effects(text,farmer_traits[n].work,farmer_traits[n].morale);
        return;
    }
    text_add(text,local_trait_text[n-FARMERTRAITS]);
}

void trait_icon(int x,int y,int scale,int icon,unsigned int color) {
    int i,j;
    for (i=0;i<8;i++) { for (j=0;j<8;j++) {
        if (trait_icons[icon][i]&(128>>j)) { gfx_rect_fill(x+j*scale,y+i*scale,scale,scale,color); }
    } }
}

/* one trait: its picture, its name when there's room, and the box you see when you hover over it. Returns the next x */
#define MARKMOST 24
struct person_mark { int icon;unsigned int color;const char* name;char text[TIPTEXT]; };
struct person_mark person_marks[MARKMOST];
int marking=0,mark_count=0; /* 1 lists the traits in person_marks and draws nothing */
int draw_trait(int x,int y,int scale,int named,int icon,unsigned int color,const char* name,const char* text) {
    if (marking) {
        if (mark_count<MARKMOST) { struct person_mark *m=&person_marks[mark_count++];m->icon=icon;m->color=color;m->name=name;copy_string(m->text,text); }
        return x;
    }
    trait_icon(x,y,scale,icon,color);
    if (named) { gfx_draw_raw(x+8*scale+6,y+4*scale-4,name,WHITE); }
    add_tip(x-2,y-2,named?150:8*scale+4,8*scale+4,name,text);
    return x+(named?154:8*scale+5);
}

/* what they were born with, a picture for each. Stops at x most */
int draw_born(int x,int y,int scale,int most,const struct person* p,int year) {
    char text[TIPTEXT];
    int n;
    /* what anybody can see comes first */
    n=stache_of(p,year);
    if (n) { x=draw_trait(x,y,scale,0,ICONFACE,GOLD,stache_table[n].name,stache_table[n].about); }
    if (face_mark(p,year)) { x=draw_trait(x,y,scale,0,ICONFACE,ORANGE,mark_table[p->mark].name,mark_table[p->mark].about); }
    for (n=0;n<BORNCOUNT&&x+8*scale<=most;n++) {
        if (!born_with(p,n)) { continue; }
        born_text(text,n);
        x=draw_trait(x,y,scale,0,born_table[n].icon,born_table[n].color,born_table[n].name,text);
    }
    return x;
}

/* everything about somebody: the main trait, their two quirks, and sleep apnea if they have it */
int draw_traits(int x,int y,int scale,int named,const struct person* p,const char* trait,int age) {
    char text[TIPTEXT];
    int n;
    for (n=0;n<MAINTRAITS;n++) {
        if (!same_text(main_traits[n].name,trait)) { continue; }
        main_trait_text(text,n);
        x=draw_trait(x,y,scale,named,main_traits[n].icon,main_traits[n].color,trait,text);
    }
    if (age<4) { return draw_trait(x,y,scale,named,ICONQUESTION,GRAY,"Still growing","Their personality shows up at age 4. Time together now shapes who they become."); }
    for (n=0;n<QUIRKSEACH;n++) {
        quirk_text(text,p->quirks[n]);
        if (age<13) { text_add(text," Kids don't do this until they're 13."); }
        x=draw_trait(x,y,scale,named,quirk_table[p->quirks[n]].icon,quirk_table[p->quirks[n]].color,quirk_table[p->quirks[n]].name,text);
    }
    if (poor_sleep(p)&&age>=6) {
        x=draw_trait(x,y,scale,named,ICONMOON,RED,"Sleep apnea","Snores and wakes up tired. About one year in five, a rough night costs 2% of the harvest.");
    }
    return x;
}
/* everything there is to know about somebody, wherever their face is small. Personality first, then what they were born with */
int marks_of(const struct person* p,const char* trait,int year) {
    marking=1;mark_count=0;
    draw_traits(0,0,1,0,p,trait,year-p->born);draw_born(0,0,1,30000,p,year);
    marking=0;
    return mark_count;
}
void draw_mark(int x,int y,int scale,int n) { draw_trait(x,y,scale,0,person_marks[n].icon,person_marks[n].color,person_marks[n].name,person_marks[n].text); }
/* a row of them that starts at x, or has mid in its middle, and is never wider than wide */
void person_row(int x,int y,int scale,int wide,const struct person* p,const char* trait,int year) {
    int n,count=smaller(marks_of(p,trait,year),(wide+scale*2)/(10*scale));
    for (n=0;n<count;n++) { draw_mark(x+n*10*scale,y,scale,n); }
}
void person_strip(int mid,int y,int scale,int wide,const struct person* p,const char* trait,int year) {
    int count=smaller(marks_of(p,trait,year),(wide+scale*2)/(10*scale));
    person_row(mid-(count*10-2)*scale/2,y,scale,wide,p,trait,year);
}
/* down both sides of a face in a box, high of them on each side */
void person_sides(int x,int y,int wide,int scale,int high,const struct person* p,const char* trait,int year) {
    int n,count=smaller(marks_of(p,trait,year),high*2);
    for (n=0;n<count;n++) { draw_mark(n%2?x+wide-8*scale:x,y+n/2*10*scale,scale,n); }
}
/* the same thing in words, for the box over a tiny face */
void person_words(char* t,const struct person* p,const char* trait,int year) {
    int n,count=marks_of(p,trait,year);
    for (n=0;n<count&&my_strlen(t)<200;n++) { text_add(t,person_marks[n].name);text_add(t,". "); }
}
/* names in a box this wide. The letters scoot together when it's a long one */
void draw_fitted(int x,int y,int wide,const char* text,unsigned int color) {
    int n,count=(int)my_strlen(text),step=8;
    char one[2];
    one[1]='\0';
    while (step>6&&count*step>wide) { step--; }
    for (n=0;n<count&&(n+1)*step<=wide+1;n++) { one[0]=text[n];gfx_draw_raw(x+n*step,y,one,color); }
}
void draw_middle(int x,int y,int wide,const char* text,unsigned int color) {
    int step=8,count=(int)my_strlen(text);
    while (step>6&&count*step>wide) { step--; }
    draw_fitted(x+bigger(wide-step*count,0)/2,y,wide,text,color);
}
void person_panel(const struct person* p,const char* name,const char* role,const char* trait,int year,int bond) {
    char t[160];
    int age=year-p->born;
    gfx_rect_fill(30,64,102,109,NAVY);
    gfx_rect(30,64,102,109,GOLD);
    portrait_stand(81,172,5,105,p,year,bond);
    gfx_draw_big_string(156,68,name,2,GOLD);
    t[0]='\0';text_add(t,role);text_add(t,"   Age ");text_add_int(t,age);
    if (bond>=0) { text_add(t,"   Bond ");text_add_int(t,bond);text_add(t,"/5"); }
    gfx_draw_raw(156,96,t,WHITE);
    draw_traits(158,120,3,1,p,trait,age);
    draw_born(bigger(520,164+16*(int)my_strlen(name)),68,3,768,p,year);
    gfx_draw_raw(156,158,"Hover over a trait to see what it does.",GRAY);
    gfx_hline(UILEFT,770,177,NAVY);
}
void person_text(const struct person* p,const char* name,int year) {
    say("\n");say(name);say("   Age ");print_int(year-p->born);say("   ");
    say(disposition(p,year-p->born,0));say("\n");
}
void person_tree(struct game* g,const struct person* p,const char* name,int* ans);
/* somebody's page. The last answer is always their family tree, and then it comes back here */
int person_menu(struct game* g,const struct person* p,const char* name,const char* role,const char* trait,int bond,
        const char* description,const char** choices,const char** notes,int n,int* ans) {
    int i,pick;
    char prompt[480];
again:
    gui_basic_utils(g->money,g->year);
    person_text(p,name,g->year);say(role);say("   ");say(trait);say("\n");say(description);say("\n");
    if (gfx_ready()) {
        ui_screen(name,GOLD);
        person_panel(p,name,role,trait,g->year,bond);
        gfx_draw_wrapped(UILEFT,198,90,description,WHITE);
        for (i=0;i<n;i++) { ui_button(275,i,choices[i],notes[i],0); }
        add_button(600,146,170,26,"Family tree",n+1,0,0);
        ui_hint("Esc takes the first option.");
    }
    for (i=0;i<n;i++) { say(choices[i]);say("  ");say(notes[i]);say("\n"); }
    options_prompt(prompt,choices,n);
    print_int(n+1);print_text("-Family tree\n");
    pick=wait_for_pick(prompt,n+1,ans);
    if (pick>n) { *ans=0;person_tree(g,p,name,ans);*ans=0;goto again; }
    return pick;
}
#endif
