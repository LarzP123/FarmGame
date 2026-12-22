#ifndef DARKVISITS
#define DARKVISITS

/* Ghosts, plans that got as far as your porch, and a wagon full of things */

int ghost_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "Ask what's wrong","","Sing to it","Leave a pie and go home" };
    char text[EVENTTEXTLEN],line[400],money[60];
    int n,at=-1,i,pick,cost=bigger(1,town_dollars(3)),odds,about;
    struct ghost *gh;
    for (n=0;n<GHOSTS;n++) { if (world.ghost[n].used&&(at<0||rand_range(0,1))) { at=n; } }
    if (at<0) { return 0; }
    gh=&world.ghost[at];i=ghost_house(at);about=spot_of(gh->about);
    text[0]='\0';
    if (i!=NOBODY) { world_story(text,"# asked you to come over after dark. It's @, who's been dead since ",gh->rec,rec_of(i),XNOTHING,0); } else { world_story(text,"There's a light in the old house. It's @, who's been dead since ",gh->rec,0,XNOTHING,0); }
    text_add_int(text,gh->since);text_add(text,". ");text_add(text,ghost_signs[(gh->rec+g->year)%6]);
    copy_string(money,"Bring the preacher $");text_add_int(money,cost);options[1]=money;
    town_event(&e,"Somebody's still here",CYAN);
    pick=show_event(&e,text,options,4,ans);line[0]='\0';
    if (pick==2&&cant_pay(g,cost)) { return 1; }
    odds=pick==1?40+world.mind.skill[SKILLTALK]*3:pick==2?55:pick==3?25+world.mind.skill[SKILLMUSIC]*5:0;
    if (pick==2) { if (g->money<cost) { odds=0; } else { pay_town(g,cost,"A preacher after dark"); } }
    if (pick==1) { mind_learn(SKILLTALK,60); }
    if (pick==3) { mind_learn(SKILLMUSIC,60); }
    if (rand_range(1,100)<=odds) {
        text_add(line,"It turns out @ ");text_add(line,ghost_whys[gh->why]);text_add(line,". ");
        text_add(line,gh->why==GHOSTWISH?"You told them about yours. You both sat there a while, and then it was just you.":gh->why==GHOSTFEUD?"You went and got #, in a nightshirt. They yelled until it got light, and that was all it needed.":gh->why==GHOSTLOVE?"You went and told #. # said, \"I knew.\" Every candle in the house went out at once.":gh->why==GHOSTTHING?"You read the whole list out loud, who has what. It only got mad once, about the ladder.":"You paid for the ham.");
        copy_string(text,line);line[0]='\0';world_story(line,text,gh->rec,gh->about,XNOTHING,0);
        if (about!=NOBODY) { world.soul[about].stress=bigger(world.soul[about].stress-20,0);bond_add(about,1); } if (i!=NOBODY) { bond_add(i,2); }
        standing_add(6);mind_calm(12);ghost_goes(at,1);remember_home(line,GOLD);
    } else if (pick==4) { if (i!=NOBODY) { bond_add(i,1); } remember_home("The pie was gone in the morning. The plate was clean and it was on the roof.",CYAN); }
    else { world.mind.stress=smaller(world.mind.stress+10,100);remember_home(pick==2&&odds?"The preacher got as far as \"Dear\" and remembered he left the stove on.":pick==3?"It sang the next verse. You didn't know there was one.":"It said something, but it was all backwards and about soup.",ORANGE); }
    return 1;
}

int scheme_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "Tell the sheriff","Tell the one it's about","Ask for a part of it","You didn't hear anything" };
    char text[EVENTTEXTLEN],line[300];
    int n,at=-1,pick,teller,target,boss,pay;
    struct scheme *s;
    for (n=0;n<SCHEMES;n++) { if (world.scheme[n].used&&world.scheme[n].known>=20&&(at<0||rand_range(0,1))) { at=n; } }
    if (at<0) { return 0; }
    s=&world.scheme[at];boss=spot_of(s->boss);target=spot_of(s->target);if (boss==NOBODY||target==NOBODY) { return 0; }
    teller=s->helper&&rand_range(0,1)?spot_of(s->helper):NOBODY;for (n=0;n<12&&(teller==NOBODY||teller==boss||teller==target);n++) { teller=pick_resident(g->year,0,boss); }
    if (teller==NOBODY||teller==target) { return 0; }
    text[0]='\0';world_story(text,s->helper==rec_of(teller)?"@ can't sleep, and it's because they've been helping with something. ":"@ looked behind your door first, and then said it. ",rec_of(teller),0,XNOTHING,0);
    world_story(text,scheme_table[s->kind].plan,s->boss,s->target,XNOTHING,0);text_add(text,s->known>=65?" Half the town's heard some of it.":" Nobody else knows, or nobody else is saying.");
    town_event(&e,"Somebody has a plan",MAGENTA);
    pick=show_event(&e,text,options,4,ans);line[0]='\0';
    if (pick==1) {
        if (rand_range(1,100)<=35+s->known/2+town.standing/5) { bond_add(target,2);bond_add(boss,-3);standing_add(8);world_story(line,scheme_table[s->kind].caught,s->boss,s->target,XNOTHING,0);text_add(line," The sheriff shook your hand twice.");scheme_caught(at);remember_home(line,GOLD); }
        else { s->known=smaller(s->known+10,99);bond_add(boss,-2);standing_add(-3);world_story(line,"The sheriff asked @, and @ said no, and that was the whole investigation. @ knows it was you.",s->boss,0,XNOTHING,0);remember_home(line,ORANGE); }
    } else if (pick==2) { bond_add(target,2);s->step=bigger(s->step-2,0);s->known=smaller(s->known+20,99);world_story(line,"@ went white, and then red, and then bought a lock.",s->target,0,XNOTHING,0);remember_home(line,GREEN); }
    else if (pick==3) {
        if (rand_range(1,100)<=60) { pay=bigger(1,town_dollars(5));g->money+=pay;town_pay(JOBSHOPKEEPERS,-pay);book_add("For not saying anything",pay);bond_add(boss,1);s->step++;remember_home("There was an envelope under the milk. You don't feel as good as you thought.",ORANGE);world.mind.stress=smaller(world.mind.stress+12,100); }
        else { standing_add(-10);s->known=smaller(s->known+25,99);remember_home("Somebody heard you ask. Now you're in the story, and not in the good part.",RED); }
    } else { world.mind.stress=smaller(world.mind.stress+4,100);remember_home("You went on pouring the coffee, and it went on the table.",GRAY); }
    return 1;
}

int wagon_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "","Talk the price down","Trade them a story","Wave" };
    char text[EVENTTEXTLEN],line[300],money[80];
    int from=pick_near(-1),kind=rand_range(0,THINGKINDS-1),quality=rand_range(6,20),cost,pick,n,got=0,pay;
    if (from<0) { return 0; }
    cost=bigger(3,town_dollars(quality*(world.near[from].feel[NEARHOME]>=20?3:world.near[from].feel[NEARHOME]<=-20?7:5)/5));
    text[0]='\0';near_story(text,"A wagon from @ stopped at your gate. It has pans, a parrot and a rack of hats, and under a blanket there's a ",from,-1);
    n=(int)my_strlen(text);text_add(text,thing_nouns[kind]);if (text[n]>='A'&&text[n]<='Z') { text[n]=(char)(text[n]+32); }
    text_add(text,quality>=15?". It's the best one you've ever seen.":quality>=10?". Somebody took their time with it.":". It's all right.");
    text_add(text,world.near[from].feel[NEARHOME]>=20?" They like your town, so there's a price for you.":world.near[from].feel[NEARHOME]<=-20?" They don't like your town, and there's a price for that too.":"");
    copy_string(money,"Buy it $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"A wagon full of things",YELLOW);
    pick=show_event(&e,text,options,4,ans);line[0]='\0';pay=cost;
    if (pick==1) { got=1; }
    else if (pick==2) { got=rand_range(1,100)<=35+world.mind.skill[SKILLTALK]*4;pay=cost*3/5;mind_learn(SKILLTALK,60);if (!got) { near_feel(from,NEARHOME,-5);remember_home("They put the blanket back on it, slowly, looking at you.",ORANGE);return 1; } }
    else if (pick==3) { got=rand_range(1,100)<=8+wish_now(3)*15+wish_now(2)*10+world.mind.trips*2;pay=0;if (!got) { near_feel(from,NEARHOME,8);remember_home("They'd heard it, but they liked how you did the voices. They'll tell people your town's all right.",GREEN);return 1; } }
    if (!got) { remember_home("The parrot waved back.",GRAY);return 1; }
    if (g->money<pay) { remember_home("You turned out your pockets, and the parrot laughed.",GRAY);return 1; }
    if (pay) { pay_town(g,pay,"Something off a wagon"); }
    n=new_thing(kind,0,RECYOU,quality);near_feel(from,NEARHOME,6);
    world_story(line,pay?"You have % now. The parrot said goodbye to it.":"It was a good story. You have % now, and they have the story.",0,0,XTHING,pack_thing(n));remember_home(line,GOLD);
    return 1;
}

int dark_visits(struct game* g,int* ans) {
    int first=rand_range(0,2),n,got=0;
    for (n=0;n<3&&!got;n++) { switch ((first+n)%3) { case 0: { got=ghost_visit(g,ans);break; } case 1: { got=scheme_visit(g,ans);break; } default: { got=wagon_visit(g,ans); } } }
    return got;
}

#endif
