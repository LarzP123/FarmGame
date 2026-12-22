#ifndef NEARVISITS
#define NEARVISITS

/* What the other towns and the buildings in this one do to you */

int bell_gone(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "","Go get it tonight","Ring a cowbell instead" };
    char text[300],money[60];
    int n,k,pick,cost=bigger(3,town_dollars(9)),friends=0,thief=-1,away=world.bell!=NEARHOME;
    if (away) { thief=world.bell; }
    else for (n=1;n<NEARS;n++) { if (near_here(n)&&world.near[n].feel[NEARHOME]<=-15&&(thief<0||world.near[n].feel[NEARHOME]<world.near[thief].feel[NEARHOME])) { thief=n; } }
    if (thief<0) { return 0; }
    for (k=0;k<TOWNSPOTS;k++) { friends+=town.who[k].used&&town.who[k].bond>=3&&resident_age(k,g->year)>=16; }
    text[0]='\0';near_story(text,away?"Your bell still hangs in @. They ring it extra on Sundays, facing this way. The preacher here has been hitting a pan.":"The church bell is gone. It weighs more than a horse, and somebody took it down without a sound. There's mud on the steps, and it's the color of @.",thief,-1);
    copy_string(money,"Pay for a new one $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"The bell is gone",ORANGE);
    if (!away) { near_tell(NEWSBELL,thief,NEARHOME); }
    pick=show_event(&e,text,options,3,ans);text[0]='\0';
    if (pick==1&&g->money<cost) { world.bell=thief;remember_home("You can't pay for a bell. The preacher hits a pan on Sundays now.",GRAY);return 1; }
    if (pick==1) { pay_town(g,cost,"A church bell");world.bell=NEARHOME;standing_add(9);remember_home("The new bell has your name on the inside, where only the bats can read it.",GREEN); }
    else if (pick==2&&rand_range(1,100)<=38+smaller(friends,6)*6) {
        world.bell=NEARHOME;standing_add(14);near_feel(thief,NEARHOME,-20);near_tell(NEWSBELLBACK,thief,NEARHOME);
        near_story(text,"You drove to @ with six men and no lamp and came home with the bell. And a door. Nobody knows why there's a door.",thief,-1);remember_home(text,GOLD);
    } else if (pick==2) { world.bell=thief;labor.bonus-=3;near_feel(thief,NEARHOME,-10);near_story(text,"You got as far as the steeple in @. Then the bell rang. You walked home without the wagon. -3% harvest.",thief,-1);remember_home(text,RED); }
    else { world.bell=thief;standing_add(-2);near_story(text,"On a quiet Sunday you can hear your bell, all the way from @.",thief,-1);remember_home(text,GRAY); }
    return 1;
}

int county_seat(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "","Tell the county why it should be here (-4% harvest)","Stay out of it" };
    char text[300];
    int home=world.seat==NEARHOME,other=home?pick_near(-1):world.seat,pick,odds=30+town.standing/4;
    if (other<0||g->year<1805) { return 0; }
    text[0]='\0';
    near_story(text,home?"@ wants the county seat. That's the courthouse, the judge, the jail and everybody who has to buy lunch near them. They say they'll come and get it.":"The county seat is in @. The judge, the land office and all the lunches. Land would be worth more here if it was here. There's one night watchman and he's deaf.",other,-1);
    options[0]=home?"Sleep in the courthouse with a frying pan":"Go at night and bring the desks home";
    town_event(&e,"The county seat",GOLD);
    pick=show_event(&e,text,options,3,ans);text[0]='\0';
    if (pick==2) { labor.bonus-=4;odds+=gene_sum(&life.self,GENEWITS)*6; }
    if (pick==3) { odds=home?55:4; }
    if (rand_range(1,100)<=odds) {
        if (!home) { near_tell(NEWSSEAT,NEARHOME,other);world.seat=NEARHOME; }
        near_feel(other,NEARHOME,-35);standing_add(pick==3?0:11);
        near_story(text,home?"Nobody got the desks. @ says it never wanted them.":"The county seat is here now. So are 14 desks, a flag and one judge who was asleep in a chair. Land is worth more.",other,-1);remember_home(text,GREEN);
    } else {
        if (home) { near_tell(NEWSSEAT,other,NEARHOME);world.seat=other; } else { near_feel(other,NEARHOME,-15); }
        near_story(text,home?"@ got it. They waved from the wagons. Land here is worth a little less.":"The desks are still in @. The watchman isn't deaf.",other,-1);remember_home(text,ORANGE);
    }
    return 1;
}

int ball_game(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "Swing at everything","Wait for a good one","Bunt and run like a chicken" };
    const char* pitch[4]={ "Their pitcher has one eye and it's looking at you.","Their pitcher spit on the ball, and then the umpire did.","Their pitcher is somebody's grandmother. She's struck out nine.","Their pitcher keeps the ball behind his back and won't say which hand." };
    char text[400];
    int other=pick_near(-1),round,ours=rand_range(8,16),theirs=rand_range(9,18),pick,good=gene_sum(&life.self,GENEMUSCLE)*4;
    if (other<0||g->year<1867||farmer_age(g->year)>50) { return 0; }
    for (round=1;round<=3;round++) {
        text[0]='\0';near_story(text,"You're playing @. The score is ",other,-1);text_add_int(text,ours);text_add(text," to ");text_add_int(text,theirs);
        text_add(text,round==1?" and it's your turn to hit. ":round==2?". You're up again. ":". Last inning. The whole town is standing on the fence. ");text_add(text,pitch[rand_range(0,3)]);
        town_event(&e,"The ball game",GREEN);if (round>1) { outcome_more(); } /* one outcome at the end, not one for every pitch */
        pick=show_event(&e,text,options,3,ans);
        if (pick==1) { ours+=rand_range(1,100)<=30+good?rand_range(3,6):0; }
        else if (pick==2) { ours+=rand_range(1,100)<=58?rand_range(1,3):0; }
        else { ours+=rand_range(1,100)<=48+hidden_sum(&life.self,HIDROAM)*3?rand_range(1,4):0; }
        theirs+=rand_range(0,3);
    }
    text[0]='\0';
    if (ours>theirs) { standing_add(9);life.self.mood=smaller(100,life.self.mood+15);near_story(text,"You beat @! ",other,-1); }
    else if (ours==theirs) { standing_add(2);near_story(text,"It was a tie with @, because the cow ate the ball. ",other,-1); }
    else { standing_add(1);near_story(text,"@ won. ",other,-1); }
    text_add_int(text,ours);text_add(text," to ");text_add_int(text,theirs);text_add(text,". People will tell you about it for the rest of your life.");
    near_feel(other,NEARHOME,ours>theirs?-8:5);remember_home(text,ours>theirs?GOLD:WHITE);
    return 1;
}

int town_dying(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "","Bring the wagons home full of lumber","Say goodbye" };
    char text[300],money[60];
    int n,at=-1,pick,cost=bigger(2,town_dollars(6)),pay;
    for (n=1;n<NEARS;n++) { if (near_here(n)&&world.near[n].people<70&&g->year-world.near[n].since>25) { at=n; } }
    if (at<0) { return 0; }
    text[0]='\0';near_story(text,"There are ",at,-1);text_add_int(text,world.near[at].people);near_story(text," people left in @. The store's closed and somebody's goat is running the post office. They want to know if your town has room.",at,-1);
    copy_string(money,"Help two families move here $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"A town is dying",GRAY);
    pick=show_event(&e,text,options,3,ans);text[0]='\0';
    if (pick==1&&cant_pay(g,cost)) { return 1; }
    if (pick==1&&g->money>=cost) {
        pay_town(g,cost,"Helped families move");standing_add(10);new_couple(g->year,1);new_couple(g->year,0);
        near_story(text,"Two families came with everything they had, and one door. @ is mostly quiet now.",at,-1);remember_home(text,GREEN);
        world.near[at].people=bigger(world.near[at].people-20,1);
    } else if (pick==2) {
        pay=bigger(1,town_dollars(3));g->money+=pay;town_pay(JOBLUMBERJACKS,-pay);book_add("Lumber from an empty town",pay);standing_add(-2);world.near[at].people=world.near[at].people*3/4;
        near_story(text,"Some of the houses in @ weren't as empty as they looked. You put those back.",at,-1);remember_home(text,ORANGE);
    } else { near_story(text,"You shook everybody's hand in @. It didn't take long.",at,-1);remember_home(text,GRAY); }
    return 1;
}

int road_between(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "","Send your crew with shovels (-4% harvest)","The mud is fine" };
    char text[300],money[60];
    int n,at=-1,pick,cost=bigger(4,town_dollars(14));
    for (n=1;n<NEARS;n++) { if (near_here(n)&&!world.near[n].road&&world.near[n].feel[NEARHOME]>=0&&(at<0||world.near[n].people>world.near[at].people)) { at=n; } }
    if (at<0) { return 0; }
    text[0]='\0';near_story(text,"The road to @ is a line of holes that know each other. ",at,-1);text_add(text,town_men[world.near[at].first]);text_add(text," ");text_add(text,surnames[world.near[at].family]);text_add(text," runs the place, and says they'll do their half if you do yours. Land is worth more on a real road.");
    copy_string(money,"Pay for your half $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"A road to the next town",YELLOW);
    pick=show_event(&e,text,options,3,ans);text[0]='\0';
    if (pick==1&&cant_pay(g,cost)) { return 1; }
    if ((pick==1&&g->money>=cost)||pick==2) {
        if (pick==1) { pay_town(g,cost,"Half a road"); } else { labor.bonus-=4; }
        world.near[at].road=1;near_feel(at,NEARHOME,30);near_tell(NEWSROAD,NEARHOME,at);standing_add(7);
        near_story(text,"The halves met in the middle, almost. There's a small jump. Land here is worth 2% more.",at,-1);remember_home(text,GREEN);
    } else { near_feel(at,NEARHOME,-10);near_story(text,"@ did their half anyway. It stops in the grass and points at you.",at,-1);remember_home(text,GRAY); }
    return 1;
}

int fire_night(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "Start a line of buckets (-2% harvest)","Pull down the house next to it","Watch from the hill" };
    char text[300];
    int n,k,pick,count,owner;
    for (k=0,n=rand_range(0,PLOTS-1);k<PLOTS&&(!world.plot[n].used||plot_kind(n)==PLOTASHES);k++) { n=(n+1)%PLOTS; }
    if (k==PLOTS) { return 0; }
    owner=world.plot[n].owner;text[0]='\0';
    if (plot_kind(n)==PLOTHOUSE) { world_story(text,owner?"@'s house is on fire. ":"The empty house is on fire. ",owner,0,XNOTHING,0); }
    else { plot_name(text,n);text_add(text," is on fire. "); }
    text_add(text,weather.rain[home_area()]<85?"It hasn't rained in weeks and everything else is made of wood.":"The wind can't make up its mind.");text_add(text," Everybody's in the street in their underwear, looking at you.");
    town_event(&e,"Fire in town",RED);
    pick=show_event(&e,text,options,3,ans);
    if (pick==1) { labor.bonus-=2;standing_add(8); }
    if (pick==2) { standing_add(rand_range(0,1)?5:-6); }
    if (pick==3) { standing_add(-7); }
    count=plots_burn(n,pick==1?70:pick==2?50:0);if (count>0&&count<5) { deed_add(count==1?DEEDBURNED:DEEDBURNEDFEW,owner,0,-1); }
    if (pick<3&&spot_of(owner)!=NOBODY) { bond_add(spot_of(owner),2); }
    text[0]='\0';text_add_int(text,count);text_add(text,count==1?" building burned. ":" buildings burned. ");
    text_add(text,pick==1?"Your arms don't work, and the pump is a hero.":pick==2?"The house you pulled down turned out to be fine. It was the wrong side. You bought the pie.":"You could see everything from up there. They could see you too.");
    remember_home(text,count==1?GREEN:ORANGE);
    return 1;
}

int shop_broke(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "","Buy them supper and listen","Take the shelves off their hands","Wish them luck" };
    char text[400],money[60];
    int n,k,i,pick,cost;
    struct building *p=NULL;
    for (k=0,n=rand_range(0,PLOTS-1);k<PLOTS;k++) { n=(n+1)%PLOTS;if (world.plot[n].used&&world.plot[n].closed&&plot_table[plot_kind(n)].shop&&spot_of(world.plot[n].ran)!=NOBODY) { p=&world.plot[n];break; } }
    if (p==NULL) { return 0; }
    i=spot_of(p->ran);cost=shop_price(p);
    text[0]='\0';world_story(text,"@ is sitting on the step of ",p->ran,0,XNOTHING,0);add_plot(text,pack_plot(n));text_add(text," under the FOR SALE sign. ");
    if (g->year-p->closed>=2) { text_add(text,"It's been up since ");text_add_int(text,p->closed);text_add(text," and a bird lives in the O. "); }
    text_add(text,"\"I painted that sign myself,\" they say. \"It's the best work I ever did in there.\"");
    copy_string(money,"Buy it and keep them on $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"A shop went broke",YELLOW);
    pick=show_event(&e,text,options,4,ans);
    if (pick==1&&cant_pay(g,cost)) { return 1; }
    if (pick==1) {
        pay_town(g,cost,"A shop");sell_shop(n,i,g->year);p->yours=1;bond_add(i,2);standing_add(4);
        remember_home("The sign's down and the door's open. In a good year it pays you a little, and in a bad year you get a free hat.",GREEN);
    } else if (pick==2) { bond_add(i,2);world.soul[i].stress=bigger(world.soul[i].stress-25,0);remember_home("They talked about shelves until midnight. Then they slept, for the first time since the sign.",GREEN); }
    else if (pick==3) { labor.bonus+=1;bond_add(i,-1);remember_home("Good shelves. The tools fit on them. +1% harvest.",ORANGE); }
    else { remember_home("They waved. The bird waved.",GRAY); }
    return 1;
}
/* what your part of the shops makes */
void shop_pay(struct game* g) {
    int n,pay,sum=0;
    for (n=0;n<PLOTS;n++) { if (world.plot[n].used&&world.plot[n].yours&&!world.plot[n].closed&&world.plot[n].cash>=15) { pay=bigger(1,town_dollars(rand_range(1,2)));world.plot[n].cash-=2;sum+=pay; } }
    if (sum) { g->money+=sum;town_pay(JOBSHOPKEEPERS,-sum);book_add("Your part of a shop",sum); }
}

int near_visits(struct game* g,int* ans) {
    int first=rand_range(0,6),n,got=0;
    for (n=0;n<3&&!got;n++) {
        switch ((first+n)%7) {
            case 0: { got=bell_gone(g,ans);break; }
            case 1: { got=county_seat(g,ans);break; }
            case 2: { got=ball_game(g,ans);break; }
            case 3: { got=town_dying(g,ans);break; }
            case 4: { got=road_between(g,ans);break; }
            case 5: { got=fire_night(g,ans);break; }
            default: { got=shop_broke(g,ans); }
        }
    }
    return got;
}

#endif
