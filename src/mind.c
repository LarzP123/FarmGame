#ifndef MIND
#define MIND

/*
You have insides too. You get good at what you do, you need things you've had before, it all wears on you, and there's one
thing you always wanted to do. When you're gone, your kid starts over with half of what you knew.
*/

#define YOURWISHES 9
/* Begin comma spacing override so lots of rows fit on a line */
const char* wish_you[YOURWISHES]={ "See every town in the county","Own four things with names","Be in a song","Kill an animal with a name","Raise three kids","Be a master at something","Own part of two shops","Have a holiday named after what you did","Have five real friends in town" };
/* End comma spacing override */

void mind_need(int need,int amount) { world.mind.need[need]=keep_between(world.mind.need[need]+amount,0,100);if (amount>0) { world.mind.fed[need]=1; } }
void mind_calm(int amount) { world.mind.stress=keep_between(world.mind.stress-amount,0,100); }
void mind_learn(int skill,int odds) {
    int *s=&world.mind.skill[skill];
    if (*s>=SKILLMOST||rand_range(1,100)>odds*(SKILLMOST+2-*s)/SKILLMOST) { return; }
    (*s)++;if (*s==SKILLMASTER) { deed_add(DEEDMASTER,RECYOU,0,skill); }
}
/* what it does to the harvest, in percent */
int mind_harvest() {
    const struct mind *m=&world.mind;
    return m->skill[SKILLFARM]/4+(m->stress>=80?-3:m->stress>=60?-1:m->stress<20?1:0)-(m->hurt>=50?2:m->hurt>=20?1:0);
}
void mind_start() {
    struct mind *m=&world.mind;
    int n;
    mem_set(m,0,sizeof(*m));
    for (n=0;n<SKILLS;n++) { m->skill[n]=rand_range(0,3); }
    m->skill[SKILLFARM]+=2;m->skill[SKILLSHOOT]+=gene_sum(&life.self,GENEMUSCLE)/3;m->skill[SKILLTALK]+=gene_sum(&life.self,GENEWITS)/3;
    for (n=0;n<NEEDS;n++) { m->need[n]=50; }
    m->stress=30;m->wish=rand_range(0,YOURWISHES-1);
}
void mind_heir() {
    struct mind old=world.mind;
    int n;
    mind_start();
    for (n=0;n<SKILLS;n++) { world.mind.skill[n]=bigger(world.mind.skill[n],old.skill[n]/2); }
    if (old.wish_year==0&&rand_range(0,1)) { world.mind.wish=old.wish; } /* "your father always wanted to" */
}

int towns_seen() { int n,count=0;for (n=1;n<NEARS;n++) { count+=near_here(n)&&((world.mind.seen>>n)&1); } return count; }
int towns_left() { int n,count=0;for (n=1;n<NEARS;n++) { count+=near_here(n)&&!((world.mind.seen>>n)&1); } return count; }
/* how far along the wish is */
int wish_now(int wish) {
    int n,count=0;
    switch (wish) {
        case 0: { return towns_seen(); }
        case 1: { return your_things(-1); }
        case 2: { for (n=0;n<SONGS;n++) { count+=world.song[n].used&&world.song[n].a==RECYOU; } return count; }
        case 3: { for (n=0;n<BEASTS;n++) { count+=world.beast[n].used&&world.beast[n].gone&&world.beast[n].killer==RECYOU; } return count; }
        case 4: { return labor.kid_count; }
        case 5: { for (n=0;n<SKILLS;n++) { count=bigger(count,world.mind.skill[n]); } return count; }
        case 6: { for (n=0;n<PLOTS;n++) { count+=world.plot[n].used&&world.plot[n].yours; } return count; }
        case 7: { for (n=0;n<FEASTS;n++) { count+=world.feast[n].used&&world.feast[n].a==RECYOU; } return count; }
    }
    for (n=0;n<TOWNSPOTS;n++) { count+=town.who[n].used&&town.who[n].bond>=4; }
    return count;
}
int wish_goal(int wish) {
    switch (wish) { case 0: { return towns_seen()+towns_left(); } case 1: { return 4; } case 4: { return 3; } case 5: { return SKILLMASTER; } case 6: { return 2; } case 8: { return 5; } }
    return 1;
}

/* they picked the one that costs money, and there isn't any. Nothing else happens */
int cant_pay(struct game* g,int cost) {
    if (g->money>=cost) { return 0; }
    remember_home("You turned out your pockets. There was a button. You can't pay for that, so nothing happened.",GRAY);
    return 1;
}

int mind_visit(struct game* g,int* ans) {
    struct event_info e;
    struct mind *m=&world.mind;
    const char* tired[3]={ "Sit there until it's better (-6% harvest)","Go fishing with nobody (-3% harvest)","Get up" };
    const char* idea[3]={ "Lock the barn door (-6% harvest)","Draw it on the wall for later","Go back to sleep" };
    int pick,n,k,best=0;
    char text[EVENTTEXTLEN],line[300];
    text[0]='\0';line[0]='\0';
    if (m->stress>=70) {
        for (n=1;n<NEEDS;n++) { if (m->fed[n]&&m->need[n]<m->need[best]) { best=n; } }
        text_add(text,"You sat down in the middle of the field and didn't get up. The crows came and stood around. What you're missing most is ");
        text_add(text,best==NEEDCOMPANY?"other people":best==NEEDCHURCH?"church":best==NEEDDRINK?"a drink":best==NEEDWORK?"work you're proud of":best==NEEDQUIET?"some quiet":"your family");text_add(text,".");
        town_event(&e,"You sat down in the field",GRAY);
        pick=show_event(&e,text,tired,3,ans);
        if (pick==1) { labor.bonus-=6;mind_calm(45);mind_need(NEEDQUIET,40);remember_home("It took until Thursday. Then you were hungry, and that's how you knew.",GREEN); }
        else if (pick==2) { labor.bonus-=3;mind_calm(22);mind_need(NEEDQUIET,25);remember_home("You caught one fish and let it go, and it looked at you like it understood.",GREEN); }
        else if (rand_range(1,100)<=40) { m->hurt=55;labor.bonus-=2;remember_home("You got up, and then you walked into the plow. You'll limp for a few years. -2% harvest.",RED); }
        else { mind_calm(5);remember_home("You got up. Some years that's the whole harvest.",WHITE); }
        return 1;
    }
    if (rand_range(1,100)>20) { return 0; }
    for (k=1;k<THINGKINDS-1;k++) { if (m->skill[thing_skill[k]]>m->skill[thing_skill[best]]) { best=k; } }
    text_add(text,"You woke up at three in the morning and you know exactly how to make ");text_add(text,best==THINGTOOL?"a tool":"a ");if (best!=THINGTOOL) { n=(int)my_strlen(text);text_add(text,thing_nouns[best]);if (text[n]>='A'&&text[n]<='Z') { text[n]=(char)(text[n]+32); } }
    text_add(text,". Nobody's ever made one like it. It's all in your head, and it's starting to leak out.");
    town_event(&e,"You had an idea",CYAN);
    pick=show_event(&e,text,idea,3,ans);
    if (pick==1) {
        labor.bonus-=6;
        if (rand_range(1,100)<=45+m->skill[thing_skill[best]]*4) {
            n=new_thing(best,RECYOU,RECYOU,m->skill[thing_skill[best]]+4);deed_add(DEEDMADE,RECYOU,0,pack_thing(n));
            mind_learn(thing_skill[best],100);mind_learn(thing_skill[best],100);mind_need(NEEDWORK,60);mind_calm(30);standing_add(5);
            world_story(line,"You came out after nine days with %. The dog didn't know you.",0,0,XTHING,pack_thing(n));remember_home(line,GOLD);
        } else { m->stress=smaller(m->stress+20,100);mind_learn(thing_skill[best],100);deed_add(DEEDNOTHING,RECYOU,0,-1);remember_home("It was so clear in the dark. In the light it's mostly nails.",ORANGE); }
    } else if (pick==2) { mind_learn(thing_skill[best],100);remember_home("You can't read it in the morning, but your hands remember some.",CYAN); }
    else { m->stress=smaller(m->stress+6,100);remember_home("You slept. Somewhere, somebody else woke up.",GRAY); }
    return 1;
}

/* once a year, after the harvest */
void mind_year(struct game* g) {
    struct mind *m=&world.mind;
    int n,low=0,sum=0,count=0,friends=0;
    char line[200];
    for (n=0;n<TOWNSPOTS;n++) { friends+=town.who[n].used&&town.who[n].bond>=3; }
    if (friends) { mind_need(NEEDCOMPANY,smaller(friends*3,15)); }
    if (world.your_sect) { mind_need(NEEDCHURCH,18+world.soul[bigger(spot_of(world.sect[world.your_sect-1].preacher),0)].skill[SKILLTALK]/2); }
    if (house.married||labor.kid_count) { mind_need(NEEDFAMILY,(house.married?10:0)+smaller(labor.kid_count,3)*4); }
    mind_need(NEEDWORK,8+m->skill[SKILLFARM]/2);mind_need(NEEDQUIET,labor.kid_count>=4?4:labor.kid_count>=2?10:14);
    for (n=0;n<NEEDS;n++) {
        if (!m->fed[n]) { continue; }
        m->need[n]=keep_between(m->need[n]-12,0,100);sum+=m->need[n];count++;low+=m->need[n]<20;
    }
    m->stress=keep_between(m->stress+low*2+(count?(45-sum/count)/6:0)+2+(m->hurt>=40?3:0)+(g->money<=0?6:0)+rand_range(-3,3),0,100);
    m->hurt=bigger(m->hurt-10,0);
    mind_learn(SKILLFARM,34);if (house.married||labor.hired) { mind_learn(SKILLTALK,8); } mind_learn(rand_range(1,SKILLS-1),14);
    if (m->wish_year&&g->year-m->wish_year>=4) { m->wish=(m->wish+rand_range(1,YOURWISHES-1))%YOURWISHES;m->wish_year=0; }
    if (!m->wish_year&&wish_now(m->wish)>=wish_goal(m->wish)) {
        m->wish_year=g->year;m->wishes++;mind_calm(40);standing_add(6);labor.bonus+=3;deed_add(DEEDDREAM,RECYOU,0,m->wish);
        copy_string(line,"You did it: ");text_add(line,wish_you[m->wish]);text_add(line,". You stood in the yard for a while. +3% harvest.");remember_home(line,GOLD);
    }
}

int mind_fine() {
    int n;
    for (n=0;n<SKILLS;n++) { if (!in_range(world.mind.skill[n],SKILLMOST+1)) { return 0; } }
    for (n=0;n<NEEDS;n++) { if (!in_range(world.mind.need[n],101)) { return 0; } }
    return in_range(world.mind.stress,101)&&in_range(world.mind.hurt,101)&&in_range(world.mind.wish,YOURWISHES);
}

#endif
