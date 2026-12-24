#ifndef CULTUREVISITS
#define CULTUREVISITS

/* Churches, songs, holidays and somebody who wants to hit you */

int church_asks(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "Join them","Stay where you are","Tell them which rule is wrong" };
    char text[EVENTTEXTLEN],line[300];
    int n,k,at=-1,lead,pick;
    for (n=0;n<SECTS;n++) { if (sect_here(n)&&world.your_sect!=n+1&&spot_of(world.sect[n].preacher)!=NOBODY&&(at<0||rand_range(0,1))) { at=n; } }
    if (at<0) { return 0; }
    lead=spot_of(world.sect[at].preacher);
    text[0]='\0';world_story(text,"@ stopped by about ",rec_of(lead),0,XNOTHING,0);add_the_sect(text,at);text_add(text,". There are ");text_add_int(text,sect_members(at));text_add(text," of them and they have three rules. ");
    for (k=0;k<TENETS;k++) { text_add(text,tenet_table[world.sect[at].tenet[k]].text);text_add(text,". "); }
    if (world.your_sect) { text_add(text,"You're with ");add_the_sect(text,world.your_sect-1);text_add(text,"."); }
    town_event(&e,"Somebody from church",GOLD);
    pick=show_event(&e,text,options,3,ans);line[0]='\0';
    if (pick==1) {
        for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&world.soul[n].faith) { bond_add(n,world.soul[n].faith==at+1?1:world.your_sect&&world.soul[n].faith==world.your_sect?-1:0); } }
        world.your_sect=at+1;life.self.mood=smaller(100,life.self.mood+8);
        text_add(line,"You're in. Everybody in ");add_the_sect(line,at);text_add(line," likes you a little more, and you know where to sit.");deed_add(DEEDCONVERT,RECYOU,0,pack_sect(at));
        remember_home(line,GREEN);
    } else if (pick==3) {
        if (rand_range(1,100)<=30+gene_sum(&life.self,GENEWITS)*8) {
            k=rand_range(0,TENETS-1);n=world.sect[at].tenet[k];world.sect[at].tenet[k]=rand_range(k*7,smaller(k*7+6,TENETKINDS-1));bond_add(lead,1);
            text_add(line,"You talked until dark, and they crossed out \"");text_add(line,tenet_table[n].text);text_add(line,"\". Now it's \"");text_add(line,tenet_table[world.sect[at].tenet[k]].text);text_add(line,"\".");
            remember_home(line,GOLD);
        } else { bond_add(lead,-2);remember_home("They're going to pray for you, by name, on Sunday, slowly.",ORANGE); }
    } else { bond_add(lead,-1);remember_home("They left you a small book. The dog has it.",GRAY); }
    return 1;
}

int song_about(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "Sing it with them","","Write one back" };
    char text[EVENTTEXTLEN],money[60];
    int n,at=-1,i,pick,cost=bigger(1,town_dollars(2));
    struct song *s;
    for (n=0;n<SONGS;n++) { if (world.song[n].used&&world.song[n].known>=20&&(at<0||world.song[n].a==RECYOU||rand_range(0,3)==0)) { at=n; } }
    if (at<0) { return 0; }
    s=&world.song[at];i=spot_of(s->writer);
    text[0]='\0';text_add(text,"They're singing at the store. It's \"");song_title(text,s);text_add(text,"\". ");text_add(text,song_starts[s->tune]);text_add(text," It's about ");text_add_int(text,s->about);text_add(text,": ");copied_deed(text,s->kind,s->a,s->b,s->x);
    copy_string(money,"Buy the singer a drink $");text_add_int(money,cost);options[1]=money;
    town_event(&e,"A song at the store",CYAN);
    pick=show_event(&e,text,options,3,ans);
    if (pick==2&&cant_pay(g,cost)) { return 1; }
    if (pick==1) { standing_add(4);s->known=smaller(s->known+10,100);life.self.mood=smaller(100,life.self.mood+8);remember_home("You knew more of the words than you thought. People moved over on the bench.",GREEN); }
    else if (pick==2&&g->money>=cost) { pay_town(g,cost,"A drink for the singer");standing_add(3);if (i!=NOBODY) { bond_add(i,2); } remember_home("They did all eleven verses at you, with eye contact.",GREEN); }
    else if (rand_range(1,100)<=35+gene_sum(&life.self,GENEWITS)*7) { standing_add(8);s->known=bigger(s->known-25,1);remember_home("Yours has a dance. Nobody's singing the other one anymore.",GOLD); }
    else { standing_add(-3);remember_home("You rhymed 'orange' with 'porridge' and somebody left.",ORANGE); }
    return 1;
}

int feast_day(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "Go, and stay late (-3% harvest)","","Plow. It's a dry day" };
    char text[EVENTTEXTLEN],money[60],name[60];
    int n,at=-1,pick,cost=bigger(1,town_dollars(3));
    struct feast *f;
    for (n=0;n<FEASTS;n++) { if (world.feast[n].used&&!world.feast[n].gone&&(at<0||rand_range(0,1))) { at=n; } }
    if (at<0) { return 0; }
    f=&world.feast[at];name[0]='\0';add_feast_name(name,f->name);
    text[0]='\0';text_add(text,"It's ");text_add(text,name);text_add(text,". The town does it every ");text_add(text,month_names[f->month]);text_add(text,", because of ");text_add_int(text,f->about);text_add(text,": ");copied_deed(text,f->kind,f->a,f->b,f->x);
    text_add(text,f->size>=60?" Everybody goes, in costumes. ":f->size>=30?" Most people go. ":" There are nine people and a drum. ");text_add(text,"Everybody eats ");text_add_char(text,(char)(thing_name(f->food)[0]+32));text_add(text,thing_name(f->food)+1);text_add(text," until you can't.");
    copy_string(money,"Bring enough for everybody $");text_add_int(money,cost);options[1]=money;
    town_event(&e,"A town holiday",MAGENTA);
    pick=show_event(&e,text,options,3,ans);
    if (pick==2&&cant_pay(g,cost)) { return 1; }
    if (pick==1) { labor.bonus-=3;standing_add(5);life.self.mood=smaller(100,life.self.mood+14);bond_add(pick_resident(g->year,0,NOBODY),1);f->size=smaller(f->size+5,100);remember_home("You were somebody's horse in the play. The back half. It was a good back half.",GREEN); }
    else if (pick==2&&g->money>=cost) { pay_town(g,cost,"Food for a holiday");standing_add(8);f->size=smaller(f->size+15,100);remember_home("You're in the story now. Next year somebody plays you.",GOLD); }
    else { standing_add(-3);f->size=bigger(f->size-6,8);labor.bonus+=1;remember_home("You got a lot done, and you could hear the drum the whole time. +1% harvest.",GRAY); }
    return 1;
}

/* round by round, and you pick */
int fist_fight(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "Swing for the head","Go low","Throw whatever's closest","Say you're sorry and mean it" };
    char text[EVENTTEXTLEN],line[300];
    int i=pick_resident(g->year,1,NOBODY),n,round,pick,move,you,them,first,before;
    struct fight *f;
    for (n=0;n<16&&i!=NOBODY&&(town.who[i].bond>0||world.soul[i].nature[NATURETEMPER]<50||world.soul[i].jail||resident_age(i,g->year)>60);n++) { i=pick_resident(g->year,1,NOBODY); }
    if (i==NOBODY||n==16||farmer_age(g->year)>65||farmer_age(g->year)<18) { return 0; }
    f=new_fight(TOWNYOU,i);you=first=fight_strength(TOWNYOU);them=before=fight_strength(i);
    text[0]='\0';world_story(text,"@ is behind the tavern with both sleeves up. It's about something you said in the spring. Four men are already holding hats.",rec_of(i),0,XNOTHING,0);
    for (round=0;round<5&&you>0&&them>0;round++) {
        town_event(&e,"Behind the tavern",RED);if (round) { outcome_more(); }
        text_add(text," You: ");text_add_int(text,bigger(you,0)*100/first);text_add(text,"%. Them: ");text_add_int(text,bigger(them,0)*100/before);text_add(text,"%.");
        pick=show_event(&e,text,options,round?3:4,ans);
        if (pick==4) { world.fights--;mem_set(f,0,sizeof(*f));bond_add(i,1);standing_add(-2);remember_home("You said sorry. They'd practiced a whole speech, so you listened to that too. +1 bond.",GRAY);return 1; }
        move=pick==1?(rand_range(0,2)==0?2:0):pick==2?(rand_range(0,1)?1:8):(rand_range(0,1)?4:5);
        text[0]='\0';them-=one_blow(f,0,TOWNYOU,i,move);blow_text(text,f,f->blow[f->count-1]);text_add(text," ");
        if (them>0) { you-=one_blow(f,1,i,TOWNYOU,rand_range(0,MOVES-1));blow_text(text,f,f->blow[f->count-1]); }
    }
    n=them*before/bigger(before,1)<=you?1:2;if (them<=0) { n=1; } if (you<=0) { n=2; }
    fight_over(f,TOWNYOU,i,n);line[0]='\0';
    if (n==1) { standing_add(4);bond_add(i,1);world_story(line,"You won. @ bought you a drink after, and that's how it works.",rec_of(i),0,XNOTHING,0);remember_home(line,GOLD); }
    else { labor.bonus-=3;standing_add(1);world_story(line,"You lost. @ carried you home and wiped their feet first. -3% harvest.",rec_of(i),0,XNOTHING,0);remember_home(line,ORANGE); }
    return 1;
}

int paper_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "","Tell them everything","Write it yourself","No comment" };
    char text[EVENTTEXTLEN],money[60];
    int i=paper_editor(),pick,cost=bigger(1,town_dollars(4)),mad;
    if (i==NOBODY) { return 0; }
    mad=paper_slant(i,RECYOU);text[0]='\0';
    world_story(text,"@ from the newspaper is in your kitchen with a pencil. ",rec_of(i),0,XNOTHING,0);
    text_add(text,mad<0?"The story's already written. It's called WHAT IS WRONG WITH THAT FARM.":mad>0?"It's for a page called PEOPLE WE LIKE. You'd be the only one on it.":"There's a hole on page one the size of a farm.");
    copy_string(money,"Buy a very big ad $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"The newspaper came by",WHITE);
    pick=show_event(&e,text,options,4,ans);
    if (pick==1&&cant_pay(g,cost)) { return 1; }
    if (pick==1&&g->money>=cost) { pay_town(g,cost,"An ad in the paper");standing_add(6);bond_add(i,1);remember_home("It says FARM, and under that it says GOOD. People nodded at you.",GREEN); }
    else if (pick==2) { if (rand_range(1,100)<=50+mad*30) { standing_add(7);remember_home("They printed all of it, even the part about the goose. People like you better with the goose.",GREEN); } else { standing_add(-6);remember_home("They printed the worst part three times, once upside down.",ORANGE); } mind_calm(6); }
    else if (pick==3) { if (rand_range(1,100)<=30+world.mind.skill[SKILLTALK]*5) { standing_add(10);mind_learn(SKILLTALK,100);remember_home("It was so good that people think somebody else wrote it.",GOLD); } else { mind_learn(SKILLTALK,100);remember_home("Forty lines about dirt. You left out the ending.",GRAY); } }
    else { bond_add(i,-1);remember_home("NO COMMENT, SAYS FARMER WHO CLEARLY HAS ONE.",ORANGE); }
    return 1;
}

int culture_visits(struct game* g,int* ans) {
    int first=rand_range(0,4),n,got=0;
    for (n=0;n<5&&!got;n++) {
        switch ((first+n)%5) {
            case 0: { got=church_asks(g,ans);break; }
            case 1: { got=song_about(g,ans);break; }
            case 2: { got=feast_day(g,ans);break; }
            case 3: { got=paper_visit(g,ans);break; }
            default: { got=fist_fight(g,ans); }
        }
    }
    return got;
}

#endif
