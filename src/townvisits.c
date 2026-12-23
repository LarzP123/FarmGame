#ifndef TOWNVISITS
#define TOWNVISITS

/* The gang, the mine, the animals, whoever doesn't get older and whatever the town's building, when they come to your door */

int gang_visit(struct game* g,int* ans) {
    struct event_info e;
    struct gang *b=&world.gang;
    const char* options[4]={ "","Shoot at the hats","Ask to come along","" };
    char text[EVENTTEXTLEN],line[300],pay[60],name[80];
    int pick,cost,i=spot_of(b->boss),n,sheriff=sheriff_spot(),lost;
    if (!b->used||i==NOBODY) { return 0; }
    cost=bigger(2,keep_between(g->money/8,town_dollars(3),town_dollars(12)));
    text[0]='\0';text_add(text,"Riders in the yard, at supper. They've got sacks on, with holes, and one of the holes is in the wrong place. \"We're ");text_add(text,gang_names[b->name]);
    text_add(text,",\" says the tall one. \"Good evening. It's a toll. It's for the road.\" You know that voice from somewhere. You heard it at church.");
    copy_string(pay,"Pay the toll $");text_add_int(pay,cost);options[0]=pay;copy_string(name,"\"Good evening, ");add_record(name,b->boss);text_add(name,"\"");options[3]=b->known&1?name:"Look at their boots";
    if (b->you) { options[2]="Remind them you're one of them"; }
    town_event(&e,"Sacks with holes in them",RED);pick=show_event(&e,text,options,4,ans);line[0]='\0';
    if (pick==1&&cant_pay(g,cost)) { return 1; }
    if (pick==1) { g->money-=cost;book_add("A toll, for the road",-cost);b->loot+=cost;remember_home("They gave you a receipt. It says ROAD.",ORANGE); }
    else if (pick==2) {
        if (rand_range(1,100)<=38+world.mind.skill[SKILLSHOOT]*4) { mind_learn(SKILLSHOOT,100);standing_add(5);b->heat=smaller(b->heat+30,100);world_story(line,"One of them dropped a hat. It's got a name sewn in it, and the name is @.",b->boss,0,XNOTHING,0);b->known|=1;remember_home(line,GOLD); }
        else { world.mind.hurt=smaller(world.mind.hurt+35,100);labor.bonus-=4;lost=smaller(g->money,cost);g->money-=lost;if (lost) { book_add("Robbed at supper",-lost); } b->loot+=lost;remember_home("You hit the weather vane. They hit you, a little, and took the soup. -4% harvest.",RED); }
    } else if (pick==3) {
        if (b->you) { remember_home("\"Oh,\" said the sack. \"Sorry. It's dark.\" They left you a ham.",GREEN);mind_calm(6); }
        else if (town.standing>=70&&rand_range(0,2)) { remember_home("They laughed for a while. You're the one who brings pie, they said.",ORANGE); }
        else { b->you=g->year;b->known|=1;standing_add(-6);world_story(line,"They gave you a sack. The holes are in the right place on yours. The tall one's @. You get a share every year.",b->boss,0,XNOTHING,0);remember_home(line,ORANGE); }
    } else if (b->known&1) {
        if (rand_range(1,100)<=60) { b->heat=smaller(b->heat+15,100);world_story(line,"Nobody said anything. Then @ said \"Evening\" and they all rode off, and nobody asked for the toll again.",b->boss,0,XNOTHING,0);bond_add(i,-2);remember_home(line,GREEN); }
        else { labor.bonus-=5;remember_home("That was the wrong thing to say with a barn standing right there. It's shorter now. -5% harvest.",RED); }
    } else {
        for (n=0;n<GANGMOST&&(!b->member[n]||b->known&2<<n);n++) { }
        if (n<GANGMOST&&rand_range(0,1)) { b->known|=2<<n;world_story(line,"You know those boots. You sold them to @.",b->member[n],0,XNOTHING,0); } else { b->known|=1;world_story(line,"The tall one's boots have a patch shaped like a duck. So do @'s.",b->boss,0,XNOTHING,0); }
        if (sheriff!=NOBODY&&!in_gang(rec_of(sheriff))) { b->heat=smaller(b->heat+8,100); } lost=smaller(g->money,cost);g->money-=lost;if (lost) { book_add("A toll, for the road",-lost); } b->loot+=lost;text_add(line," You paid the toll.");remember_home(line,GOLD);
    }
    return 1;
}

int mine_visit(struct game* g,int* ans) {
    struct event_info e;
    struct shaft *m=&world.mine;
    const char* fell[4]={ "Dig all night (-4% harvest)","","Send somebody else","Tell the paper about the roof" };
    const char* strikes[4]={ "Bring soup to the hill (-2% harvest)","Go talk to the owner","Take a shovel and go down","Watch" };
    char text[EVENTTEXTLEN],line[300],money[60];
    int pick,cost,n,k,i=spot_of(m->owner);
    if (!m->used||i==NOBODY) { return 0; }
    text[0]='\0';line[0]='\0';cost=bigger(1,town_dollars(6));
    if (m->strike) {
        text_add(text,"Everybody from the mine is sitting on the hill with their hats on. They want ");text_add(text,m->timber<45?"boards. ":"another nickel. ");
        world_story(text,"@ is sitting in the office with the door open, so everybody can see how much it doesn't matter.",m->owner,0,XNOTHING,0);
        town_event(&e,"Sitting on the hill",ORANGE);pick=show_event(&e,text,strikes,4,ans);
        if (pick==1) { labor.bonus-=2;standing_add(6);for (k=0;k<4;k++) { n=pick_miner(g->year);if (n!=NOBODY) { bond_add(n,1); } } bond_add(i,-2);remember_home("They sang for you. It was about soup, and one part was about the owner. -2% harvest.",GREEN); }
        else if (pick==2) { if (rand_range(1,100)<=30+world.mind.skill[SKILLTALK]*4+town.who[i].bond*6) { m->strike=0;m->timber=smaller(m->timber+40,100);m->hurt=0;standing_add(8);mind_learn(SKILLTALK,100);world_story(line,"You told @ what a board costs, and then what a funeral costs. The boards came Friday.",m->owner,0,XNOTHING,0);deed_add(DEEDSTRIKEWON,m->owner,0,m->ore);remember_home(line,GREEN); } else { remember_home("The owner gave you a small piece of the mine, in a box, and showed you the door. It was already open.",ORANGE); } }
        else if (pick==3) { k=bigger(1,town_dollars(7));g->money+=k;town_pay(JOBSHOPKEEPERS,-k);book_add("The mine paid you",k);standing_add(-10);bond_add(i,2);m->strike=0;remember_home("It paid double. Nobody on the hill said a word to you until June.",RED); }
        else { remember_home("It's a good hill. You could see your own house from there, and somebody waving at it.",GRAY); }
        return 1;
    }
    if (m->timber>=60&&m->wet<50) { return 0; }
    text_add(text,"The bell at the mine won't stop. The roof came down in the second row, and somebody's still talking under there. ");
    world_story(text,"@ says it's fine. @ is saying it from pretty far away.",m->owner,0,XNOTHING,0);
    copy_string(money,"Buy boards to hold it up $");text_add_int(money,cost);fell[1]=money;
    town_event(&e,"The bell at the mine",RED);pick=show_event(&e,text,fell,4,ans);
    if (pick==2&&cant_pay(g,cost)) { return 1; }
    n=pick_miner(g->year);
    if (pick==1) { labor.bonus-=4;standing_add(8);if (n!=NOBODY) { bond_add(n,4);soul_memory(n,MEMSAVED,RECYOU,80);world_story(line,"You got to them at sunup. It was @, and @ was telling a joke, and wanted to finish it. -4% harvest.",rec_of(n),0,XNOTHING,0); } else { copy_string(line,"Everybody was out already. They'd been digging toward you. -4% harvest."); } m->timber=smaller(m->timber+10,100);remember_home(line,GREEN); }
    else if (pick==2) { pay_town(g,cost,"Boards for the mine");m->timber=smaller(m->timber+45,100);standing_add(6);bond_add(i,2);remember_home("They held. You could hear them holding.",GREEN); }
    else if (pick==3) { if (n!=NOBODY) { bond_add(n,-3);hurt_person(n,3,45);soul_memory(n,MEMHURT,RECYOU,-40); } standing_add(-5);remember_home("They sent up everybody but the one who wanted to know who'd sent them.",RED); }
    else { standing_add(4);bond_add(i,-4);m->timber=smaller(m->timber+25,100);remember_home("It was on the front page, with a drawing. The owner bought every copy, and then some boards.",GOLD); }
    return 1;
}

int pet_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "Keep one","Keep all of them (-2% harvest)","Leave them on somebody's porch","Put the box in the barn" };
    char text[EVENTTEXTLEN],line[300];
    int pick,n,k,count=rand_range(3,6),dog=rand_range(0,2)==0;
    text[0]='\0';text_add(text,"There's a box by the gate with holes in it, and the holes have noses in them. It's ");text_add_int(text,count);text_add(text,dog?" dogs":" cats");
    text_add(text,". There's a note. It says THEY ARE VERY GOOD, and then, smaller, NO THEY ARE NOT.");
    town_event(&e,"A box with noses",GREEN);pick=show_event(&e,text,options,4,ans);line[0]='\0';
    if (pick==1) { n=new_pet(dog,RECYOU,g->year);mind_calm(10);if (n>=0) { world_story(line,"Its name's %. You didn't pick it, it just was.",0,0,XPET,pack_pet(n)); } else { copy_string(line,"It walked off to join the others. There are a lot of others."); } remember_home(line,GREEN); }
    else if (pick==2) { labor.bonus-=2;for (k=0;k<count;k++) { new_pet(dog,RECYOU,g->year); } mind_calm(16);mind_need(NEEDCOMPANY,40);remember_home(dog?"You don't own the bed now. -2% harvest.":"They own the barn, the porch and the chair. -2% harvest.",GREEN); }
    else if (pick==3) { n=pick_resident(g->year,0,NOBODY);if (n!=NOBODY) { for (k=0;k<count;k++) { new_pet(dog,rec_of(n),g->year); } bond_add(n,rand_range(0,1)?1:-2);world_story(line,"@ knew it was you right away. You signed the box.",rec_of(n),0,XNOTHING,0); } else { copy_string(line,"There wasn't a porch."); } remember_home(line,ORANGE); }
    else { for (k=0;k<2;k++) { new_pet(dog,0,g->year); } world.wild.now[WILDMICE]=bigger(world.wild.now[WILDMICE]-(dog?10:40),20);remember_home(dog?"They dug under the barn. The barn's thinking about it.":"By fall there wasn't a mouse in the barn, or a string.",WHITE); }
    return 1;
}

int pale_visit(struct game* g,int* ans) {
    struct event_info e;
    struct stranger *s=&world.night;
    const char* options[4]={ "Hang garlic on everything","Stay up and watch","Open the window and say come in","It's mosquitoes" };
    char text[EVENTTEXTLEN],line[400];
    int pick,i=spot_of(s->rec),k,n;
    if (!s->rec||i==NOBODY||s->fed<2) { return 0; }
    text_add_int((text[0]='\0',text),s->fed);text_add(text," people have woken up pale now, with two little holes and a very good dream. This morning it's you. The window was shut. There's a card on the sill that says THANK YOU, in handwriting nobody's used for a hundred years.");
    town_event(&e,"Two little holes",MAGENTA);pick=show_event(&e,text,options,4,ans);line[0]='\0';
    if (pick==1) { mind_calm(4);bond_add(i,-1);standing_add(-1);remember_home("Nobody comes to the window now. Nobody comes to the door either.",WHITE); }
    else if (pick==2) {
        if (rand_range(1,100)<=45+world.mind.skill[SKILLSHOOT]*3) {
            /* you only get part of it, and the part's always true */
            n=rand_range(0,3);
            if (n==0) { text_add(line,"You saw a back going over the wall, and it was ");text_add(line,town.who[i].person.female?"a lady's. She was wearing her good shoes.":"a man's. He tipped his hat at the moon."); }
            else if (n==1) { text_add(line,"It dropped a ring. There's a letter in it, and the letter is ");k=(int)my_strlen(line);line[k]=surnames[world.rec[s->rec].family][0];line[k+1]='\0';text_add(line,"."); }
            else if (n==2) { text_add(line,"It went home. You lost it by ");text_add(line,home_plot(i)<0?"the hotel":home_plot(i)/PLOTSWIDE<2?"the top of town":"the bottom of town");text_add(line,"."); }
            else { text_add(line,"You heard it humming. Your grandmother hummed that. It's been here since ");text_add_int(line,s->since/10*10);text_add(line," or so."); }
            remember_home(line,GOLD);
        } else { world.mind.stress=smaller(world.mind.stress+6,100);remember_home("You fell asleep at four. There was a blanket on you when you woke up, and it wasn't your blanket.",ORANGE); }
    } else if (pick==3) { bond_add(i,3);world.mind.hurt=smaller(world.mind.hurt+10,100);mind_need(NEEDCOMPANY,50);labor.bonus-=2;for (k=0,n=0;n<IDEAS;n++) { if (knows(i,n)&&!knows(TOWNYOU,n)&&!k) { world.your_ideas|=1<<n;k=1; } } mind_learn(rand_range(0,SKILLS-1),100);remember_home("They sat on the edge of the chair and told you about Vienna. You learned a lot and got a little cold. -2% harvest.",MAGENTA); }
    else { remember_home("The mosquitoes left you a card.",GRAY); }
    return 1;
}

int site_visit(struct game* g,int* ans) {
    struct event_info e;
    int n=site_going(),pick,cost,i,k;
    const char* options[4]={ "","Go up there and help (-4% harvest)","Tell them it's crooked","Ask what it's for" };
    char text[EVENTTEXTLEN],line[300],money[60];
    struct worksite *s;
    if (n<0) { return 0; }
    s=&world.site[n];i=spot_of(s->boss);if (i==NOBODY) { return 0; }
    cost=bigger(1,town_dollars(site_table[s->used-1].cost/7));text[0]='\0';
    world_story(text,"@ has been building % since ",s->boss,0,XSITE,s->used-1);text_add_int(text,s->start);text_add(text,". It's ");text_add_int(text,s->share);text_add(text,"% done, and the ");text_add(text,s->money<5?"money's all done. ":"other part is just sky. ");
    if (s->used==SITESTATUE+1&&s->who) { world_story(text,"It's going to be @, and there's a fight about the nose. ",s->who,0,XNOTHING,0); }
    text_add(text,"They've got a jar with them and they're shaking it.");
    copy_string(money,"Put in $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"Somebody's building something",CYAN);pick=show_event(&e,text,options,4,ans);line[0]='\0';
    if (pick==1&&cant_pay(g,cost)) { return 1; }
    if (pick==1) { g->money-=cost;book_add("For the town's building",-cost);s->money+=site_table[s->used-1].cost/6;s->stuck=0;bond_add(i,2);standing_add(6);remember_home("They're putting your name on a brick. It's an inside brick.",GREEN); }
    else if (pick==2) { labor.bonus-=4;s->share=smaller(s->share+8+world.mind.skill[SKILLWOOD],99);mind_learn(SKILLWOOD,100);mind_need(NEEDWORK,45);bond_add(i,3);standing_add(4);if (rand_range(1,100)<=12) { world.mind.hurt=smaller(world.mind.hurt+25,100);remember_home("You fell off of it, onto the jar. -4% harvest.",ORANGE); } else { remember_home("You can see your place from up there. Somebody left the gate open. -4% harvest.",GREEN); } }
    else if (pick==3) { bond_add(i,-3);k=rand_range(0,1);s->share=bigger(s->share-(k?10:0),1);if (k) { world.plot[s->plot].shape=100; } remember_home(k?"It was. They took down the top part and didn't look at you.":"It wasn't. You were standing on a hill.",k?WHITE:ORANGE); }
    else { text_add(line,"\"");text_add(line,site_table[s->used-1].does);text_add(line,"\" That's what they said, anyway, and they'd clearly practiced it.");remember_home(line,CYAN); }
    return 1;
}

int order_visit(struct game* g,int* ans) {
    struct event_info e;
    struct decree *d=&world.decree;
    const char* yours[4]={ "","","","No signs" };
    const char* options[4]={ "","Say you'll do it, and do it (-2% harvest)","Do it so much that it's a problem","Paint over the sign" };
    char text[EVENTTEXTLEN],line[300],fine[60],name[3][90];
    int pick,k,kind[3],cost=bigger(1,town_dollars(3)),mayor=town.mayor;
    text[0]='\0';line[0]='\0';
    if (!d->used) {
        if (mayor!=TOWNYOU) { return 0; }
        for (k=0;k<3;k++) { kind[k]=(rand_range(0,ORDERS/3-1)*3+k)%ORDERS;name[k][0]='\0';text_add(name[k],"From now on, ");add_order(name[k],kind[k]);yours[k]=name[k]; }
        copy_string(text,"You're the mayor, and there's a board, a brush and a wall. You've had some ideas in the bath. Nobody can stop you from putting up a sign, and the clerk has already tried.");
        town_event(&e,"Something for the wall",CYAN);pick=show_event(&e,text,yours,4,ans);
        if (pick<4) { order_given(kind[pick-1],RECYOU,g->year);standing_add(order_table[kind[pick-1]].stress>0?-4:6);mind_need(NEEDWORK,30);remember_home(order_table[kind[pick-1]].stress>0?"They're doing it. They're looking at you while they do it.":"They like it. Somebody added a heart.",order_table[kind[pick-1]].stress>0?ORANGE:GREEN); }
        else { mind_calm(3);remember_home("You painted the wall instead. It's a good wall.",WHITE); }
        return 1;
    }
    if (mayor<0) { return 0; }
    text_add(text,"There's a man at your gate with a badge he made. The sign says ");add_order(text,d->used-1);text_add(text,". \"");text_add(text,order_table[d->used-1].why);
    text_add(text,"\" He's got you down in the book for forgetting. ");world_story(text,"It's @'s sign, so it's @'s book, too.",rec_of(mayor),0,XNOTHING,0);
    copy_string(fine,"Pay the fine $");text_add_int(fine,cost);options[0]=fine;
    town_event(&e,"A man with a homemade badge",ORANGE);pick=show_event(&e,text,options,4,ans);
    if (pick==1&&cant_pay(g,cost)) { return 1; }
    if (pick==1) { g->money-=cost;book_add("Not listening to a sign",-cost);town.who[mayor].money+=cost;remember_home("He gave you change in buttons, and a small salute.",WHITE); }
    else if (pick==2) { labor.bonus-=2;bond_add(mayor,1);remember_home("It isn't that bad. You've started telling other people. -2% harvest.",WHITE); }
    else if (pick==3) {
        if (rand_range(1,100)<=50+town.standing/4) { d->until=g->year;standing_add(8);mind_calm(8);bond_add(mayor,-2);world_story(line,"So did everybody else. It went on for nine days, in front of @'s window. The sign comes down this year.",rec_of(mayor),0,XNOTHING,0);remember_home(line,GOLD); }
        else { bond_add(mayor,2);world_story(line,"@ loved it. It's going to be two signs.",rec_of(mayor),0,XNOTHING,0);d->until+=3;remember_home(line,ORANGE); }
    } else if (rand_range(1,100)<=55) { d->until=g->year;standing_add(5);remember_home("It says NEVER MIND now. Nobody's asked who did it, and four people said thank you.",GREEN); }
    else { world.mind.stress=smaller(world.mind.stress+8,100);standing_add(-3);labor.bonus-=3;bond_add(mayor,-2);remember_home("You spent two nights in the jail, and it's a blue door now, and so are you. -3% harvest.",RED); }
    return 1;
}

int town_deep_visits(struct game* g,int* ans) {
    if (world.mine.used&&(world.mine.strike||world.mine.timber<35)&&rand_range(0,1)&&mine_visit(g,ans)) { return 1; }
    switch (rand_range(0,town.mayor==TOWNYOU?13:11)) {
        case 0: case 1: { return gang_visit(g,ans); }
        case 2: case 3: { return mine_visit(g,ans); }
        case 4: { return pet_visit(g,ans); }
        case 5: case 6: { return pale_visit(g,ans); }
        case 10: case 11: case 12: case 13: { return order_visit(g,ans); }
    }
    return site_visit(g,ans);
}

#endif
