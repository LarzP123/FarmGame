#ifndef WARTIME
#define WARTIME

/*
A big war gets to the farm in two ways: your grown sons get called up, and people with guns come by for supplies.
Most sons come home. Whatever the war did to them comes home too.
*/

const char* letter_lines[8]={
    "\"The food is beans. The pillows are also beans.\"",
    "\"I'm fine. I learned to sew. I sew everybody's buttons.\"",
    "\"It rained for nine days and then we marched back to where we started.\"",
    "\"Tell the dog I said hello. Read it to him slowly.\"",
    "\"The sergeant fell in the river and we got a day off.\"",
    "\"We heard cannons all night. I'm all right. Send socks.\"",
    "\"I met a fellow from two farms over. We talked about your fence.\"",
    "\"I got promoted because I'm the only one who can read the map.\""
};

#define TAKERS 6
struct taker { const char* title;const char* text; };
/* Begin comma spacing override so lots of rows fit on a line */
const struct taker taker_table[TAKERS]={
    { "Men with guns","Eleven men in half a uniform each ride up with rifles. The Army needs corn, they say, and you have corn." },
    { "The quartermaster","A captain with a very clean hat reads you a list. It's everything in your barn, in alphabetical order." },
    { "Riders at night","Lanterns in the yard. Six riders who won't say which side they're on want food, blankets and whatever's in your barn." },
    { "Deserters","Three hungry boys with muskets are standing in your corn. They don't want to fight. They want supper. They still have the muskets." },
    { "The militia","The county militia is camped on your best field. They'd like to be paid for protecting it." },
    { "A wagon and a flag","Soldiers with an empty wagon and a big flag want it to stop being empty." }
};
/* End comma spacing override */

void kid_line(char* text,const struct kid* k,const char* rest) { text[0]='\0';text_add(text,kid_names[k->name]);text_add(text,rest); }

void call_up(struct game* g,struct kid* k,int* ans) {
    struct event_info e;
    const char* options[3]={ "Let him go","","Hide him in the root cellar" };
    char text[EVENTTEXTLEN],money[60];
    int cost=bigger(2,town_dollars(14)),pick;
    labor_event(&e,"Called up",RED);
    kid_line(text,k," got a letter from the Army. He's ");text_add_int(text,kid_age(k,g->year));
    text_add(text," and they want him by Monday. Most of them come home. You can pay another man to go in his place.");
    money[0]='\0';text_add(money,"Pay for a substitute $");text_add_int(money,cost);options[1]=money;
    kid_in_event=k;pick=show_event(&e,text,options,3,ans);kid_in_event=NULL;
    if (pick==2&&g->money>=cost) {
        g->money-=cost;town_pay(JOBDRIFTERS,cost);book_add("A substitute soldier",-cost);standing_add(-3);
        kid_line(text,k," stays home. A man named Dale went instead. He seemed happy about it.");remember_home(text,GOLD);return;
    }
    if (pick==3&&rand_range(1,100)<=60) {
        k->friend.bond=smaller(k->friend.bond+1,5);standing_add(-4);
        kid_line(text,k," sat with the potatoes for two weeks. They stopped looking.");remember_home(text,GOLD);return;
    }
    if (pick==3) { standing_add(-10);kid_line(text,k," sneezed. They took him, and the whole town heard about the cellar."); }
    else if (pick==2) { kid_line(text,k," counted your money with you. It wasn't enough. He went."); }
    else { standing_add(5);kid_line(text,k," went off to war. He looked back twice."); }
    k->status=KIDWAR;k->left=g->year;
    remember_home(text,ORANGE);history_add(ORANGE,text);
}

/* the war's over, or he got sent home early */
void back_from_war(struct game* g,struct kid* k,int early,int* ans) {
    char text[EVENTTEXTLEN];
    int roll=rand_range(1,100);
    k->status=KIDHOME;k->left=g->year;
    if (early||roll<=22) {
        k->person.illness=ILLSHOT;k->person.sick_until=g->year+1;k->person.scar=1;
        kid_line(text,k," came home on a wagon with a bad leg and a good story. He can't do much for two harvests.");
    } else if (roll<=40) { k->person.mood=20;kid_line(text,k," is home. He sits on the porch at night and doesn't say why. Spend some time with him."); }
    else if (roll<=60) { g->money+=town_dollars(6);town_pay(JOBRICHFOLKS,-town_dollars(6));book_add("Army pay",town_dollars(6));kid_line(text,k," is home, with his Army pay and somebody else's boots."); }
    else { k->person.mood=85;kid_line(text,k," walked up the road and dropped his bag. He's home and he's hungry."); }
    remember_home(text,GREEN);kid_news(g,"Home from the war",GREEN,text,ans);
}

void war_supplies(struct game* g,int* ans) {
    struct event_info e;
    const struct taker *t=&taker_table[rand_range(0,TAKERS-1)];
    const char* options[4]={ "Give them corn (-6% harvest)","","Say you have nothing","Stand in the door with your rifle" };
    char money[60];
    int cost=bigger(2,town_dollars(7)),pick;
    labor_event(&e,t->title,RED);
    money[0]='\0';text_add(money,"Give them $");text_add_int(money,cost);options[1]=money;
    pick=show_event(&e,t->text,options,4,ans);
    if (pick==1) { labor.bonus-=6;standing_add(3);remember_home("They loaded up and one of them said thank you. -6% harvest.",ORANGE); }
    else if (pick==2&&g->money>=cost) { g->money-=cost;town_pay(JOBDRIFTERS,cost);book_add("War supplies",-cost);remember_home("They counted it twice and rode on.",GOLD); }
    else if (pick==4) {
        if (rand_range(1,100)<=38+gene_sum(&life.self,GENEMUSCLE)*4+hired_hands()*5) { standing_add(8);remember_home("Your workers came out and stood behind you. The men with guns remembered somewhere else to be.",GREEN); }
        else {
            life.self.illness=ILLSHOT;life.self.sick_until=g->year+1;life.self.scar=1;labor.bonus-=6;
            remember_home("They shot you in the arm and took the corn anyway. -6% harvest, and you can't work much for two years.",RED);
        }
    } else if (rand_range(1,100)<=40+gene_sum(&life.self,GENEWITS)*6) { remember_home("They looked at the empty shed you showed them. They didn't look at the other shed.",GREEN); }
    else { labor.bonus-=9;g->items.in_stock[ITEMMULE]=1;remember_home("They found it all, and then they took the good bucket too. -9% harvest.",RED); }
}

void war_year(struct game* g,int* ans) {
    int n,war=draft_war_going();
    char text[EVENTTEXTLEN];
    for (n=labor.kid_count-1;n>=0;n--) {
        struct kid *k=&labor.kids[n];
        if (k->status!=KIDWAR) { continue; }
        if (!war) { back_from_war(g,k,0,ans);outcome_show(ans);continue; }
        if (k->left==g->year) { continue; }
        if (rand_range(1,100)<=5) {
            kid_line(text,k," isn't coming home. An officer brought his hat and stood in the yard a long time.");
            remember_home(text,RED);kid_news(g,"A knock at the door",RED,text,ans);
            kin_dies(k->book,g->year,CAUSEWAR);
            remove_child(n);life.self.mood=bigger(life.self.mood-40,0);house.bond=smaller(house.bond+1,house.bond?5:0);
        } else if (rand_range(1,100)<=9) { back_from_war(g,k,1,ans); }
        else {
            kid_line(text,k," wrote from the war. ");text_add(text,letter_lines[rand_range(0,7)]);
            kid_news(g,"A letter from the war",CYAN,text,ans);
        }
        outcome_show(ans);
    }
    if (!war||farmer_age(g->year)<18) { return; }
    for (n=0;n<labor.kid_count;n++) {
        struct kid *k=&labor.kids[n];
        if (k->status!=KIDHOME||k->person.female||kid_age(k,g->year)<18||kid_age(k,g->year)>38) { continue; }
        /* they don't take somebody who can't see the other army */
        if (born_with(&k->person,BORNEYES)||born_with(&k->person,BORNFOOT)||born_with(&k->person,BORNCHEST)||born_with(&k->person,BORNDEAF)||born_with(&k->person,BORNBLOOD)) { continue; }
        if (rand_range(1,100)<=40) { call_up(g,k,ans);outcome_show(ans); }
    }
    if (!turn_events&&rand_range(1,100)<=45) { war_supplies(g,ans); }
}

#endif
