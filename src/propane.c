#ifndef PROPANE
#define PROPANE

/*
Once in a long while you invent something. A jug of gasoline hisses at you, a chemist writes back, you catch the gas in a
steel bottle and then you try to drive to town on it. Every step is a year, and you can quit at any of them.
propane.step is what happens next: 1 the jug, 2 the letter, 3 the bottle, 4 the drive, 5 the oil company, 0 nothing.
*/

int propane_pay(struct game* g,int cost) {
    if (g->money<cost) { return 0; }
    g->money-=cost;town_pay(JOBBLACKSMITHS,cost);book_add("Propane car",-cost);
    return 1;
}
/* "Send him $6" */
void propane_option(char* text,const char* words,int cost) { copy_string(text,words);text_add(text," $");text_add_int(text,cost); }

void propane_jug(int* ans) {
    struct event_info e;
    const char* options[3]={ "Find out why","Pour it in the ditch","Tell your wife about it" };
    int pick;
    if (!house.married) { options[2]="Tell the dog about it"; }
    labor_event(&e,"The hissing jug",ORANGE);
    pick=show_event(&e,"You bought a jug of gasoline and left it in the warm shed. It's hissing. Every time you open it there's less gasoline, and the air over it burns blue.",options,3,ans);
    if (pick==2) { propane.step=0;remember_home("You poured the jug in the ditch. The frogs moved.",GRAY);return; }
    propane.step=2;propane.skill=pick==1?1:0;
    remember_home(pick==1?"Something in the gasoline keeps trying to leave. You wrote to a chemist.":house.married?"She said to write to a chemist and get it out of the shed. You did the first one.":"The dog left the shed. You took that seriously and wrote to a chemist.",CYAN);
}

void propane_letter(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "","Build one out of a milk can","Forget the whole thing" };
    char pay[60];
    int cost=bigger(3,town_dollars(8)),pick;
    propane_option(pay,"Order his steel bottle",cost);options[0]=pay;
    labor_event(&e,"A letter about gas",CYAN);
    pick=show_event(&e,"Professor Thistlewick wrote back, nine pages. There's a gas hiding in gasoline called propane. Squeeze it hard enough and it turns to water. Let it out and it's gas again. He sells a bottle that can hold it. He used to have eyebrows, he says.",options,3,ans);
    if (pick==3) { propane.step=0;remember_home("You lit the stove with the letter. It burned fine without propane.",GRAY);return; }
    propane.step=3;
    if (pick==1&&propane_pay(g,cost)) { propane.skill+=2;remember_home("A steel bottle came on the train. It weighs as much as a calf.",GREEN);return; }
    if (rand_range(1,100)<=35+gene_sum(&life.self,GENEWITS)*8) { propane.skill+=1;remember_home("The milk can held. You're as surprised as anybody.",GREEN);return; }
    life.self.scar=1;labor.bonus-=4;
    remember_home("The milk can went through the roof and landed in the next county. You have a new scar and a better idea of what not to do. -4% harvest.",RED);
}

void propane_bottle(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "","Hook it to the kitchen stove","Sell the bottle for scrap" };
    char pay[60];
    int own=freight.team==TEAMMOTOR,cost=bigger(4,town_dollars(own?6:30)),pick;
    propane_option(pay,own?"Put it on your motor wagon":"Buy a worn-out car for it",cost);options[0]=pay;
    labor_event(&e,"The steel bottle",YELLOW);
    pick=show_event(&e,"You caught it. There's a bottle of propane on the workbench, and it's just sitting there being cold. It burns clean, with no smoke at all. An engine wouldn't know the difference. Probably.",options,3,ans);
    if (pick==1&&propane_pay(g,cost)) { propane.step=4;remember_home("You spent the winter under a car with a hose, a bottle and a lot of string.",CYAN);return; }
    if (pick==1) { remember_home("You couldn't pay for it this year. The bottle can wait.",GRAY);return; }
    propane.step=0;
    if (pick==2) { life.self.mood=smaller(100,life.self.mood+15);standing_add(6);remember_home("You have the only stove in the county with a blue flame. People come over to watch soup.",GREEN);return; }
    g->money+=town_dollars(3);town_pay(JOBBLACKSMITHS,-town_dollars(3));book_add("Scrap",town_dollars(3));
    remember_home("The blacksmith took the bottle. He asked what it was for and you said nothing.",GRAY);
}

void propane_drive(int* ans) {
    struct event_info e;
    const char* options[3]={ "Drive it to town","Work on it one more year","Give up" };
    int pick;
    labor_event(&e,"The propane car",GREEN);
    pick=show_event(&e,propane.tries?"It's running again. It sounds like a goose in a barrel, but a happy one. The whole town heard about last time and they brought chairs.":
        "It's a car with a steel bottle tied on the back. No smoke comes out. Your neighbors are standing behind a wall. Town is four miles away.",options,3,ans);
    if (pick==3) { propane.step=0;remember_home("The chickens live in the car now. They like it.",GRAY);return; }
    if (pick==2) { propane.skill++;labor.bonus-=3;remember_home("You tightened everything and then loosened half of it. -3% harvest, and it'll go better next year.",CYAN);return; }
    propane.tries++;
    if (rand_range(1,100)<=25+propane.skill*13+gene_sum(&life.self,GENEWITS)*4+propane.tries*6) {
        propane.step=5;propane.works=1;freight.team=TEAMMOTOR;
        standing_add(15);life.self.mood=100;
        remember_home("You drove to town and back on propane! Nobody has ever done that before. The paper spelled your name wrong. Your car hauls the harvest now, and the fuel costs half.",GOLD);
        return;
    }
    if (rand_range(1,3)==1) { life.self.scar=1;labor.bonus-=5;remember_home("It got to the bridge and caught fire. You got out and the creek did the rest. -5% harvest while you heal up.",RED); }
    else { remember_home("It went forty feet, sneezed and rolled into the pond. You know what you did wrong. You'll try again next year.",ORANGE); }
    propane.skill++;
}

void propane_offer(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "","Build them yourself in the barn","Tell everybody how it works" };
    char pay[60];
    int price=town_dollars(rand_range(180,320)),pick;
    propane_option(pay,"Sell him the idea for",price);options[0]=pay;propane.step=0;
    labor_event(&e,"The oil company",GOLD);
    pick=show_event(&e,"A man from an oil company walks around your car three times. They've been throwing propane away because they didn't know what it was for. He'd like to buy the idea, and he'd like you to stop telling people about it.",options,3,ans);
    if (pick==1) { g->money+=price;town_pay(JOBRICHFOLKS,-price);book_add("Propane idea",price);remember_home("You sold it. He burned nothing on the way out, which was a little sad.",GOLD); }
    else if (pick==2) { propane.kits=1;remember_home("There's a sign on the barn now. You put propane in other people's cars, a few a year.",GREEN); }
    else { standing_add(25);kin_log(g->year,GOLD,"@ built a car that ran on propane and told everybody how, for nothing.",kin.self,0,0);remember_home("You nailed the drawings to the church door. By spring there were four of them, and one of them worked. Everybody in town likes you a lot.",GOLD); }
}

void propane_year(struct game* g,int* ans) {
    int amount;
    if (propane.kits) {
        amount=town_dollars(rand_range(8,26));
        g->money+=amount;town_pay(JOBRICHFOLKS,-amount);book_add("Propane cars",amount);
    }
    if (!propane.step||turn_events||g->year<propane.when||farmer_age(g->year)<18) { return; }
    propane.when=g->year+1;
    switch (propane.step) {
        case 1: { propane_jug(ans);break; }
        case 2: { propane_letter(g,ans);break; }
        case 3: { propane_bottle(g,ans);break; }
        case 4: { propane_drive(ans);break; }
        case 5: { propane_offer(g,ans);break; }
    }
}

#endif
