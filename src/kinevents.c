#ifndef KINEVENTS
#define KINEVENTS

/*
Weddings, funerals and family trouble. A wedding or a funeral is a room full of people like the tavern is: you have time for a
few things, and everybody there knows something. Family trouble comes to you.
*/

int courting_spot(void);

/* ─── what people tell you ──────────────────────────────────────── */

#define HEARDMAX 5
#define HEARDLEN 170
char heard[HEARDMAX][HEARDLEN];
unsigned int heard_color[HEARDMAX];
int heard_count=0;

void hear(const char* text,unsigned int color) {
    int n;
    if (heard_count==HEARDMAX) { for (n=1;n<HEARDMAX;n++) { copy_string(heard[n-1],heard[n]);heard_color[n-1]=heard_color[n]; } heard_count--; }
    for (n=0;text[n]&&n<HEARDLEN-1;n++) { heard[heard_count][n]=text[n]; }
    heard[heard_count][n]='\0';heard_color[heard_count++]=color;
    history_add(color,text);town_note[0]='\0';
}

/* somebody else's secret, if there's one you don't know yet. Whoever tells you doesn't tell you their own */
int hear_secret(int teller) {
    int n,list[RELATIVES],count=0;
    char text[300];
    for (n=1;n<=kin.count;n++) { if (kin_alive(n)&&n!=teller&&n!=kin.self&&kin.who[n].secret&&!kin.who[n].known&&kin_close(n)>=2) { list[count++]=n; } }
    if (!count) { return 0; }
    n=list[rand_range(0,count-1)];
    kin.who[n].known=1;
    text[0]='\0';kin_story(text,"Between us, about your ~ @: ",n,0,0);
    kin_story(text,secret_table[kin.who[n].secret].text,n,0,secret_money(n));
    hear(text,MAGENTA);
    return 1;
}
void hear_grudge(int about) {
    char text[300];
    int n,k;
    for (n=0;n<kin.count;n++) {
        k=(about+n)%kin.count+1;
        if (!kin_alive(k)||!kin.who[k].grudge||kin_close(k)<2) { continue; }
        text[0]='\0';kin_story(text,grudge_table[kin.who[k].why],k,kin.who[k].grudge,0);
        if (text[0]>='a'&&text[0]<='z') { text[0]-=32; }
        hear(text,ORANGE);return;
    }
    hear("Everybody in the family is getting along. It's making people nervous.",GREEN);
}
void hear_story(int teller,int year) {
    char text[300];
    int n,tries;
    struct kin_line *line;
    for (tries=0;tries<30;tries++) {
        n=rand_range(0,kin.log_count-1);line=kin_line_at(n);
        if (line->year<year-90||(tries<20&&line->year>year-15)) { continue; }
        text[0]='\0';text_add_int(text,line->year);text_add(text,": ");text_add(text,line->text);
        hear(text,CYAN);return;
    }
    hear(legend_table[(teller+year)%LEGENDS],CYAN);
}
/* something true about money. Whoever's asking at a wedding gets it a year before the paper has it */
void hear_prices(struct game* g) {
    char text[300];
    struct crop *c,*best=NULL;
    struct bank *bank=&g->market->county.bank;
    int kind=rand_range(0,4),good,rain;
    text[0]='\0';
    if (kind==0) {
        text_add(text,barn.land_push>4?"\"Land's going up and everybody's buying. That's when I'd sell.\" ":barn.land_push<-4?"\"Land's falling. My brother bought at the top. He cries in the barn.\" ":"\"Land isn't going anywhere this year.\" ");
        text_add(text,"It costs ");text_add_int(text,barn.land);text_add(text,"% of normal.");
    } else if (kind==1) {
        rain=weather.next_enso;
        text_add(text,rain>=ENSOON?"\"The sea's warm down in Peru. Next year's wet down South.\"":rain<=-ENSOON?"\"A sailor told me the sea's cold. Watch the Plains dry up next year.\"":"\"The sailors say the sea is just the sea. An ordinary year coming.\"");
    } else if (kind==2) {
        for (c=g->crops;c!=NULL;c=c->next_crop) { good=good_for_crop(c);if (good!=NOGOOD&&(best==NULL||c->price*100/bigger(normal_price(good),1)>best->price*100/bigger(normal_price(good_for_crop(best)),1))) { best=c; } }
        if (best==NULL) { return; }
        text_add(text,"\"If I had a field right now it'd be all ");text_add(text,best->name);text_add(text,".\" It pays ");
        text_add_int(text,best->price*100/bigger(normal_price(good_for_crop(best)),1));text_add(text,"% of normal.");
    } else if (kind==3) {
        text_add(text,bank->eco.count&&bank->eco.flipped[0]?"\"Short loans cost more than long ones. My uncle says that's how it always starts.\"":bank->confidence<80?"\"I'd take my money out of that bank. I did. It's in a boot.\"":"\"The bank's fine. The banker bought his wife a hat.\"");
        text_add(text," Loans are at ");text_add_tenths(text,bank->rate);text_add(text,"%.");
    } else {
        text_add(text,nation.tension>=60?"\"There'll be a war. Buy cotton and hide your sons.\"":nation.tension>=30?"\"They're yelling at each other in Washington again.\"":"\"It's quiet out there. Quiet is good for wheat.\"");
        text_add(text," The tariff is ");text_add_int(text,nation.tariff);text_add(text,"%.");
    }
    hear(text,GOLD);
}

/* ─── who's there ───────────────────────────────────────────────── */

#define GUESTS 5
#define GUESTKIN 0
#define GUESTTOWN 1
#define GUESTWOMAN 2
struct guest { int kind,at,talked; }; /* at is a spot in the book, in the town or in life.town */

const struct person* guest_person(const struct guest* t) { return t->kind==GUESTKIN?&kin.who[t->at].person:t->kind==GUESTTOWN?&town.who[t->at].person:&life.town[t->at].person; }
void guest_name(char* text,const struct guest* t) {
    if (t->kind==GUESTKIN) { kin_full(text,t->at); } else if (t->kind==GUESTTOWN) { add_resident(text,t->at); } else { text_add(text,local_name(t->at)); }
}
int guest_bond(const struct guest* t) { return t->kind==GUESTKIN?kin.who[t->at].bond:t->kind==GUESTTOWN?town.who[t->at].bond:life.town[t->at].bond; }

/* one of the four cousins who could still say yes: a grown woman, not married, and so are you */
int cousin_free(int book,int year) {
    int n;
    struct relative *r=kin_at(book);
    if (!book||!kin_alive(book)||!r->person.female||kin_age(book,year)<18||kin_age(book,year)>42||farmer_age(year)<18||house.married) { return NOPERSON; }
    if (r->spouse&&kin_alive(r->spouse)) { return NOPERSON; }
    for (n=0;n<COUSINS;n++) { if (life.cousins[n].book==book&&hand_index(life.cousins[n].id)<0) { return n; } }
    return NOPERSON;
}

int guest_list(struct game* g,const struct party* p,struct guest* list) {
    int n,k,i,count=0,tries,old=life.farm_from&&life.farm_from==p->a,want=old?GUESTS-1:p->a?3:1,close,best;
    for (;count<want;) {
        best=0;close=1;
        for (n=1;n<=kin.count;n++) {
            if (!kin_alive(n)||n==kin.self||n==p->a||n==p->b||kin_age(n,g->year)<14) { continue; }
            if (house.married&&life.town[house.partner].book==n) { continue; }
            for (i=0;i<count&&list[i].at!=n;i++) { }
            if (i<count) { continue; }
            k=kin_close(n)+rand_range(0,6)+(kin.who[n].grudge==kin.self?3:0);
            /* his own children come before anybody */
            if (old&&kin.who[n].father==p->a) { k+=20; }
            if (k>close) { close=k;best=n; }
        }
        if (!best) { break; }
        list[count].kind=GUESTKIN;list[count].talked=0;list[count++].at=best;
    }
    /* the family's kids, and if there aren't any, somebody else's */
    for (tries=p->a&&house.married&&!old?2:1;tries>0&&count<GUESTS;tries--) {
        best=0;close=1;
        for (n=1;n<=kin.count;n++) {
            if (!kin_alive(n)||kin_age(n,g->year)<4||kin_age(n,g->year)>=14||n==kin.self) { continue; }
            for (i=0;i<count&&list[i].at!=n;i++) { }
            if (i<count) { continue; }
            k=kin_close(n)+rand_range(0,6);
            if (k>close) { close=k;best=n; }
        }
        list[count].kind=GUESTKIN;list[count].talked=0;
        if (best) { list[count++].at=best;continue; }
        k=rand_range(0,TOWNSPOTS-1);
        for (n=0;n<TOWNSPOTS;n++) {
            i=(k+n)%TOWNSPOTS;
            if (town.who[i].used&&resident_age(i,g->year)>=4&&resident_age(i,g->year)<14) { list[count].kind=GUESTTOWN;list[count++].at=i;break; }
        }
        break;
    }
    /* somebody to dance with. Nobody brings a date to a funeral */
    if (p->kind==PARTYWEDDING&&farmer_age(g->year)>=18&&!house.married&&count<GUESTS) {
        for (tries=0;tries<12;tries++) {
            n=rand_range(0,LOCALS-1);
            if (life.town[n].support_start||life.pending==n||g->year-life.town[n].person.born<18||life.town[n].cousin) { continue; }
            list[count].kind=GUESTWOMAN;list[count].talked=0;list[count++].at=n;break;
        }
    }
    for (tries=0;tries<40&&count<GUESTS;tries++) {
        n=pick_resident(g->year,0,NOBODY);
        for (i=0;i<count&&(list[i].kind!=GUESTTOWN||list[i].at!=n);i++) { }
        if (n==NOBODY||i<count) { continue; }
        list[count].kind=GUESTTOWN;list[count].talked=0;list[count++].at=n;
    }
    return count;
}

const char* kid_talk[8]={
    "\"I ate the little man off the cake. Don't look at me like that.\"",
    "\"I'm under this table because of a bet.\"",
    "\"My shoes are my brother's. They're also my cousin's.\"",
    "\"Do you want to see a frog? You have to say yes before I show you.\"",
    "\"They said I can't yell in here. They didn't say anything about singing.\"",
    "\"I can burp the whole alphabet up to M.\"",
    "\"Are you old? You look old. How old is the oldest you ever saw?\"",
    "\"I lost a tooth in the punch. I'm not telling which one.\""
};
/* the short ones know everything, because nobody sees them down there */
void party_kid(struct game* g,struct guest* t,const char* name,int* ans) {
    const char *choices[4]={ "Pat them on the head","Ask what they heard","Sneak them more dessert","Look at the frog" };
    const char *notes[4]={ "They hate that.","Kids repeat everything, and they do the voices.","+1 bond. Their mother is watching you.","It's a good frog. Your mood goes up." };
    const struct person *who=guest_person(t);
    char role[60];
    int pick;
    role[0]='\0';if (t->kind==GUESTKIN) { kin_word(role,kin.self,t->at);if (role[0]>='a') { role[0]-=32; } } else { text_add(role,"A kid from town"); }
    pick=person_menu(g,who,name,role,"",guest_bond(t),kid_talk[(who->style+t->at)%8],choices,notes,4,ans);*ans=0;
    if (pick==1) { return; }
    t->talked=1;
    if (pick==2) { if (!hear_secret(0)) { hear_grudge(t->at*7+g->year); } }
    else if (pick==3) { if (t->kind==GUESTKIN) { kin_bond(t->at,1);kin_mood(t->at,8); } else { bond_add(t->at,1); } hear("You passed a plate under the table. A small hand took it. +1 bond.",GREEN); }
    else { life.self.mood=smaller(life.self.mood+4,100);hear("You looked at the frog. It got out. The rest of the room met the frog too.",GREEN); }
}

/* ─── a cousin ──────────────────────────────────────────────────── */

const char* cousin_no[4]={
    "\"We're cousins. That's weird. No.\"",
    "\"No! You're my cousin. That's so weird. Go get some punch.\"",
    "\"My grandmother is your grandmother. That's weird. I'm going to go stand over there.\"",
    "\"You're sweet and you're my cousin, and that's weird. No.\""
};
/* from here on she's somebody you're courting, and another cousin turns up on the tree. Returns 0 if she said no */
int ask_cousin(struct game* g,int at,char* said) {
    struct cousin *c=&life.cousins[at],was=*c;
    int i=courting_spot();
    said[0]='\0';text_add(said,hand_first_name(c->id,c->person.origin));text_add(said,": ");
    if (i<0||c->person.style%5<3) {
        kin_bond(c->book,-1);c->bond=bigger(c->bond-1,0);
        text_add(said,cousin_no[c->person.style%4]);text_add(said," -1 bond.");return 0;
    }
    kin_at(was.book)->live=LIVECOURTED;
    new_cousin(at,g->year);
    mem_set(&life.town[i],0,sizeof(struct contact));
    life.town[i].person=was.person;life.town[i].bond=bigger(was.bond,2);life.town[i].cousin=was.id+1;life.town[i].book=was.book;
    house.partner=i;house.bond=life.town[i].bond;
    text_add(said,"\"I was wondering when you'd ask.\" You're courting now.");
    return 1;
}

/* puts them under the picture until the event is over. Either one can be NULL */
void show_faces(const struct person* a,const char* a_name,const struct person* b,const char* b_name) {
    event_faces[0]=a;event_names[0]=a_name;event_faces[1]=b;event_names[1]=b_name;
}
/* a cousin who's in town, a late supper, and a wife who went to bed early. It hardly ever comes to anything */
void cousin_night(struct game* g,int at,int* ans) {
    struct cousin *c=&life.cousins[at],was;
    struct event_info e;
    const char* options[3]={ "Walk her back to town","Sit up and talk","Kiss her" };
    char text[EVENTTEXTLEN],name[40];
    int age=g->year-c->person.born,i,pick;
    if (!house.married||!c->person.female||age<18||age>44||farmer_age(g->year)<18||rand_range(1,100)>18) { return; }
    copy_string(name,hand_first_name(c->id,c->person.origin));
    text[0]='\0';text_add(text,"Your cousin ");text_add(text,name);text_add(text," came for supper and it got late. Your wife went to bed. The fire's low, ");text_add(text,name);
    text_add(text," is telling you about somebody who left her, and she's sitting closer than she was an hour ago.");
    labor_event(&e,"A late supper",MAGENTA);show_faces(&c->person,name,NULL,NULL);
    pick=show_event(&e,text,options,3,ans);show_faces(NULL,"",NULL,"");
    if (pick==1) { c->bond=smaller(c->bond+1,5);copy_string(text,"You walked her back with a lantern. Your wife was awake when you got home, and she was glad to see you. +1 bond with ");text_add(text,name);text_add(text,".");outcome_say(text);return; }
    if (pick==2) { c->bond=smaller(c->bond+2,5);copy_string(text,"You talked till the fire went out, and then she slept in the good chair. +2 bond with ");text_add(text,name);text_add(text,".");outcome_say(text);return; }
    if (rand_range(1,100)>30+c->bond*8) {
        c->bond=bigger(c->bond-1,0);copy_string(text,name);text_add(text,": ");text_add(text,cousin_no[c->person.style%4]);text_add(text," -1 bond. You both agreed it was the cider.");outcome_say(text);return;
    }
    c->bond=5;copy_string(text,"She kissed you back. You blew out the lamp, and she didn't get back to the boarding house until morning.");
    if (rand_range(1,100)<=45) {
        life.trust=bigger(life.trust-3,0);house.bond=bigger(house.bond-2,1);life.town[house.partner].bond=house.bond;
        text_add(text," Your wife found a hairpin that isn't hers. She put it next to your plate at breakfast and didn't say anything. Her trust and bond fell.");
    } else { text_add(text," Nobody knows but the dog."); }
    i=courting_spot();
    if (i>=0&&life.pending<0&&rand_range(1,100)<=30) {
        /* she takes a room in town, and you'll hear from her */
        was=*c;kin_at(was.book)->live=LIVECOURTED;new_cousin(at,g->year);
        mem_set(&life.town[i],0,sizeof(struct contact));
        life.town[i].person=was.person;life.town[i].bond=was.bond;life.town[i].cousin=was.id+1;life.town[i].book=was.book;life.pending=i;
        text_add(text," She's taken a room in town for the year, and won't say why.");
    }
    outcome_say(text);
}

/* ─── talking to somebody ───────────────────────────────────────── */

const char* wedding_talk[10]={
    "\"I give it six years. I gave the last one six years and it's been thirty.\"",
    "\"The cake is mostly plaster. Don't tell anybody. Eat around it.\"",
    "\"I cried at the part with the goat.\"",
    "\"I wore this to my own wedding, and to the trial.\"",
    "\"Is that the good punch or the preacher's punch?\"",
    "\"They look happy. Somebody should check on them.\"",
    "\"I'm not dancing. My knee knows what's coming.\"",
    "\"I sat on somebody's present. It was a vase.\"",
    "\"You haven't changed. I mean it. Is that the same shirt?\"",
    "\"I only came for the ham and to be seen near the ham.\""
};
const char* funeral_talk[8]={
    "\"They would've hated the flowers.\"",
    "\"They still had my good shovel.\"",
    "\"Never sick a day. Then sick one day.\"",
    "\"I keep looking at the door like they'll come in and complain.\"",
    "\"Nice ham. They always said they wanted a nice ham.\"",
    "\"The preacher said the wrong name twice. They would've laughed.\"",
    "\"You have their eyes. I don't mean anything by it.\"",
    "\"Somebody has to take the dog.\""
};

int party_guest(struct game* g,const struct party* p,struct guest* t,int* ans) {
    const char *choices[7],*notes[7];
    char text[700],name[60],role[90];
    int n=1,pick,news=0,lore=0,money=0,dance=0,peace=0,known=0,wedding=p->kind==PARTYWEDDING,at=NOPERSON,roll;
    const struct person *who=guest_person(t);
    struct relative *r=t->kind==GUESTKIN?&kin.who[t->at]:NULL;
    t->talked=1;
    if (t->kind==GUESTWOMAN) { meet_woman(g,t->at,wedding?"At the wedding":"At the funeral",ans);return 1; }
    name[0]='\0';guest_name(name,t);role[0]='\0';
    if (g->year-who->born<14) { party_kid(g,t,name,ans);return t->talked; }
    if (r) { kin_word(role,kin.self,t->at);text_add(role,", ");text_add(role,kin_job_name(t->at));text_add(role,", ");text_add(role,kin_places[r->place]);if (role[0]>='a') { role[0]-=32; } }
    else { text_add(role,resident_work(t->at)); }
    copy_string(text,wedding?wedding_talk[(who->style+t->at)%10]:funeral_talk[(who->style+t->at)%8]);
    text_add(text,"\n");
    if (r) {
        text_add(text,"Likes ");text_add(text,kin_like(who->style,0));text_add(text," and ");text_add(text,kin_like(who->style,1));
        text_add(text,". Can't stand ");text_add(text,kin_hates[who->style%KINHATES]);text_add(text,".");
        if (r->grudge) { text_add(text,"\n");kin_story(text,grudge_table[r->why],t->at,r->grudge,0); }
        if (r->secret&&r->known) { text_add(text,"\nYou know something: ");kin_story(text,secret_table[r->secret].text,t->at,0,secret_money(t->at)); }
        at=wedding?cousin_free(t->at,g->year):NOPERSON;
    }
    choices[0]="Just say hello";notes[0]="And that's them done.";
    news=n+1;choices[n]="Ask who isn't speaking";notes[n++]="Grudges and secrets. People talk at these things.";
    lore=n+1;choices[n]=r?"Ask about the old days":"Ask about the family";notes[n++]="+1 bond. A story from the family book.";
    money=n+1;choices[n]="Talk about money";notes[n++]="Prices, land, the bank and the weather.";
    if (r&&r->grudge==kin.self) { peace=n+1;choices[n]="Say you're sorry";notes[n++]="Works better the more they like you."; }
    else if (r&&r->grudge) { peace=n+1;choices[n]="Talk them into making up";notes[n++]="Works better the more they like you."; }
    if (r&&r->secret&&r->known==1) { known=n+1;choices[n]="Say what you know";notes[n++]="They might pay you to forget it, or never forgive you."; }
    if (at>=0&&n<7) { dance=n+1;choices[n]="Ask her to dance";notes[n++]="+1 bond."; }
    pick=person_menu(g,who,name,role,"",guest_bond(t),text,choices,notes,n,ans);*ans=0;
    if (pick==1) { return 0; }
    text[0]='\0';
    if (pick==news) {
        if (!hear_secret(r?t->at:0)||rand_range(0,3)==0) { hear_grudge(t->at*7+g->year); }
    } else if (pick==lore) {
        hear_story(t->at,g->year);if (r) { kin_bond(t->at,1); } else { bond_add(t->at,1); }
    } else if (pick==money) { hear_prices(g); }
    else if (pick==peace) {
        roll=25+r->bond*13+town.standing/8+(p->kind==PARTYFUNERAL?20:0);
        if (rand_range(1,100)<=roll) {
            kin_story(text,"@ and # shook hands. Somebody's aunt clapped.",t->at,r->grudge,0);
            kin_forgive(t->at,g->year);kin_bond(t->at,1);hear(text,GREEN);
        } else { kin_story(text,"@ said \"hm\" and went to look at the ham. -1 bond.",t->at,0,0);kin_bond(t->at,-1);hear(text,ORANGE); }
    } else if (pick==known) {
        roll=secret_table[r->secret].bad;
        if (rand_range(1,100)<=45) {
            money=bigger(town_dollars(1+smaller(r->money,60)/8),1);
            kin_story(text,"@ gave you $ and asked you to forget it. You forgot it.",t->at,0,money);
            g->money+=money;town_pay(JOBSHOPKEEPERS,-money);book_add("To forget it",money);r->money=bigger(r->money-10,0);kin_bond(t->at,-1);hear(text,GOLD);
        } else if (rand_range(1,100)<=roll) { secret_out(t->at,g->year,kin.self);kin_story(text,"@ yelled it out loud. Now everybody knows.",t->at,0,0);hear(text,RED); }
        else { kin_story(text,"@ laughed for a long time. \"That? Everybody knows that.\" +1 bond.",t->at,0,0);r->known=2;kin_bond(t->at,1);hear(text,GREEN); }
    } else if (pick==dance) {
        const char *next[2]={ "Say goodnight","Walk her home" },*costs[2]={ "She has to help with the plates.","It's a long road and a nice night." };
        kin_bond(t->at,1);
        kin_story(text,"You and @ danced until the fiddler ran out of songs.",t->at,0,0);
        /* most of the time it's only a dance */
        if (house.bond||rand_range(1,100)>40||courting_spot()<0) { hear(text,CYAN);return 1; }
        text_add(text,"\nShe isn't in a hurry to sit down.");
        if (person_menu(g,who,name,"At the wedding","",r->bond,text,next,costs,2,ans)==2) { ask_cousin(g,at,text);hear(text,GOLD); }
        else { hear("You said goodnight and stacked some plates.",WHITE); }
        *ans=0;
    }
    return 1;
}

/* ─── the room ──────────────────────────────────────────────────── */

const char* wedding_ends[12]={
    "The cake fell over. It was already leaning when you got there and you have witnesses.",
    "The fiddler and the preacher ran off together to start a band.",
    "Somebody's goat ate the vows. They did them again from memory and they were better.",
    "The two grandmothers arm wrestled. It isn't over.",
    "It rained. The hats all became one hat.",
    "The best man lost the ring, found a different ring, and nobody asked.",
    "The punch was mostly turpentine. Everybody had seconds.",
    "The wagon with the presents left early, on its own.",
    "A dog got married too, by accident. It's legal.",
    "The bride's father gave a toast that's still going.",
    "The barn floor gave out and the party went on in the cellar.",
    "Everybody went home happy, which nobody was ready for."
};

/* and what went on because of who was there */
const char* wedding_ours[KINDS][3]={
    { "Everybody said it was lovely and nobody said what they meant.","There was a queue for the cake. It was the best part.","It rained, and they all agreed it hadn't." },
    { "They had to saw a log in half before anybody could eat. It was a very thick log.","Everybody broke a plate for luck, and then there were no plates.","They stole the bride, as you do, and forgot which tavern." },
    { "The fight was at nine, so it was over in time for the dancing.","Somebody sang all ninety verses. People wept, mostly at eighty.","They rang a little bell to stop the arguments. It's cracked." },
    { "They banged pots under the window until somebody came out with wine.","The cake was a tower of cream puffs. It had a view.","There were nine courses. The sixth was a rest." },
    { "They wrapped the two of them in one blanket, and that was that.","The drum went until sunup and nobody was tired.","The grandmothers gave a speech each. The whole river was quiet." },
    { "They jumped the broom, and then the preacher did.","The choir came to sing one song, and it's Tuesday.","There was enough food for everybody, twice, and somebody's aunt had made all of it." },
    { "Every time somebody hit a glass they had to kiss. There were a lot of glasses.","The bride's crown weighed nine pounds. She never put a foot wrong.","The speeches were short. One of them was \"yes\"." },
    { "It was day three, and they'd only just started on the soup.","They met them with bread and salt, and then with vodka, and then with a chair.","Everybody shouted \"bitter\" until they kissed, and then shouted it some more." }
};

void party_room(struct game* g,const struct party* p,const struct guest* list,int count,int next,int did,int mine) {
    int n,x,y,wedding=p->kind==PARTYWEDDING,left=0;
    char t[200];
    const struct person *a=p->a?&kin.who[p->a].person:&p->who[0],*b=p->b?&kin.who[p->b].person:&p->who[1];
    const char *name=wedding?"The wedding":"The funeral";
    unsigned int wall=wedding?COLRGB(70,40,60):COLRGB(34,34,44);
    ui_screen(name,wedding?GOLD:GRAY);
    t[0]='\0';if (p->a) { kin_full(t,p->a); } else { text_add(t,p->name[0]); }
    if (wedding) { text_add(t," & ");if (p->b) { text_add(t,kin_at(p->b)->name); } else { text_add(t,p->name[1]); } }
    gfx_draw_big_string(30,64,t,my_strlen(t)>34?1:2,wedding?GOLD:WHITE);
    t[0]='\0';
    if (p->a==kin.self) { text_add(t,"Your "); } else if (p->a) { text_add(t,"Your ");kin_word(t,kin.self,p->a);text_add(t,"'s "); } else { text_add(t,"A "); }
    text_add(t,wedding?"wedding":"funeral");text_add(t,p->a?"":" in town");
    for (n=0;n<count;n++) { left+=!list[n].talked; }
    text_add(t,mine?".  ":". Two days away, so 3% less grows. ");
    if (left) { text_add_int(t,left);text_add(t,left==1?" person left to talk to.":" people to talk to."); } else { text_add(t,"You talked to everybody."); }
    y=gfx_draw_wrapped(30,82,wedding?76:74,t,WHITE);
    gfx_draw_wrapped(30,y+2,wedding?76:74,town_note,CYAN);
    /* the happy couple, or whoever it's all about */
    gfx_rect_fill(30,126,740,214,wall);
    gfx_rect_fill(30,284,740,56,wedding?BROWN:COLRGB(60,50,44));
    if (wedding) {
        for (x=0;x<18;x++) { for (y=0;y<9;y++) { gfx_hline(48+x*40+y/2,62+x*40-y/2,136+y,x%3==0?RED:x%3==1?GOLD:WHITE); } }
        gfx_hline(30,769,135,WHITE);
        portrait_stand(690,124,3,70,a,g->year,3);portrait_stand(744,124,3,70,b,g->year,3);
        draw_sprite(SPRHEART,707,56,2);
    } else {
        for (x=60;x<760;x+=136) { gfx_rect_fill(x,150,6,40,WHITE);gfx_rect_fill(x+1,142,4,8,ORANGE); }
        gfx_rect_fill(640,62,130,58,BROWN);gfx_rect(640,62,130,58,GOLD);
        portrait(676,63,3,a,p->a&&kin.who[p->a].died?kin.who[p->a].died:g->year,-1);
        gfx_rect_hatch(676,63,56,56,COLRGB(60,40,24),4);
    }
    for (n=0;n<count;n++) {
        const struct person *who=guest_person(&list[n]);
        int bond=guest_bond(&list[n]);
        x=400+(2*n-count+1)*73;
        portrait_stand(x,284,5,138,who,g->year,bond);
        gfx_rect_fill(x-71,284,142,54,NAVY);
        if (list[n].kind==GUESTKIN&&kin.who[list[n].at].grudge==kin.self) { gfx_rect(x-71,284,142,54,RED); }
        t[0]='\0';guest_name(t,&list[n]);if (my_strlen(t)>17) { for (y=0;t[y]!=' ';y++) { } t[y]='\0'; }
        gfx_draw_raw(x-4*(int)my_strlen(t),287,t,GOLD);
        person_strip(x,309,2,138,who,list[n].kind==GUESTKIN||list[n].kind==GUESTTOWN?"":local_traits[list[n].at],g->year);
        t[0]='\0';
        if (list[n].kind==GUESTKIN) { kin_word(t,kin.self,list[n].at);if (t[0]>='a') { t[0]-=32; } }
        else { text_add(t,list[n].kind==GUESTTOWN?(g->year-who->born<14?"From town":resident_work(list[n].at)):local_traits[list[n].at]); }
        /* the ones you already talked to are gray */
        text_add(t,", ");text_add_int(t,g->year-who->born);draw_middle(x-69,298,138,t,list[n].talked?GRAY:WHITE);
        /* a green sign when you're done with them, and a gold one when you aren't */
        gfx_rect_fill(x-44,141,88,15,list[n].talked?COLRGB(20,110,50):COLRGB(120,86,10));gfx_rect(x-44,141,88,15,list[n].talked?GREEN:GOLD);
        gfx_draw_raw(x-(list[n].talked?26:32),145,list[n].talked?"Talked":"Say hello",WHITE);
        if (list[n].talked) { gfx_line(x+28,148,x+31,152,WHITE);gfx_line(x+31,152,x+38,143,WHITE); }
        for (y=0;y<5;y++) { gfx_rect_fill(x-29+12*y,329,9,7,y<bond?GOLD:BLACK); }
        if (!list[n].talked) { add_hitbox(x-71,140,142,198,n+2); }
    }
    if (next<0) { copy_string(t,"Go home"); }
    else { copy_string(t,"Talk to ");n=(int)my_strlen(t);guest_name(t,&list[next]);while (t[n]&&t[n]!=' ') { n++; } t[n]='\0'; }
    add_button(30,352,176,32,t,1,0,next<0);
    if (!(did&1)) { add_button(218,352,176,32,wedding?"Give a toast":"Say a few words",count+2,0,0); }
    if (!(did&2)) { add_button(406,352,176,32,wedding?"Eat some cake":"Eat some ham",count+3,0,0); }
    if (!(did&4)) { add_button(594,352,176,32,wedding?"Dance":"Dig",count+4,0,0); }
    gfx_draw_raw(30,398,"What you've heard so far",GOLD);
    for (n=0,y=416;n<heard_count;n++) { y=gfx_draw_wrapped(30,y,92,heard[n],heard_color[n])+5; }
    if (!heard_count) { gfx_draw_raw(30,416,"Nothing yet. Click somebody and ask them something.",GRAY); }
    ui_hint(!left?"You talked to everybody, so you can go home now.":wedding?"You can't leave until you've talked to everybody. A red frame means they're mad at you.":"Talk to everybody before you go. People forgive things at funerals.");
}

/* a toast or a eulogy: what you say, and whether it lands */
void party_speech(struct game* g,const struct party* p,const struct guest* list,int count,int* ans) {
    const char* toast[4]={ "Tell a funny story","Say something kind","Keep it short","Tell the truth" };
    const char* words[4]={ "Tell a funny story","Say what they were like","Keep it short","Tell the truth" };
    const char* notes[4]={ "Wits help. It might be the wrong story.","Safe. +1 bond with some of them.","Nobody ever got mad at a short one.","Something comes out." };
    char text[300],name[60];
    int pick,n,wits=gene_sum(&life.self,GENEWITS)+rand_range(-2,4),wedding=p->kind==PARTYWEDDING;
    copy_string(name,farmer_name());
    copy_string(text,wedding?"Everybody stops chewing and looks at you. Somebody taps a glass and breaks it.":"The preacher asks if anybody has something to say. The room goes quiet, and then looks at you.");
    pick=person_menu(g,&life.self,name,wedding?"The toast":"A few words","",-1,text,wedding?toast:words,notes,4,ans);*ans=0;
    if (pick==1) {
        if (wits>=3) { for (n=0;n<count;n++) { if (list[n].kind==GUESTKIN) { kin_bond(list[n].at,1); } else if (list[n].kind==GUESTTOWN) { bond_add(list[n].at,1); } } standing_add(5);hear("You told the one about the mule and the bishop. A man fell off his chair. +1 bond with everybody here.",GREEN); }
        else {
            hear("You told the wrong story. Half the room looked at the other half.",RED);standing_add(-3);
            for (n=0;n<count;n++) { if (list[n].kind==GUESTKIN&&rand_range(0,1)) { kin_grudge(list[n].at,kin.self,GRUDGEPARTY,g->year);break; } }
        }
    } else if (pick==2) {
        for (n=0;n<count;n++) { if (rand_range(0,1)) { if (list[n].kind==GUESTKIN) { kin_bond(list[n].at,1); } else if (list[n].kind==GUESTTOWN) { bond_add(list[n].at,1); } } }
        life.self.mood=smaller(life.self.mood+4,100);hear(wedding?"You said something nice and meant it. Two aunts cried. +1 bond with some of them.":"You said what they were like. People nodded at the right parts. +1 bond with some of them.",GREEN);
    } else if (pick==3) { standing_add(2);hear(wedding?"\"To them.\" Everybody drank. Best toast of the night.":"\"They were here, and now it's quieter.\" The preacher wrote it down.",WHITE); }
    else {
        for (n=0;n<count;n++) { if (list[n].kind==GUESTKIN&&kin.who[list[n].at].secret&&kin.who[list[n].at].known<2) { break; } }
        if (n<count) { hear("You told the truth. All of it. Somebody dropped the potatoes.",MAGENTA);secret_out(list[n].at,g->year,kin.self); }
        else { hear("You told the truth. It turns out everybody already knew.",WHITE);standing_add(1); }
    }
}

/* ─── the will ──────────────────────────────────────────────────── */

void read_will(struct game* g,int dead,int* ans) {
    struct event_info e;
    const char* options[3];
    char text[EVENTTEXTLEN],share[60],extra[80];
    struct relative *r=kin_at(dead);
    int list[16],count=kin_children(dead,list,16,1),n,other=0,mine=0,thing=-1,pick,cash,heir=0,widow=r->spouse&&kin_alive(r->spouse);
    if (r->father==kin.self||r->mother==kin.self||dead==kin.who[kin.self].spouse) { kin_divide(dead,g->year);return; }
    for (n=0;n<count;n++) { if (list[n]==kin.self) { heir=1; } else if (kin_age(list[n],g->year)>=16&&!other) { other=list[n]; } }
    /* somebody without kids leaves it to whoever wrote to them */
    if (!count&&!widow&&r->bond>=2) { heir=1; }
    if (!heir) { kin_divide(dead,g->year);return; }
    for (n=0;n<HEIRLOOMS;n++) { if (kin.things[n].made&&kin.things[n].owner==dead&&(thing<0||rand_range(0,1))) { thing=n; } }
    mine=count?r->money/bigger(count+widow,1):r->money;
    cash=mine>0?bigger(town_dollars(mine),1):0;
    text[0]='\0';kin_story(text,"A lawyer with a cold reads what @ left. ",dead,0,0);
    if (cash) { text_add(text,"You get $");text_add_int(text,cash);text_add(text,thing>=0?" and ":". "); }
    if (thing>=0) { text_add(text,cash?"":"You get ");text_add(text,heirloom_name(thing));text_add(text,". ");text_add(text,heirloom_table[kin.things[thing].kind].about);text_add(text," "); }
    if (!cash&&thing<0) { text_add(text,"It's a drawer of string, and advice. ");if (rand_range(0,1)) { return; } }
    if (other) { kin_story(text,"Your ~ @ is sitting very still.",other,0,0); } else { text_add(text,"Nobody else came."); }
    options[0]="Take what it says";
    copy_string(share,"Split it down the middle");
    if (other) { share[0]='\0';kin_story(share,thing>=0?"Give @ the best part":"Split yours with @",other,0,0); }
    copy_string(extra,"Say there should've been more");
    options[1]=share;options[2]=extra;
    labor_event(&e,"The will",GOLD);
    pick=show_event(&e,text,options,other?3:1,ans);
    r->money=bigger(r->money-mine,0);
    if (pick==2) {
        cash/=2;if (thing>=0) { heirloom_to(thing,other,g->year,0);thing=-1; }
        kin_bond(other,2);if (kin.who[other].grudge==kin.self) { kin_forgive(other,g->year); }
        kin_mood(other,10);text[0]='\0';kin_story(text,"@ hugged you too hard and left with it. +2 bond.",other,0,0);remember_home(text,GREEN);
    } else if (pick==3) {
        if (rand_range(1,100)<=35+gene_sum(&life.self,GENEWITS)*5) { cash+=bigger(town_dollars(bigger(r->money/2,6)),1);remember_home("The lawyer found another page. It was stuck to his lunch.",GOLD); }
        else { cash=cash*2/3;remember_home("The lawyer billed you for the argument.",ORANGE); }
        kin_grudge(other,kin.self,GRUDGEWILL,g->year);
    } else if (other&&thing>=0&&rand_range(1,100)<=40) { kin_grudge(other,kin.self,GRUDGEWILL,g->year); }
    if (cash>0) { g->money+=cash;town_pay(JOBRICHFOLKS,-cash);book_add("Inheritance",cash); }
    if (thing>=0) { heirloom_to(thing,kin.self,g->year,0); }
    kin_divide(dead,g->year);
}

/* your brothers and sisters, after the farm went to you */
void divide_farm(struct game* g,int old,int* ans) {
    struct event_info e;
    const char* options[3];
    char text[EVENTTEXTLEN],pay[60],some[60];
    int list[16],count=kin_children(old,list,16,1),n,others=0,each=bigger(town_dollars(8),1),total,pick,thing;
    for (n=0;n<count;n++) { if (list[n]!=kin.self&&kin_age(list[n],g->year)>=12) { list[others++]=list[n]; } }
    for (thing=0;thing<HEIRLOOMS;thing++) { if (kin.things[thing].made&&kin.things[thing].owner==old) { heirloom_to(thing,kin.self,g->year,0); } }
    if (!others) { return; }
    total=each*others;
    text[0]='\0';text_add(text,"The farm is yours. ");
    for (n=0;n<smaller(others,4);n++) { text_add(text,n?", ":"");text_add(text,kin.who[list[n]].name); }
    text_add(text,others==1?" got a clock and a firm handshake, and is looking at you.":" got a clock and a firm handshake to share, and they're all looking at you.");
    copy_string(pay,"Give each of them $");text_add_int(pay,each);
    copy_string(some,"Promise them Christmas on the farm");
    options[0]=pay;options[1]=some;options[2]="A farm is a farm";
    labor_event(&e,"The farm is yours",GOLD);
    pick=show_event(&e,text,options,3,ans);
    if (pick==1&&g->money<total) { remember_home("You counted the money twice. There isn't enough of it.",ORANGE);pick=2; }
    if (pick==1) { g->money-=total;town_pay(JOBSHOPKEEPERS,total);book_add("Brothers and sisters",-total); }
    for (n=0;n<others;n++) {
        if (pick==1) { kin_bond(list[n],2);kin_mood(list[n],10);kin.who[list[n]].money+=8; }
        else if (rand_range(1,100)<=(pick==2?25:60)) { kin_grudge(list[n],kin.self,GRUDGEFARM,g->year); }
    }
    remember_home(pick==1?"Nobody can say you weren't fair, and two of them tried.":pick==2?"They'll be here every Christmas until you die.":"They left without finishing the pie.",pick==1?GREEN:pick==2?WHITE:ORANGE);
}

/* ─── going ─────────────────────────────────────────────────────── */

/* the names, like "Your cousin Rose is marrying Otto" */
void party_title(char* text,const struct party* p) {
    if (p->a) { text_add(text,"Your ");kin_word(text,kin.self,p->a);text_add(text," ");text_add(text,kin_at(p->a)->name); }
    else { text_add(text,p->name[0]); }
    if (p->kind==PARTYFUNERAL) { return; }
    text_add(text," is marrying ");text_add(text,p->b?kin_at(p->b)->name:p->name[1]);
}

void run_party(struct game* g,struct party* p,int mine,int* ans) {
    struct guest list[GUESTS+1];
    int count=guest_list(g,p,list),next,did=0,pick,n,wedding=p->kind==PARTYWEDDING; /* did: 1 the speech, 2 the food, 4 the dancing */
    char text[200];
    const char* end;
    heard_count=0;town_note[0]='\0';kin.parties++;
    if (!mine) { labor.bonus-=3; }
    for (;;) {
        for (next=0;next<count&&list[next].talked;next++) { }
        if (next==count) { next=-1; }
        gui_basic_utils(g->money,g->year);
        print_text(wedding?"\n=== The wedding ===\n":"\n=== The funeral ===\n");print_text(next<0?"1-Go home\n":"1-Talk to the next one\n");
        for (n=0;n<count;n++) { text[0]='\0';text_add_int(text,n+2);text_add(text,"-");guest_name(text,&list[n]);text_add(text,list[n].talked?", done\n":"\n");print_text(text); }
        if (!(did&1)) { print_int(count+2);print_text(wedding?"-Give a toast\n":"-Say a few words\n"); }
        print_int(count+3);print_text("-Eat\n");print_int(count+4);print_text(wedding?"-Dance\n":"-Dig\n");
        for (n=0;n<heard_count;n++) { print_text(heard[n]);print_text("\n"); }
        if (gfx_ready()) { party_room(g,p,list,count,next,did,mine); }
        pick=wait_for_pick("What do you do? ",count+4,ans);*ans=0;town_note[0]='\0';
        if (pick==1&&next<0) { break; }
        if (pick==1) { pick=next+2; }
        if (pick<count+2) { if (!list[pick-2].talked) { party_guest(g,p,&list[pick-2],ans); } continue; }
        n=1<<(pick-count-2);
        if (did&n) { continue; }
        did|=n;
        if (n==1) { party_speech(g,p,list,count,ans); }
        else if (n==2) { hear(wedding?"The cake was good, except for the plaster part. You feel better.":"It was a very nice ham.",WHITE);life.self.mood=smaller(life.self.mood+3,100); }
        else if (wedding) {
            for (n=0;n<count;n++) { if (rand_range(0,2)==0) { if (list[n].kind==GUESTKIN) { kin_bond(list[n].at,1); } else if (list[n].kind==GUESTTOWN) { bond_add(list[n].at,1); } } }
            standing_add(3);hear("You danced with a grandmother, a judge and a chair. The town likes you a little more.",CYAN);
        } else { standing_add(4);for (n=0;n<count;n++) { if (list[n].kind==GUESTKIN&&list[n].at&&rand_range(0,1)) { kin_bond(list[n].at,1); } } hear("You took a turn with the shovel. People remember who took a turn. The town likes you a little more.",WHITE); }
    }
    hear(wedding?"The lamps burned down and everybody found their hats.":"They filled it in, and everybody walked back slowly.",GRAY);
    if (wedding) {
        n=rand_range(0,11);
        end=rand_range(0,1)?wedding_ours[town_culture(g->year)][n%3]:wedding_ends[n];
        if (p->a) { kin_log(g->year,GOLD,end,p->a,p->b,0); }
        remember_home(end,GOLD);
        if (n==3||n==9) { standing_add(1); }
        if (p->a) { kin_bond(p->a,1); }
    }
}

/* a wedding or a funeral you've heard about */
void party_invite(struct game* g,struct party* p,int* ans) {
    struct event_info e;
    const char* options[4];
    char text[EVENTTEXTLEN],gift[60];
    int cost=bigger(1,town_dollars(3)),pick,wedding=p->kind==PARTYWEDDING;
    text[0]='\0';party_title(text,p);
    if (wedding) {
        text_add(text,". ");
        if (p->a) { text_add(text,kin.who[p->a].live==LIVEHOME?"It's on your own farm, and everybody is coming. ":"They want you there. It's two days on the road each way, and everybody in the family who can still sit on a wagon is going. "); }
        else { text_add(text,"The whole town is going. "); }
        text_add(text,"Weddings are where you find out who's mad, who's broke and who can dance.");
        copy_string(gift,"Go, with a present $");text_add_int(gift,cost);
        options[0]=gift;options[1]="Go, and eat";options[2]="Send a nice letter";
    } else {
        text_add(text," died ");text_add(text,cause_words[p->cause]);text_add(text,". The funeral is on Saturday. ");
        text_add(text,p->a?"The family will be there, and so will the lawyer.":"There will be ham.");
        copy_string(gift,"Go, and pay for the flowers $");text_add_int(gift,cost);
        options[0]=gift;options[1]="Go";options[2]="Stay home and work";
    }
    labor_event(&e,wedding?"A wedding":"A funeral",wedding?GOLD:GRAY);
    if (p->a) { show_faces(&kin.who[p->a].person,kin.who[p->a].name,wedding&&p->b?&kin.who[p->b].person:NULL,kin_at(p->b)->name); }
    else { show_faces(&p->who[0],"",wedding?&p->who[1]:NULL,""); }
    pick=show_event(&e,text,options,3,ans);
    show_faces(NULL,"",NULL,"");
    if (pick==1&&g->money<cost) { pick=2; }
    if (pick==1) {
        g->money-=cost;town_pay(JOBSHOPKEEPERS,cost);book_add(wedding?"Wedding present":"Flowers",-cost);
        if (p->a) { kin_bond(wedding?p->a:kin_at(p->a)->spouse,1);if (wedding) { kin_bond(p->b,1); } }
        standing_add(2);
    }
    if (pick==3) {
        if (p->a&&wedding&&rand_range(1,100)<=22) { kin_grudge(p->a,kin.self,GRUDGECHILD,g->year); }
        remember_home(wedding?"You wrote four pages and crossed out three.":"You worked through it. It was a quiet day.",GRAY);
        if (!wedding&&p->a) { kin_divide(p->a,g->year); }
        return;
    }
    run_party(g,p,0,ans);
    if (!wedding&&p->a) { read_will(g,p->a,ans); }
}

/* the day you get married, or the day you marry into whatever this is */
void your_wedding(struct game* g,int* ans) {
    struct party p;
    mem_set(&p,0,sizeof(p));
    p.kind=PARTYWEDDING;p.a=kin.self;p.b=kin.who[kin.self].spouse;
    if (!p.b||kin.who[p.b].died) { return; }
    run_party(g,&p,1,ans);
    copy_string(town_note,"You're married. Everybody is still in the yard.");
}

/* ─── family trouble ────────────────────────────────────────────── */

#define WHOKIN 0        /* anybody grown who lives somewhere else */
#define WHOPARENT 1
#define WHOSIBLING 2
#define WHOKID 3        /* 8 to 17, at home */
#define WHOGROWN 4      /* a kid of yours over 18 */
#define WHOWIFE 5
#define WHOCOUSIN 6
#define WHOMAD 7        /* somebody with a grudge against you. */
#define WHOFEUD 8       /* a is mad at b */
#define WHOSECRET 9     /* you know theirs */
#define WHOOWNER 10     /* has an heirloom */
#define WHOYOUOWN 11    /* anybody, while you have an heirloom */
#define WHONEVER 12     /* only comes after something else */

#define DONOTHING 0
#define DOMADYOU 1      /* a gets mad at you */
#define DOMADB 2        /* a gets mad at b */
#define DOPEACE 3       /* a stops being mad */
#define DOSECRET 4      /* what a is hiding comes out */
#define DOTAKE 5        /* you get a's heirloom */
#define DOGIVE 6        /* a gets one of yours */
#define DOVISIT 7       /* a comes to town, if a is one of the four cousins */
#define DOLATER 8       /* the next thing in the table happens, in a couple of years */
#define DOMARRY 9

struct drama {
    const char* name;
    const char* text;
    int who,first;
    const char* pick[3];
    int cost;                   /* of the first choice, in dollars at 1800 prices. $ in the text is this one */
    const char* good[3];
    const char* bad[3];         /* NULL when it always works */
    int odds[3];                /* percent it goes the good way */
    int does[3][6];             /* money, bond with a, bond with b, your mood, percent of the harvest, and one of the DO numbers */
    int fails[3];               /* the DO number when it goes the bad way */
};
/* Begin comma spacing override so lots of rows fit on a line */
const struct drama drama_table[DRAMAS]={
    { "Hat in hand","Your ~ @ is at the gate, hat in hand. The business with the $ hats didn't work out. Could you lend that much, just until spring?",WHOKIN,0,
        { "Lend $","Give them a week of work","Say no" },8,
        { "@ promised twice. That's one more than usual.","@ fixed the fence and ate like three people. +3% harvest.","@ said it was fine in a voice that wasn't." }, { NULL,NULL,"@ went home and told everybody." }, { 100,100,55 },
        { { -8,2,0,0,0,DOLATER }, { 0,1,0,0,3,0 }, { 0,-1,0,-2,0,0 } }, { 0,0,DOMADYOU } },
    { "The money comes back","Two years ago you lent your ~ @ money for hats. Today a wagon stops at the gate.",WHONEVER,0,
        { "Go out and look" },0, { "It's all there, and a hat. The hat is terrible." }, { "It isn't money. It's 200 hats." }, { 60 }, { { 11,1,0,3,0,0 } }, { 0 } },
    { "The fence line","Your ^ # wrote. @ moved the fence again and # wants you to say whose side of the creek it is.",WHOFEUD,0,
        { "Say @ is right","Say # is right","Say the creek is right" },0,
        { "@ framed your letter.","# read it out loud in church.","They both agree that you're no help. It's the first thing they've agreed on." }, { NULL,NULL,"Now they're both mad, but not at each other." }, { 100,100,45 },
        { { 0,2,-1,0,0,0 }, { 0,-1,2,0,0,0 }, { 0,1,1,0,0,DOPEACE } }, { 0,0,DOPEACE } },
    { "Supper for two enemies","@ still won't talk to #. Your mother's old trick was to lock both of them in the smokehouse with one ham.",WHOFEUD,0,
        { "Lock them in","Write them both a letter","Leave it" },0,
        { "They came out friends. There was no ham left.","It took three letters and a drawing.","Not everything needs you." }, { "They came out with a chair leg each.","@ corrected your spelling and sent it back.",NULL }, { 55,40,100 },
        { { 0,1,1,4,0,DOPEACE }, { 0,1,1,2,0,DOPEACE }, { 0,0,0,0,0,0 } }, { DOMADYOU,0,0 } },
    { "Christmas","It's your turn to have everybody for Christmas. @ and 14 others are on the way, and one of them is bringing a tuba.",WHOKIN,0,
        { "Do it right $","Do it cheap","Hide in the barn" },6,
        { "Nobody cried, or everybody did at the same time. It was a good one.","You served turnips six ways. They still talk about the fourth way.","They sang at the house for an hour and then ate everything." }, { NULL,"Somebody counted the potatoes out loud.","They found you. You were wearing the horse blanket." }, { 100,60,50 },
        { { -6,2,0,8,0,0 }, { -1,1,0,2,0,0 }, { 0,-1,0,3,0,0 } }, { 0,DOMADYOU,DOMADYOU } },
    { "What you know","Your ~ @ sent a very polite letter. They heard that you heard about the thing. They'd like to know what you plan to do.",WHOSECRET,0,
        { "Promise to say nothing","Ask for something nice","Tell everybody" },0,
        { "@ sent a cheese. You both know what the cheese means.","A box came with no name on it. There was money in it.","It went around the family in nine days. A record." }, { NULL,"@ told on themselves first and blamed you.",NULL }, { 100,55,100 },
        { { 0,2,0,2,0,0 }, { 9,-2,0,0,0,0 }, { 0,-3,0,0,0,DOSECRET } }, { 0,DOSECRET,0 } },
    { "It came out at supper","Everybody was having a nice time. Then your ~ @ had a third cup of cider and stood up.",WHOKIN,0,
        { "Pull them back down","Let them talk","Start singing" },0,
        { "@ sat. Whatever it was, it was close.","Well. Now everybody knows.","Everybody joined in, out of fear." }, { "@ said it from the floor.",NULL,"You don't have the voice for it, and it came out anyway." }, { 60,100,50 },
        { { 0,1,0,0,0,0 }, { 0,0,0,2,0,DOSECRET }, { 0,1,0,3,0,0 } }, { DOSECRET,0,DOSECRET } },
    { "The heirloom","Your ~ @ has the thing you were always going to get. Everybody knows it. Grandma said so, once, near a window.",WHOOWNER,0,
        { "Buy it for $","Take it when they're asleep","Let it go" },12,
        { "@ counted the money and then handed it over with both hands.","It was easier than it should've been.","It's just a thing. You think about it every day." }, { "@ took the money and gave you a different one.","The floor had one loud board, and you found it.",NULL }, { 85,50,100 },
        { { -12,0,0,5,0,DOTAKE }, { 0,-2,0,2,0,DOTAKE }, { 0,1,0,-2,0,0 } }, { 0,DOMADYOU,0 } },
    { "Somebody was in the house","Nothing is missing, except the one thing. There's a wagon track that leans to the left, and your ~ @ has a wagon that leans to the left.",WHOYOUOWN,0,
        { "Ride after them","Say they can keep it","Tell the sheriff" },0,
        { "You caught up at the bridge. @ said it fell into the wagon.","@ sent a letter with one word in it. The word was \"good\".","The sheriff brought it back and wants to know what it is." }, { "The road forked. You picked the other one.",NULL,"The sheriff says it's a family matter. The sheriff is also family." }, { 60,100,50 },
        { { 0,-1,0,3,-2,0 }, { 0,2,0,-4,0,DOGIVE }, { 0,-2,0,0,0,0 } }, { DOGIVE,0,DOGIVE } },
    { "The new preacher","Your ~ @ has started a church in a tent. There are rules about hats. @ wants the whole family to come, and to bring shovels.",WHOKIN,1820,
        { "Go once","Send $ for the tent","Say you're busy until you die" },4,
        { "It was mostly singing and digging. You don't know what the hole was for.","@ put your name on a pole.","@ is praying for you. Loudly, on Tuesdays." }, { "You joined by accident. It took a month to get out. -4% harvest.",NULL,NULL }, { 65,100,100 },
        { { 0,1,0,3,-1,0 }, { -4,2,0,0,0,0 }, { 0,-1,0,1,0,0 } }, { 0,0,0 } },
    { "A baby on the porch","There's a basket on the porch. In it is a note from your ~ @ and a goat. The note says \"just for a while\".",WHOKIN,0,
        { "Keep the goat","Take it back","Name it after @" },0,
        { "It eats the laundry, the fence and one hymn book. You're attached to it.","It beat you home.","@ is honored. The goat is not." }, { NULL,NULL,"@ did not think it was funny." }, { 100,100,60 },
        { { 0,1,0,5,-1,0 }, { 0,-1,0,0,-1,0 }, { 0,1,0,4,0,0 } }, { 0,0,DOMADYOU } },
    { "Running away to sea","@ is packing a bag with a spoon and two potatoes. They heard about pirates and it sounded better than the turnips.",WHOKID,0,
        { "Give them the big speech","Pack them a lunch","Hide the potatoes" },0,
        { "@ cried, you cried, the dog cried. The turnips are fine.","They got as far as the creek and were home for supper.","No one goes to sea without potatoes." }, { "@ said pirates don't give speeches.",NULL,"@ found your potatoes too." }, { 70,100,70 },
        { { 0,1,0,2,0,0 }, { 0,2,0,3,-1,0 }, { 0,0,0,1,0,0 } }, { DOMADYOU,0,0 } },
    { "The brown jug","You found @ asleep in the corn next to an empty brown jug. @ says it was the pig. The pig does look happy.",WHOKID,0,
        { "Have a long talk","Laugh","Make them plow" },0,
        { "They listened to nearly half of it.","You both know a pig that likes cider now.","The straightest rows you've ever had. +2% harvest." }, { "@ says you're the one who left it by the pig.",NULL,"The rows spell something." }, { 70,100,75 },
        { { 0,1,0,0,0,0 }, { 0,2,0,3,0,0 }, { 0,-1,0,0,2,0 } }, { 0,0,DOMADYOU } },
    { "Not a farmer","@ came home from school and said it out loud: they don't want to be a farmer. They want to draw birds.",WHOKID,0,
        { "Buy the paints $","Say birds don't pay","Ask to see the birds" },3,
        { "The barn has a heron on it now. It's a good heron.","@ went quiet and planted beans.","They're good birds. You didn't know that about @." }, { NULL,"@ drew you. As a vulture.",NULL }, { 100,50,100 },
        { { -3,3,0,5,0,0 }, { 0,-2,0,-3,1,0 }, { 0,2,0,4,0,0 } }, { 0,DOMADYOU,0 } },
    { "The good plate","The good plate is broken. @ says it was the cat. You don't have a cat.",WHOKID,0,
        { "Ask again","Get a cat","Let it be the cat" },0,
        { "It was @. It was also you, a little. You left it on the edge.","Now you have a cat, and it breaks plates.","@ knows that you know. It's working on them." }, { "@ stuck to it. There's a drawing of the cat now.",NULL,NULL }, { 70,100,100 },
        { { 0,1,0,0,0,0 }, { -1,2,0,6,0,0 }, { 0,1,0,0,0,0 } }, { 0,0,0 } },
    { "Home for good","@ is back, with one suitcase and a face you know not to ask about. \"Just for a while.\"",WHOGROWN,0,
        { "Set another plate","Ask what happened","Say it's a small house" },0,
        { "@ stayed a month, fixed the roof and left happier. +3% harvest.","It was about money, and a horse, and money.","@ found a room in town. You see them at church. They wave." }, { NULL,"@ said it was nothing, and slammed the nothing.","@ left without the suitcase. It's still on the porch." }, { 100,65,40 },
        { { 0,2,0,5,3,0 }, { 0,1,0,0,0,0 }, { 0,-2,0,-6,0,0 } }, { 0,0,DOMADYOU } },
    { "Who's getting the farm","@ wants to know, not for any reason, just wondering, who's getting the farm.",WHOGROWN,0,
        { "Say it hasn't been decided","Say you're not dead yet","Talk about it for real" },0,
        { "It hasn't. That's the problem.","@ laughed. A little early, but they laughed.","It took all night. You both feel better, and older." }, { "@ wrote it down with the date.","@ said \"I know\", and it wasn't how you'd want it said.",NULL }, { 65,60,100 },
        { { 0,0,0,0,0,0 }, { 0,1,0,1,0,0 }, { 0,2,0,3,-1,0 } }, { DOMADYOU,DOMADYOU,0 } },
    { "The wrong bed","Your wife moved the bed to the other wall. You've walked into it nine times. She says it's better there.",WHOWIFE,0,
        { "Say it's better there","Move it back at night","Sleep in the barn" },0,
        { "She smiled. You bought peace for one shin.","She moved it to the porch. You sleep on the porch now.","The cow is quieter than you'd think." }, { NULL,"She heard. She let you finish, and then she lit the lamp.",NULL }, { 100,40,100 },
        { { 0,2,0,2,0,0 }, { 0,0,0,1,0,0 }, { 0,-2,0,-4,0,0 } }, { 0,DOMADYOU,0 } },
    { "Her mother","Your wife's mother is coming to stay. She has views about the floor, the kids, the bread and your face.",WHOWIFE,0,
        { "Be nice for a month","Have a lot of work to do","Agree with everything" },0,
        { "Nobody has ever been so nice for so long. Your wife noticed.","The far field has never looked better. +3% harvest.","She ran out of views on the ninth day and went home." }, { "You made it to the 26th.","She found the far field.",NULL }, { 65,70,100 },
        { { 0,2,0,-3,0,0 }, { 0,-1,0,2,3,0 }, { 0,1,0,-5,0,0 } }, { 0,0,0 } },
    { "A letter you weren't supposed to see","There's a letter to your wife in a man's handwriting. It smells like horses.",WHOWIFE,0,
        { "Ask her","Read it","Put it back" },0,
        { "It's from her brother. He wants money.","It's from her brother. Now you have to pretend you don't know he wants money.","You put it back exactly how it was. She knew anyway, and she liked that." }, { "She said that you should've known, and it's a fair point.","She was standing right behind you.",NULL }, { 75,50,100 },
        { { 0,1,0,0,0,0 }, { 0,0,0,-2,0,0 }, { 0,2,0,0,0,0 } }, { 0,DOMADYOU,0 } },
    { "Her cooking","It's a new recipe. It's gray. It moved. Everybody is looking at you.",WHOWIFE,0,
        { "Ask for more","Feed it to the dog","Tell the truth" },0,
        { "You were sick for a week, and loved for a year. -2% harvest.","The dog buried it. Then the dog buried the bowl.","She tasted it. You had bread. It was the best supper in months." }, { NULL,"The dog brought it back.","She put down the spoon and went for a very long walk." }, { 100,60,55 },
        { { 0,3,0,0,-2,0 }, { 0,0,0,1,0,0 }, { 0,1,0,4,0,0 } }, { 0,DOMADYOU,DOMADYOU } },
    { "The old man's pipe","Your ~ @ fell asleep with a lit pipe in the hayloft. There's still a loft. There's less hay.",WHOPARENT,0,
        { "Take the pipe away","Build a bench by the pond $","Say nothing" },2,
        { "@ has another pipe. There's always another pipe.","@ sits there every evening and tells the ducks what's wrong with them.","@ knows. There was pie on your table that night." }, { "@ has not said one word since. It's been nice, and then it wasn't.",NULL,NULL }, { 60,100,100 },
        { { 0,-1,0,0,0,0 }, { -2,3,0,5,0,0 }, { 0,1,0,1,-1,0 } }, { DOMADYOU,0,0 } },
    { "Moving in","Your ~ @ can't do the stairs any more. Somebody has to take them. Everybody in the family has written to say how much they'd like to, and can't.",WHOPARENT,0,
        { "Take them in","Send $ every year","Write that you'd like to, and can't" },5,
        { "@ has the warm room, and opinions about how you hold a hammer. The kids love it.","It pays for a nurse named Gertrude. They play cards for matches.","So it went around the family twice." }, { NULL,NULL,"@ kept the letters." }, { 100,100,40 },
        { { -1,3,0,4,-2,0 }, { -5,1,0,0,0,0 }, { 0,-2,0,-6,0,0 } }, { 0,0,DOMADYOU } },
    { "The recipe","Your ~ @ has never told anybody what's in the stew. There's a doctor on the way and she's waving you closer.",WHOPARENT,0,
        { "Lean in","Get everybody else","Say you already know" },0,
        { "It was nutmeg. She feels better now. You're not allowed to tell.","She told all nine of you. It was the dog's favorite too.","She laughed so hard that she got better." }, { "She said \"nice try\" and went back to sleep.",NULL,"You did not already know." }, { 70,100,50 },
        { { 0,1,0,4,0,0 }, { 0,1,0,2,0,0 }, { 0,2,0,5,0,0 } }, { 0,0,0 } },
    { "Brother against brother","Your ~ @ says you got the farm because you cried the most. You did not cry the most.",WHOSIBLING,0,
        { "Say you're sorry anyway","Bring up the boat","Wrestle in the yard" },0,
        { "@ wasn't ready for that, and stayed for supper.","You both laughed about the boat. Somebody has to.","You both lost. It helped." }, { "@ said you never could finish a sentence.","You should never have brought up the boat.","@ still has the elbow. -3% harvest." }, { 65,45,55 },
        { { 0,2,0,3,0,DOPEACE }, { 0,1,0,3,0,DOPEACE }, { 0,2,0,4,0,DOPEACE } }, { 0,DOMADYOU,DOMADYOU } },
    { "A partner","Your ~ @ has an idea. It's a mill, but for hats. You put in $ and they put in the idea.",WHOSIBLING,0,
        { "Put in $","Offer to feed them instead","Explain what a mill is" },15,
        { "@ says the first hat is nearly done.","@ ate for two weeks and forgot about the mill.","@ nodded all the way through and still wants to build it." }, { NULL,NULL,"@ knows what a mill is." }, { 100,100,60 },
        { { -15,2,0,0,0,DOLATER }, { -1,1,0,0,0,0 }, { 0,0,0,0,0,0 } }, { 0,0,DOMADYOU } },
    { "The hat mill","Your ~ @ is running up the road with papers. It's about the mill.",WHONEVER,0,
        { "Read the papers" },0, { "It worked. Nobody can explain it. They're wearing them in Boston." }, { "It burned down. Hats burn very well." }, { 45 }, { { 38,1,0,6,0,0 } }, { 0 } },
    { "By the pond","Your ~ @ was seen holding hands by the pond with a juggler. Nobody in the family likes jugglers.",WHOKIN,0,
        { "Say you're happy for them","Say what everybody else is saying","Go look at the pond" },0,
        { "@ says you're the only one who did.","The family is glad you're sensible. @ isn't.","It's a nice pond." }, { NULL,NULL,NULL }, { 100,100,100 },
        { { 0,2,0,3,0,0 }, { 0,-2,0,0,0,DOMADYOU }, { 0,0,0,2,0,0 } }, { 0,0,0 } },
    { "The cousin from out west","@ rode in with a new coat, two pistols and a story that changes. They need a place to stay until some men stop looking.",WHOCOUSIN,1820,
        { "Let them stay","Give them $ and a head start","Tell the men" },4,
        { "@ was good company, and the men never came. +2% harvest.","A year later a gold watch came in the mail. It had somebody's name on it.","The men paid you and were polite about it." }, { "The men came. They took the coat, the watch and some of yours.",NULL,NULL }, { 65,100,100 },
        { { 0,2,0,3,2,DOVISIT }, { 3,2,0,0,0,0 }, { 7,-4,0,-6,0,DOMADYOU } }, { DOSECRET,0,0 } },
    { "The letter with no stamp","@ writes that # is telling people you won the farm at cards. You'd like to know which cards.",WHOKIN,0,
        { "Write to # and ask","Tell a worse story about #","Frame it" },0,
        { "# says it was a compliment.","It's about # and a duck. It's spreading.","It's a better story than the real one." }, { "# says it's true.","# heard it, and it's not the kind of story you get back.",NULL }, { 60,50,100 },
        { { 0,0,1,0,0,0 }, { 0,1,-2,3,0,0 }, { 0,1,0,4,0,0 } }, { 0,0,0 } },
    { "A name for the baby","@ is having a baby and wants to name it after you. # says that name is cursed, and has a list.",WHOKIN,0,
        { "Say you're honored","Say # has a point","Ask to see the list" },0,
        { "The baby has your name and, sadly, your ears.","They named it after the dog. Everybody liked the dog.","It's a long list. You burned it." }, { NULL,"@ named it that anyway, at you.",NULL }, { 100,60,100 },
        { { 0,2,-1,5,0,0 }, { 0,-1,2,0,0,0 }, { 0,1,1,-1,0,0 } }, { 0,DOMADYOU,0 } },
    { "The Bible with a page missing","@ was reading the family Bible and there's a page cut out of the births. The one right after you.",WHOKIN,0,
        { "Ask the oldest person you know","Leave it","Write your own page" },0,
        { "She closed her eyes and told you. You wrote it in the back, small.","Some things got cut out on purpose.","You have an older brother now named Magnificent." }, { "She said to ask your father, and laughed at something.",NULL,NULL }, { 60,100,100 },
        { { 0,1,0,-2,0,DOSECRET }, { 0,0,0,0,0,0 }, { 0,1,0,4,0,0 } }, { 0,0,0 } },
    { "Not speaking to you","It's been a while since you heard from your ~ @. Then a pie came, with a bite out of it and no note.",WHOMAD,0,
        { "Send a pie back","Ride over there","Eat the pie" },0,
        { "@ ate all of it. It's over.","You talked through a door for an hour. Then the door opened.","It's a good pie. You're both stubborn." }, { "@ sent back the plate. In pieces.","It was the wrong door.",NULL }, { 60,70,100 },
        { { 0,2,0,3,0,DOPEACE }, { 0,2,0,3,-2,DOPEACE }, { 0,0,0,1,0,0 } }, { 0,0,0 } },
    { "They're building a fence","Your ~ @ bought the land next to yours, just to put a fence on it. It's a very tall fence. There's a face painted on your side.",WHOMAD,0,
        { "Paint a bigger face","Say you're sorry","Plant beans on it" },0,
        { "@ laughed. You heard it through the fence.","@ handed you a brush. You did the hat together.","The best beans in the county. +2% harvest." }, { "Now there's a tower.","@ said \"for what?\", and you got it wrong.",NULL }, { 45,65,100 },
        { { 0,1,0,4,0,DOPEACE }, { 0,2,0,2,0,DOPEACE }, { 0,-1,0,2,2,0 } }, { 0,0,0 } },
    { "The duel","Your ~ @ says there's only one way to settle this, and it's in the yard at six in the morning.",WHOMAD,0,
        { "Show up with breakfast","Show up","Don't show up" },0,
        { "Nobody can shoot anybody over eggs.","You both missed on purpose, and hit the same goose.","@ waited until noon and got sunburned." }, { "@ ate the eggs first.","You got it in the shoulder. @ drove you to the doctor and cried. -8% harvest.",NULL }, { 75,60,100 },
        { { 0,3,0,3,0,DOPEACE }, { 0,3,0,2,0,DOPEACE }, { 0,-1,0,-4,0,0 } }, { 0,DOPEACE,0 } },
    { "The poison pen","Letters are going around with no name on them. They say that @ has a wooden heart and that # smells like the dentist. The handwriting looks like yours.",WHOKIN,0,
        { "Swear it wasn't you","Find out who","Write a nice one about each" },0,
        { "They believe you. Mostly because of the spelling.","It was the schoolteacher, for practice.","Nobody knows what to think now." }, { "Swearing made it worse.","You went to eleven houses, and got one letter yourself.",NULL }, { 65,50,100 },
        { { 0,0,0,0,0,0 }, { 0,1,1,3,-1,0 }, { 0,1,1,1,0,0 } }, { DOMADYOU,DOMADYOU,0 } },
    { "The family picture","A man with a box on three legs is taking everybody's picture. You have to hold still for two minutes. @ is next to # and somebody has already sneezed.",WHOKIN,1845,
        { "Pay for a good one $","Take the one with the sneeze","Stand at the end and make a face" },4,
        { "It's on the wall. Nobody in it is smiling and everybody was happy.","@ is a blur. It's a good likeness.","In a hundred years they'll wonder about you." }, { NULL,NULL,NULL }, { 100,100,100 },
        { { -4,2,1,6,0,0 }, { -1,1,1,3,0,0 }, { 0,0,0,5,0,0 } }, { 0,0,0 } },
    { "Out of the will","Your ~ @ has changed the will again. You were in it on Monday. There's a lawyer who lives with them now.",WHOPARENT,0,
        { "Visit more","Say you don't want it","Bribe the lawyer $" },6,
        { "@ wasn't mad. @ was bored. The lawyer plays cards.","@ put you back in, out of spite.","He's a very good lawyer." }, { NULL,"@ said \"good\", and rang a bell.","He's also @'s nephew." }, { 100,60,55 },
        { { 0,2,0,2,-2,0 }, { 0,1,0,0,0,0 }, { -6,0,0,0,0,0 } }, { 0,0,DOMADYOU } },
    { "The seance","Your ~ @ found a lady in a shawl who can talk to grandpa. He says to look under the floor. He also says hello, and that he misses ham.",WHOKIN,1848,
        { "Pull up the floor","Ask him something","Ask for your $ back" },2,
        { "There was a jar. There was money in the jar. Nobody has slept since.","He got it right. He got it right and you don't like it.","She saw that coming." }, { "There's no floor now, and no jar.","He said \"yes\" to everything.",NULL }, { 35,50,100 },
        { { 14,1,0,4,0,0 }, { 0,1,0,-3,0,0 }, { 2,-1,0,0,0,0 } }, { 0,0,0 } },
    { "Gold","Your ~ @ writes that you pick it up off the ground like apples. They need $ for a shovel and they'll split everything.",WHOKIN,1849,
        { "Send $","Send your own shovel","Write back about apples" },9,
        { "@ bought a very good shovel.","It's your second-best shovel, and @ can tell.","@ says you'll be sorry." }, { NULL,NULL,NULL }, { 100,100,100 },
        { { -9,2,0,0,0,DOLATER }, { -1,1,0,0,0,DOLATER }, { 0,-1,0,0,0,0 } }, { 0,0,0 } },
    { "News from the gold fields","A box from your ~ @. It's heavy, and it rattles.",WHONEVER,1849,
        { "Open it" },0, { "It's gold. It's real gold. The bank man bit it and lost a tooth." }, { "It's apples. They were apples." }, { 35 }, { { 44,1,0,8,0,0 } }, { 0 } },
    { "The snake oil","@ is selling a medicine that cures everything and is mostly lamp oil. There's a picture of you on the bottle, looking cured.",WHOKIN,1840,
        { "Ask for your share","Ask them to stop","Try some" },0,
        { "A nickel a bottle, and you get recognized at the store.","@ put a mustache on you. It's something.","You feel terrific. You can see sounds." }, { "They ran @ out of Kentucky. There's a poster, with your face.","It's a bigger picture now.","You were cured of eating for a week. -3% harvest." }, { 55,60,40 },
        { { 9,1,0,0,0,0 }, { 0,0,0,0,0,0 }, { 0,1,0,6,0,0 } }, { 0,0,0 } },
    { "The other side of the war","Your ~ @ joined the other army. The letter got here with holes cut in it, and it asks about the dog.",WHOKIN,1861,
        { "Write back about the dog","Burn the letter","Keep it and say nothing" },0,
        { "You wrote two pages about the dog. It got there.","The fire didn't help.","It's in the clock. Everybody knows it's in the clock." }, { NULL,NULL,NULL }, { 100,100,100 },
        { { 0,3,0,2,0,0 }, { 0,-3,0,-6,0,DOMADYOU }, { 0,0,0,-2,0,0 } }, { 0,0,0 } },
    { "The telephone","Your ~ @ got a telephone and calls the store every day at noon to ask if you're there. You're a farmer. It's noon.",WHOKIN,1890,
        { "Go once a week","Get one yourself $","Have the store say you died" },7,
        { "They tell you what they had for lunch. You've started looking forward to it.","It rings. It never stops ringing. You know what everybody had for lunch.","They sent flowers to the store." }, { NULL,NULL,"They came to the funeral. There wasn't one." }, { 100,100,45 },
        { { 0,2,0,4,-2,0 }, { -7,3,0,2,0,0 }, { 0,0,0,2,0,0 } }, { 0,0,DOMADYOU } },
    { "The car","Your ~ @ drove here in a car. They'd like to show you how it stops. It hasn't yet.",WHOKIN,1905,
        { "Open the barn doors","Jump on","Stand in front and wave" },0,
        { "Straight through, both doors, and into the pond. Beautiful.","You were in the next county in an hour, and the county after that.","It stopped. An inch. You both sat down for a while." }, { "They picked the wall.","It ran out of gas in a church. During church.","It didn't stop. -5% harvest." }, { 70,65,45 },
        { { 0,1,0,4,0,0 }, { 0,2,0,7,-1,0 }, { 0,2,0,0,0,0 } }, { 0,0,0 } },
    { "The reunion","41 people with your nose are coming on Saturday. @ is in charge of the games and # is in charge of @.",WHOKIN,0,
        { "Rent the good tent $","Say it's in the field","Win every game" },7,
        { "Nobody got rained on, and nobody left until Tuesday.","It rained. They'll tell it to their grandkids as a good thing.","You beat a nine year old at sacks. You'd do it again." }, { NULL,NULL,"You lost to a grandmother and she let everybody know." }, { 100,100,60 },
        { { -7,2,2,7,0,0 }, { 0,1,1,2,0,0 }, { 0,0,0,5,0,0 } }, { 0,0,0 } },
    { "The dog","Your ~ @ died a little inside when they had to move to the city, and they'd like you to take the dog. It's a big dog. It bites one kind of person, and you don't know which yet.",WHOKIN,0,
        { "Take the dog","Find somebody in town","Say no to the dog" },0,
        { "It's preachers. It bites preachers.","The undertaker took it. They look alike.","You said it to the dog's face." }, { NULL,NULL,NULL }, { 100,100,100 },
        { { 0,2,0,6,1,0 }, { 0,1,0,0,0,0 }, { 0,-1,0,-4,0,0 } }, { 0,0,0 } },
    { "Who broke the wagon","The wagon is broken. @ says it was #. # says it was @. There's a wheel in a tree.",WHOKIN,0,
        { "Blame @","Blame #","Blame the tree" },0,
        { "@ paid for the wheel and has started a list.","# paid for the wheel and has started a list.","The tree is coming down on Saturday. Everybody's helping. +1% harvest." }, { NULL,NULL,NULL }, { 100,100,100 },
        { { 2,-2,1,0,0,DOMADYOU }, { 2,1,-2,0,0,0 }, { 0,1,1,3,1,0 } }, { 0,0,0 } }
};
/* End comma spacing override */

int pick_kin(int who,int year,int never) {
    int n,k,list[RELATIVES],count=0,a,b;
    for (n=1;n<=kin.count;n++) {
        struct relative *r=&kin.who[n];
        if (r->died||n==kin.self||n==never) { continue; }
        k=kin_age(n,year);a=b=0;
        switch (who) {
            case WHOPARENT: { if (n!=kin.who[kin.self].father&&n!=kin.who[kin.self].mother) { continue; } break; }
            case WHOSIBLING: { if (k<16||!kin_steps(kin.self,n,&a,&b)||a!=1||b!=1) { continue; } break; }
            case WHOKID: { if (k<8||k>17||r->live!=LIVEHOME||r->father!=kin.self) { continue; } break; }
            case WHOGROWN: { if (k<18||r->father!=kin.self) { continue; } break; }
            case WHOWIFE: { if (!house.married||n!=kin.who[kin.self].spouse) { continue; } break; }
            case WHOCOUSIN: { for (a=0;a<COUSINS&&life.cousins[a].book!=n;a++) { } if (a==COUSINS||k<18) { continue; } break; }
            case WHOMAD: { if (r->grudge!=kin.self||k<16) { continue; } break; }
            case WHOFEUD: { if (!r->grudge||r->grudge==kin.self||k<14||kin_close(n)<2) { continue; } break; }
            case WHOSECRET: { if (!r->secret||r->known!=1||k<18) { continue; } break; }
            case WHOOWNER: { if (!heirlooms_of(n)||k<18||kin_close(n)<2) { continue; } break; }
            default: { if (k<18||r->live==LIVEHOME||kin_close(n)<2) { continue; } }
        }
        list[count++]=n;
    }
    return count?list[rand_range(0,count-1)]:0;
}

void drama_does(struct game* g,int what,int a,int b,int at) {
    int n;
    switch (what) {
        case DOMADYOU: { kin_grudge(a,kin.self,rand_range(GRUDGERANDOM,GRUDGES-1),g->year);break; }
        case DOMADB: { kin_grudge(a,b,rand_range(GRUDGERANDOM,GRUDGES-1),g->year);break; }
        case DOPEACE: { kin_forgive(a,g->year);break; }
        case DOSECRET: {
            if (!kin.who[a].secret) { do { kin.who[a].secret=rand_range(SECRETRANDOM,SECRETS-1); } while (secret_table[kin.who[a].secret].adult>kin_age(a,g->year)); }
            secret_out(a,g->year,0);break;
        }
        case DOTAKE: { for (n=0;n<HEIRLOOMS;n++) { if (kin.things[n].made&&kin.things[n].owner==a) { heirloom_to(n,kin.self,g->year,0);remember_home(heirloom_table[kin.things[n].kind].about,GOLD);return; } } break; }
        case DOGIVE: { for (n=0;n<HEIRLOOMS;n++) { if (kin.things[n].made&&kin.things[n].owner==kin.self) { heirloom_to(n,a,g->year,1);return; } } break; }
        case DOVISIT: { for (n=0;n<COUSINS;n++) { if (life.cousins[n].book==a) { life.cousins[n].here=g->year; } } break; }
        case DOLATER: { for (n=0;n<KINTHREADS;n++) { if (!kin.threads[n].year) { kin.threads[n].drama=at+1;kin.threads[n].a=a;kin.threads[n].b=b;kin.threads[n].year=g->year+2;return; } } }
    }
}

void run_drama(struct game* g,int at,int a,int b,int* ans) {
    const struct drama *d=&drama_table[at];
    struct event_info e;
    char text[EVENTTEXTLEN],said[3][90];
    const char* options[3];
    int cost=bigger(town_dollars(d->cost),1),n,count=0,pick,good;
    const int *does;
    for (n=0;n<3;n++) { if (d->pick[n]!=NULL) { said[n][0]='\0';kin_story(said[n],d->pick[n],a,b,cost);options[count++]=said[n]; } }
    text[0]='\0';kin_story(text,d->text,a,b,cost);
    if (text[0]>='a'&&text[0]<='z') { text[0]-=32; }
    labor_event(&e,d->name,GOLD);
    kin.last_drama[2]=kin.last_drama[1];kin.last_drama[1]=kin.last_drama[0];kin.last_drama[0]=at+1;
    if (count>1) {
        /* b is only there if the story says so */
        good=b&&a!=b&&(name_has(d->text,"#")||name_has(options[0],kin_at(b)->name));
        show_faces(&kin.who[a].person,kin.who[a].name,good?&kin.who[b].person:NULL,kin_at(b)->name);
        pick=show_event(&e,text,options,count,ans)-1;
        show_faces(NULL,"",NULL,"");
    }
    else { remember_home(text,WHITE);pick=0; }
    does=d->does[pick];
    if (does[0]<0&&g->money<town_dollars(-does[0])) { remember_home("You turned out your pockets. There was a button.",ORANGE);kin_bond(a,-1);return; }
    good=rand_range(1,100)<=d->odds[pick]||d->bad[pick]==NULL;
    if (good||does[0]<0) {
        n=does[0]>0?bigger(town_dollars(does[0]),1):-bigger(town_dollars(-does[0]),does[0]!=0);
        if (n) { g->money+=n;town_pay(JOBSHOPKEEPERS,-n);book_add("Family",n); }
    }
    if (good) { kin_bond(a,does[1]);if (b) { kin_bond(b,does[2]); } life.self.mood=keep_between(life.self.mood+does[3],0,100);labor.bonus+=does[4];drama_does(g,does[5],a,b,at); }
    else { kin_bond(a,-1);life.self.mood=bigger(life.self.mood-4,0);if (does[4]<0||name_has(d->bad[pick],"harvest")) { labor.bonus-=3; } drama_does(g,d->fails[pick],a,b,at); }
    text[0]='\0';kin_story(text,good?d->good[pick]:d->bad[pick],a,b,cost);
    if (text[0]>='a'&&text[0]<='z') { text[0]-=32; }
    remember_home(text,good?GREEN:ORANGE);
    if (count==1) { kid_news(g,d->name,good?GREEN:ORANGE,text,ans); }
    kin_log(g->year,good?WHITE:ORANGE,good?d->good[pick]:d->bad[pick],a,b,cost);
    if (life.town[house.partner].book==a&&house.married) { life.trust=keep_between(life.trust+(does[1]>1&&good)-(!good),0,5); }
}

/* what the family is up to this year: at most one party and one bit of trouble */
#include "parents.c"

void family_events(struct game* g,int* ans) {
    int n,best=-1,at,a=0,b=0,tries,wait=kin.funeral;
    struct party p;
    if (!kin.count) { return; }
    if (wait) {
        kin.funeral=0;
        if (kin.who[kin.self].father==wait&&life.farm_from==wait) {
            /* the old farmer. Everybody comes here */
            mem_set(&p,0,sizeof(p));p.kind=PARTYFUNERAL;p.a=wait;p.cause=kin.who[wait].cause;p.close=20;
            if (farmer_age(g->year)>=6) { run_party(g,&p,1,ans);outcome_show(ans);divide_farm(g,wait,ans); } else { kin_divide(wait,g->year); }
            life.farm_from=0;outcome_show(ans);return;
        }
        mem_set(&p,0,sizeof(p));p.kind=PARTYFUNERAL;p.a=wait;p.cause=kin.who[wait].cause;p.close=20;
        party_invite(g,&p,ans);outcome_show(ans);
    } else {
        for (n=0;n<party_count;n++) {
            if (parties[n].a&&parties[n].kind==PARTYWEDDING&&(kin.who[parties[n].a].died||kin.who[parties[n].b].died)) { continue; }
            if (best<0||parties[n].close+rand_range(0,2)+(parties[n].kind==PARTYWEDDING?3:0)>parties[best].close) { best=n; }
        }
        if (best>=0&&farmer_age(g->year)>=14&&(parties[best].close>=6||!turn_events)&&(parties[best].close>=6||rand_range(1,100)<=(parties[best].kind==PARTYWEDDING?80:35))) { p=parties[best];party_invite(g,&p,ans);outcome_show(ans); }
    }
    party_count=0;
    if (life.line_ended||farmer_age(g->year)<14||!turn_open(TURNFAMILY)||parents_year(g,ans)) { return; }
    for (n=0;n<KINTHREADS;n++) {
        struct kin_thread *t=&kin.threads[n];
        if (!t->year||t->year>g->year) { continue; }
        t->year=0;if (!kin_alive(t->a)) { continue; }
        run_drama(g,t->drama,t->a,t->b,ans);outcome_show(ans);return;
    }
    if (rand_range(1,100)>52) { return; }
    for (tries=0;tries<30;tries++) {
        at=rand_range(0,DRAMAS-1);
        if (drama_table[at].who==WHONEVER||drama_table[at].first>g->year||at+1==kin.last_drama[0]||at+1==kin.last_drama[1]||at+1==kin.last_drama[2]) { continue; }
        if (same_text(drama_table[at].name,"The other side of the war")&&!draft_war_going()) { continue; }
        if (drama_table[at].who==WHOYOUOWN&&!heirlooms_of(kin.self)) { continue; }
        a=pick_kin(drama_table[at].who,g->year,0);
        if (!a) { continue; }
        if (same_text(drama_table[at].name,"The recipe")&&!kin.who[a].person.female) { continue; }
        b=drama_table[at].who==WHOFEUD?kin.who[a].grudge:pick_kin(WHOKIN,g->year,a);
        if (!b&&name_has(drama_table[at].text,"#")) { continue; }
        run_drama(g,at,a,b,ans);outcome_show(ans);return;
    }
}

#endif
