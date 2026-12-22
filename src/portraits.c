#ifndef PORTRAITS
#define PORTRAITS
/* The same pixel portrait and badges appear before and after a hire. */
const char* eye_names[]={ "Blue eyes","Green eyes","Hazel eyes","Brown eyes" };
const char* hair_names[]={ "Blond hair","Red hair","Chestnut hair","Brown hair","Black hair" };
const char* roots[]={ "Local family","German family","Irish family","French family","Ojibwe family","Lakota family" };
const unsigned int eyes[]={ COLRGB(52,123,222),COLRGB(27,141,83),COLRGB(155,118,40),COLRGB(91,49,27) };
const unsigned int hair_colors[]={ COLRGB(255,204,108),COLRGB(192,68,28),COLRGB(140,75,38),COLRGB(83,43,33),COLRGB(29,21,33) };
const unsigned int complexions[]={ 0xfff3eb,0xffeee3,0xffecdf,0xffe7da,0xffe6d5,0xffe1cf,0xffdfca };
const unsigned int coats[]={ COLRGB(181,65,41),COLRGB(46,133,81),COLRGB(180,107,22),COLRGB(110,74,156),COLRGB(42,94,154),COLRGB(160,48,88) };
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
/* what women have on their heads. A dot leaves whatever is there, and a space takes it away.
K is the hat, D its shadow, F feathers and lace, R ribbon, Y straw and G flowers */
#define WEARNOTHING -1
#define WEARPLUME 0
#define WEARFLOWERS 1
#define WEARSTRAW 2
#define WEARBONNET 3
#define WEARSCARF 4
#define WEARBOW 5
#define WEARS 6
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
      "..........RR.RR.." }
};
const unsigned int wear_colors[7]={ COLRGB(60,70,120),COLRGB(120,50,60),COLRGB(50,46,54),COLRGB(214,200,170),COLRGB(70,110,80),COLRGB(140,90,130),COLRGB(178,120,60) };
const unsigned int ribbon_colors[5]={ COLRGB(200,60,60),COLRGB(80,130,210),COLRGB(240,200,80),COLRGB(236,236,236),COLRGB(130,70,150) };

/* big hats with feathers came later, and a lot of women don't wear anything */
int head_wear(const struct person* p,int year) {
    int age=year-p->born,pick=(p->style*5+p->side[1]%97)%10;
    if (!p->female||age<4||is_native(p->origin)) { return WEARNOTHING; }
    if (age<14) { return pick<4?WEARBOW:pick<6?WEARBONNET:pick<7?WEARSTRAW:WEARNOTHING; }
    switch (pick) {
        case 0: case 1: { return year>=1870?WEARPLUME:WEARBONNET; }
        case 2: { return year>=1840?WEARFLOWERS:WEARSTRAW; }
        case 3: { return WEARSTRAW; }
        case 4: { return year<1880?WEARBONNET:WEARFLOWERS; }
        case 5: { return WEARSCARF; }
        case 6: { return WEARBOW; }
    }
    return WEARNOTHING;
}

void portrait(int x,int y,int s,const struct person* p,int year,int bond) {
    const char* rows[]={
        "      hhhhh      ","    hhhhhhhhh    ","   hhhHHHHhhhh   ",
        "  hhhhhhhhhhhhh  ","  hhhhssssshhhh  ","  hhssssssssshh  ",
        "  hhssbbsssbssh  ","  hsssssssssssh  "," oshswesssewshso ",
        " ossswbsssbwssso ","  osssssmssssso  ","   ssssssmmsss   ",
        "   ossssssssso   ","    ossbbbssm    ","     osssssm     ",
        "      msssm      ","    ccwssswcc    ","  cccccwSwccccc  ",
        " cccCcccccccCccc "};
    int i,j,age=year-p->born,h=hair_color(p),skin=feature(p,SKIN);
    unsigned int col,c=coats[p->style%6],hair=age>=65?COLRGB(196,188,166):hair_colors[h];
    int native=is_native(p->origin),beard=!native&&!p->female&&age>=22&&(p->style%4!=0),style=(p->style>>5)%3;
    unsigned int face=native?native_skin[skin%3]:complexions[skin],eye=native?eyes[3]:eyes[eye_color(p)];
    int wear=head_wear(p,year);
    if (native) {
        /* long black hair in two braids, a beaded band and a hide shirt with beadwork */
        c=COLRGB(170,122,70);style=0;
        if (age<65) { hair=hair_colors[4]; }
    }
    rows[6]=(p->style&8)?"  hsbbsssssbbsh  ":"  hssbbsssbbssh  ";
    if (bond>=3) { rows[12]="   ossbsssbssm   "; }
    if (copies(p,CURL)==2) { rows[1]="   hhHhhHhhHhh   ";rows[4]=" hhhshshshsshhh  "; }
    else if (!copies(p,CURL)) { rows[4]="  hhhssssssshhh  "; }
    if (p->female&&style==1) { rows[0]="    hhhh hhhh    ";rows[2]="  hhhhHH HHhhhh  ";rows[4]=" hhhhhhssshhhhhh "; }
    if (p->female&&style==2) { rows[0]="   hhhHHHhhh     ";rows[4]="  hhhhhhhssshhh  ";rows[5]="  hhhhssssssshh  "; }
    if (!p->female&&style==1&&age>40) { rows[1]="    hhhhhhhhh    ";rows[4]="  hhssssssssshh  "; }
    if (!p->female&&age>=26&&style==2) { rows[12]="   oshhhhhhhso   "; }
    if (native) {
        rows[0]="       hhh       ";rows[1]="    hhhhhhhhh    ";rows[2]="   hhhhHhHhhhh   ";rows[3]="  hhhhhhHhhhhhh  ";
        rows[4]="  tBtBtBtBtBtBt  ";rows[5]="  hhssssssssshh  ";rows[12]="   ossbbbbbssm   ";
        rows[16]="    ccBsssBcc    ";rows[17]="  ccccBtBtBcccc  ";
    }
    if (age<4) { rows[0]="                 ";rows[1]="      hhhhh      "; }
    for (i=0;i<19;i++) {
        for (j=0;j<17;j++) {
            char q=rows[i][j];
            if (native&&i>=6&&i<=17&&((j>=1&&j<3)||(j>13&&j<=15))) { q=i==15?'t':i==17&&(j==1||j==15)?' ':'h'; }
            if (!native&&p->female&&i>=7&&i<=(style==0?16:style==1?12:14)&&((j>=1&&j<3)||(j>13&&j<=15))) { q='h'; }
            if (p->female&&style==2&&i>=14&&i<=18&&(j==2||j==3)) { q=(i==17?'c':'h'); }
            if (p->female&&style==1&&i==11&&(j==2||j==14)) { q='w'; }
            if (beard&&i>=12&&i<=14&&(q=='o'||q=='m'||(i==14&&q=='s'))) { q='h'; }
            if (beard&&i==15&&j>=6&&j<=10) { q='h'; }
            if (beard&&i>=9&&i<=12&&(j==3||j==13)) { q='h'; }
            if (wear!=WEARNOTHING&&wear_rows[wear][i]!=NULL&&wear_rows[wear][i][j]!='.') { q=wear_rows[wear][i][j]; }
            if (!p->female&&i>=16&&q=='c'&&(j%4==0||(style&&i==18))) { q='C'; }
            if (p->scar&&i>=9&&i<=12&&j==22-i) { q='r'; }
            if (!p->scar&&copies(p,FRECKLE)==2&&i==11&&(j==4||j==6||j==10||j==12)) { q='m'; }
            if (i==13&&copies(p,DIMPLE)==2&&(j==5||j==11)) { q='m'; }
            switch(q) {
                case 'h': col=hair;break;
                case 'H': col=age>=48?GRAY:shade(hair);break;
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
                case 'C': col=shade(c);break;
                case 'c': col=c;break;
                case 'S': col=GOLD;break;
                default:continue;
            }
            gfx_rect_fill(x+s*j,y+s*i,s,s,col);
        }
    }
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
int draw_trait(int x,int y,int scale,int named,int icon,unsigned int color,const char* name,const char* text) {
    trait_icon(x,y,scale,icon,color);
    if (named) { gfx_draw_raw(x+8*scale+6,y+4*scale-4,name,WHITE); }
    add_tip(x-2,y-2,named?150:8*scale+4,8*scale+4,name,text);
    return x+(named?154:8*scale+5);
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
        if (age<13) { text_add(text," Starts counting at age 13."); }
        x=draw_trait(x,y,scale,named,quirk_table[p->quirks[n]].icon,quirk_table[p->quirks[n]].color,quirk_table[p->quirks[n]].name,text);
    }
    if (poor_sleep(p)&&age>=6) {
        x=draw_trait(x,y,scale,named,ICONMOON,RED,"Sleep apnea","Snores and wakes up tired. About one year in five, a rough night costs 2% of the harvest.");
    }
    return x;
}
void person_panel(const struct person* p,const char* name,const char* role,const char* trait,int year,int bond) {
    char t[160];
    int age=year-p->born;
    gfx_rect_fill(30,64,102,104,NAVY);
    gfx_rect(30,64,102,104,GOLD);
    portrait(39,68,5,p,year,bond);
    gfx_draw_big_string(156,68,name,2,GOLD);
    t[0]='\0';text_add(t,role);text_add(t,"   Age ");text_add_int(t,age);
    if (bond>=0) { text_add(t,"   Bond ");text_add_int(t,bond);text_add(t,"/5"); }
    gfx_draw_raw(156,96,t,WHITE);
    draw_traits(158,120,3,1,p,trait,age);
    gfx_draw_raw(156,158,"Hover over a trait to see what it does.",GRAY);
    gfx_hline(UILEFT,770,177,NAVY);
}
void person_text(const struct person* p,const char* name,int year) {
    say("\n");say(name);say("   Age ");print_int(year-p->born);say("   ");
    say(disposition(p,year-p->born,0));say("\n");
}
int person_menu(struct game* g,const struct person* p,const char* name,const char* role,const char* trait,int bond,
        const char* description,const char** choices,const char** notes,int n,int* ans) {
    int i;
    char prompt[480];
    gui_basic_utils(g->money,g->year);
    person_text(p,name,g->year);say(role);say("   ");say(trait);say("\n");say(description);say("\n");
    if (gfx_present()) {
        ui_screen(name,GOLD);
        person_panel(p,name,role,trait,g->year,bond);
        gfx_draw_wrapped(UILEFT,198,90,description,WHITE);
        for (i=0;i<n;i++) { ui_button(275,i,choices[i],notes[i],0); }
        ui_hint("Esc takes the first option.");
    }
    for (i=0;i<n;i++) { say(choices[i]);say("  ");say(notes[i]);say("\n"); }
    options_prompt(prompt,choices,n);
    return wait_for_pick(prompt,n,ans);
}
#endif
