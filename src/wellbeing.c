#ifndef WELLBEING
#define WELLBEING

/*
Who's sick and how everybody feels. It all gets worked out after the harvest, so you see it at the Farmhouse and have the
whole year to do something about it: call the doctor, visit somebody, pay more, or hire enough people.
- Mood goes halfway to its goal every year. The goal comes from pay, how much they like you, their quirks, being sick,
  and how much of the work nobody else is doing.
- Unhappy people do less. After that workers run off, kids run away, and somebody furious might come at you with a gun.
*/

/* the parts of somebody's mood goal, so the hover box can list them. Returns the goal */
#define MOODPARTS 14
struct mood_part { const char* name;int value; };

int mood_goal(const struct crew_member* m,struct game* g,struct mood_part* parts,int* count) {
    int n=0,goal=50,i,staffed;
    const struct person *p=m?m->person:&life.self;
    int needed=hands_a_farm(&g->items)*10*count_farms(g->farms);
#define PART(label,number) if ((number)!=0) { parts[n].name=label;parts[n].value=(number);n++; }
    staffed=planned_coverage(needed,g->year+1,0);
    if (m==NULL) {
        int home=0;
        for (i=0;i<labor.kid_count;i++) { if (labor.kids[i].status==KIDHOME) { home++; } }
        PART("Marriage",house.married?(life.trust-2)*8:0);
        PART("Kids at home",smaller(home*4,12));
        PART("Your parents at home",life.roomers?(kin_at(life.roomers&1?kin.who[kin.self].father:kin.who[kin.self].mother)->bond-2)*3:0);
        PART("Things from the family",smaller(heirlooms_of(kin.self)*2,8));
        PART("Money trouble",g->money<0?-20:0);
        PART("Money in the bank",g->money>=town_dollars(300)?8:0);
    } else if (m->hand) {
        PART("Pay",keep_between((pay_steps[labor.pay]-100)*6/5,-30,24));
        PART("They like you",m->f->bond*6-6);
        PART("The bunkhouse",labor.bunkhouse?8:0);
        PART("Too much work",staffed<90?-smaller((90-staffed)/2,22):0);
    } else {
        PART("They like you",m->f->bond*8-4);
        PART("In school",kid_in_school(m->kid,g->year+1)?6:0);
        PART("Farm work so young",kid_age(m->kid,g->year+1)<13&&kid_tenths(m->kid,g->year+1)>3?-12:0);
        PART("Too much work",kid_age(m->kid,g->year+1)>=8&&staffed<90?-smaller((90-staffed)/4,10):0);
    }
    PART("Your personality",m?farmer_traits[labor.farmer].morale:0);
    PART("Their quirks",quirk_morale(p)*3);
    PART("The water",water_mood());
    PART("Lead in them",p->lead>=LEADTIRED?-p->lead/6:0);
    PART("Being sick",is_sick(p,g->year+1)?-15:0);
#undef PART
    for (i=0;i<n;i++) { goal+=parts[i].value; }
    *count=n;
    return keep_between(goal,0,100);
}

/* what the hover box over a mood says */
void mood_text(char* text,const struct crew_member* m,struct game* g) {
    struct mood_part parts[MOODPARTS];
    const struct person *p=m?m->person:&life.self;
    int count,n,goal=mood_goal(m,g,parts,&count);
    text[0]='\0';text_add_int(text,p->mood);text_add(text," of 100, heading for ");text_add_int(text,goal);text_add(text,". ");
    for (n=0;n<count;n++) {
        text_add(text,parts[n].name);text_add(text,parts[n].value>0?" +":" ");text_add_int(text,parts[n].value);text_add(text,". ");
    }
    if (p->mood<MOODLOW) { text_add(text,"Does 20% less work and could walk off."); }
    if (p->mood>=MOODHIGH) { text_add(text,"Does 10% more work."); }
}

int doctor_cost() { return bigger(1,town_dollars(law_on(LAWDOCTOR)||friend_doctor()?1:3)); }

/* somebody new might get sick. Clumsy people break things, and some of those are arms */
void maybe_sick(struct person* p,const char* name,int year) {
    int pick,n;
    char text[180];
    const int helps[ILLPICKS]={ HIDFLU,HIDAGUE,NOGENE,NOGENE,NOGENE,NOGENE,HIDLUNGS };
    if (is_sick(p,year+1)) { return; }
    if (rand_range(1,100)>bigger(7+(world.land.high==HIGHSWAMP?3:0)-(home_water(WATERSULFUR)>=45?1:0)+(year-p->born>50?5:0)+born_sick(p)-(law_on(LAWDOCTOR)?2:0)-(world.your_ideas&1)-(world.your_ideas>>11&1)+(world.your_ideas>>15&1),2)) { return; }
    pick=rand_range(1,100);
    for (n=0;n<ILLPICKS-1&&pick>illness_table[n].odds;n++) { pick-=illness_table[n].odds; }
    if (n==5&&year-p->born<40) { n=0; }
    /* some families hardly ever catch some things */
    if (rand_range(1,100)>catches(p,helps[n])) { return; }
    p->illness=n;p->sick_until=year+illness_table[n].years;
    text[0]='\0';text_add(text,name);text_add(text,": ");text_add(text,illness_table[n].name);text_add(text,". ");
    text_add(text,same_text(name,"You")?"You do ":"They do ");text_add_int(text,illness_table[n].left);text_add(text,same_text(name,"You")?"% of your":"% of their");text_add(text," usual work next harvest. Open Workers to call the doctor.");
    remember_home(text,ORANGE);
}

/* a furious worker with a gun. The year before, the news said they were furious */
void gun_event(struct game* g,int index,int* ans) {
    struct event_info e;
    const char* options[3]={ "Pay them what they ask","Talk to them","Run for the barn" };
    struct hand *hand=&roster.people[index];
    int pay=bigger(1,town_dollars(8)),pick,odds;
    char text[EVENTTEXTLEN],name[24];
    name[0]='\0';add_hand_name(name,hand->id);
    labor_event(&e,"A gun in the yard",RED);
    text[0]='\0';text_add(text,name);text_add(text," is standing in the yard with a rifle, yelling about their pay. They want $");
    text_add_int(text,pay);text_add(text," and a way out of the county. Somebody could get shot.");
    pick=show_event(&e,text,options,3,ans);
    if (pick==1&&g->money>=pay) {
        g->money-=pay;year_cost_add("Paid off a worker",pay);town_pay(JOBFARMHANDS,pay);
        copy_string(text,name);text_add(text," took the money and rode off.");
        release_hand(index);labor.quit+=10;remember_home(text,ORANGE);return;
    }
    odds=(pick==2)?35+hand->friend.bond*12+(labor.farmer==FARMERKIND||labor.farmer==FARMERJOLLY?20:0):60;
    if (rand_range(1,100)<=odds) {
        copy_string(text,name);
        if (pick==2) { text_add(text," put the rifle down and cried. They stayed.");hand->person.mood=45;hand->friend.bond=smaller(5,hand->friend.bond+1); }
        else { text_add(text," shot the barn door and ran off.");release_hand(index);labor.quit+=10; }
        remember_home(text,GOLD);return;
    }
    release_hand(index);labor.quit+=10;
    if (rand_range(1,100)<=12) {
        copy_string(text,name);text_add(text," shot you and ran. You didn't make it through the night.");
        remember_home(text,RED);history_add(RED,text);life.died_of=CAUSEGUN;inherit_farm(g,ans);return;
    }
    life.self.illness=ILLSHOT;life.self.sick_until=g->year+illness_table[ILLSHOT].years;
    copy_string(text,name);text_add(text," shot you in the leg and ran. You'll do 20% of your usual work for two harvests.");
    remember_home(text,RED);history_add(RED,text);
}

void wellbeing_year(struct game* g,int* ans) {
    struct mood_part parts[MOODPARTS];
    struct crew_member m;
    int row,count,n,old,mood_sum=0,hands=0;
    char text[200];
    maybe_sick(&life.self,"You",g->year);
    life.self.mood=keep_between((life.self.mood+mood_goal(NULL,g,parts,&count)+hidden_mood(&life.self))/2,0,100);
    for (row=0;crew_at(row,g->year,&m);row++) {
        if (m.away) { continue; }
        if (m.hand||kid_age(m.kid,g->year)>=5) { maybe_sick(m.person,m.name,g->year); }
        old=m.person->mood;
        m.person->mood=keep_between((old+mood_goal(&m,g,parts,&count)+hidden_mood(m.person))/2,0,100);
        if (old>=MOODAWFUL&&m.person->mood<MOODAWFUL&&m.hand) {
            text[0]='\0';text_add(text,m.name);text_add(text," is furious. Visit them or raise the pay before somebody does something stupid.");
            remember_home(text,RED);
        }
    }
    /* workers who run off in the night */
    for (n=roster.count-1;n>=0;n--) {
        struct hand *hand=&roster.people[n];
        int mood=hand->person.mood,odds;
        if (hand->away||hand->since==g->year||mood>=MOODLOW) { continue; }
        if (mood<MOODAWFUL&&rand_range(1,100)<=18) { gun_event(g,n,ans);outcome_show(ans);if (life.line_ended) { return; } continue; }
        odds=(MOODLOW-mood)*2+10;
        if (quirk_leave(&hand->person)>0) { odds*=2; }
        if (quirk_leave(&hand->person)<0) { odds/=2; }
        if (rand_range(1,100)>odds) { continue; }
        text[0]='\0';add_hand_name(text,hand->id);
        if (rand_range(1,3)==1&&g->money>town_dollars(4)) {
            old=bigger(1,town_dollars(2));g->money-=old;year_cost_add("Stolen",old);
            text_add(text," ran off in the night with $");text_add_int(text,old);text_add(text," from the kitchen.");
        } else { text_add(text,rand_range(0,1)?" quit. \"I've had enough of this place.\"":" ran off in the night. The bed was still made."); }
        release_hand(n);labor.quit+=10;remember_home(text,ORANGE);history_add(ORANGE,text);
    }
    /* and kids */
    for (n=0;n<labor.kid_count;n++) {
        struct kid *kid=&labor.kids[n];
        if (kid->status!=KIDHOME||kid_age(kid,g->year)<13||kid->person.mood>=MOODLOW||rand_range(1,100)>(MOODLOW-kid->person.mood)*2) { continue; }
        text[0]='\0';add_kid_name(text,kid);
        if (rand_range(0,1)) {
            text_add(text,"ran away. They got as far as the next town and came home hungry.");
            kid->person.mood=45;
        } else {
            kid->status=KIDGONE;kid->left=g->year;kid->place=0;
            text_add(text,"packed a bag, climbed out the window and never came back.");
        }
        remember_home(text,RED);history_add(RED,text);
    }
    /* the crew's morale is how the workers feel, on average */
    for (n=0;n<roster.count;n++) { if (!roster.people[n].away) { mood_sum+=roster.people[n].person.mood;hands++; } }
    if (hands) { labor.morale=(labor.morale+mood_sum/hands)/2; }
}

#endif
