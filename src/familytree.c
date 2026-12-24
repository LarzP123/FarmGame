#ifndef FAMILYTREE
#define FAMILYTREE

/*
You & family: everybody you're related to on one tree. Click somebody to see who they are. Cousins live all over, and
they come through town now and then. You can hire one who's in town and wants the job.
*/

#define TREEWORKERS 2
#define TREETRAITS 3
#define TREEBOOK 4
#define TREEMORE 5                    /* cousins who aren't on the tree */
#define TREEOTHER (TREEMORE+COUSINS)  /* kids in town with somebody else */
#define TREEFIRST (TREEOTHER+LOCALS)

/* where a cousin lives and what they're like */
#define COUSINLIVES 10
const char* cousin_lives[COUSINLIVES]={
    "runs a ferry with one oar and a lot of opinions.",
    "works in a tannery, and nobody sits close at church.",
    "started four businesses. The last one was hats for cows.",
    "keeps bees and talks to them.",
    "plays the fiddle at weddings, invited or not.",
    "was going to be a preacher until meeting the other preachers.",
    "is the best shot in the family and will tell you about it.",
    "hauls freight with a mule named Senator.",
    "still owes you a dollar from when you were 9.",
    "pulled you out of the river when you were kids, and brings it up a lot."
};

int cousin_hired(const struct cousin* c) { return hand_index(c->id)>=0; }
int cousin_willing(const struct cousin* c) { return !c->person.female&&(c->bond>=2||pay_steps[labor.pay]>=110||(c->person.mood+c->person.style)%3==0); }

void parent_person(struct person* p,int mother) {
    *p=life.parent[mother];p->mood=60;
}

/* what somebody at the table has to say about whoever you're courting */
#define KINLINES 10
const char* kin_fine[KINLINES]={
    "\"Well, she already knows where the good plates are.\"",
    "\"Huh. Good. One less person to invite for Christmas.\"",
    "\"I like her. I always liked her. Pass the potatoes.\"",
    "\"Be nice to her. And wash your neck.\"",
    "\"Fine by me. She's a better shot than you are.\"",
    "\"About time. You've been mooning at her since the picnic.\"",
    "\"Does she know about the snoring?\"",
    "\"She ate two helpings. I trust that.\"",
    "\"The dog likes her, and the dog doesn't like you.\"",
    "\"Good. Somebody has to tell you when your shirt's on backwards.\""
};
void family_says(struct game* g,int* ans) {
    const char *choices[1]={ "Pass the bread" },*notes[1]={ "" };
    struct person who;
    int i=rand_range(0,1);
    char name[24];
    copy_string(name,i?"Your mother":"Your father");
    parent_person(&who,i);
    if (parent_gone(i)) {
        i=rand_range(0,COUSINS-1);who=life.cousins[i].person;
        name[0]='\0';add_hand_name(name,life.cousins[i].id);
    }
    person_menu(g,&who,name,"At Sunday supper","",-1,kin_fine[rand_range(0,KINLINES-1)],choices,notes,1,ans);
}

/* a spot in town for somebody you want to court, or NOPERSON */
int courting_spot(void) {
    int i;
    for (i=0;i<LOCALS;i++) {
        if (life.pending==i||life.town[i].support_start||(house.bond&&house.partner==i)) { continue; }
        return i;
    }
    return NOPERSON;
}
int can_court(struct game* g,const struct cousin* c) {
    return cousin_free(c->book,g->year)>=0&&c->bond>=3&&!house.evening&&g->year<g->last_year&&courting_spot()>=0;
}
void court_cousin(struct game* g,struct cousin* c,int* ans) {
    char t[300];
    house.evening=4;
    if (ask_cousin(g,(int)(c-life.cousins),t)) { text_add(t," You were gone all day, so 4% less grows.");town_result(t);family_says(g,ans); }
    else { town_result(t); }
}

void hire_cousin(struct game* g,struct cousin* c) {
    struct person looking=life.applicant;
    int next=roster.next,ad=life.ad;
    life.applicant=c->person;roster.next=c->id;
    if (hire_hand(g->year)) { roster.people[roster.count-1].friend.bond=c->bond; }
    life.applicant=looking;roster.next=next;life.ad=ad;c->here=0;
}

void meet_cousin(struct game* g,struct cousin* c,int* ans) {
    const char *choices[5]={ "Back" },*notes[5]={ "Back to the family tree." };
    int n=1,supper=0,hire=0,letter=0,pick,willing=cousin_willing(c),here=c->here==g->year;
    int court=0;
    char t[500],name[24],wage[90];
    name[0]='\0';add_hand_name(name,c->id);
    copy_string(t,c->person.female?"She ":"He ");text_add(t,cousin_lives[(c->id+c->person.style)%COUSINLIVES]);
    if (cousin_hired(c)) { text_add(t,c->person.female?"\nShe works for you. Visit her under Workers.":"\nHe works for you. Visit him under Workers."); }
    else if (here) {
        text_add(t,c->person.female?"\nShe's at the boarding house in town this year.\n":"\nHe's at the boarding house in town this year.\n");
        text_add(t,c->person.female?"\"I came to see the family, and to look at the hats. I'm not here to dig.\"":willing?"\"I could use the work. And you could use the help, I saw your fence.\"":"\"Work for you? We'd fight by Tuesday. Maybe if we knew each other better, or if you paid better.\"");
        if (!house.evening&&g->year<g->last_year) { supper=n+1;choices[n]="Have supper together";notes[n++]="+2 bond. A day off the farm, so 4% less grows."; }
        if (can_court(g,c)) { court=n+1;choices[n]="Ask to court her";notes[n++]="A day off the farm, so 4% less grows."; }
        if (willing&&crew_space()&&g->year<g->last_year) {
            copy_string(wage,"Wage ");text_add_wage(wage,pay_rate());text_add(wage," per year, starting next harvest.");
            hire=n+1;choices[n]="Hire them";notes[n++]=wage;
        } else if (willing) { text_add(t,"\nYou don't have room for another worker."); }
    } else {
        text_add(t,c->person.female?"\nShe lives a few days away. ":"\nHe lives a few days away. ");
        if (c->wrote==g->year) { text_add(t,"Your letter to ");text_add(t,hand_first_name(c->id,c->person.origin));text_add(t,c->person.female?" is on its way. She'll probably visit next year.":" is on its way. He'll probably visit next year."); }
        else { text_add(t,c->person.female?"She'll probably visit next year if you write to her.":"He'll probably visit next year if you write to him.");letter=n+1;choices[n]=c->person.female?"Write to her $1":"Write to him $1";notes[n++]="Probably a visit next year. +1 bond."; }
    }
    pick=person_menu(g,&c->person,name,"Cousin","",c->bond,t,choices,notes,n,ans);
    if (pick==supper) {
        house.evening=4;c->bond=smaller(5,c->bond+2);
        copy_string(t,"Supper with ");text_add(t,name);text_add(t,". You told all the old stories. +2 bond. A day off the farm, so 4% less grows.");town_result(t);
    } else if (pick==court) {
        court_cousin(g,c,ans);
    } else if (pick==hire) {
        hire_cousin(g,c);
        copy_string(t,"Your cousin ");text_add(t,name);text_add(t," works for you now. First wages due next harvest.");town_result(t);
    } else if (pick==letter&&town_spend(g,1,JOBSHOPKEEPERS)) {
        c->wrote=g->year;c->bond=smaller(5,c->bond+1);
        copy_string(t,"You wrote to ");text_add(t,name);text_add(t,". +1 bond.");town_result(t);
    }
}

void meet_parent(struct game* g,int mother,int* ans) {
    struct person p;
    const char *choices[5]={ "Back" },*notes[5]={ "Back to the family tree." };
    int n=1,pick,work=0,live=0,leave=0,letter=0,book=parent_book(mother),home=life.roomers&(1<<mother),hired=!mother&&dad_works();
    char t[500],name[40];
    parent_person(&p,mother);
    t[0]='\0';
    if (life.generation) { text_add(t,mother?"She raised you on this farm.":"He ran this farm before you did."); }
    else { text_add(t,mother?"She told you not to go west and then packed you enough bread for a month.":"He gave you $50 and a handshake when you left. Both were firm."); }
    text_add(t,"\n");
    if (parent_gone(mother)) { text_add(t,mother?"She's gone now.":"He's gone now."); }
    else if (home) { text_add(t,mother?"She lives in your spare room, and helps with whatever she can.":"He lives in your spare room, and helps with whatever he can."); }
    else if (hired) { text_add(t,"He works for you now. Visit him under Workers."); }
    else {
        text_add(t,mother?"She writes every Christmas and asks about your socks.":"He writes when the weather is bad, to say he told you so.");
        if (farmer_age(g->year)>=18&&g->year<g->last_year) {
            if (life.asked_in!=g->year) {
                if (!mother&&crew_space()&&g->year-p.born<PARENTWORKS) { work=n+1;choices[n]="Ask him to work for you";notes[n++]="He gets a worker's pay. He might say no."; }
                live=n+1;choices[n]=mother?"Ask her to live with you":"Ask him to live with you";notes[n++]="Costs food, and does some of the work. Might say no.";
            } else { text_add(t,"\nYou already asked one of your parents to move in or work for you this year. Try again next year."); }
            if (kin_at(book)->bond<5) { letter=n+1;choices[n]=mother?"Write to her $1":"Write to him $1";notes[n++]="+1 bond. The more they like you, the more likely they come."; }
        }
    }
    if (home) { leave=n+1;choices[n]=mother?"Ask her to move out":"Ask him to move out";notes[n++]="-2 bond."; }
    text_add(t,"\nYou got half of what you look like from each of your parents.");
    name[0]='\0';kin_full(name,book);
    pick=person_menu(g,&p,name,mother?"Your mother":"Your father","",parent_gone(mother)?-1:kin_at(book)->bond,t,choices,notes,n,ans);
    if (pick==1) { return; }
    if (pick==work||pick==live) {
        life.asked_in=g->year;
        if (rand_range(1,100)>parent_says(mother,pick==work,g->year)) { town_result(pick==work?"He says he already has a job, and it doesn't involve you telling him what to do.":mother?"She says she has her own kitchen, and it's bigger than yours.":"He says he has his own roof, and it leaks less than yours."); }
        else if (pick==work) { hire_dad(g);town_result("Your father works for you now. First wages due next harvest."); }
        else { outcome_start("Room for one more","Room for one more",'*',GOLD,mother?"Ask her to live with you":"Ask him to live with you");parent_moves_in(g,mother,t);outcome_say(t);outcome_show(ans); }
    } else if (pick==leave) {
        life.roomers&=~(1<<mother);kin_bond(book,-2);town_result(mother?"Your mother packed her chair and left. It was a quiet afternoon.":"Your father packed his chair and left. It was a quiet afternoon.");
    } else if (pick==letter&&town_spend(g,1,JOBSHOPKEEPERS)) { kin_bond(book,1);town_result(mother?"You wrote to your mother. +1 bond.":"You wrote to your father. +1 bond."); }
}

/* cousins from too far away to fit on the tree still have a button under it */
int cousin_missing(int i) { return tree_find(life.cousins[i].book)<0; }

void gui_family_tree(struct game* g) {
    char name[60];
    int i,count=0,at=0,wide;
    ui_screen("You & family",GOLD);
    for (i=0;i<COUSINS;i++) { count+=cousin_missing(i); }
    for (i=0;i<LOCALS;i++) { count+=life.town[i].support_start!=0; }
    wide=smaller(182,(748-6*(count-1))/bigger(count,1));
    for (i=0;i<COUSINS;i++) {
        struct cousin* c=&life.cousins[i];
        if (!cousin_missing(i)) { continue; }
        name[0]='\0';add_hand_name(name,c->id);if (wide>170) { text_add(name,cousin_hired(c)?", worker":c->here==g->year?", in town":", cousin"); }
        name[(wide-36)/8]='\0';
        add_button(26+at++*(wide+6),474,wide,26,name,TREEMORE+i,0,c->here==g->year);
    }
    for (i=0;i<LOCALS;i++) {
        if (!life.town[i].support_start) { continue; }
        copy_string(name,kid_names[life.town[i].child_name]);text_add(name,", ");text_add(name,local_name(i));name[(wide-36)/8]='\0';
        add_button(26+at++*(wide+6),474,wide,26,name,TREEOTHER+i,0,0);
    }
    gfx_draw_raw(UILEFT,505,town_note[0]?town_note:"Cousins with a green box are in town, and you can talk to them about a job.",town_note[0]?CYAN:GRAY);
    add_button(UILEFT,520,180,32,"Back",1,0,0);
    add_button(UILEFT+190,520,180,32,"Workers",TREEWORKERS,0,0);
    add_button(UILEFT+380,520,180,32,"Family traits",TREETRAITS,0,0);
    add_button(UILEFT+570,520,170,32,"Family book",TREEBOOK,0,0);
    ui_hint("Click somebody to see who they are, talk to them, or see their own family tree.");
}

/* ─── what runs in the family ───────────────────────────────────── */

#define KINCOLUMNS 12
struct kin_column { const struct person* p;const char* name;int father,mother; }; /* the parents are columns, or -1 */

int kin_columns(struct kin_column* kin) {
    int n=0,i;
    for (i=0;i<2;i++) { kin[n].p=&life.parent[i];kin[n].name=i?"Mother":"Father";kin[n].father=kin[n].mother=-1;n++; }
    kin[n].p=&life.self;kin[n].name=farmer_name();kin[n].father=0;kin[n].mother=1;n++;
    if (house.married) { kin[n].p=&life.town[house.partner].person;kin[n].name=local_name(house.partner);kin[n].father=kin[n].mother=-1;n++; }
    for (i=0;i<labor.kid_count&&n<KINCOLUMNS;i++) {
        if (labor.kids[i].kin) { continue; }
        kin[n].p=&labor.kids[i].person;kin[n].name=kid_names[labor.kids[i].name];
        kin[n].father=2;kin[n].mother=house.married?3:-1;n++;
    }
    return n;
}

/* 2 if they have it, 1 if it must be hiding in them: a parent or a child has it both ways and they don't */
int kin_shows(const struct kin_column* kin,int count,int spot,int trait) {
    int n,gene=born_table[trait].gene;
    if (born_with(kin[spot].p,trait)) { return 2; }
    if (gene==NOGENE||gene==GENEBLOOD||!gene_copies(kin[spot].p,gene)) { return 0; }
    for (n=0;n<count;n++) {
        if ((n==kin[spot].father||n==kin[spot].mother||kin[n].father==spot||kin[n].mother==spot)&&born_with(kin[n].p,trait)) { return 1; }
    }
    return 0;
}

void family_traits(struct game* g,int* ans) {
    struct kin_column kin[KINCOLUMNS];
    const char* sums[4]={ "Strength","Wits","Health","Long life" };
    const unsigned int colors[4]={ GREEN,YELLOW,CYAN,GOLD };
    char t[TIPTEXT],name[12];
    int count=kin_columns(kin),n,row,x,y,i,had,shows,pips;
    gui_basic_utils(g->money,g->year);
    print_text("\n=== What runs in the family ===\n");
    for (n=0;n<count;n++) {
        print_text(kin[n].name);print_text(":");
        for (row=0;row<4;row++) { print_text(" ");print_text(sums[row]);print_text(" ");print_int(gene_sum(kin[n].p,row*3));print_text("/6"); }
        for (row=0;row<BORNCOUNT;row++) {
            shows=kin_shows(kin,count,n,row);
            if (shows) { print_text(shows==2?", ":", can pass on ");print_text(born_table[row].name); }
        }
        print_text("\n");
    }
    if (gfx_ready()) {
        ui_screen("What runs in the family",GOLD);
        for (n=0;n<count;n++) {
            x=170+n*50;
            portrait(x+4,62,2,kin[n].p,g->year,-1);
            copy_string(name,"");for (i=0;i<6&&kin[n].name[i];i++) { name[i]=kin[n].name[i]; }
            name[i]='\0';gfx_draw_raw(x+21-4*i,104,name,WHITE);
        }
        for (row=0;row<4;row++) {
            y=122+row*18;
            gfx_draw_raw(UILEFT,y,sums[row],colors[row]);
            for (n=0;n<count;n++) {
                pips=gene_sum(kin[n].p,row*3);
                for (i=0;i<6;i++) { gfx_rect_fill(170+n*50+i*7,y,5,8,i<pips?colors[row]:NAVY); }
            }
        }
        gfx_hline(UILEFT,770,196,NAVY);
        y=206;
        for (row=0;row<BORNCOUNT;row++) {
            for (had=0,n=0;n<count;n++) { had+=kin_shows(kin,count,n,row)>0; }
            if (!had) { continue; }
            trait_icon(UILEFT,y,2,born_table[row].icon,born_table[row].color);
            gfx_draw_raw(UILEFT+22,y+4,born_table[row].name,WHITE);
            born_text(t,row);add_tip(UILEFT,y-2,136,20,born_table[row].name,t);
            for (n=0;n<count;n++) {
                shows=kin_shows(kin,count,n,row);
                if (shows==2) { trait_icon(183+n*50,y,2,born_table[row].icon,born_table[row].color); }
                else if (shows==1) { gfx_rect(188+n*50,y+5,6,6,born_table[row].color); }
            }
            gfx_hline(UILEFT,770,y+18,COLRGB(18,18,46));
            y+=22;
        }
        if (y==206) { gfx_draw_raw(UILEFT,y,"Nothing out of the ordinary.",GRAY); }
        gfx_draw_wrapped(UILEFT,478,90,"Kids get half from each parent. A picture means they have it. An empty square means it's hiding in them and their kids could still get it.",GRAY);
        add_button(UILEFT,520,180,32,"Back",1,0,0);
    }
    wait_for_pick("1-Back: ",1,ans);
}

void farmer_profile(struct game* g,int* ans);

void family_book(struct game* g,int* ans);
void family_menu(struct game* g,int* ans) {
    int i,n,pick,key,row;
    char t[200];
    town_note[0]='\0';
    for (;;) {
        kin_sync(g->year);tree_of_kin(kin.self,g->year);
        /* somebody you're courting, and kids the book has no room for */
        if (house.bond&&!house.married) {
            struct contact *c=&life.town[house.partner];
            tree_add(c->book?c->book:-KEYPERSON,2,151,&c->person,local_name(house.partner),"",0,0,0);
        }
        for (i=0;i<labor.kid_count;i++) { if (!labor.kids[i].book) { tree_add(-KEYKID-i,3,20+i,&labor.kids[i].person,kid_names[labor.kids[i].name],"",0,kin.self,0); } }
        gui_basic_utils(g->money,g->year);
        if (gfx_ready()) { gui_family_tree(g); }
        t[0]='\0';text_add(t,"\n=== You & family ===\n1-Back\n");text_add_int(t,TREEWORKERS);text_add(t,"-Workers\n");
        text_add_int(t,TREETRAITS);text_add(t,"-Family traits\n");text_add_int(t,TREEBOOK);text_add(t,"-Family book\n");print_text(t);
        for (i=0;i<COUSINS;i++) {
            if (!cousin_missing(i)) { continue; }
            t[0]='\0';text_add_int(t,TREEMORE+i);text_add(t,"-Cousin ");add_hand_name(t,life.cousins[i].id);
            text_add(t,cousin_hired(&life.cousins[i])?", works for you\n":life.cousins[i].here==g->year?", in town\n":", far away\n");print_text(t);
        }
        for (i=0;i<LOCALS;i++) { if (life.town[i].support_start) { print_int(TREEOTHER+i);print_text("-");print_text(kid_names[life.town[i].child_name]);print_text(", in town\n"); } }
        tree_draw(TREEFIRST,g->year);
        pick=wait_for_pick("Who? ",TREEFIRST+tree_count-1,ans);*ans=0;
        town_note[0]='\0';
        if (pick==1) { return; }
        if (pick==TREEWORKERS) { hiring_menu(g,ans); }
        else if (pick==TREETRAITS) { family_traits(g,ans); }
        else if (pick==TREEBOOK) { family_book(g,ans); }
        else if (pick<TREEOTHER) { meet_cousin(g,&life.cousins[pick-TREEMORE],ans); }
        else if (pick<TREEFIRST) {
            struct contact* c=&life.town[pick-TREEOTHER];
            const char *choices[1]={ "Back" },*notes[1]={ "Back to the family tree." };
            if (c->support_start) {
                person_menu(g,&c->child,kid_names[c->child_name],c->child.female?"Daughter":"Son","Lives away",-1,
                    g->year-c->support_start>=18?"Grown and living away.":c->pay_support?"Lives with their mother in town. Support continues until 18.":"Lives with their mother in town.",choices,notes,1,ans);
            }
        } else {
            key=tree[pick-TREEFIRST].key;
            for (i=0,n=0,row=-1;i<labor.kid_count;i++) {
                if (labor.kids[i].status==KIDGONE) { continue; }
                if ((key>0&&labor.kids[i].book==key)||key==-KEYKID-i) { row=n; }
                n++;
            }
            if (key==kin.self) { farmer_profile(g,ans); }
            else if (house.bond&&(key==-KEYPERSON||key==life.town[house.partner].book)) { household_detail(g,ans); }
            else if (key==parent_book(0)||key==parent_book(1)) { meet_parent(g,key==parent_book(1),ans); }
            else if (key>0&&cousin_of_book(key)>=0) { meet_cousin(g,&life.cousins[cousin_of_book(key)],ans); }
            else if (row>=0) { t[0]='\0';if (visit_member(g,roster.count+row,ans,t)) { town_result(t); } }
            else if (key>0) { kin_open(g,key,ans); }
        }
        *ans=0;
    }
}

#endif
