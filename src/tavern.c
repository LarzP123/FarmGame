void hiring_menu(struct game* g,int* ans);
#ifndef TAVERN
#define TAVERN
const char* favorites[]={ "Dancing","Fiddle tunes","Cards" };
const char* interests[]={ "She teaches a lively reel on market nights.","She knows every verse the fiddler forgets.","She keeps a lucky ace behind her ear." };
const char* invitations[][3]={
    { "\"Save me the first dance?\"","\"Do you know the tune he's playing?\"","\"A game before the lamps go out?\"" },
    { "\"My father taught me this waltz. Your hand?\"","\"I learned this song on the road from Bremen.\"","\"Cut the deck for me, will you?\"" },
    { "\"A reel, if the fiddler's up to it!\"","\"My sister sent me a song from Cork. Want to hear?\"","\"Last time I played here I won a horse.\"" },
    { "\"Bonsoir ! Vous dansez avec moi ?\"","\"Vous connaissez cet air ? Je peux chanter avec vous.\"","\"Une partie de cartes ? Je vous laisse distribuer.\"" }
};
const char* reply_fr[]={ "\"Encore une danse ! La nuit est encore jeune.\"",
    "\"Tu joues bien ! Demain, je te montrerai un autre air.\"","\"Tu as du talent. Je veux ma revanche !\""};

void household_detail(struct game* g,int* ans) {
    const char *choices[5]={ "Back" },*notes[5]={ "Back to the Farmhouse." };
    struct contact* c=&life.town[house.partner];
    int n=1,pick,supper=0,plans=0,propose=0,repair=0;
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
        else { text_add(t,labor.more_kids?"Open to children.":"Waiting to have children."); }
        text_add(t,"\nA close bond, trust and evenings together improve your chances of starting a family.");
        if (!house.evening) {
            supper=n+1;choices[n]="Family supper";notes[n++]="Spend the evening together. +1 bond, +1 trust, +2% harvest.";
            if (life.trust<4) {
                repair=n+1;choices[n]="Talk things through";notes[n++]="Give her your evening. +2 trust and +1 bond.";
            }
        }
        if (mother_age(g->year)<45) {
            plans=n+1;choices[n]=labor.more_kids?"Wait to have children":"Open to children";
            notes[n++]=labor.baby_due?"This won't change the current pregnancy.":"Agree on family plans. Keeps your evening free.";
        }
    } else {
        text_add(t,"\nMeet again at the tavern. At 3 bond you can propose at home.");
        if (house.bond>=3&&!house.evening) {
            int gift=c->person.style%5?bigger(1,town_dollars(6)):0;
            text_add(t,"  Bride price $");text_add_int(t,gift);
            propose=n+1;choices[n]="Propose marriage";notes[n++]="Pay the bride price and celebrate together.";
        }
    }
    pick=person_menu(g,&c->person,local_name(house.partner),house.married?"Wife":"Courting",
                     local_traits[house.partner],house.bond,t,choices,notes,n,ans);
    if (pick==1) { return; }
    if (pick==plans) {
        labor.more_kids=!labor.more_kids;
        town_result(labor.more_kids?"You both feel ready for children.":"You agreed to wait. An expected baby is still coming.");
    } else if (pick==propose) {
        if (c->person.style%5&&!town_spend(g,bigger(1,town_dollars(6)),JOBFARMHANDS)) { return; }
        marry_contact(house.partner);house.evening=2;
        town_result(c->person.origin==FRENCH?"\"Oui, de tout mon coeur !\" You marry. Next harvest +2%.":
            "She said yes! You celebrate at home. Next harvest +2%.");
    } else if (pick==repair||pick==supper) {
        house.evening=pick==repair?3:2;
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
    if (!house.bond&&age>=18) { text_add(t,"\nChoose Tavern at the Farmhouse to meet someone."); }
    person_menu(g,&life.self,farmer_name(),"Farmer",farmer_traits[labor.farmer].name,-1,t,choices,notes,1,ans);
}

void tavern_conversation(struct game* g,int i,int* ans) {
    const char* choices[4]={ "Back","Dance","Play a tune","Play cards" };
    const char* notes[4]={ "Look around the room." };
    const char* next[4]={ "Say goodnight","Walk her home","Stay the night" };
    const char* costs[4]={ "Part as friends.","Walk back together.","The lamps are burning low." };
    const char* moments[]={ "You dance until the floorboards creak.","You play a tune while she hums along.","You split the pot after a close game." };
    char t[400];
    int j,pick,answer,n=2;
    struct contact* c=&life.town[i];
    t[0]='\0';text_add(t,invitations[c->person.origin][i]);
    text_add(t,"\nChoose one activity. This evening is already spent, and it cost 8% of the harvest.");
    if (house.married) { text_add(t,"\nYou're married. Word of a private walk can travel home."); }
    for (j=0;j<3;j++) { notes[j+1]=j==i?"Her favorite. +2 bond.":"+1 bond."; }
    pick=person_menu(g,&c->person,local_name(i),"At the tavern",local_traits[i],c->bond,t,choices,notes,4,ans);
    if (pick==1) { *ans=0;return; }
    c->bond=smaller(5,c->bond+1+(pick-2==i));
    if (!house.married&&(!house.bond||house.partner==i)) { house.partner=i;house.bond=c->bond; }
    t[0]='\0';
    if (c->person.origin==FRENCH) { text_add(t,reply_fr[pick-2]);text_add(t,"\n"); }
    text_add(t,moments[pick-2]);text_add(t,"\nThe fiddler packs up. ");text_add(t,local_name(i));
    text_add(t," waits with you by the door.");
    if (life.pending<0&&!c->support_start&&g->year-c->person.born<45&&c->bond>=2) { n=3; }
    if (house.married) { costs[1]="Flirt. Risk a loss of trust at home."; }
    else if (house.bond&&house.partner!=i) { costs[1]="Switch whom you're courting. +1 bond."; }
    answer=person_menu(g,&c->person,local_name(i),"Closing time",local_traits[i],c->bond,t,next,costs,n,ans);
    if (answer>1) {
        c->bond=smaller(5,c->bond+1);
        if (answer==3&&rand_range(1,100)<=40) { life.pending=i; }
        if (!house.married) { house.partner=i;house.bond=c->bond; }
        else if (answer==3||rand_range(1,100)<=50) {
            life.trust=bigger(0,life.trust-(answer==3?3:2));
            house.bond=bigger(1,house.bond-1);
            life.town[house.partner].bond=house.bond;
            town_result("Word got home first. Your wife's trust and bond fell. Talk to her next year.");return;
        }
    }
    t[0]='\0';text_add(t,local_name(i));
    if (c->person.origin==FRENCH) { text_add(t,answer==1?"   \"Bonne nuit !\"":"   \"Reste un peu avec moi.\""); }
    else { text_add(t,answer==1?" waved goodnight.":" stayed with you past closing."); }
    text_add(t," Bond ");text_add_int(t,c->bond);text_add(t,"/5.");
    if (!house.married&&house.bond>=3) { text_add(t," You can propose next season."); }
    town_result(t);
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
        else { life.carry-=6;life.self.scar=1;town_result("A split cheek. You lose another 6% of the harvest."); }
    }
    if(p==6) {
        if(rand_range(1,3)==1) { earn(g,8,"Sold a worthless deed"); }
        else { g->money-=10;town_result("The sheriff caught you. $10 fine."); }
    }
    if(p==7&&town_spend(g,4,JOBSHOPKEEPERS)) {
        if(rand_range(1,6)==1) { inherit_farm(g,ans); }
        else { town_result("You woke on the porch. The bottle was gone."); }
    }
}
void tavern_room(struct game* g,int* guests,int count,int crew) {
    int i,x,y;
    char t[100];
    ui_screen("Tavern",GOLD);
    gfx_draw_big_string(30,74,"The Copper Hen",2,GOLD);
    gfx_draw_raw(350,81,"Evening spent     -8% next harvest",ORANGE);
    t[0]='\0';text_add(t,my_home()->name);
    if (french_territory()) { text_add(t,"  /  French territory"); }
    else if (near_chicago(g->year)) { text_add(t,"  /  Chicago road"); }
    gfx_draw_raw(30,112,t,GOLD);
    gfx_draw_raw(350,112,count?"Pick someone to talk to or head home.":"A quiet night. No one new in town.",WHITE);
    /* A timber wall, two lanterns and a long bar below the portraits. */
    gfx_rect_fill(30,145,740,201,COLRGB(43,21,20));
    for (y=145;y<343;y+=24) { gfx_hline(30,769,y,COLRGB(94,52,31)); }
    for (x=50;x<=750;x+=700) {
        gfx_vline(x,145,183,BROWN);gfx_rect_fill(x-9,184,19,28,BROWN);
        gfx_rect_fill(x-6,188,13,20,ORANGE);gfx_rect_fill(x-2,194,5,14,GOLD);
        gfx_rect_fill(x-12,211,25,4,GOLD);
    }
    for (i=0;i<count;i++) {
        int id=guests[i];
        struct contact* c=&life.town[id];
        x=400+(2*i-count+1)*130;
        portrait(x-51,182,6,&c->person,g->year,c->bond);
        gfx_rect_fill(x-102,296,204,46,NAVY);
        gfx_draw_raw(x-4*(int)my_strlen(local_name(id)),306,local_name(id),GOLD);
        gfx_draw_raw(x-4*(int)my_strlen(local_traits[id]),325,local_traits[id],WHITE);
        add_hitbox(x-102,163,204,178,i+2);
        copy_string(t,"Meet ");text_add(t,local_name(id));
        add_button(x-102,383,204,32,t,i+2,0,0);
    }
    gfx_rect_fill(30,342,740,23,BROWN);gfx_hline(30,769,342,GOLD);
    gfx_hline(30,769,363,ORANGE);
    add_button(30,456,196,32,"Head home",1,0,0);
    add_button(510,456,240,32,"Henry at the bar",count+2+crew,0,0);
    if (crew) { add_button(246,456,244,32,"Join your workers",count+2,0,0); }
    if (house.married) { gfx_draw_raw(30,516,"Your wife is waiting at home. Repeated nights out can strain her trust.",GOLD); }
    ui_hint("You can look at profiles until you choose an activity. Leaving won't refund the visit.");
}

void tavern_menu(struct game* g,int* ans) {
    int guests[LOCALS],count=0,i,j,pick,crew=labor.hired>0;
    int start=rand_range(0,2),cost=bigger(1,town_dollars(2));
    if (farmer_age(g->year)<18) { town_result("The tavern is open to adults only.");return; }
    if (house.evening||g->year>=g->last_year) { town_result("No evening left this season.");return; }
    if (!town_spend(g,cost,JOBSHOPKEEPERS)) { return; }
    house.evening=1;
    if (house.married&&life.last_outing>=g->year-1) {
        life.trust=bigger(0,life.trust-1);history_add(ORANGE,"Two nights out in a row. Trust fell at home.");
    }
    life.last_outing=g->year;
    town_result("You entered the Copper Hen. Evening spent. -8% next harvest.");
    for (j=0;j<LOCALS;j++) {
        i=(start+j)%LOCALS;
        if ((house.married&&house.partner==i)||life.town[i].support_start||g->year-life.town[i].person.born<18) { continue; }
        if (count&&!(house.bond&&house.partner==i)&&rand_range(1,100)<=35) { continue; }
        guests[count++]=i;
    }
    for (;;) {
        gui_basic_utils(g->money,g->year);
        if (gfx_present()) { tavern_room(g,guests,count,crew); }
        say("\nThe Copper Hen. Evening spent. -8% harvest.\n1-Head home\n");
        for (i=0;i<count;i++) { print_int(i+2);say(" ");say(local_name(guests[i]));say("\n"); }
        if (crew) { print_int(count+2);say(" Join your workers\n"); }
        pick=wait_for_pick("What do you do? ",count+2+crew,ans);
        if (pick==count+2+crew) { back_room(g,ans);return; }
        if (pick==1) { return; }
        if (pick==count+2) {
            morale_add(house.lead==1?16:10);
            town_result("You swap stories with your workers. Morale improved. -8% next harvest.");return;
        }
        tavern_conversation(g,guests[pick-2],ans);
        if (*ans) { return; }
    }
}
int select_heir(struct game* g,struct heir_option* sons,int count,int* ans) {
    int i,x,y,age,visible;
    char text[160];
    if (watching) { return 0; }
    gui_basic_utils(g->money,g->year);
    visible=gfx_present();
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
        text[0]='\0';draw_traits(x+52,y+24,2,0,p,"",age);add_hitbox(x,y,364,46,i+1);
    }
    return wait_for_pick("Who inherits? ",count,ans)-1;
}
#endif
