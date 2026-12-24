void hiring_menu(struct game* g,int* ans);
#ifndef TAVERN
#define TAVERN
const char* favorites[]={ "Dancing","Fiddle tunes","Cards" };
const char* interests[]={ "She teaches a lively reel on market nights.","She knows every verse the fiddler forgets.","She keeps a lucky ace behind her ear." };
const char* invitations[][3]={
    { "\"Save me the first dance?\"","\"Do you know the tune he's playing?\"","\"A game before the lamps go out?\"" },
    { "\"My father taught me this waltz. Your hand?\"","\"I learned this song on the road from Bremen.\"","\"Cut the deck for me, will you?\"" },
    { "\"A reel, if the fiddler's up to it!\"","\"My sister sent me a song from Cork. Want to hear?\"","\"Last time I played here I won a horse.\"" },
    { "\"Bonsoir ! Vous dansez avec moi ?\"","\"Vous connaissez cet air ? Je peux chanter avec vous.\"","\"Une partie de cartes ? Je vous laisse distribuer.\"" },
    { "\"Dance?\"","\"Sing with me.\"","\"Cards?\"" },
    { "\"Dance?\"","\"Sing with me.\"","\"Cards?\"" },
    { "\"This one goes around in a circle. Come on.\"","\"My uncle plays this on a fiddle with nine strings.\"","\"I only bet herring.\"" },
    { "\"It's a polka. Hold on to something.\"","\"My mother sang this one over the soup. Want to hear?\"","\"Loser peels the potatoes.\"" },
    { "\"They're playing the good one. Come on.\"","\"I know a better verse than that one.\"","\"Deal, and I'm watching your sleeves.\"" }
};
const char* reply_fr[]={ "\"Encore une danse ! La nuit est encore jeune.\"",
    "\"Tu joues bien ! Demain, je te montrerai un autre air.\"","\"Tu as du talent. Je veux ma revanche !\""};

void household_detail(struct game* g,int* ans) {
    const char *choices[5]={ "Back" },*notes[5]={ "Back to the Farmhouse." };
    struct contact* c=&life.town[house.partner];
    int n=1,pick,supper=0,propose=0,repair=0,leave=0;
    char t[420];
    t[0]='\0';
    if (c->person.origin==FRENCH) {
        text_add(t,!house.married?"\"J'aime nos promenades. Et toi ?\"":life.trust<3?
            "\"Il faut qu'on parle de tes nuits dehors.\"":labor.baby_due?
            "\"Viens voir le petit berceau que j'ai fait.\"":"\"Le pain est encore chaud. Tu restes ce soir ?\"");
    } else { text_add(t,interests[house.partner]); }
    if (house.married) {
        text_add(t,"\nTrust ");text_add_int(t,life.trust);text_add(t,"/5   ");
        if (labor.baby_due) { text_add(t,"Baby due ");text_add_int(t,labor.baby_due); }
        else if (mother_age(g->year)>=45) { text_add(t,"Past the baby years."); }
        else if (!crew_space()) { text_add(t,"No room for a baby. All 12 places are taken."); }
        else { text_add(t,house.bond+life.trust>=9?"You can't keep your hands off each other. ":house.bond+life.trust>=6?"You're close. ":house.bond+life.trust>=3?"You're polite to each other. ":"You sleep on two sides of the bed. ");text_add_int(t,family_chance(g->year));text_add(t,"% chance of a baby this year."); }
        n=g->year-life.last_supper;
        if (n>=3) { text_add(t,"\nIt's been ");text_add_int(t,n);text_add(t," years since you two had an evening. She's counted."); }
        else { text_add(t,"\nBabies come when they come. The more bond and trust you two have, the more often."); }
        n=1;
        if (!house.evening) {
            supper=n+1;choices[n]="Family supper";notes[n++]="+1 bond, +1 trust, +2% harvest. A baby is more likely.";
            if (life.trust<4) {
                repair=n+1;choices[n]="Talk things through";notes[n++]="Give her your evening. +2 trust and +1 bond.";
            }
        }
        if (life.trust<=1&&n<5) { leave=n+1;choices[n]="Talk about ending it";notes[n++]=creed_table[your_creed()].divorce?"Your church lets you. The judge wants a fee.":"Your church doesn't allow it. There are ways."; }
    } else {
        text_add(t,"\nSee her at the next get-together in Town. At 3 bond you can propose at home.");
        if (house.bond>=3&&!house.evening) {
            int gift=c->person.style%5?bigger(1,town_dollars(6)):0;
            text_add(t,"  Bride price $");text_add_int(t,gift);
            propose=n+1;choices[n]="Propose marriage";notes[n++]="Pay the bride price and celebrate together.";
        }
    }
    pick=person_menu(g,&c->person,local_name(house.partner),house.married?"Wife":"Courting",
                     local_traits[house.partner],house.bond,t,choices,notes,n,ans);
    if (pick==1) { return; }
    if (pick==leave) { divorce_talk(g,0,ans);outcome_show(ans);return; }
    if (pick==propose) {
        if (c->person.style%5&&!town_spend(g,bigger(1,town_dollars(6)),JOBFARMHANDS)) { return; }
        marry_contact(house.partner);house.evening=2;
        town_result(c->person.origin==FRENCH?"\"Oui, de tout mon coeur !\" You marry. Next harvest +2%.":
            "She said yes! You celebrate at home. Next harvest +2%.");
        your_wedding(g,ans);
    } else if (pick==repair||pick==supper) {
        house.evening=pick==repair?3:2;life.last_supper=g->year;
        house.bond=smaller(5,house.bond+1);c->bond=house.bond;
        life.trust=smaller(5,life.trust+(pick==repair?2:1));
        town_result(pick==repair?"You talked until the lamp went out. Trust and bond improved.":
            "Supper together. Trust and bond improved. +2% next harvest.");
    }
}

void farmer_profile(struct game* g,int* ans) {
    const char* choices[1]={ "Back" },*notes[1]={ "Back to the family tree." };
    int i,age=farmer_age(g->year);
    struct heir_option sons[CREWCAP+LOCALS];
    int count=list_sons(sons);
    char t[560];
    t[0]='\0';text_add(t,farmer_traits[labor.farmer].about);
    text_add(t,"\nGeneration ");text_add_int(t,life.generation+1);
    text_add(t,age<18?"   Caretaker covers ":"   Jobs you cover ");text_add_tenths(t,owner_work(g->year));
    text_add(t,"   Children at home ");text_add_int(t,kids_at_home());
    text_add(t,"   Support $");text_add_int(t,support_bill(g->year+1));text_add(t,"/year");
    text_add(t,age<18?"\nYour caretaker runs the farm until you turn 18.":"\nWork declines after 40. A son must inherit when you die.");
    if (count) {
        text_add(t,"\nSons who can inherit   ");
        for (i=0;i<smaller(count,5);i++) {
            if (i) { text_add(t,", "); }
            text_add(t,kid_names[sons[i].name]);
        }
        if (count>5) { text_add(t," +");text_add_int(t,count-5); }
    } else if (age>=18) { text_add(t,"\nNo heir yet. The game ends if you die without a living son."); }
    if (!house.bond&&age>=18) { text_add(t,"\nChoose Town at the Farmhouse and go to whatever is on this season to meet someone."); }
    person_menu(g,&life.self,farmer_name(),"Farmer",farmer_traits[labor.farmer].name,-1,t,choices,notes,1,ans);
}

/* dancing, music or a game with one of the women in town. place is where you are */
/* staying the night. Either it went well or you got the floor */
#define NIGHTLINES 5
const char* nights_together[NIGHTLINES]={
    "She blew out the lamp and you didn't sleep on the floor. You didn't sleep much at all. You walked home at sunrise with your shirt on inside out.",
    "One bed, one blanket, and nobody complained. In the morning you couldn't find your boots, and she wasn't helping.",
    "You kissed on the stairs, and again at the top of them, and she shut the door behind you both. The neighbors have been very polite to you since.",
    "It rained all night, and neither of you noticed until breakfast. You ate it at noon.",
    "You spent the night together. The bed lost a leg around midnight, and it's propped up on her hymn book now."
};
const char* nights_alone[NIGHTLINES]={
    "She gave you a blanket and the floor by the stove. You slept alone, unless you count the cat.",
    "Her aunt was home. You slept alone in the kitchen, sitting up, with her aunt watching.",
    "She fell asleep in the middle of your story about the fence. You slept alone in a chair.",
    "You slept alone in the hayloft. A goat lives there, and he made that clear.",
    "She said goodnight at her door and shut it with her on the other side. You slept alone on the porch bench."
};

void meet_woman(struct game* g,int i,const char* place,int* ans) {
    const char* choices[4]={ "Back","Dance","Play a tune","Play a game" };
    const char* notes[4]={ "Look around the room." };
    const char* next[4]={ "Say goodnight","Walk her home","Stay the night" };
    const char* costs[4]={ "Part as friends.","Walk back together.","It's late. The more she likes you, the better that goes." };
    const char* moments[]={ "You dance until the floorboards creak.","You play a tune while she hums along.","You lose by one point and she makes you say it out loud." };
    char t[400];
    int j,pick,answer,n=2,together=0;
    struct contact* c=&life.town[i];
    t[0]='\0';text_add(t,invitations[c->person.origin][i]);
    text_add(t,"\nChoose one activity.");
    if (house.married) { text_add(t,"\nYou're married. Word of a private walk can travel home."); }
    for (j=0;j<3;j++) { notes[j+1]=j==i?"Her favorite. +2 bond.":"+1 bond."; }
    pick=person_menu(g,&c->person,local_name(i),place,local_traits[i],c->bond,t,choices,notes,4,ans);
    if (pick==1) { *ans=0;return; }
    c->bond=smaller(5,c->bond+1+(pick-2==i));
    if (!house.married&&(!house.bond||house.partner==i)) { house.partner=i;house.bond=c->bond; }
    t[0]='\0';
    if (c->person.origin==FRENCH) { text_add(t,reply_fr[pick-2]);text_add(t,"\n"); }
    text_add(t,moments[pick-2]);text_add(t,"\nPeople start to go home. ");text_add(t,local_name(i));
    text_add(t," waits with you by the door.");
    if (life.pending<0&&!c->support_start&&g->year-c->person.born<45&&c->bond>=2) { n=3; }
    if (house.married) { costs[1]="Flirt. Risk a loss of trust at home."; }
    else if (house.bond&&house.partner!=i) { costs[1]="Switch whom you're courting. +1 bond."; }
    answer=person_menu(g,&c->person,local_name(i),"Time to go home",local_traits[i],c->bond,t,next,costs,n,ans);
    /* the night gets a page of its own, with what came of it */
    if (answer==3) { outcome_start("Stay the night",local_name(i),'*',MAGENTA,"Stay the night"); }
    if (answer>1) {
        together=answer==3&&rand_range(1,100)<=c->bond*20-10;
        if (answer==2||together) { c->bond=smaller(5,c->bond+1); }
        if (together&&rand_range(1,100)<=25) { life.pending=i; }
        if (!house.married) { house.partner=i;house.bond=c->bond; }
        else if (answer==3||rand_range(1,100)<=50) {
            if (answer==3) { history_add(GRAY,together?"You didn't sleep at home, or alone.":"You didn't sleep at home."); }
            life.trust=bigger(0,life.trust-(answer==3?3:2));
            house.bond=bigger(1,house.bond-1);
            life.town[house.partner].bond=house.bond;
            if (answer==3) { outcome_say((together?nights_together:nights_alone)[rand_range(0,NIGHTLINES-1)]);outcome_say("Word got home first. Your wife's trust and bond fell.");outcome_show(ans); }
            else { town_result("Word got home first. Your wife's trust and bond fell. Talk to her next year."); }
            return;
        }
    }
    t[0]='\0';
    if (answer==3) {
        text_add(t,"You stayed the night at ");text_add(t,local_name(i));text_add(t,"'s.");history_add(MAGENTA,t);
        copy_string(t,(together?nights_together:nights_alone)[rand_range(0,NIGHTLINES-1)]);
    } else {
        text_add(t,local_name(i));
        if (c->person.origin==FRENCH) { text_add(t,answer==1?"   \"Bonne nuit !\"":"   \"Reste un peu avec moi.\""); }
        else { text_add(t,answer==1?" waved goodnight.":" talked to you at her gate until the lamps went out."); }
    }
    text_add(t," Bond ");text_add_int(t,c->bond);text_add(t,"/5.");
    if (!house.married&&house.bond>=3) { text_add(t," You can propose next season."); }
    if (answer==3) { outcome_say(t);outcome_show(ans); } else { town_result(t); }
}

void back_room(struct game* g,int* ans) {
    const char* opts[]={ "Back","Ask about work","Ask about the back room","Play cards $3","Join a fight","Try a crooked deal","Buy a mystery tonic $4" };
    int rare=rand_range(1,30)==1,p;
    struct person man;
    const char* notes[]={ "","Find someone looking for work.","Listen to the rumors.","Stake $3.","Bare knuckles.","Pitch a worthless deed.","An unmarked bottle." };
    man=life.self;man.born=g->year-32;man.style=69;man.scar=1;
    man.side[0]=2389011;man.side[1]=1620441;
    p=person_menu(g,&man,"Henry","Traveler","Gambler",-1,life.clubs?
        "\"Cards in the cellar. Fights out back. Keep it quiet.\"":"\"Looking for work or looking for trouble?\"",opts,notes,life.clubs?6+rare:3,ans);
    if(p==2) { life.ad=2;town_result("A worker will call at the farm. Look under Workers."); }
    if(p==3) { life.clubs=1;town_result("Henry told you about a card club and a fight ring. Find him another evening."); }
    if(p==4&&town_spend(g,3,JOBSHOPKEEPERS)) {
        if(rand_range(1,10)<=4) { earn(g,7,"Won at cards"); }
        else { town_result("Marked cards. Your stake is gone."); }
    }
    if(p==5) {
        if(rand_range(1,2)==1) { earn(g,6,"Fight purse"); }
        else { life.carry=bigger(life.carry-6,-60);life.self.scar=1;town_result("A split cheek. You lose another 6% of the harvest."); }
    }
    if(p==6) {
        if(rand_range(1,3)==1) { earn(g,8,"Sold a worthless deed"); }
        else { g->money-=10;town_result("The sheriff caught you. $10 fine."); }
    }
    if(p==7&&town_spend(g,4,JOBSHOPKEEPERS)) {
        if(rand_range(1,6)==1) { life.died_of=CAUSETONIC;inherit_farm(g,ans); }
        else { town_result("You woke on the porch. The bottle was gone."); }
    }
}
#include "poker.c"

#define MENOUT 4       /* the most men at the bar in one night */
#define NIGHTTHINGS 3  /* what you have time for before they close */

const char* bar_talk[10]={
    "\"My mule can open doors. Don't tell the other mules.\"",
    "\"They say it'll rain. They always say it'll rain.\"",
    "\"You ever look at a chicken? I mean really look at one?\"",
    "\"I had a hat just like yours. A goat ate it.\"",
    "\"The trick to a good fence is having good neighbors, and I don't have a good fence.\"",
    "\"I'm not saying I saw a ghost. I'm saying it knew my name.\"",
    "\"Beans. That's where the money is. Beans.\"",
    "\"I've been thinking about moving west. I've been thinking about it for 20 years.\"",
    "\"If I sit very still my wife thinks I'm a coat.\"",
    "\"You can tell a man by how he treats a borrowed shovel.\""
};

/* best of one. Strong people win more, and so do people who pick right */
void arm_wrestle(struct game* g,int i,int* ans) {
    const char* moves[3]={ "Slam it down fast","Hold still and wait","Tell him his shoe's untied" };
    const char* notes[3]={ "Beats somebody who waits.","Beats somebody who looks away.","Beats somebody who goes fast." };
    struct resident *r=&town.who[i];
    int his=r->person.style%2?rand_range(0,2):(r->person.style/2)%3,pick,odds;
    char t[200],name[50];
    name[0]='\0';add_resident(name,i);
    copy_string(t,name);text_add(t," rolls up a sleeve. ");
    text_add(t,his==0?"He's breathing like a bull.":his==1?"He hasn't blinked in a while.":"He keeps looking at the pie on the bar.");
    pick=person_menu(g,&r->person,name,"Arm wrestling",resident_work(i),r->bond,t,moves,notes,3,ans);*ans=0;
    odds=50+(gene_sum(&life.self,GENEMUSCLE)-gene_sum(&r->person,GENEMUSCLE))*9;
    if ((pick==1&&his==1)||(pick==2&&his==2)||(pick==3&&his==0)) { odds+=30; }
    if ((pick==1&&his==2)||(pick==2&&his==0)||(pick==3&&his==1)) { odds-=18; }
    bond_add(i,1);
    /* nobody practices against a left hand */
    odds+=(hidden_copies(&life.self,HIDLEFT)==2)*8-(hidden_copies(&r->person,HIDLEFT)==2)*8;
    if (rand_range(1,100)<=odds) { standing_add(3);copy_string(t,"You beat ");text_add(t,name);text_add(t," at arm wrestling. The table broke a little. +1 bond."); }
    else { copy_string(t,name);text_add(t," put your hand through the pretzels. +1 bond for being nice about it."); }
    town_result(t);
}

/* a talk with one of the men. Returns 1 if it took some of the night */
int tavern_man(struct game* g,int i,int* ans) {
    const char *choices[6],*notes[6];
    struct resident *r=&town.who[i];
    int n=1,pick,peace=-1,pay=bigger(1,town_dollars(1)),k;
    char t[400],name[50],drink[40],role[60];
    name[0]='\0';add_resident(name,i);
    copy_string(t,bar_talk[(r->person.style+g->year+i)%10]);
    if (r->foe!=NOBODY) { town_story(t,"\nHe isn't speaking to #.",i,r->foe); }
    if (r->pal!=NOBODY) { town_story(t,"\nHe and # are good friends.",i,r->pal); }
    if (r->owes) { text_add(t,"\nHe owes you $");text_add_int(t,r->owes*6/5+1);text_add(t," in ");text_add_int(t,r->due);text_add(t,"."); }
    choices[0]="Back";notes[0]="Look around the room.";
    copy_string(drink,"Buy him a drink $");text_add_int(drink,pay);
    choices[n]=drink;notes[n++]="+1 bond. Friends lend a hand and pay you back.";
    choices[n]="Arm wrestle";notes[n++]="Strength runs in families. So does losing.";
    choices[n]="Ask what's new";notes[n++]="He tells you something about somebody.";
    if (r->foe!=NOBODY) { peace=n+1;choices[n]="Talk him into making up";notes[n++]="Works better when he likes you."; }
    copy_string(role,resident_work(i));
    pick=person_menu(g,&r->person,name,role,"",r->bond,t,choices,notes,n,ans);*ans=0;
    if (pick==1) { return 0; }
    t[0]='\0';
    if (pick==2) {
        if (!town_spend(g,pay,JOBSHOPKEEPERS)) { return 0; }
        book_add("Drinks",-pay);bond_add(i,1);
        text_add(t,"You and ");text_add(t,name);text_add(t," drank to the mule. +1 bond.");
    } else if (pick==3) { arm_wrestle(g,i,ans);return 1; }
    else if (pick==4) {
        for (k=town.log_count-1;k>0&&(town_line_at(k)->year<g->year-6||rand_range(0,3));k--) { }
        text_add(t,"\"Did you hear? ");text_add(t,town_line_at(k)->text);text_add(t,"\"");
        history_add(CYAN,t);if (my_strlen(t)>90) { copy_string(t+86,"...\""); }
        copy_string(town_note,t);return 1;
    } else if (pick==peace) {
        if (rand_range(1,100)<=20+r->bond*12+town.standing/4) {
            k=r->foe;r->foe=NOBODY;town.who[k].foe=NOBODY;bond_add(k,1);standing_add(4);
            town_story(t,"@ bought # a drink. It's over.",i,k);town_log(g->year,GREEN,t);
        } else { bond_add(i,-1);text_add(t,name);text_add(t," got up and sat somewhere else. -1 bond."); }
    }
    town_result(t);
    return 1;
}

void tavern_room(struct game* g,int* men,int count,int crew,int left) {
    int i,x,y,at=count+2;
    char t[120],buy[60];
    copy_string(buy,"Everybody gets ");text_add(buy,town_word(SAYDRINK,g->year));
    ui_screen("Tavern",GOLD);town_bunting(g->year);
    /* whoever has the tavern put their name on it */
    copy_string(t,"The Copper Hen");
    for (i=0;i<PLOTS;i++) { if (world.plot[i].used&&plot_kind(i)==PLOTTAVERN&&!world.plot[i].closed) { t[0]='\0';plot_name(t,i);break; } }
    if (my_strlen(t)>19) { gfx_draw_raw(30,77,t,GOLD); } else { gfx_draw_big_string(30,70,t,2,GOLD); }
    gfx_draw_raw(350,77,"You won't farm much tomorrow, so 8% less grows",ORANGE);
    t[0]='\0';text_add(t,"Time for ");text_add_int(t,left);text_add(t,left==1?" more thing tonight.":" more things tonight.");
    gfx_draw_raw(30,102,town_note[0]?town_note:t,town_note[0]?CYAN:WHITE);
    if (town_note[0]) { gfx_draw_raw(30,118,t,WHITE); }
    /* a timber wall, two lanterns and the bar */
    gfx_rect_fill(30,136,740,201,tavern_walls[town_culture(g->year)]);
    for (y=136;y<334;y+=24) { gfx_hline(30,769,y,COLRGB(94,52,31)); }
    for (x=50;x<=750;x+=700) { gfx_vline(x,136,174,BROWN);gfx_rect_fill(x-9,175,19,28,BROWN);gfx_rect_fill(x-6,179,13,20,ORANGE); }
    for (i=0;i<count;i++) {
        struct resident *r=&town.who[men[i]];
        x=400+(2*i-count+1)*85;
        portrait_stand(x,274,5,125,&r->person,g->year,r->bond);
        gfx_rect_fill(x-80,274,160,60,NAVY);
        t[0]='\0';add_resident(t,men[i]);if (my_strlen(t)>19) { t[19]='\0'; }
        gfx_draw_raw(x-4*(int)my_strlen(t),279,t,GOLD);
        copy_string(t,resident_work(men[i]));
        gfx_draw_raw(x-4*(int)my_strlen(t),291,t,WHITE);person_strip(x,303,2,154,&r->person,"",g->year);
        for (y=0;y<5;y++) { gfx_rect_fill(x-29+12*y,324,9,7,y<r->bond?GOLD:BLACK); }
        add_hitbox(x-80,150,160,184,i+2);
    }
    gfx_rect_fill(30,336,740,23,BROWN);gfx_hline(30,769,336,GOLD);
    if (!count) { gfx_draw_raw(300,230,"A quiet night. Just you and the hen.",WHITE); }
    add_button(30,376,236,32,"Head home",1,0,0);
    add_button(282,376,236,32,"Poker club",at,0,0);
    add_button(534,376,236,32,buy,at+1,0,0);
    add_button(30,418,236,32,"Henry at the bar",at+2,0,0);
    if (crew) { add_button(282,418,236,32,"Join your workers",at+3,0,0); }
    gfx_draw_raw(30,470,"Click a man to talk, drink or arm wrestle. Poker is five card draw with whoever's here.",WHITE);
    if (house.married) { gfx_draw_raw(30,490,"Your wife is waiting at home. Two nights out in a row strain her trust.",GOLD); }
    ui_hint("Women don't come in here much. Meet them at whatever's on this season, under Town.");
}

void tavern_menu(struct game* g,int* ans) {
    int men[MENOUT],count=0,i,j,pick,left=NIGHTTHINGS,tries,crew=labor.hired>0,round;
    int cost=bigger(1,town_dollars(2));
    char t[160];
    if (farmer_age(g->year)<18) { town_result("The tavern is open to adults only.");return; }
    if (house.evening||g->year>=g->last_year) { town_result("No evening left this season.");return; }
    if (!town_spend(g,cost,JOBSHOPKEEPERS)) { return; }
    house.evening=1;mind_need(NEEDDRINK,35);mind_need(NEEDCOMPANY,18);mind_calm(8);
    if (house.married&&life.last_outing>=g->year-1) {
        life.trust=bigger(0,life.trust-1);history_add(ORANGE,"Two nights out in a row. Trust fell at home.");
    }
    life.last_outing=g->year;
    history_add(CYAN,"You spent the evening at the tavern and the next day in bed. 8% less grows this year.");
    town_note[0]='\0';
    for (tries=0;tries<60&&count<MENOUT;tries++) {
        i=pick_resident(g->year,1,NOBODY);
        for (j=0;j<count&&men[j]!=i;j++) { }
        if (i==NOBODY||j<count||resident_age(i,g->year)<21||(town.who[i].job==WORKPREACHER&&rand_range(0,3))) { continue; }
        men[count++]=i;
    }
    while (left>0) {
        gui_basic_utils(g->money,g->year);
        if (gfx_ready()) { tavern_room(g,men,count,crew,left); }
        print_text("\nThe Copper Hen. Time for ");print_int(left);print_text(" more.\n1-Head home\n");
        for (i=0;i<count;i++) { t[0]='\0';text_add_int(t,i+2);text_add(t,"-");add_resident(t,men[i]);text_add(t,", ");text_add(t,resident_work(men[i]));text_add(t,"\n");print_text(t); }
        print_int(count+2);print_text("-Poker club\n");print_int(count+3);print_text("-Buy everybody a round\n");print_int(count+4);print_text("-Henry at the bar\n");
        if (crew) { print_int(count+5);print_text("-Join your workers\n"); }
        pick=wait_for_pick("What do you do? ",count+4+crew,ans);
        town_note[0]='\0';
        if (pick==1) { return; }
        if (pick<=count+1) { left-=tavern_man(g,men[pick-2],ans);continue; }
        if (pick==count+2) { poker_club(g,men,count,ans);left-=2;continue; }
        if (pick==count+3) {
            round=bigger(2,town_dollars(3));
            if (town_spend(g,round,JOBSHOPKEEPERS)) {
                book_add("Drinks",-round);for (i=0;i<count;i++) { bond_add(men[i],1); }
                standing_add(4);town_result("Everybody drank to your health, twice. +1 bond with every man here.");left--;
            }
            continue;
        }
        if (pick==count+4) { back_room(g,ans);return; }
        morale_add(house.lead==1?16:10);
        town_result("You swap stories with your workers. Morale improved.");left--;
    }
}
int select_heir(struct game* g,struct heir_option* sons,int count,int* ans) {
    int i,x,y,age,visible;
    char text[160];
    if (watching) { return 0; }
    gui_basic_utils(g->money,g->year);
    visible=gfx_ready();
    if (visible) {
        ui_screen("Inheritance",GOLD);
        gfx_draw_big_string(30,68,"Who inherits the farm?",2,GOLD);
        copy_string(text,"The farmer died at age ");text_add_int(text,farmer_age(g->year));
        text_add(text,". Land, equipment, workers and debts stay with the farm.");
        gfx_draw_raw(30,103,text,WHITE);
        gfx_draw_raw(30,123,"Choose a son. A caretaker covers one job until a young heir reaches 18.",WHITE);
    }
    say("\nThe farmer has died. Choose a son to inherit the farm.\n");
    for (i=0;i<count;i++) {
        struct person* p=sons[i].person;
        age=g->year-p->born;
        text[0]='\0';text_add_int(text,i+1);text_add(text,"  ");text_add(text,kid_names[sons[i].name]);
        text_add(text,"   Age ");text_add_int(text,age);text_add(text,age<18?"   Caretaker":"   Take over");
        say(text);say("\n");
        if (!visible) { continue; }
        x=30+(i%2)*376;y=154+(i/2)*50;
        gfx_rect_fill(x,y,364,46,NAVY);gfx_rect(x,y,364,46,WHITE);
        portrait(x+6,y+4,2,p,g->year,4);
        gfx_draw_raw(x+52,y+9,text,GOLD);
        text[0]='\0';person_row(x+52,y+24,2,304,p,"",g->year);add_hitbox(x,y,364,46,i+1);
    }
    return wait_for_pick("Who inherits? ",count,ans)-1;
}
#endif
