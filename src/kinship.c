#ifndef KINSHIP
#define KINSHIP

void mind_heir();

/* The roll belongs to the household, not to a menu. Remember the parent
   at conception even if a worker later leaves, is drafted or retires. */
void expect_baby(int year) {
    int i,n=0,possible[CREWCAP];
    struct person* parent=&life.self;
    for (i=0;i<roster.count;i++) {
        struct hand* h=&roster.people[i];
        if (!h->away&&!h->person.female&&year-h->person.born>=18) { possible[n++]=i; }
    }
    if (n&&rand_range(1,1000)<=(life.trust<=1?12:3)) {
        parent=&roster.people[possible[rand_range(0,n-1)]].person;
    }
    life.other_man=parent==&life.self?0:year+1;
    life.other_parent[0]=parent->side[0];life.other_parent[1]=parent->side[1];
    life.other_gene[0]=parent->gene[0];life.other_gene[1]=parent->gene[1];
    life.other_hidden[0]=parent->hidden[0];life.other_hidden[1]=parent->hidden[1];
    labor.baby_due=year+1;
    add_early_news("A baby is on the way!");
}

void your_wedding(struct game* g,int* ans);
void remember_home(const char* text,unsigned int color) {
    history_add(color,text);add_early_news(text);
}
/* cause is a spot in cause_words, or 0 when she was just old */
void lose_wife(struct game* g,int cause,int* ans) {
    int i=house.partner;
    char text[200];
    text[0]='\0';text_add(text,local_name(i));
    if (!cause||cause==CAUSEBIRTH) { text_add(text,cause?" died soon after the delivery. No one knows why.":" died in her sleep. The house feels very quiet."); }
    else { text_add(text," died ");text_add(text,cause_words[cause]);text_add(text,". The house feels very quiet."); }
    remember_home(text,ORANGE);kid_news(g,"A death in the family",ORANGE,text,ans);
    kin_dies(life.town[i].book,g->year,cause?cause:CAUSEAGE);
    life.widowed=1;life.trust=0;house.married=0;house.bond=0;
    labor.baby_due=0;
    new_contact(i,g->year,(life.town[i].name+3)%12);
}

/* one baby for your house. twin is the one that came first, or -1. Returns its spot, or -1 if it didn't make it */
int born_at_home(struct game* g,struct person* father,struct person* mother,int twin) {
    int slot=add_kid(g->year);
    struct kid* kid;
    if (slot<0) { return -1; }
    kid=&labor.kids[slot];
    /* a third of twins are the same baby twice */
    if (twin>=0&&labor.kids[twin].name%2==kid->name%2&&rand_range(1,3)==1) { kid->person=labor.kids[twin].person;kid->person.mark=roll_mark(); }
    else { inherit_person(&kid->person,father,mother,g->year,kid->name%2); }
    kid->person.origin=life.self.origin; /* they get your name, whoever's they are */
    kid->trait=born_personality(&kid->person);
    if (pregnancy_loss(mother,&kid->person)) { labor.kid_count--;return -1; }
    return slot;
}

void welcome_baby(struct game* g,int* ans) {
    struct person* mother=&life.town[house.partner].person;
    struct person parent=life.self;
    char text[260];
    int slot,second=-1,twins=rand_range(1,1000)<=twin_odds(mother);
    labor.baby_due=0;
    if (!crew_space()||labor.kid_count>=MAXKIDS) { return; }
    if (crew_space()<2||labor.kid_count+1>=MAXKIDS) { twins=0; } /* only when there's room for both */
    if (life.other_parent[0]||life.other_parent[1]) {
        parent.side[0]=life.other_parent[0];parent.side[1]=life.other_parent[1];
        parent.gene[0]=life.other_gene[0];parent.gene[1]=life.other_gene[1];
        parent.hidden[0]=life.other_hidden[0];parent.hidden[1]=life.other_hidden[1];
    }
    life.other_parent[0]=life.other_parent[1]=0;
    slot=born_at_home(g,&parent,mother,-1);
    if (twins) { second=born_at_home(g,&parent,mother,slot); }
    if (slot<0) { slot=second;second=-1; }
    if (slot<0) {
        copy_string(text,"The baby did not survive the night. Nobody could tell the family why.");
        remember_home(text,ORANGE);kid_news(g,"A loss at home",ORANGE,text,ans);
    } else if (second>=0) {
        copy_string(text,"Twins! You named them ");text_add(text,kid_names[labor.kids[slot].name]);text_add(text," and ");text_add(text,kid_names[labor.kids[second].name]);
        text_add(text,labor.kids[slot].person.hidden[0]==labor.kids[second].person.hidden[0]&&labor.kids[slot].person.side[1]==labor.kids[second].person.side[1]?". Nobody can tell them apart, and they know it.":". They don't look alike at all.");
        remember_home(text,GOLD);kid_news(g,"New Baby",GOLD,text,ans);
    } else {
        copy_string(text,labor.kids[slot].person.female?"A daughter was born! You named her ":"A son was born! You named him ");
        text_add(text,kid_names[labor.kids[slot].name]);text_add(text,".");
        if (twins) { text_add(text," There were two. The other one didn't live."); }
        remember_home(text,GOLD);kid_news(g,"New Baby",GOLD,text,ans);
    }
    if (rand_range(1,1000)<=(mother_age(g->year)>=38?18:7)) { lose_wife(g,CAUSEBIRTH,ans); }
}

/* Resolve a duel as a simultaneous three-way choice. A tell is usually
   reliable. The player can always settle without risking an injury. */
int showdown(struct game* g,int* ans) {
    const char* moves[]={ "Settle and pay support","Draw  (beats Feint)","Feint  (beats Wait)","Wait  (beats Draw)" };
    const char* signs[]={ "Draw","Feint","Wait" };
    struct event_info event;
    int guess=rand_range(0,2),move=rand_range(1,100)<=70?guess:(guess+rand_range(1,2))%3,pick;
    char text[260];
    labor_event(&event,"High noon",ORANGE);
    copy_string(text,"Her father calls you out behind the mill. The barkeep thinks he'll choose ");
    text_add(text,signs[guess]);text_add(text,". Win and he backs down. Tie and pay support. Lose and you also lose 12% of this harvest.");
    pick=show_event(&event,text,moves,4,ans)-2;
    if (pick<0) { return 1; }
    if ((pick+1)%3==move) {
        remember_home("You won the showdown. Her family refuses your money.",GOLD);return 0;
    }
    if (pick==move) { remember_home("A standoff. The sheriff made you agree to support.",ORANGE);return 1; }
    life.self.scar=1;labor.bonus-=12;
    remember_home("You were wounded at the mill. -12% harvest and support due.",RED);return 1;
}

void tavern_baby(struct game* g,int* ans) {
    int i=life.pending,pick,can_marry;
    struct contact* c;
    struct event_info event;
    const char* options[3]={ "Agree to support","Refuse and face her father","Agree to a hurried wedding" };
    char text[280];
    if (i<0) { return; }
    life.pending=NOPERSON;
    c=&life.town[i];
    if (house.married&&house.partner==i) {
        if (!labor.baby_due&&crew_space()&&labor.kid_count<MAXKIDS) { welcome_baby(g,ans); }
        return;
    }
    c->child_name=family_name(c->person.origin);
    inherit_person(&c->child,&life.self,&c->person,g->year,c->child_name%2);
    c->child.origin=c->person.origin; /* this one grows up at her house */
    if (pregnancy_loss(&c->person,&c->child)) {
        kid_news(g,"A letter from town",ORANGE,"The baby did not survive. Nobody knows why.",ans);return;
    }
    can_marry=!house.married&&crew_space()&&labor.kid_count<MAXKIDS;
    text[0]='\0';
    if (c->person.origin==FRENCH) { text_add(text,"\"Il faut penser au bien de notre enfant. Tu vas nous aider ?\"\n"); }
    text_add(text,local_name(i));text_add(text," brought your ");
    text_add(text,c->child.female?"daughter ":"son ");text_add(text,kid_names[c->child_name]);
    text_add(text," to the farm. She asks for $");text_add_int(text,bigger(1,town_dollars(3)));
    text_add(text," a year at today's prices until age 18.");
    if (can_marry) { text_add(text," Her father insists on a wedding. She'll agree if you do."); }
    else { text_add(text," Her father is waiting outside."); }
    if (house.married) { life.trust=0;house.bond=1;life.town[house.partner].bond=1; }
    labor_event(&event,"A knock at the door",GOLD);
    pick=show_event(&event,text,options,can_marry?3:2,ans);
    if (pick==3) {
        int slot=add_kid(g->year);
        labor.kids[slot].name=c->child_name;labor.kids[slot].person=c->child;labor.kids[slot].trait=born_personality(&c->child);
        marry_contact(i);remember_home("A hurried wedding. Mother and baby moved to the farm.",GOLD);your_wedding(g,ans);
    } else {
        c->support_start=g->year;c->pay_support=pick==1||showdown(g,ans);
        if (!house.married&&house.partner==i) { house.bond=0;c->bond=0; }
        text[0]='\0';text_add(text,kid_names[c->child_name]);text_add(text," lives in town with ");text_add(text,local_name(i));
        text_add(text,".");remember_home(text,ORANGE);
    }
}
void pay_support(struct game* g) {
    int due=support_bill(g->year);
    if (due) {
        g->money-=due;year_cost_add("Child support",due);town_pay(JOBFARMHANDS,due);
    }
}

const char* suitors[]={ "Albert","Frank","George","Roy","James","Henry",
    "Hans","Ludwig","Wilhelm","Otto","Jakob","Ernst",
    "Patrick","Michael","Seamus","Brendan","Cormac","Owen",
    "Henri","Marcel","Pierre","Jean","Louis","Jules"};
int courtship(struct game* g,struct kid* k,int* ans) {
    struct event_info e;
    const char* options[]={ "Invite them to supper","Let her decide","Object to the match" };
    char text[260];
    int choice;
    if (k->kin||!k->person.female||kid_age(k,g->year)<18||k->suitor<0) { return 0; }
    if (k->suitor>0) {
        if (g->year<=k->asked) { return 0; }
        text[0]='\0';add_kid_name(text,k);
        if (rand_range(1,100)<=55) {
            k->status=KIDGONE;k->left=g->year;k->place=1;
            kin_moves_out(k->book,g->year,suitors[k->suitor-1],(k->suitor-1)/6);
            text_add(text,"married ");text_add(text,suitors[k->suitor-1]);text_add(text," and moved down the road.");
        } else { text_add(text,"called off the match and came home for harvest."); }
        k->suitor=-1;remember_home(text,GOLD);kid_news(g,"News of your daughter",GOLD,text,ans);return 1;
    }
    if (rand_range(1,100)>35) { return 0; }
    k->suitor=town_origin(g->year)*6+1+rand_range(0,5);k->asked=g->year;
    text[0]='\0';
    if (k->suitor>18) { text_add(text,"\"Monsieur, puis-je inviter votre fille au bal dimanche ?\"\n"); }
    text_add(text,suitors[k->suitor-1]);text_add(text," asks to court your daughter ");
    text_add(text,kid_names[k->name]);text_add(text,". She's interested, but wants to hear what you think.");
    labor_event(&e,"A Sunday caller",GOLD);kid_in_event=k;
    choice=show_event(&e,text,options,3,ans);kid_in_event=NULL;
    if (choice==3) { k->suitor=-1;remember(&k->friend,g->year,MEMOBJECT,-1); }
    else { remember(&k->friend,g->year,MEMCOURT,choice==1?1:2); }
    return 1;
}

struct heir_option { int name,index;struct person* person; };
int select_heir(struct game* g,struct heir_option* sons,int count,int* ans);

int final_year_of_life(const struct person* p,int year) {
    int age=body_age(p,year);
    if (age<55) { return 0; }
    return age>=90||rand_range(1,1000)<=(age<65?12:age<75?42:age<83?110:240);
}

void remove_child(int idx) {
    int j;
    for (j=idx+1;j<labor.kid_count;j++) { labor.kids[j-1]=labor.kids[j]; }
    labor.kid_count--;
}

int list_sons(struct heir_option* sons) {
    int n=0,i;
    for (i=0;i<labor.kid_count;i++) {
        struct kid* k=&labor.kids[i];
        if (k->kin||k->person.female) { continue; }
        sons[n].index=i;sons[n].person=&k->person;sons[n++].name=k->name;
    }
    for (i=0;i<LOCALS;i++) {
        struct contact* c=&life.town[i];
        if (!c->support_start||c->child.female) { continue; }
        sons[n].index=-1-i;sons[n].person=&c->child;sons[n++].name=c->child_name;
    }
    return n;
}

void inherit_farm(struct game* g,int* ans) {
    struct heir_option sons[CREWCAP+LOCALS];
    struct person old=life.self,mother;
    int count=list_sons(sons),i,pick,was=kin.self,widow=house.married;
    char text[160];
    text[0]='\0';text_add(text,life.heir<0?"The first farmer":farmer_name());
    text_add(text," died at age ");text_add_int(text,farmer_age(g->year));text_add(text,".");
    remember_home(text,ORANGE);
    kin_sync(g->year);kin_dies(was,g->year,life.died_of?life.died_of:CAUSEAGE);life.died_of=0;
    if (!count) { life.line_ended=1;return; }
    pick=select_heir(g,sons,count,ans);
    /* everybody moves up a spot on the tree. Your brothers and sisters are the new farmer's aunts and uncles */
    mother=sons[pick].index>=0?life.wife:life.town[-1-sons[pick].index].person;
    inherit_person(&life.uncle,&life.parent[0],&life.parent[1],old.born+2,0);
    if (kin.funeral) { kin_divide(kin.funeral,g->year); }
    kin.self=sons[pick].index>=0?labor.kids[sons[pick].index].book:life.town[-1-sons[pick].index].child_book;
    kin.funeral=life.farm_from=was;
    life.self=*sons[pick].person;life.parent[0]=old;life.parent[1]=mother;life.wife=mother;life.heir=sons[pick].name;life.generation++;mind_heir();
    if (sons[pick].index>=0) { remove_child(sons[pick].index); }
    for (i=labor.kid_count-1;i>=0;i--) {
        struct kid* k=&labor.kids[i];
        if (k->status==KIDGONE) { remove_child(i);continue; }
        k->kin=1;k->suitor=0;
    }
    for (i=0;i<LOCALS;i++) { new_contact(i,g->year,(life.town[i].name+3)%12); }
    life.last_outing=0;life.trust=3;life.widowed=0;life.pending=NOPERSON;
    life.dad=0;life.dad_hand=0;life.asked_in=0;
    /* his widow stays right where she is */
    life.roomers=widow&&kin_alive(kin.who[kin.self].mother)&&kin.who[was].spouse==kin.who[kin.self].mother?2:0;
    house.partner=house.married=house.bond=0;
    /* their cousins are other people. The ones who work here stay as workers */
    kin_sync(g->year);
    for (i=0;i<COUSINS;i++) { if (hand_index(life.cousins[i].id)<0) { kin_at(life.cousins[i].book)->live=LIVEFAR; } }
    for (i=0;i<COUSINS;i++) { life.cousins[i].id=-1; }
    for (i=0;i<COUSINS;i++) { new_cousin(i,g->year); }
    labor.baby_due=labor.farmer=rand_range(0,FARMERTRAITS-1);
    text[0]='\0';text_add(text,farmer_name());text_add(text," inherited the farm.");
    if (farmer_age(g->year)<18) { text_add(text," A caretaker helps until age 18."); }
    remember_home(text,GOLD);gui_basic_utils(g->money,g->year);
}

/* cousins come through town now and then, and more when you write to them */
void cousin_night(struct game* g,int at,int* ans);
void cousins_year(struct game* g,int* ans) {
    int i;
    char text[170];
    for (i=0;i<COUSINS;i++) {
        struct cousin* c=&life.cousins[i];
        if (hand_index(c->id)>=0) { continue; }
        if (g->year-c->person.born>=58) { new_cousin(i,g->year);continue; }
        c->here=0;
        if (rand_range(1,100)>(c->wrote==g->year-1&&c->wrote?75:14+c->bond*3)) { continue; }
        c->here=g->year;
        text[0]='\0';text_add(text,"Your cousin ");add_hand_name(text,c->id);
        text_add(text,c->person.female?" is staying at the boarding house in town. Meet her under You & family.":" is staying at the boarding house in town. Meet him under You & family.");
        remember_home(text,GOLD);
        cousin_night(g,i,ans);
    }
}

void people_year(struct game* g,int* ans) {
    int i,age,rested=1;
    char text[170];
    kin_year(g->year);
    for (i=roster.count-1;i>=0;i--) {
        struct hand* h=&roster.people[i];
        if (h->away) { continue; }
        if (g->year-h->person.born>=68) {
            text[0]='\0';add_hand_name(text,h->id);text_add(text," retired after ");
            text_add_int(text,g->year-h->since);text_add(text," years on your farm.");
            release_hand(i);remember_home(text,GOLD);
        } else if (rested&&poor_sleep(&h->person)&&rand_range(1,100)<=20) {
            text[0]='\0';add_hand_name(text,h->id);text_add(text," slept poorly. -2% this harvest.");
            labor.bonus-=2;rested=0;remember_home(text,ORANGE);
        }
    }
    if (g->year-life.applicant.born>=55) {
        roster.next=next_hand_id(roster.next);
        new_applicant(roster.next,g->year);
    }
    if (poor_sleep(&life.self)&&rand_range(1,100)<=18) {
        labor.bonus-=2;remember_home("A sleepless night. -2% this harvest.",ORANGE);
    }
    /* This tiny domestic detail never changes work, money or relationships. */
    if (rand_range(1,3000)==1) {
        add_early_news(copies(&life.self,WAXBIT)?"You noticed a little sticky earwax on the washcloth.":"A fleck of dry earwax fell on your collar.");
    }
    for (i=0;i<LOCALS;i++) {
        struct contact* c=&life.town[i];
        if (c->support_start&&final_year_of_life(&c->child,g->year)) {
            text[0]='\0';text_add(text,kid_names[c->child_name]);text_add(text," died in town.");
            remember_home(text,ORANGE);kin_dies(c->child_book,g->year,CAUSEAGE);c->support_start=0;c->pay_support=0;
        }
        if (c->support_start||life.pending==i||(house.bond&&house.partner==i)) { continue; }
        if (g->year-c->person.born>=50) { new_contact(i,g->year,(c->name+3)%12); }
    }
    for (i=labor.kid_count-1;i>=0;i--) {
        if (final_year_of_life(&labor.kids[i].person,g->year)) {
            text[0]='\0';add_kid_name(text,&labor.kids[i]);text_add(text,"passed away.");
            remember_home(text,ORANGE);kin_dies(labor.kids[i].book,g->year,CAUSEAGE);remove_child(i);
        }
    }
    if (house.bond&&final_year_of_life(&life.town[house.partner].person,g->year)) {
        if (house.married) { lose_wife(g,0,ans); }
        else {
            i=house.partner;house.bond=0;
            remember_home("The person you were courting passed away.",ORANGE);
            new_contact(i,g->year,(life.town[i].name+3)%12);
        }
    }
    cousins_year(g,ans);
    age=farmer_age(g->year);
    if (age==18&&life.generation) { remember_home("You turned 18. The farm is yours to run.",GOLD); }
    if (final_year_of_life(&life.self,g->year)) { inherit_farm(g,ans); }
}
#endif
