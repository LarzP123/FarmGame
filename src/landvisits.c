#ifndef LANDVISITS
#define LANDVISITS

/* Bridges, floods, swamps and wells, when they turn up at your door */

/* each of these only ever comes up once every so often */
#define ASKEDPIPES 1
#define ASKEDSWAMP 2

int bridge_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "","Haul stone all week (-3% harvest)","Run a raft across, for a fee","Walk around" };
    char text[EVENTTEXTLEN],line[300],money[60],name[40];
    int at=bridge_down(),pick,cost=bigger(2,town_dollars(9)),pay;
    if (at<0) { return 0; }
    text[0]='\0';text_add(text,"The ");text_add(text,bridge_name(name,at));text_add(text," is in ");text_add(text,river_name());text_add(text,". It went in ");text_add_int(text,world.land.bridge[at].down);
    text_add(text,". The store's on one side and half the town is on the other, and people are throwing bread across. Shipping costs more until somebody builds a new one.");
    copy_string(money,"Pay for the new one $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"The bridge is out",ORANGE);
    pick=show_event(&e,text,options,4,ans);line[0]='\0';
    if (pick==1&&cant_pay(g,cost)) { return 1; }
    if (pick==1||pick==2) {
        if (pick==1) { pay_town(g,cost,"A bridge"); } else { labor.bonus-=3; }
        if (pick==2&&rand_range(1,100)>70+world.mind.skill[SKILLWOOD]*2) { standing_add(5);remember_home("It reached most of the way across. Everybody said thanks, from the near side.",ORANGE);return 1; }
        build_bridge(at,g->year,TOWNYOU);standing_add(pick==1?12:10);
        text_add(line,"There's a new ");text_add(line,span_table[world.land.bridge[at].kind].name);line[14]=(char)(line[14]>='A'&&line[14]<='Z'?line[14]+32:line[14]);text_add(line,". Your name is on it, on the side only the fish can read.");remember_home(line,GREEN);
    } else if (pick==3) {
        if (rand_range(1,100)<=75) { pay=bigger(2,town_dollars(6));g->money+=pay;town_pay(JOBSHOPKEEPERS,-pay);book_add("A raft",pay);standing_add(-2);remember_home("They paid by the foot. People have started asking who really wants a new bridge.",GOLD); }
        else { standing_add(-5);labor.bonus-=1;remember_home("The raft went to the next town with nine people and a piano on it. They like it there. -1% harvest.",RED); }
    } else { remember_home("It's eleven miles around. You know every cow now.",GRAY); }
    return 1;
}

int flood_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "","Fill sandbags with everybody (-3% harvest)","Take in the wet ones","Sell towels" };
    char text[EVENTTEXTLEN],money[60];
    int pick,cost=bigger(2,town_dollars(12)),pay,n;
    if (!world.land.river||!world.land.flood||g->year-world.land.flood>1||world.land.levee) { return 0; }
    text[0]='\0';text_add(text,river_name());if (text[0]=='t') { text[0]='T'; }
    text_add(text," came up the street, looked in every window and went home, and it took the pickles with it. Everybody by the water is hanging their floors out to dry. There's talk of a wall.");
    copy_string(money,"Pay for a wall $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"The river came in",CYAN);
    pick=show_event(&e,text,options,4,ans);
    if (pick==1&&cant_pay(g,cost)) { return 1; }
    if (pick==1) { pay_town(g,cost,"A wall by the river");world.land.levee=g->year;deed_add(DEEDLEVEE,RECYOU,0,-1);standing_add(12);remember_home("There's a wall now. The river's been reading it.",GREEN); }
    else if (pick==2) {
        labor.bonus-=3;standing_add(8);
        if (rand_range(1,100)<=45+town.standing/3) { world.land.levee=g->year;deed_add(DEEDLEVEE,RECYOU,0,-1);remember_home("By Friday the pile was so high somebody planted grass on it. It's a wall now.",GREEN); }
        else { remember_home("It held until the goats found out there was corn in the sacks.",ORANGE); }
    } else if (pick==3) {
        for (n=0;n<TOWNSPOTS;n++) { int at=town.who[n].used?home_plot(n):-1;if (at>=0&&river_side(at)) { bond_add(n,1); } }
        standing_add(5);life.self.mood=smaller(life.self.mood+4,100);remember_home("Eleven people and a wet dog in the kitchen for a month. You miss them now, except one.",GREEN);
    } else { pay=bigger(2,town_dollars(7));g->money+=pay;town_pay(JOBSHOPKEEPERS,-pay);book_add("Towels",pay);standing_add(-7);remember_home("You sold every towel. They'll remember the price longer than the water.",ORANGE); }
    return 1;
}

int swamp_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "","Put frogs on the menu","Tell them a monster lives in it","Leave it alone" };
    char text[EVENTTEXTLEN],money[60];
    int pick,cost=bigger(3,town_dollars(14)),pay;
    if (world.land.high!=HIGHSWAMP||(world.land.asked&ASKEDSWAMP)) { return 0; }
    world.land.asked|=ASKEDSWAMP;
    text[0]='\0';text_add(text,"Half the town has chills, and everybody's mad at ");text_add(text,high_name());text_add(text,". It hums all night, and it's got somebody's cow. You could dig a ditch from it to anywhere else and it'd be four good lots.");
    copy_string(money,"Pay for a ditch $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"The swamp",GREEN);
    pick=show_event(&e,text,options,4,ans);
    if (pick==1&&cant_pay(g,cost)) { return 1; }
    if (pick==1) { pay_town(g,cost,"A ditch");world.land.high=0;deed_add(DEEDDRAINED,RECYOU,0,-1);standing_add(12);remember_home("It went down the ditch with a noise like a bishop. There's room for houses, and people are sick less.",GREEN); }
    else if (pick==2) { pay=bigger(1,town_dollars(5));g->money+=pay;town_pay(JOBSHOPKEEPERS,-pay);book_add("Frogs",pay);remember_home("They sell well if you don't say what they are.",GOLD); }
    else if (pick==3) { standing_add(rand_range(0,1)?6:-4);mind_learn(SKILLTALK,80);remember_home("Now people come from other towns to look at it. Somebody saw it, and it was you, in a sheet.",CYAN); }
    else { remember_home("It hummed at you.",GRAY); }
    return 1;
}

int pipes_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "Lead. It bends so nicely, and it's cheap","","Hollow logs, like grandpa had","No pipes. I like my bucket" };
    char text[EVENTTEXTLEN],iron[60],line[300];
    int pick,cost=bigger(2,town_dollars(8)),get;
    if (g->year<1872||world.land.pipes||(world.land.asked&ASKEDPIPES)) { return 0; }
    world.land.asked|=ASKEDPIPES;
    copy_string(text,"A man with a wrench wants to put a water tower on the hill and a faucet in every kitchen. The whole town's in the church, arguing about what the pipes should be made of. ");
    text_add(text,world.land.told?"Somebody remembers what was in the pan when they boiled the well.":world.land.water[WATERLIME]>=60?"He says with water this hard a pipe grows its own rock inside.":"He says water this soft will clean out anything it touches.");
    copy_string(iron,"Iron, and I'll help pay $");text_add_int(iron,cost);options[1]=iron;
    town_event(&e,"A faucet in every kitchen",CYAN);
    pick=show_event(&e,text,options,4,ans);line[0]='\0';
    if (pick==2&&cant_pay(g,cost)) { return 1; }
    if (pick==2) { pay_town(g,cost,"Iron pipes"); }
    get=pick==2||rand_range(1,100)<=35+town.standing/2?pick:world.land.told?2:rand_range(1,4);
    if (get==4) { remember_home("The town decided to keep using buckets. The man with the wrench cried.",ORANGE);return 1; }
    if (world.land.told&&get==1) { get=2; }
    pipes_laid(get==1?PIPESLEAD:get==2?PIPESIRON:PIPESLOGS,g->year);standing_add(4);
    text_add(line,"They went with ");text_add(line,get==1?"lead":get==2?"iron":"logs");text_add(line,get==1?". It's shiny, and the water's a little sweet.":get==2?". The water comes out orange on Mondays.":". There's a squirrel in the kitchen now, in the sink.");
    remember_home(line,GREEN);
    return 1;
}

/* somebody on the farm has it, and nobody knows what it is */
int lead_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "","Get the preacher","Drink more water","Drink cider for a month" };
    char text[EVENTTEXTLEN],money[60],name[80];
    int pick,cost=bigger(1,town_dollars(3)),n,worst=life.self.lead,level=home_water(WATERLEAD);
    copy_string(name,"You're");
    if (house.married&&life.town[house.partner].person.lead>worst) { worst=life.town[house.partner].person.lead;copy_string(name,local_name(house.partner));text_add(name," is"); }
    for (n=0;n<labor.kid_count;n++) { if (labor.kids[n].status==KIDHOME&&labor.kids[n].person.lead>worst) { worst=labor.kids[n].person.lead;copy_string(name,kid_names[labor.kids[n].name]);text_add(name," is"); } }
    if (worst<LEADTIRED||world.land.tested||world.land.barrel) { return 0; }
    copy_string(text,name);text_add(text," tired all day and mad about it, with a bellyache nobody can explain and a thin blue line along the gums. The cat drinks from the river. The cat's fine.");
    copy_string(money,"Have the well tested $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"Something in the coffee",ORANGE);
    pick=show_event(&e,text,options,4,ans);
    if (pick==1&&cant_pay(g,cost)) { return 1; }
    if (pick==1) {
        pay_town(g,cost,"Tested the well");world.land.tested=g->year;
        remember_home(level>=20?"It's lead. It's in your well. Town, The streets, Well water: dig somewhere else, or catch rain.":"Your well's all right now. Whatever it was, it was before.",level>=20?RED:GREEN);
    } else if (pick==2) { standing_add(2);remember_home("He prayed for a while and then had a glass of water. Now he's tired too.",ORANGE); }
    else if (pick==3) { for (n=0;n<labor.kid_count;n++) { labor.kids[n].person.lead=smaller(labor.kids[n].person.lead+level/12,100); } life.self.lead=smaller(life.self.lead+level/12,100);remember_home("Everybody had eight glasses a day. It didn't help. It really didn't help.",RED); }
    else { life.self.lead=life.self.lead*9/10;life.self.mood=smaller(life.self.mood+8,100);labor.bonus-=1;remember_home("Everybody felt better, and nobody can say why, or anything else. -1% harvest.",GOLD); }
    return 1;
}

int land_visits(struct game* g,int* ans) {
    if (bridge_down()>=0&&g->year-world.land.bridge[bridge_down()].down<=1&&rand_range(1,100)<=70) { return bridge_visit(g,ans); }
    if (rand_range(1,100)<=60&&flood_visit(g,ans)) { return 1; }
    if (rand_range(1,100)<=35&&lead_visit(g,ans)) { return 1; }
    if (rand_range(1,100)<=15&&pipes_visit(g,ans)) { return 1; }
    return rand_range(1,100)<=12&&swamp_visit(g,ans);
}

#endif
