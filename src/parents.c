#ifndef PARENTS
#define PARENTS

/*
Your father and mother, once you've left. Now and then one of them ends up alone, or old, or out of money, and wants to live
in your spare room or work for you. In the spare room they eat, do some of the work and have opinions. A father on the crew
is a worker like anybody else, and you pay him.
*/

int parent_book(int mother) { return mother?kin.who[kin.self].mother:kin.who[kin.self].father; }
int parent_gone(int mother) { return !kin_alive(parent_book(mother)); }

/* percent they say yes, if you're the one asking */
int parent_says(int mother,int work,int year) {
    int book=parent_book(mother),age=year-life.parent[mother].born,chance=kin_at(book)->bond*8+5;
    if (work) { return keep_between(chance+(kin_at(book)->money<15?25:0),10,75); }
    return keep_between(chance+(parent_gone(!mother)?40:0)+(age>=66?25:0)-(age<56?20:0),5,95);
}

void hire_dad(struct game* g) {
    struct person looking=life.applicant;
    int next=roster.next,ad=life.ad,id=kin_at(parent_book(0))->hand;
    while (id<0||name_taken(id)||cousin_with_id(id)>=0) { id=hand_for(0); }
    kin_at(parent_book(0))->hand=id;
    life.applicant=life.parent[0];roster.next=id;
    if (hire_hand(g->year)) { roster.people[roster.count-1].friend.bond=kin_at(parent_book(0))->bond;life.dad_hand=id+1;life.roomers&=~1; }
    life.applicant=looking;roster.next=next;life.ad=ad;
}

/* whoever's left comes along, so the two of them never live apart */
void parent_moves_in(struct game* g,int mother,char* text) {
    int both=!parent_gone(!mother)&&!(mother&&dad_works());
    life.roomers|=1<<mother;if (both) { life.roomers|=1<<!mother; }
    copy_string(text,both?"Your parents live":mother?"Your mother lives":"Your father lives");text_add(text," in your spare room now.");
    text_add(text,both?" They eat your food, and they help with the work.":mother?" She eats your food, and she helps with the work.":" He eats your food, and he helps with the work.");
    if (house.married&&rand_range(1,100)<=45) { life.trust=bigger(life.trust-1,0);text_add(text," Your wife says it's fine. She says it twice. -1 trust at home."); }
    history_add(GOLD,both?"Your parents moved in with you.":mother?"Your mother moved in with you.":"Your father moved in with you.");
    (void)g;
}

/* one of them shows up. Returns 1 if they did */
int parents_year(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3];
    char text[400],send[60];
    int mother=rand_range(0,1),n,book,age,alone,poor,chance,cost=bigger(3,town_dollars(12)),pick,job;
    for (n=0;n<2;n++) { if (parent_gone(n)) { life.roomers&=~(1<<n); } }
    if (life.dad_hand&&!dad_works()) { life.dad_hand=0; }
    if (parent_gone(mother)) { mother=!mother; }
    if (parent_gone(mother)||(life.roomers&(1<<mother))||(!mother&&dad_works())||g->year-life.asked_in<4||farmer_age(g->year)<18) { return 0; }
    book=parent_book(mother);age=g->year-life.parent[mother].born;alone=parent_gone(!mother);poor=kin.who[book].money<10;
    chance=2+(alone?14:0)+(age>=68?8:0)+(poor?5:0);
    if (rand_range(1,100)>chance) { return 0; }
    life.asked_in=g->year;
    job=!mother&&crew_space()&&age<PARENTWORKS&&rand_range(0,1);
    text[0]='\0';
    if (job) {
        text_add(text,"Your father is at the door with his own shovel. He's out of work. He says he'd rather work for you than for a stranger, and that you're holding yours wrong.");
        options[0]="Hire him";options[1]="Give him the spare room";options[2]="Say no";
    } else {
        if (alone) { text_add(text,mother?"Your mother has been alone since your father died. ":"Your father has been alone since your mother died. "); }
        else if (age>=68) { text_add(text,mother?"Your mother is ":"Your father is ");text_add_int(text,age);text_add(text,mother?" and fell on the ice last week. ":" and fell off his own roof last week. "); }
        else { text_add(text,"Your parents lost their house to the bank. "); }
        text_add(text,alone||age>=68?(mother?"She wants to come live with you. She already packed.":"He wants to come live with you. He already packed."):"They want to come live with you. They already packed.");
        copy_string(send,"Send money instead $");text_add_int(send,cost);
        options[0]=alone?(mother?"Give her the spare room":"Give him the spare room"):"Give them the spare room";options[1]=send;options[2]="Say no";
    }
    labor_event(&e,job?"Dad wants a job":"Room for one more",GOLD);
    pick=show_event(&e,text,options,3,ans);
    if (job&&pick==1) { hire_dad(g);history_add(GOLD,"Your father came to work for you.");outcome_say("Your father works for you now, and gets paid like everybody else. He's already told two of them how to do it."); }
    else if (pick==1||(job&&pick==2)) { parent_moves_in(g,mother,text);outcome_say(text); }
    else if (pick==2&&g->money>=cost) {
        g->money-=cost;year_cost_add("Money for your parents",cost);kin.who[book].money+=12;kin_bond(book,1);
        outcome_say(mother?"She wrote back to say thank you, and that you should eat more. +1 bond.":"He wrote back to say thank you, and that he'd have managed. +1 bond.");
    } else {
        kin_bond(book,-2);outcome_say(pick==2?"You don't have that much. It was an awkward talk. -2 bond.":mother?"She said she understood. She didn't. -2 bond.":"He said he understood. He didn't. -2 bond.");
    }
    return 1;
}

#endif
