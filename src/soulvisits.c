#ifndef SOULVISITS
#define SOULVISITS

/* What goes on in soulyear.c ends up on your porch. Every one of these is about somebody or something that's really in there */

/* "Two people saw somebody run." */
const char* seen_text[4]={ "Nobody saw anything. ","One person saw a hat. ","Two people saw somebody run. ","Three people saw it, and they agree on the boots. " };

int jury_duty(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "Guilty","Not guilty","Look around first (-4% harvest)" };
    char text[EVENTTEXTLEN],line[400];
    struct crime *c=NULL;
    int n,i,v,pick,guilty,right;
    for (n=0;n<CRIMES;n++) { if (world.crime[n].used&&world.crime[n].state==CRIMETRIAL&&spot_of(world.crime[n].suspect)!=NOBODY) { c=&world.crime[n]; } }
    if (c==NULL||rand_range(1,100)>70) { return 0; }
    i=spot_of(c->suspect);v=spot_of(c->victim);right=c->suspect==c->who;
    text[0]='\0';world_story(text,"You're on the jury. The sheriff says @ did it, to #. ",c->suspect,c->victim,XNOTHING,0);
    text_add(text,"It's about: ");text_add(text,crime_names[c->kind]);text_add(text,". ");text_add(text,seen_text[c->seen]);
    if (v!=NOBODY) { text_add(text,world.feel[i][v]<=-40?"Everybody knows they can't stand each other. ":world.feel[i][v]>=30?"The two of them always got along. ":"They hardly know each other. "); }
    text_add(text,town.who[i].money<8?"There's no money in that house. ":"");
    text_add(text,world.soul[i].nature[NATUREHONEST]>=65?"You never heard of them telling a lie. ":world.soul[i].nature[NATUREHONEST]<=35?"They've lied about smaller things. ":"");
    text_add(text,town_opinion(i)<=-5?"The town made up its mind already.":"The room is quiet.");
    town_event(&e,"Jury duty",WHITE);
    pick=show_event(&e,text,options,3,ans);
    if (pick==3) {
        labor.bonus-=4;
        if (rand_range(1,100)<=80) { copy_string(text,right?"You found the ladder in their shed, and it's wet. It looks like they did it.":"You tried the boots on them. They don't fit, not even close. It looks like it was somebody else."); }
        else { copy_string(text,"You looked around for two days. You found a nice stick."); }
        options[2]="Leave it to the others";
        pick=show_event(&e,text,options,3,ans);
    }
    guilty=pick==1?rand_range(1,100)<=85:pick==2?rand_range(1,100)<=20:rand_range(0,1);
    line[0]='\0';
    world_story(line,guilty?"The jury said guilty. ":"The jury said not guilty. ",c->suspect,c->victim,XNOTHING,0);
    if (pick==2) { bond_add(i,2);if (!guilty) { soul_memory(i,MEMGIFT,RECYOU,50); } }
    if (pick==1) { bond_add(i,-2); }
    if (v!=NOBODY) { bond_add(v,guilty==(pick==1)?1:-1); }
    trial_ends(c,guilty);
    text_add(line,guilty==(pick==1)?"You go home and sleep fine, mostly.":"You voted the other way and everybody saw.");
    standing_add(guilty==(pick==1)?3:-1);
    remember_home(line,guilty?ORANGE:GREEN);
    return g->year>0;
}

int barn_locked(struct game* g,int* ans) {
    static const char* wants[6]={ "wants bones, copper wire and quiet","drew a picture of a goose and keeps pointing at it","wants the good wood and nobody else's opinion","asked for silver, string and a second candle","keeps saying it isn't done yet, and nobody asked","wants red paint. All of it" };
    struct event_info e;
    const char* options[3]={ "","Hold the lamp all week (-3% harvest)","Leave them to it" };
    char text[EVENTTEXTLEN],money[60],line[300];
    int i=pick_resident(g->year,0,NOBODY),n,pick,cost=bigger(2,town_dollars(5)),odds=45;
    if (i==NOBODY||world.soul[i].jail) { return 0; }
    odds+=world.soul[i].nature[NATUREWONDER]/4;
    text[0]='\0';world_story(text,"@ locked the barn from the inside three days ago. There's hammering at night. Somebody looked through a crack. @ ",rec_of(i),0,XNOTHING,0);
    text_add(text,wants[rand_range(0,5)]);text_add(text,".");
    copy_string(money,"Bring what they need $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"The locked barn",MAGENTA);
    pick=show_event(&e,text,options,3,ans);
    if (pick==1&&g->money>=cost) { pay_town(g,cost,"Things for a barn");odds+=40;bond_add(i,1); }
    else if (pick==2) { labor.bonus-=3;odds+=30;bond_add(i,2); }
    line[0]='\0';
    if (rand_range(1,100)<=odds) {
        n=make_thing(i);
        world_story(line,"@ came out on the ninth day with %. ",rec_of(i),0,XTHING,pack_thing(n));
        if (pick<3&&rand_range(1,100)<=45) {
            deed_add(DEEDGAVE,rec_of(i),RECYOU,pack_thing(n));world.thing[n].owner=RECYOU;
            text_add(line,world.thing[n].kind==THINGTOOL?"Then they gave it to you. +1% harvest, every year.":"Then they gave it to you. It's at your house now.");
        } else { text_add(line,"They won't let anybody touch it."); }
        remember_home(line,GOLD);
    } else { world_story(line,"@ came out with nothing and hasn't said a word about it.",rec_of(i),0,XNOTHING,0);world.soul[i].stress=smaller(100,world.soul[i].stress+30);deed_add(DEEDNOTHING,rec_of(i),0,-1);remember_home(line,GRAY); }
    return 1;
}

int beast_on_farm(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "Go after it alone","Get the neighbors together","Leave a ham out and hope" };
    char text[EVENTTEXTLEN],line[300];
    int n=beast_here(),k,pick,odds,friends=0,shooter=best_at(SKILLSHOOT);
    struct beast *b;
    if (n<0) { return 0; }
    b=&world.beast[n];b->raids++;labor.bonus-=2;
    for (k=0;k<TOWNSPOTS;k++) { friends+=town.who[k].used&&town.who[k].bond>=3&&resident_age(k,g->year)>=16; }
    text[0]='\0';world_story(text,"% was in your corn last night. -2% of the harvest. It lives at ",0,0,XBEAST,pack_beast(n));text_add(text,lair_names[b->lair]);text_add(text,", and people have been telling stories about it since ");text_add_int(text,b->came);text_add(text,". ");
    if (b->kills) { text_add(text,"It's killed ");text_add_int(text,b->kills);text_add(text,b->kills==1?" person. ":" people. "); }
    text_add(text,"It looked right at you.");
    town_event(&e,"Something in the corn",RED);
    pick=show_event(&e,text,options,3,ans);line[0]='\0';
    if (pick==3) {
        if (rand_range(1,2)==1) { remember_home("It took the ham and left. You'd call that a deal.",GREEN); }
        else { labor.bonus-=2;remember_home("It took the ham and then the corn. -2% harvest.",ORANGE); }
        return 1;
    }
    odds=(pick==1?22:26+smaller(friends,6)*7+(shooter==NOBODY?0:world.soul[shooter].skill[SKILLSHOOT]))+gene_sum(&life.self,GENEMUSCLE)*5+your_things(THINGGUN)*20-beast_bite[b->kind];
    if (rand_range(1,100)<=odds) {
        beast_dies(n,RECYOU,NOBODY);k=new_thing(THINGRUG,RECYOU,RECYOU,8+b->kills*3);
        standing_add(pick==1?14:9);life.self.mood=smaller(100,life.self.mood+20);
        world_story(line,"You got %! It's a rug now, and it has a name too. People buy you pie.",0,0,XBEAST,pack_beast(n));
        kin_log(g->year,GOLD,line,kin.self,0,0);remember_home(line,GOLD);
        return k>=0;
    }
    if (rand_range(1,100)<=beast_bite[b->kind]*5) { life.self.scar=1;labor.bonus-=5;world_story(line,"% got you first. You have a scar and a story. -5% harvest.",0,0,XBEAST,pack_beast(n)); }
    else { labor.bonus-=1;world_story(line,"You followed % for two days, and then noticed it was following you. -1% harvest.",0,0,XBEAST,pack_beast(n)); }
    remember_home(line,RED);
    return 1;
}

int thing_for_sale(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "","Offer half","No thanks" };
    char text[EVENTTEXTLEN],money[60],line[300];
    int n,i=NOBODY,tries,cost,pick;
    for (tries=0;tries<30;tries++) {
        n=rand_range(0,RELICS-1);
        if (world.thing[n].used&&world.thing[n].owner>RECYOU) { i=spot_of(world.thing[n].owner);if (i!=NOBODY) { break; } }
    }
    if (tries==30) { return 0; }
    cost=bigger(2,town_dollars(world.thing[n].worth/3));
    text[0]='\0';world_story(text,"@ is selling %. ",rec_of(i),0,XTHING,pack_thing(n));
    text_add(text,world.thing[n].maker?"It was made by ":"Nobody knows who made it, in ");if (world.thing[n].maker) { add_record(text,world.thing[n].maker);text_add(text," in "); } text_add_int(text,world.thing[n].year);text_add(text,". ");
    if (deed_at(world.thing[n].shows)!=NULL) { text_add(text,"There's a picture on it. ");deed_text(text,deed_at(world.thing[n].shows)); }
    copy_string(money,"Buy it $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"A thing with a name",GOLD);
    pick=show_event(&e,text,options,3,ans);
    if (pick==2) { if (rand_range(1,100)<=20+town.who[i].bond*12) { cost=bigger(1,cost/2); } else { bond_add(i,-1);remember_home("They put it back in the blanket without a word.",ORANGE);return 1; } }
    if (pick==3||g->money<cost) { remember_home(pick==3?"You let it go. Somebody else will have it by Sunday.":"You couldn't pay for it. You held it for a while.",GRAY);return 1; }
    pay_town(g,cost,"A thing with a name");town.who[i].money+=world.thing[n].worth/3;world.thing[n].owner=RECYOU;deed_add(DEEDSOLD,rec_of(i),RECYOU,pack_thing(n));
    line[0]='\0';world_story(line,"You own % now.",0,0,XTHING,pack_thing(n));if (world.thing[n].kind==THINGTOOL) { text_add(line," +1% harvest, every year."); }
    remember_home(line,GOLD);
    return 1;
}

int talk_about_you(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "Laugh and say it's all true","Find out who started it","Say something worse about them" };
    char text[EVENTTEXTLEN],line[300];
    int kind=rand_range(0,RUMORKINDS-1),i=pick_resident(g->year,0,NOBODY),n,pick;
    for (n=0;n<8&&i!=NOBODY&&town.who[i].bond>=2;n++) { i=pick_resident(g->year,0,NOBODY); }
    if (i==NOBODY) { return 0; }
    copy_string(text,"The store went quiet when you walked in. It turns out the whole town says that your family ");
    text_add(text,kind==0?"waters the milk":kind==1?"buried money in the orchard":kind==2?"can't read":kind==3?"talks to a scarecrow":kind==4?"has another family in Ohio":kind==5?"is related to a king":kind==6?"never paid for that hat":"saw a ghost and owes it money");text_add(text,".");
    town_event(&e,"What people say",YELLOW);
    pick=show_event(&e,text,options,3,ans);line[0]='\0';
    if (pick==1) { if (rumor_bite[kind]<-8) { standing_add(-5);remember_home("Nobody laughed with you. That was the wrong one to laugh about.",ORANGE); } else { standing_add(5);remember_home("Everybody laughed. It's hard to gossip about somebody who's enjoying it.",GREEN); } }
    else if (pick==2) {
        if (rand_range(1,100)<=45+gene_sum(&life.self,GENEWITS)*8) { bond_add(i,-1);standing_add(4);world_story(line,"It was @. You asked about it in front of everybody and they looked at their boots.",rec_of(i),0,XNOTHING,0);feel_add(pick_resident(g->year,0,i),i,-20); }
        else { standing_add(-3);world_story(line,"You decided it was @. It wasn't @.",rec_of(i),0,XNOTHING,0);bond_add(i,-2); }
        remember_home(line,GOLD);
    } else { standing_add(rand_range(0,1)?-6:2);world.soul[i].stress=smaller(100,world.soul[i].stress+20);world_story(line,"You said @ kisses the pig. Now people talk about that. The pig's fine.",rec_of(i),0,XNOTHING,0);remember_home(line,ORANGE); }
    return 1;
}

int what_they_want(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "","Tell them they can do it","Say it's a dumb idea" };
    char text[EVENTTEXTLEN],money[60],line[300];
    int i=pick_resident(g->year,0,NOBODY),n,cost=bigger(3,town_dollars(9)),pick;
    for (n=0;n<12&&i!=NOBODY&&(world.soul[i].wish_year||world.soul[i].wish>7||world.soul[i].jail);n++) { i=pick_resident(g->year,0,NOBODY); }
    if (i==NOBODY||n==12) { return 0; }
    text[0]='\0';world_story(text,"@ sat on your fence and talked until dark. All they ever wanted is to %. They never told anybody, and now they've told you.",rec_of(i),0,XWISH,world.soul[i].wish);
    copy_string(money,"Help them out $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"On the fence",CYAN);
    pick=show_event(&e,text,options,3,ans);line[0]='\0';
    if (pick==1&&g->money>=cost) {
        pay_town(g,cost,"Somebody's wish");bond_add(i,3);standing_add(4);soul_memory(i,MEMGIFT,RECYOU,80);world.soul[i].stress=bigger(0,world.soul[i].stress-30);
        n=world.soul[i].wish;
        if (n==2) { world.soul[i].skill[best_skill(i)]=SKILLMOST; }
        if (n==3) { make_thing(i); }
        if (n==4) { town.who[i].money+=40; }
        if (n==0) { for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&n!=i) { feel_add(n,i,25); } } }
        world_story(line,"You helped. @ cried into your good towel. +3 bond.",rec_of(i),0,XNOTHING,0);remember_home(line,GREEN);
    } else if (pick==3) { bond_add(i,-3);world.soul[i].stress=smaller(100,world.soul[i].stress+25);remember_home("They laughed too, a second late. Then they went home.",ORANGE); }
    else { bond_add(i,1);world.soul[i].stress=bigger(0,world.soul[i].stress-10);remember_home("They walked home a little taller. +1 bond.",GREEN); }
    return 1;
}

int club_asks(struct game* g,int* ans) {
    struct event_info e;
    const char* options[2]={ "","No thanks" };
    char text[EVENTTEXTLEN],money[60],line[300];
    int n,i,cost=bigger(1,town_dollars(2)),pick;
    for (n=0;n<CLUBS;n++) { if (world.club[n].used&&!world.club[n].gone&&spot_of(world.club[n].leader)!=NOBODY&&rand_range(0,1)) { break; } }
    if (n==CLUBS||world.your_club) { return 0; }
    text[0]='\0';world_story(text,"@ runs the %. They need one more for the picture, and they thought of you. There are ",world.club[n].leader,0,XCLUB,world.club[n].name);
    text_add_int(text,club_members(n));text_add(text," members and one chair everybody fights over.");
    copy_string(money,"Join $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"A club",CYAN);
    pick=show_event(&e,text,options,2,ans);
    if (pick==2||g->money<cost) { bond_add(spot_of(world.club[n].leader),-1);remember_home("They took the picture without you. It has a gap in it.",GRAY);return 1; }
    pay_town(g,cost,"Club dues");world.your_club=n+1;
    for (i=0;i<TOWNSPOTS;i++) { if (town.who[i].used&&world.soul[i].club==n+1) { bond_add(i,1); } }
    line[0]='\0';world_story(line,"You're in the % now. Every member likes you a little more, and there's a handshake.",0,0,XCLUB,world.club[n].name);deed_add(DEEDJOINED,RECYOU,0,world.club[n].name);
    remember_home(line,GREEN);
    return 1;
}

int secret_love(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "Write the letter for them","Tell them to say it out loud","Tell them to forget it" };
    char text[EVENTTEXTLEN],line[300];
    int n,i=NOBODY,b=NOBODY,pick;
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&world.soul[n].love&&resident_age(n,g->year)>=18&&spot_of(world.soul[n].love)!=NOBODY&&(i==NOBODY||rand_range(0,2)==0)) { i=n;b=spot_of(world.soul[n].love); } }
    if (i==NOBODY||town.who[b].spouse!=NOBODY||town.who[i].spouse!=NOBODY||resident_age(b,g->year)<18) { return 0; }
    text[0]='\0';world_story(text,freight.horses?"@ has something to say and has been saying it to your horse. It's about #.":"@ has something to say and has been saying it to your dog. It's about #.",rec_of(i),rec_of(b),XNOTHING,0);
    town_event(&e,"Somebody's secret",MAGENTA);
    pick=show_event(&e,text,options,3,ans);line[0]='\0';
    n=20+world.feel[b][i]/2+(pick==1?gene_sum(&life.self,GENEWITS)*10:world.soul[i].skill[SKILLTALK]*3);
    if (pick==3) { world.soul[i].love=0;bond_add(i,-1);soul_memory(i,MEMLOVE,rec_of(b),-40);remember_home(freight.horses?"They nodded for a long time. The horse looked at you.":"They nodded for a long time. The dog looked at you.",GRAY); }
    else if (rand_range(1,100)<=n) {
        feel_add(i,b,60);feel_add(b,i,80);bond_add(i,2);bond_add(b,1);standing_add(3);
        if (!close_kin(i,b)) { marry_residents(i,b); }
        world_story(line,"It worked! @ and # were married before the ink was dry.",rec_of(i),rec_of(b),XNOTHING,0);town_log(g->year,GOLD,line);remember_home(line,GOLD);
    } else { feel_add(b,i,-10);world.soul[i].love=0;soul_memory(i,MEMLOVE,rec_of(b),-50);world_story(line,"# said that was very nice, and shut the door.",rec_of(i),rec_of(b),XNOTHING,0);remember_home(line,ORANGE); }
    return 1;
}

/* 1 when something happened */
int deep_visits(struct game* g,int* ans);
int town_deep_visits(struct game* g,int* ans);
int soul_visits(struct game* g,int* ans) {
    int pick;
    if (world.contest==g->year) { world.contest=0;remember_home("You won the county mustache contest! They used a ruler.",GOLD); }
    if (jury_duty(g,ans)) { return 1; }
    if (rand_range(1,100)>74) { return 0; }
    pick=rand_range(1,200);
    if (pick>150) { if (town_deep_visits(g,ans)) { return 1; } pick-=50; }
    if (pick>100) { if (deep_visits(g,ans)) { return 1; } pick-=50; }
    if (pick<=30&&near_visits(g,ans)) { return 1; }
    if (pick>30&&pick<=52&&culture_visits(g,ans)) { return 1; }
    if (pick>52&&pick<=74&&dark_visits(g,ans)) { return 1; }
    switch (rand_range(0,9)) {
        case 0: case 1: { return barn_locked(g,ans); }
        case 2: case 3: { return beast_on_farm(g,ans); }
        case 4: { return thing_for_sale(g,ans); }
        case 5: { return talk_about_you(g,ans); }
        case 6: case 7: { return what_they_want(g,ans); }
        case 8: { return club_asks(g,ans); }
    }
    return secret_love(g,ans);
}

#endif
