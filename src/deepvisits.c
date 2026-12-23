#ifndef DEEPVISITS
#define DEEPVISITS

/* Ideas, empty pantries, debts and hard winters, when they get as far as your porch */

void deep_home_year(struct game* g) {
    int n,i,kind;
    char t[300];
    if (world.purse) { g->money+=world.purse;town_pay(JOBSHOPKEEPERS,-world.purse);book_add("The town paid you",world.purse);world.purse=0; }
    for (n=0;n<3;n++) {
        kind=rand_range(0,IDEAS-1);i=pick_resident(g->year,0,NOBODY);
        if (i==NOBODY||knows(TOWNYOU,kind)||!knows(i,kind)||town.who[i].bond<2) { continue; }
        world.your_ideas|=1<<kind;t[0]='\0';world_story(t,"@ talked to you over the fence about %. You do it too now.",rec_of(i),0,XIDEA,kind);remember_home(t,CYAN);break;
    }
    n=common_word(g->year);
    if (n>=0&&rand_range(1,100)<=14) {
        const char* where[4]={ "Two kids by the pump said it, ","The preacher said it right in the middle of church, ","You said it yourself this morning, ","It was in the paper, " };
        t[0]='\0';text_add(t,where[rand_range(0,3)]);text_add(t,"and nobody even looked up: \"to ");add_coined(t,n);text_add(t,".\" It means ");text_add(t,saying_of(world.word[n].kind));text_add(t,".");remember_home(t,CYAN);
    }
    for (n=0;n<IDEAS;n++) { if (!world.idea[n].works&&world.idea[n].tested) { world.your_ideas&=~(1<<n); } }
    for (n=0,kind=0;n<BOOKS;n++) { if (world.book[n].used&&world.book[n].writer==RECYOU) { kind+=world.book[n].copies; } }
    if (kind) { kind=bigger(1,town_dollars(kind)/12);g->money+=kind;town_pay(JOBSHOPKEEPERS,-kind);book_add("Your book",kind); }
}

int hungry_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "Fill the pot (-2% harvest)","","Give them work","Say you're short too" };
    char text[EVENTTEXTLEN],line[300],money[60];
    int n,i=NOBODY,pick,cost=bigger(1,town_dollars(4));
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&pantry_of(n)==n&&world.soul[n].pantry<=1&&!world.soul[n].jail&&(i==NOBODY||rand_range(0,1))) { i=n; } }
    if (i==NOBODY) { return 0; }
    text[0]='\0';world_story(text,"@ came to ask how you are, and then asked again. ",rec_of(i),0,XNOTHING,0);
    text_add(text,mouths(i)>2?"The kids are looking past you at the stove. ":"");text_add(text,"There isn't anything in that house but the plates. It's February.");
    copy_string(money,"Lend them $");text_add_int(money,cost);options[1]=money;
    town_event(&e,"The empty pantry",ORANGE);pick=show_event(&e,text,options,4,ans);line[0]='\0';
    if (pick==2&&cant_pay(g,cost)) { return 1; }
    if (pick==1) { labor.bonus-=2;world.soul[i].pantry=8;bond_add(i,2);standing_add(4);mind_need(NEEDFAMILY,20);world_story(line,"@ brought the pot back in April, washed, with a pie in it.",rec_of(i),0,XNOTHING,0);remember_home(line,GREEN); }
    else if (pick==2) { g->money-=cost;town_pay(JOBSHOPKEEPERS,cost);book_add("Lent for food",-cost);new_debt(rec_of(i),RECYOU,cost+bigger(1,cost/5),OWEFOOD);world.soul[i].pantry=7;bond_add(i,1);remember_home("They wrote it down themselves, twice, and asked you to hold the paper.",WHITE); }
    else if (pick==3) { world.soul[i].pantry=5;town.who[i].money+=2;if (rand_range(1,100)<=30+world.soul[i].skill[SKILLFARM]*4) { labor.bonus+=2;bond_add(i,1);world_story(line,"@ worked like the barn was on fire. +2% harvest.",rec_of(i),0,XNOTHING,0);remember_home(line,GREEN); } else { world_story(line,"@ tried. The gate opens the other way now.",rec_of(i),0,XNOTHING,0);remember_home(line,WHITE); } }
    else { bond_add(i,-2);standing_add(-4);world.mind.stress=smaller(world.mind.stress+6,100);world_story(line,"@ said of course, and thanked you, and you ate supper with the lamp off.",rec_of(i),0,XNOTHING,0);remember_home(line,GRAY); }
    return 1;
}

int idea_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "Do it their way","Try it on one row first","Show the whole town","Say it's nonsense" };
    char text[EVENTTEXTLEN],line[400];
    int n,i=NOBODY,kind=0,pick,k,told=0;
    for (n=0;n<30&&i==NOBODY;n++) { i=pick_resident(g->year,0,NOBODY);kind=rand_range(0,IDEAS-1);if (i!=NOBODY&&(!knows(i,kind)||knows(TOWNYOU,kind)||world.idea[kind].tested)) { i=NOBODY; } }
    if (i==NOBODY) { return 0; }
    text[0]='\0';world_story(text,"@ has been doing something and wants you to do it too: %. \"",rec_of(i),0,XIDEA,kind);text_add(text,idea_table[kind].about);text_add(text,"\" ");
    text_add_int(text,idea_share(kind));text_add(text,"% of the town already does. That doesn't tell you anything. The town also threw a pie at the moon.");
    town_event(&e,"Somebody's got an idea",CYAN);pick=show_event(&e,text,options,4,ans);line[0]='\0';
    if (pick==1) { world.your_ideas|=1<<kind;bond_add(i,1);world_story(line,"You do it now. @ comes by to watch.",rec_of(i),0,XNOTHING,0);remember_home(line,CYAN); }
    else if (pick==2) {
        world.idea[kind].tested=g->year;mind_learn(idea_table[kind].skill,100);labor.bonus-=1;
        if (world.idea[kind].works) { world.your_ideas|=1<<kind;bond_add(i,1);text_add(line,"It works! ");text_add(line,idea_table[kind].truth); } else { text_add(line,"It doesn't do a thing, and you wrote down that it doesn't. ");text_add(line,idea_table[kind].truth); }
        text_add(line," -1% harvest.");remember_home(line,world.idea[kind].works?GREEN:ORANGE);
    } else if (pick==3) {
        world.your_ideas|=1<<kind;for (k=0;k<TOWNSPOTS;k++) { if (town.who[k].used&&!knows(k,kind)&&listens(k,i,kind)) { world.soul[k].ideas|=1<<kind;told++; } }
        bond_add(i,2);standing_add(world.idea[kind].works?5:-3);text_add_int(line,told);text_add(line," people went home and tried it. ");text_add(line,world.idea[kind].works?"Nobody's thanked you yet, which is how you can tell it worked.":"It's quiet out there. You don't love how quiet.");remember_home(line,world.idea[kind].works?GREEN:ORANGE);
    } else { bond_add(i,-1);world_story(line,world.idea[kind].works?"@ shrugged. Some people have to walk into it twice.":"@ went off to tell somebody who listens. You were right, and nobody will ever know.",rec_of(i),0,XNOTHING,0);remember_home(line,GRAY); }
    return 1;
}

int debt_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "","","Tell # to wait a year","It's not your money" };
    char text[EVENTTEXTLEN],line[300],pay[60],buy[60],wait[60];
    int n,at=-1,i,to,pick,half;
    struct debt *d;
    for (n=0;n<DEBTS;n++) { if (world.debt[n].used&&world.debt[n].missed&&world.debt[n].who>RECYOU&&world.debt[n].to>RECYOU&&(at<0||world.debt[n].missed>world.debt[at].missed)) { at=n; } }
    if (at<0) { return 0; }
    d=&world.debt[at];i=spot_of(d->who);to=spot_of(d->to);if (i==NOBODY||to==NOBODY) { return 0; }
    half=bigger(1,d->amount*3/5);text[0]='\0';world_story(text,"@ is at your table with a hat full of buttons. It's $% owed to #, for ",d->who,d->to,XNUMBER,d->amount);text_add(text,owe_whys[d->why]);
    text_add(text,". They've missed ");text_add_int(text,d->missed);text_add(text,d->missed==1?" payment. ":" payments. ");
    text_add(text,house_owned(d->who)>=0&&d->amount>=10?"One more and it's the house.":"One more and it's the sheriff.");
    copy_string(pay,"Pay it for them $");text_add_int(pay,d->amount);copy_string(buy,"Buy the paper, cheap $");text_add_int(buy,half);wait[0]='\0';world_story(wait,"Ask # to wait",0,d->to,XNOTHING,0);
    options[0]=pay;options[1]=buy;options[2]=wait;
    town_event(&e,"A hat full of buttons",ORANGE);pick=show_event(&e,text,options,4,ans);line[0]='\0';
    if ((pick==1&&cant_pay(g,d->amount))||(pick==2&&cant_pay(g,half))) { return 1; }
    if (pick==1) { g->money-=d->amount;book_add("Somebody else's debt",-d->amount);town.who[to].money+=d->amount;bond_add(i,4);bond_add(to,1);standing_add(9);mem_set(d,0,sizeof(*d));world_story(line,"@ tried to say something and it came out as a hat. You have it now. It's a good hat.",rec_of(i),0,XNOTHING,0);remember_home(line,GREEN); }
    else if (pick==2) { g->money-=half;book_add("Bought a debt",-half);town.who[to].money+=half;d->to=RECYOU;d->missed=0;d->due=g->year+4;bond_add(to,1);world_story(line,"# was happy to see it go. @ owes you now, all of it, and waves from farther away.",rec_of(i),rec_of(to),XNOTHING,0);remember_home(line,GOLD); }
    else if (pick==3) {
        if (rand_range(1,100)<=30+world.mind.skill[SKILLTALK]*3+town.who[to].bond*8) { d->missed=0;d->due=g->year+3;bond_add(i,2);mind_learn(SKILLTALK,80);world_story(line,"# looked at the ceiling, and then said fine, and then said it louder.",0,rec_of(to),XNOTHING,0);remember_home(line,GREEN); }
        else { bond_add(to,-1);world_story(line,"# asked if you'd like to owe it instead.",0,rec_of(to),XNOTHING,0);remember_home(line,ORANGE); }
    } else { bond_add(i,-1);d->missed++;remember_home("They picked up the buttons one at a time. It took a while.",GRAY); }
    return 1;
}

int winter_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "Everybody sleeps in your barn","","Burn the fence","Dig a tunnel to the store" };
    char text[EVENTTEXTLEN],money[60],line[300];
    int pick,cost,n,k,pay;
    if (world.yard.winter<70) { return 0; }
    cost=bigger(1,stuff_dollars(STUFFFIREWOOD,20)+town_dollars(2));
    copy_string(text,"It snowed until the windows went dark, and then it kept going. The cow is in the kitchen. ");
    if (world.yard.cold) { text_add_int(text,world.yard.cold);text_add(text," people in town ran out of wood, and you can see which chimneys. "); }
    text_add(text,"Somebody's knocking, from above.");
    copy_string(money,"Buy a wagon of wood for the street $");text_add_int(money,cost);options[1]=money;
    town_event(&e,"The snow's over the door",CYAN);pick=show_event(&e,text,options,4,ans);line[0]='\0';
    if (pick==2&&cant_pay(g,cost)) { return 1; }
    if (pick==1) { for (n=0,k=0;n<TOWNSPOTS&&k<9;n++) { if (town.who[n].used&&rand_range(1,4)==1) { bond_add(n,1);k++;world.soul[n].stress=bigger(world.soul[n].stress-10,0); } } labor.bonus-=2;standing_add(7);mind_need(NEEDCOMPANY,50);text_add_int(line,k);text_add(line," people, a goat and one fiddle, for eleven days. Nobody talks about day nine. -2% harvest.");remember_home(line,GREEN); }
    else if (pick==2) { pay_town(g,cost,"Wood for everybody");world.yard.have[STUFFFIREWOOD]+=20;standing_add(9);for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used) { world.soul[n].stress=bigger(world.soul[n].stress-8,0); } } remember_home("By supper every chimney on the street was going. You counted twice.",GREEN); }
    else if (pick==3) { labor.bonus-=3;life.self.mood=smaller(life.self.mood+4,100);remember_home("It was a good fence, and it was a better fire. The cows have since been to three other counties. -3% harvest.",ORANGE); }
    else if (rand_range(1,100)<=50+world.mind.skill[SKILLWOOD]*3) { pay=bigger(1,town_dollars(5));g->money+=pay;town_pay(JOBSHOPKEEPERS,-pay);book_add("The snow tunnel",pay);standing_add(4);remember_home("It came up behind the counter. People paid to walk through it until March.",GOLD); }
    else { world.mind.hurt=smaller(world.mind.hurt+20,100);remember_home("It came up in the church, in the middle of a hymn, on a cold day for your ears.",ORANGE); }
    return 1;
}

int book_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "","Write your own (-4% harvest)","Ask to be left out of it","Read it standing up and give it back" };
    char text[EVENTTEXTLEN],money[60];
    int n,at=-1,pick,cost=bigger(1,town_dollars(1));
    struct book *b;
    for (n=0;n<BOOKS;n++) { if (world.book[n].used&&world.book[n].writer!=RECYOU&&(at<0||rand_range(0,1))) { at=n; } }
    if (at<0) { return 0; }
    b=&world.book[at];text[0]='\0';world_story(text,"There's a wagon full of books in front of the store. The one on top is \"%\" by @. ",b->writer,0,XBOOK,at);
    if (b->idea) { text_add(text,"It's about how to do it, with drawings. Everybody in the drawings looks worried."); } else { text_add(text,"It opens like this: \"");world_story(text,deed_words(b->deed_kind,b->x),b->a,b->b,deed_table[b->deed_kind].what,b->x);text_add(text,"\" Then it goes on for 400 pages."); }
    copy_string(money,"Buy it $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"A wagon full of books",CYAN);pick=show_event(&e,text,options,4,ans);
    if (pick==1&&cant_pay(g,cost)) { return 1; }
    if (pick==1) { pay_town(g,cost,"A book");b->copies=smaller(b->copies+2,99);mind_learn(b->idea?idea_table[b->idea-1].skill:SKILLTALK,100);if (b->idea) { world.your_ideas|=1<<(b->idea-1);remember_home("You read it by the stove and tried it in the morning.",CYAN); } else { mind_calm(10);remember_home("You were there for that. It wasn't like that at all. You read it twice.",GREEN); } }
    else if (pick==2) { labor.bonus-=4;n=world.your_ideas;for (at=-1,cost=0;cost<IDEAS;cost++) { if ((n>>cost&1)&&!in_a_book(cost)&&rand_range(0,1)) { at=cost; } } write_book(TOWNYOU,at);mind_learn(SKILLTALK,100);mind_need(NEEDWORK,50);standing_add(3);remember_home("It took all winter and most of the candles. Somebody bought one, and it wasn't your mother. -4% harvest.",GOLD); }
    else if (pick==3) { remember_home("You weren't in it until you said that.",ORANGE); }
    else { mind_learn(SKILLTALK,40);if (b->idea&&rand_range(0,1)) { world.your_ideas|=1<<(b->idea-1); } remember_home("The book man read it out loud at you, to be mean, and it was very good.",WHITE); }
    return 1;
}

int deep_visits(struct game* g,int* ans) {
    if (world.yard.winter>=70&&rand_range(1,100)<=35&&winter_visit(g,ans)) { return 1; }
    switch (rand_range(0,7)) {
        case 0: case 1: { return hungry_visit(g,ans); }
        case 2: case 3: { return idea_visit(g,ans); }
        case 4: case 5: { return debt_visit(g,ans); }
        case 6: { return book_visit(g,ans); }
    }
    return winter_visit(g,ans);
}

#endif
