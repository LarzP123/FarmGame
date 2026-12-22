#ifndef PAPER
#define PAPER

/*
The town paper. It's only ever about things that really happened, but the editor's a person in town, and it shows: people they
like did great and people they don't should be ashamed. If they aren't very honest there's also some news they made up.
*/

#define PAPERNAMES 6
#define PAPERROWS 11
#define PAPERNEXTDOOR (PAPERROWS*PAPERNAMES+1)
#define PAPERAMERICA 8
#define PAPERCANADA 9
#define PAPERPLACE 10
#define PAPERFAKES 12
#define PAPERADS 6
/* Begin comma spacing override so lots of rows fit on a line */
/* What it's called goes with what the town speaks. The second one is what that means. % is where you live */
const char* paper_names[PAPERROWS][PAPERNAMES][2]={
    { { "The Weekly Rooster","" }, { "The Town Yell","" }, { "The Honest Goose","" }, { "The Morning Mud","" }, { "The Plain Talker","" }, { "The Second Opinion","" } },
    { { "Der Laute Hahn","The Loud Rooster" }, { "Das Wurstblatt","The Sausage Sheet" }, { "Die Ehrliche Gans","The Honest Goose" }, { "Der Wochenbote","The Weekly Messenger" }, { "Die Neue Kartoffel","The New Potato" }, { "Der Grosse Zeigefinger","The Big Pointing Finger" } },
    { { "The Shamrock & Shovel","" }, { "The Freeman's Goat","" }, { "The Wet Harp","" }, { "The Nation of Brannigans","" }, { "The Wake Weekly","" }, { "The Tall Tale","And some short ones" } },
    { { "Le Canard Enrhume","The Duck with a Cold" }, { "La Grenouille Libre","The Free Frog" }, { "Le Petit Cri","The Small Shout" }, { "L'Oignon","The Onion Soup News" }, { "Le Coq du Village","The Village Rooster" }, { "La Moustache","The Mustache" } },
    { { "The Weekly Rooster","" }, { "The Town Yell","" }, { "The Honest Goose","" }, { "The Morning Mud","" }, { "The Plain Talker","" }, { "The Second Opinion","" } },
    { { "The Morning Star","" }, { "The Freeman's Lantern","" }, { "The True Bell","" }, { "The Sunday Hat","" }, { "The Open Door","" }, { "The Front Porch","" } },
    { { "Fjordposten","The Fjord Mail" }, { "Den Glade Elg","The Happy Moose" }, { "Fiskebladet","The Fish Paper" }, { "Nordlyset","The Northern Light" }, { "Kaffeposten","The Coffee Mail" }, { "Den Stille Uke","The Quiet Week" } },
    { { "Glos Kapusty","The Voice of Cabbage" }, { "Gazeta Pod Kogutem","Paper Under the Rooster" }, { "Dziennik Pierogi","The Dumpling Daily" }, { "Hlas Knedliku","The Voice of Dumplings" }, { "Nowy Buty","New Boots" }, { "Polski Bocian","The Polish Stork" } },
    { { "The Daily Automobile","" }, { "The Town Herald-Rooster","" }, { "The Modern Goose","" }, { "The Evening Telephone","" }, { "The Boosters' Bugle","" }, { "The Jazz & Livestock Report","" } },
    { { "The Dominion Goose","" }, { "The Royal Mud","" }, { "The Loyal Rooster","" }, { "The King's Second Paper","" }, { "The Northern Polite","" }, { "The Snow & Mail","" } },
    { { "The % Rooster","" }, { "The % Yell","" }, { "The % Goose","" }, { "The % Mud","" }, { "The % Plain Talker","" }, { "The % Opinion","" } }
};
/* the words on the front page, one row for each kind of town */
#define NEWSSHAME 0
#define NEWSGOOD 1
#define NEWSBAD 2
#define NEWSHUGE 3
#define NEWSHAPPENED 4
#define NEWSQUIET 5
#define NEWSNOTHING 6
#define NEWSCOUNTY 7
#define NEWSBUY 8
#define NEWSWORDS 9
const char* news_words[KINDS][NEWSWORDS]={
    { "SHAME! ","WELL DONE! ","DISGRACE","EVERYBODY'S TALKING","IT HAPPENED","QUIET WEEK","NOTHING HAPPENED","FROM THE COUNTY","BUY SOMETHING" },
    { "PFUI! ","BRAVO! ","EIN SKANDAL","ALLE REDEN DAVON","ES IST PASSIERT","RUHIGE WOCHE","NICHTS IST PASSIERT","AUS DER GEGEND","KAUFEN SIE ETWAS" },
    { "SHAME ON YOU! ","FAIR PLAY! ","A HOLY SHOW","YOU'LL NEVER GUESS","SO I'M TOLD","NOT A THING ON","NOT A THING AT ALL","FROM OVER THE HILL","BUY A ROUND" },
    { "HONTE! ","BRAVO! ","QUEL SCANDALE","TOUT LE MONDE EN PARLE","C'EST ARRIVE","SEMAINE CALME","RIEN DU TOUT","DE LA CAMPAGNE","ACHETEZ" },
    { "SHAME! ","WELL DONE! ","DISGRACE","EVERYBODY'S TALKING","IT HAPPENED","QUIET WEEK","NOTHING HAPPENED","FROM THE COUNTY","BUY SOMETHING" },
    { "SHAME! ","WELL DONE! ","WHAT WOULD MAMA SAY","EVERYBODY'S TALKING","IT'S TRUE","A QUIET ONE","NOTHING, THANK GOODNESS","FROM DOWN THE ROAD","BUY SOMETHING" },
    { "FY! ","BRA! ","EN SKANDALE","ALLE SNAKKER OM DET","DET SKJEDDE","STILLE UKE","INGENTING","FRA BYGDA","KJOP NOE" },
    { "WSTYD! ","BRAWO! ","CO ZA SKANDAL","WSZYSCY O TYM MOWIA","STALO SIE","SPOKOJNY TYDZIEN","NIC SIE NIE STALO","Z OKOLICY","KUP COS" }
};
/* two stripes under the name, in the colors of wherever they miss */
const unsigned int news_stripes[KINDS][2]={
    { COLRGB(40,36,30),COLRGB(40,36,30) }, { COLRGB(40,36,30),COLRGB(200,150,40) }, { COLRGB(30,130,70),COLRGB(220,120,40) }, { COLRGB(40,70,160),COLRGB(200,50,50) },
    { COLRGB(40,36,30),COLRGB(40,36,30) }, { COLRGB(120,60,130),COLRGB(200,150,40) }, { COLRGB(40,80,160),COLRGB(230,190,60) }, { COLRGB(200,50,50),COLRGB(200,50,50) }
};
const char* paper_fakes[PAPERFAKES]={ "LOCAL POTATO LOOKS LIKE PRESIDENT","MOON CLOSER THAN LAST WEEK, SAYS MAN ON ROOF","HAT FOUND. IT IS NOT MINE","COW GIVES ADVICE","RIVER RAN UPHILL TUESDAY WHILE YOU WERE AT CHURCH","SECOND SUN SEEN BEHIND FIRST ONE","GHOST WANTS ITS LADDER BACK","SCIENTISTS SAY BEANS","MAN WHO SLEPT NINE YEARS ASKS WHO WON","TREE WALKS HOME","LETTER FROM THE KING OF FROGS, PAGE TWO","YOUR NEIGHBOR KNOWS WHAT YOU DID" };
const char* paper_ads[PAPERADS]={ "is open, and it's warm in here.","will buy your spare teeth.","says you owe for the nails.","has a new sign. Come see the sign.","got a barrel in. Nobody knows of what.","does it cheaper than last year, and slower." };
/* End comma spacing override */

int paper_editor() { int n=find_plot(PLOTPAPER);return n<0||world.plot[n].closed?NOBODY:spot_of(world.plot[n].owner); }
/* -1 when the editor can't stand them, 1 when they're friends */
int paper_slant(int editor,int rec) {
    int n=spot_of(rec);
    if (editor==NOBODY) { return 0; }
    if (rec==RECYOU) { return town.who[editor].bond>=3||town.standing>=70?1:town.standing<25||town.who[editor].bond==0?-1:0; }
    return n==NOBODY||n==editor?0:world.feel[editor][n]<=-20?-1:world.feel[editor][n]>=30?1:0;
}
/* the language it's in. Everybody's is English after 1917 */
int paper_row(int year) {
    int k=town_culture(year);
    if (rand_range(1,100)<=american(year)||year>=1917) { return home_foreign()?PAPERCANADA:PAPERAMERICA; }
    if (k!=KINDENGLISH) { return k; }
    return home_foreign()&&rand_range(0,1)?PAPERCANADA:rand_range(0,2)?KINDENGLISH:PAPERPLACE;
}
/* the title's number is the row and the spot in it, plus 1 */
void add_paper(char* text,int title) {
    const char* t;
    if (title<=0||title>PAPERROWS*PAPERNAMES) { text_add(text,"The Paper from Next Door");return; }
    for (t=paper_names[(title-1)/PAPERNAMES][(title-1)%PAPERNAMES][0];*t;t++) { if (*t=='%') { text_add(text,my_home()->name); } else { text_add_char(text,*t); } }
}
const char* paper_means(int title) { return title<=0||title>PAPERROWS*PAPERNAMES?"":paper_names[(title-1)/PAPERNAMES][(title-1)%PAPERNAMES][1]; }
int paper_kind(int title) { int row=(title-1)/PAPERNAMES;return title<=0||row>=KINDS?KINDENGLISH:row; }
/* somebody new runs it, or nobody can read it anymore, and it gets another name */
void paper_named(int year,int editor) {
    int row=paper_row(year),old=world.paper_title,last=keep_between(year-1-PEOPLESTART,0,PAPERYEARS-1),same=old&&((old-1)/PAPERNAMES==row||(row==KINDENGLISH&&(old-1)/PAPERNAMES==PAPERPLACE)||(row==PAPERPLACE&&(old-1)/PAPERNAMES==KINDENGLISH));
    if (old&&rand_range(1,100)>(same?world.issue[last].editor!=rec_of(editor)?20:1:14)) { return; }
    do { world.paper_title=row*PAPERNAMES+rand_range(0,PAPERNAMES-1)+1; } while (world.paper_title==old);
    if (old) { deed_add(DEEDPAPER,rec_of(editor),0,world.paper_title); }
}
/* the loudest thing that year that isn't printed yet, or -1 */
int paper_next(int year,const int* used,int count) {
    int n,k,best=-1;
    for (n=bigger(world.deeds-DEEDS,0);n<world.deeds;n++) {
        const struct deed *d=deed_at(n);
        if (d->year!=year) { continue; }
        for (k=0;k<count&&used[k]!=n;k++) { }
        if (k==count&&(best<0||deed_table[d->kind].loud>deed_table[deed_at(best)->kind].loud)) { best=n; }
    }
    return best;
}
/* puts last year's away on the shelf, with its own copy of everything */
void paper_press(int year) {
    int at=year-PEOPLESTART,used[PAPERLEADS+1],n,k,editor=paper_editor();
    struct front *s;
    if (at<0||at>=PAPERYEARS) { return; }
    s=&world.issue[at];mem_set(s,0,sizeof(*s));
    /* when nobody here prints one the next town still writes about you, and they don't care who's nice */
    s->title=PAPERNEXTDOOR;if (editor!=NOBODY) { s->title=world.paper_title;s->editor=rec_of(editor); }
    for (n=0;n<PAPERLEADS;n++) {
        const struct deed *d;
        k=paper_next(year,used,n);if (k<0) { break; }
        used[n]=k;d=deed_at(k);s->kind[n]=d->kind+1;s->a[n]=d->a;s->b[n]=d->b;s->x[n]=d->thing;s->slant[n]=paper_slant(editor,d->a);
    }
}
/* what the paper says rubs off */
void paper_year(int year) {
    int editor=paper_editor(),n,i,k;
    if (editor==NOBODY) { return; }
    paper_named(year,editor);
    for (n=0;n<3;n++) {
        i=pick_resident(year,0,editor);if (i==NOBODY) { return; }
        k=world.feel[editor][i];if (abs_val(k)<30) { continue; }
        for (k=0;k<4;k++) { int j=pick_resident(year,0,i);if (j!=NOBODY&&j!=editor) { feel_add(j,i,world.feel[editor][i]>0?3:-4); } }
        if (world.feel[editor][i]<0) { feel_add(i,editor,-5); }
    }
}

#endif
