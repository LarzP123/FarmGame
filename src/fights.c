#ifndef FIGHTSFILE
#define FIGHTSFILE

/*
Two people behind the tavern, one hit at a time. Everybody has a nose, two ears and a hat, and where it lands is what hurts
later. The last few fights get written down hit by hit, because somebody always remembers all of it.
*/

struct part_info { const char* name;int odds,hurts,wound; }; /* wound is a spot in wound_names, for a really good one */
#define PARTS 14
#define MOVES 12
/* Begin comma spacing override so lots of rows fit on a line */
const struct part_info part_table[PARTS]={
    { "nose",12,14,0 }, { "jaw",10,18,0 }, { "left ear",5,9,6 }, { "right ear",5,9,6 }, { "forehead",7,6,0 }, { "ribs",12,15,7 }, { "stomach",10,13,0 },
    { "shin",8,11,2 }, { "knee",6,16,2 }, { "back",6,12,3 }, { "hand",6,10,1 }, { "foot",4,7,0 }, { "hat",6,2,0 }, { "feelings",3,17,0 } };
struct move_info { const char* hit;const char* miss;int hurts,odds; };
const struct move_info move_table[MOVES]={
    { "@ punch|es #'s %.","@ punch|es the air next to #. The air had it coming.",10,70 },
    { "@ kick|s #'s %.","@ kick|s at # and lose|s a boot.",12,58 },
    { "@ headbutt|s #'s %.","@ headbutt|s the pump.",15,45 },
    { "@ bite|s #'s %.","@ bite|s a fence post.",9,50 },
    { "@ throw|s a chair at #'s %.","@ throw|s a chair through the window.",16,42 },
    { "@ hit|s #'s % with a ham.","@ swing|s the ham and a dog leaves with it.",11,60 },
    { "@ step|s on #'s %.","@ trip|s over the dog.",8,62 },
    { "@ slap|s #'s % with a hat.","@ slap|s the preacher by accident.",4,80 },
    { "@ run|s head first into #'s %.","@ run|s at # and keep|s going for a while.",17,40 },
    { "@ say|s something about #'s %. It's true.","@ say|s something clever and nobody hears it.",6,75 },
    { "@ poke|s #'s %.","@ poke|s # and hurt|s a finger.",5,72 },
    { "@ fall|s on #'s %. It might have been on purpose.","@ fall|s in the horse trough.",13,50 } };
#define BLOWWORDS 4
const char* blow_words[BLOWWORDS]={ " It barely counts."," That's going to be purple."," Everybody says ooh."," It makes a noise." };
/* End comma spacing override */

/* the part after a | is only for somebody who isn't you */
/* 6 digits: who hit, the move, where, and how well it landed. 0 to 3, or 9 for a miss */
int pack_blow(int who,int move,int part,int how) { return who*100000+move*1000+part*10+how; }
void blow_text(char* text,const struct fight* f,int blow) {
    int who=blow/100000,move=blow/1000%100,part=blow/10%100,how=blow%10,a=who?f->b:f->a,b=who?f->a:f->b;
    const char* s;
    if (move>=MOVES||part>=PARTS) { return; }
    for (s=how==9?move_table[move].miss:move_table[move].hit;*s;s++) {
        if (*s=='|') { while (s[1]>='a'&&s[1]<='z') { s++;if (a!=RECYOU) { text_add_char(text,*s); } } }
        else if (*s=='#'&&b==RECYOU) { text_add(text,s[1]=='\''?"your":"you");if (s[1]=='\'') { s+=2; } }
        else if (*s=='@') { add_record(text,a); } else if (*s=='#') { add_record(text,b); } else if (*s=='%') { text_add(text,part_table[part].name); } else { text_add_char(text,*s); }
    }
    if (how<BLOWWORDS) { text_add(text,blow_words[how]); }
}

const struct person* fighter(int i) { return i==TOWNYOU?&life.self:&town.who[i].person; }
/* how much they can take */
int fight_strength(int i) {
    int age=world.now-fighter(i)->born,brave=i==TOWNYOU?55:world.soul[i].nature[NATUREBRAVE];
    return bigger(40+gene_sum(fighter(i),GENEMUSCLE)*6+brave/5-(age>45?age-45:0)-(i==TOWNYOU?0:pain(i)/3),20);
}
struct fight* new_fight(int a,int b) {
    struct fight *f=&world.fight[world.fights++%FIGHTLOG];
    mem_set(f,0,sizeof(*f));f->used=world.now;f->a=rec_of(a);f->b=rec_of(b);
    return f;
}
/* one swing. Returns how much it hurt */
int one_blow(struct fight* f,int who,int hitter,int other,int move) {
    int part,roll=rand_range(1,100),how,hurt;
    for (part=0;part<PARTS-1&&roll>part_table[part].odds;part++) { roll-=part_table[part].odds; }
    how=rand_range(1,100)>move_table[move].odds+gene_sum(fighter(hitter),GENEMUSCLE)*2?9:rand_range(0,3);
    if (f->count<BLOWS) { f->blow[f->count++]=pack_blow(who,move,part,how); }
    if (how==9) { return 0; }
    hurt=(move_table[move].hurts+part_table[part].hurts)*(how+2)/7;
    if (how==3&&part_table[part].wound&&move_table[move].hurts>=9&&rand_range(1,100)<=22) {
        if (other==TOWNYOU) { life.self.scar=1;world.mind.hurt=bigger(world.mind.hurt,45); } else { hurt_person(other,part_table[part].wound,rand_range(40,75)); }
    }
    return hurt;
}
void fight_over(struct fight* f,int a,int b,int won) {
    int winner=won==1?a:b,loser=won==1?b:a;
    f->won=won;
    feel_add(loser,winner,-18);feel_add(winner,loser,-4);
    if (loser>=0) { world.soul[loser].stress=smaller(world.soul[loser].stress+12,100); }
    if (winner>=0) { world.soul[winner].stress=bigger(world.soul[winner].stress-10,0); }
    deed_add(DEEDFOUGHT,rec_of(winner),rec_of(loser),-1);
}
/* 1 when a wins */
int brawl(int a,int b) {
    struct fight *f=new_fight(a,b);
    int left[2],turn=rand_range(0,1),won;
    left[0]=fight_strength(a);left[1]=fight_strength(b);
    while (f->count<BLOWS&&left[0]>0&&left[1]>0) {
        left[!turn]-=one_blow(f,turn,turn?b:a,turn?a:b,rand_range(0,MOVES-1));
        if (rand_range(1,100)<=80) { turn=!turn; }
    }
    won=left[0]>=left[1]?1:2;fight_over(f,a,b,won);
    return won==1;
}
/* two people who can't stand each other, and one pump */
void fights_year() {
    int a=pick_resident(world.now,0,NOBODY),b,n;
    for (n=0;n<6&&a!=NOBODY&&town.who[a].foe==NOBODY;n++) { a=pick_resident(world.now,0,NOBODY); }
    if (a==NOBODY||rand_range(1,100)>45) { return; }
    b=town.who[a].foe;
    if (b==NOBODY||world.soul[a].jail||world.soul[b].jail||resident_age(b,world.now)<18||resident_age(b,world.now)>65||resident_age(a,world.now)>65||town.who[a].person.female!=town.who[b].person.female) { return; }
    if (world.soul[a].nature[NATURETEMPER]+world.soul[b].nature[NATURETEMPER]>=75) { brawl(a,b); }
}
int fights_fine() { int n;for (n=0;n<FIGHTLOG;n++) { const struct fight *f=&world.fight[n];if (!in_range(f->a,RECORDS)||!in_range(f->b,RECORDS)||!in_range(f->count,BLOWS+1)) { return 0; } } return world.fights>=0; }

#endif
