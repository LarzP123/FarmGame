#ifndef LINGO
#define LINGO

/* When somebody does a thing nobody ever did before, the town names the thing after them. Some of it catches on */

struct saying { int kind;const char* means; };
/* Begin comma spacing override so lots of rows fit on a line */
#define TOWNSAYINGS 40
const struct saying saying_table[TOWNSAYINGS]={
    { DEEDNOTHING,"to work very hard on nothing" }, { DEEDLOST,"to drop something you can't get back" }, { DEEDTHEFT,"to take a chicken and also the ladder" }, { DEEDCHEAT,"to have one more than there is" },
    { DEEDSOAP,"to smile while somebody takes a bite" }, { DEEDWRONGED,"to get the blame for somebody else's goat" }, { DEEDTOLD,"to say it all at once, at night" }, { DEEDRAID,"to eat everything but the door" },
    { DEEDBITE,"to pet something you shouldn't" }, { DEEDSPLIT,"to leave a room over a chair" }, { DEEDROOF,"to go up somewhere and not come down" }, { DEEDCHAIRS,"to throw a chair, usually out" },
    { DEEDBARREL,"to buy all of it" }, { DEEDFISH,"to talk to somebody who isn't listening" }, { DEEDSAVED,"to grab somebody by the pants" }, { DEEDLOVE,"to not say it until it's too late" },
    { DEEDMUSTACHE,"to be proud of something you didn't do" }, { DEEDHOPPERS,"to come home without a hat" }, { DEEDCAVEIN,"to dig a hole and wear it" }, { DEEDBROKE,"to sell the sign last" },
    { DEEDFELLIN,"to come down slowly, over supper" }, { DEEDRAN,"to be somewhere else in the morning" }, { DEEDSCHISM,"to walk out in the middle of a word" }, { DEEDREVIVAL,"to go on for eleven hours" },
    { DEEDFOUGHT,"to win by the pump" }, { DEEDGHOST,"to not leave when it's over" }, { DEEDFADED,"to get bored of being angry" }, { DEEDDIVORCE,"to split a goose" },
    { DEEDAPART,"to draw a line down something" }, { DEEDBRIDGESWAM,"to come up holding a goose" }, { DEEDFLOOD,"to have wet floors" }, { DEEDLEADFOUND,"to look in the pan" },
    { DEEDCANTPAY,"to turn out your pockets" }, { DEEDTOOKHOUSE,"to end up with somebody's porch" }, { DEEDHUNGRY,"to eat the belt" }, { DEEDFEDTHEM,"to come over with a pot and not say why" },
    { DEEDBOOK,"to write down what everybody already knew" }, { DEEDIDEA,"to be right too early" }, { DEEDREDONE,"to fix the part that was fine" }, { DEEDMASTER,"to do it with your eyes shut" }
};
/* End comma spacing override */
const char* saying_of(int kind) { int n;for (n=0;n<TOWNSAYINGS;n++) { if (saying_table[n].kind==kind) { return saying_table[n].means; } } return NULL; }
/* "Crabtree" turns into "crabtree". Most names already sound like something you could do */
void add_coined(char* text,int n) {
    char name[40];
    int k;
    copy_string(name,surnames[world.word[n].family]);
    for (k=0;name[k];k++) { if (name[k]>='A'&&name[k]<='Z') { name[k]=(char)(name[k]+32); } }
    text_add(text,name);
}
/* deed_add tells this about everything */
void maybe_coin(int kind,int rec) {
    int n,at=-1;
    struct coined *w;
    if (rec<=RECYOU||saying_of(kind)==NULL||rand_range(1,100)>9) { return; }
    for (n=0;n<WORDS;n++) { if (world.word[n].used&&(world.word[n].kind==kind||world.word[n].family==world.rec[rec].family)) { return; } if (!world.word[n].used) { at=n; } }
    if (at<0) { return; }
    w=&world.word[at];w->used=1;w->family=world.rec[rec].family;w->rec=rec;w->kind=kind;w->year=world.now;w->known=rand_range(4,20);w->x=0;
}
void lingo_year(int year) {
    int n;
    for (n=0;n<WORDS;n++) {
        struct coined *w=&world.word[n];
        if (!w->used) { continue; }
        w->known=keep_between(w->known+rand_range(-9,9),0,100);
        if (w->known>=60&&!w->x) { w->x=year;deed_add(DEEDWORD,w->rec,0,n); }
        if (w->known<=0) { mem_set(w,0,sizeof(*w)); }
    }
}
/* one that most of the town says, or -1 */
int common_word(int seed) { int n,k=-1;for (n=0;n<WORDS;n++) { if (world.word[(n+seed)%WORDS].used&&world.word[(n+seed)%WORDS].known>=40) { k=(n+seed)%WORDS; } } return k; }
int lingo_fine() { int n;for (n=0;n<WORDS;n++) { const struct coined *w=&world.word[n];if (!in_range(w->family,SURNAMES)||!in_range(w->rec,RECORDS)||!in_range(w->kind,DEEDKINDS)||!in_range(w->known,101)||(w->used&&saying_of(w->kind)==NULL)) { return 0; } } return 1; }

#endif
