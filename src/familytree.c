#ifndef FAMILYTREE
#define FAMILYTREE

/*
You & family: everybody you're related to on one tree. Click somebody to see who they are. Cousins live all over, and
they come through town now and then. You can hire one who's in town and wants the job.
*/

#define TREEYOU 2
#define TREEWIFE 3
#define TREEPA 4
#define TREEMA 5
#define TREECOUSIN 6
#define TREEWORKERS (TREECOUSIN+COUSINS)
#define TREEOTHER (TREEWORKERS+1)
#define TREEKID (TREEOTHER+LOCALS)

/* where a cousin lives and what they're like */
#define COUSINLIVES 10
const char* cousin_lives[COUSINLIVES]={
    "They run a ferry with one oar and a lot of opinions.",
    "They work in a tannery and nobody sits next to them at church.",
    "They've started four businesses. The last one was hats for cows.",
    "They keep bees and talk to them.",
    "They play the fiddle at weddings, invited or not.",
    "They were going to be a preacher until they met the other preachers.",
    "They're the best shot in the family and they'll tell you about it.",
    "They haul freight with a mule named Senator.",
    "They still owe you a dollar from when you were 9.",
    "They pulled you out of the river when you were kids, and they bring it up a lot."
};

int cousin_hired(const struct cousin* c) { return hand_index(c->id)>=0; }
int cousin_willing(const struct cousin* c) { return c->bond>=2||pay_steps[labor.pay]>=110||(c->person.mood+c->person.style)%3==0; }

void parent_person(struct person* p,int mother) {
    /* you got one side from each of them, so that's what they look like */
    *p=life.self;
    p->female=mother;p->born=life.self.born-(mother?24:27);
    p->side[0]=p->side[1]=life.self.side[mother];
    p->style=(life.self.style*7+(mother?91:33))%256;p->scar=0;p->illness=0;p->sick_until=0;
}
int parent_lives(int mother) { return 62+(life.self.style*(mother?5:3)+(mother?7:0))%19; }

void hire_cousin(struct game* g,struct cousin* c) {
    struct person looking=life.applicant;
    int next=roster.next,ad=life.ad;
    life.applicant=c->person;roster.next=c->id;
    if (hire_hand(g->year)) { roster.people[roster.count-1].friend.bond=c->bond; }
    life.applicant=looking;roster.next=next;life.ad=ad;c->here=0;
}

void meet_cousin(struct game* g,struct cousin* c,int* ans) {
    const char *choices[4]={ "Back" },*notes[4]={ "Back to the family tree." };
    int n=1,supper=0,hire=0,letter=0,pick,willing=cousin_willing(c),here=c->here==g->year;
    char t[500],name[24],wage[90];
    name[0]='\0';add_hand_name(name,c->id);
    copy_string(t,cousin_lives[(c->id+c->person.style)%COUSINLIVES]);
    if (cousin_hired(c)) { text_add(t,"\nThey work for you. Visit them under Workers."); }
    else if (here) {
        text_add(t,"\nThey're at the boarding house in town this year.\n");
        text_add(t,willing?"\"I could use the work. And you could use the help, I saw your fence.\"":"\"Work for you? We'd fight by Tuesday. Maybe if we knew each other better, or if you paid better.\"");
        if (!house.evening&&g->year<g->last_year) { supper=n+1;choices[n]="Have supper together";notes[n++]="Takes this season's evening. +2 bond."; }
        if (willing&&crew_space()&&g->year<g->last_year) {
            copy_string(wage,"Wage ");text_add_wage(wage,pay_rate());text_add(wage," per year, starting next harvest.");
            hire=n+1;choices[n]="Hire them";notes[n++]=wage;
        } else if (willing) { text_add(t,"\nYou don't have room for another worker."); }
    } else {
        text_add(t,"\nThey live a few days away. A letter might get them to visit next year.");
        if (c->wrote==g->year) { text_add(t,"\nYou wrote to them this year."); }
        else { letter=n+1;choices[n]="Write a letter $1";notes[n++]="They probably visit next year. +1 bond."; }
    }
    pick=person_menu(g,&c->person,name,"Cousin","",c->bond,t,choices,notes,n,ans);
    if (pick==supper) {
        house.evening=4;c->bond=smaller(5,c->bond+2);
        copy_string(t,"Supper with ");text_add(t,name);text_add(t,". You told all the old stories. +2 bond, -4% next harvest.");town_result(t);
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
    const char *choices[1]={ "Back" },*notes[1]={ "Back to the family tree." };
    char t[300];
    int age;
    parent_person(&p,mother);age=g->year-p.born;
    t[0]='\0';
    if (life.generation) { text_add(t,mother?"She raised you on this farm.":"He ran this farm before you did."); }
    else { text_add(t,mother?"She told you not to go west and then packed you enough bread for a month.":"He gave you $50 and a handshake when you left. Both were firm."); }
    text_add(t,"\n");
    if ((life.generation&&!mother)||age>parent_lives(mother)) { text_add(t,mother?"She's gone now.":"He's gone now."); }
    else { text_add(t,mother?"She writes every Christmas and asks about your socks.":"He writes when the weather is bad, to say he told you so."); }
    text_add(t,"\nYou got half of what you look like from each of your parents.");
    person_menu(g,&p,mother?"Your mother":"Your father",mother?"Mother":"Father","",-1,t,choices,notes,1,ans);
}

/* one person on the tree. The box fits a face, a name and a line under it */
#define TREEWIDE 116
void tree_person(int x,int y,const struct person* p,int year,const char* name,const char* under,unsigned int color,int code,int gone) {
    gfx_rect_fill(x,y,TREEWIDE,88,NAVY);gfx_rect(x,y,TREEWIDE,88,color);
    portrait(x+32,y+4,3,p,year,-1);
    if (gone) { gfx_rect_hatch(x+30,y+3,56,58,NAVY,3); }
    gfx_draw_raw(x+(TREEWIDE-8*(int)my_strlen(name))/2,y+64,name,gone?GRAY:WHITE);
    gfx_draw_raw(x+(TREEWIDE-8*(int)my_strlen(under))/2,y+75,under,color);
    add_hitbox(x,y,TREEWIDE,88,code);
}

void gui_family_tree(struct game* g) {
    struct person p;
    char name[40],under[40];
    int i,n,x,y,kids=0,home=0,step;
    ui_screen("You & family",GOLD);
    /* your father and mother */
    for (i=0;i<2;i++) {
        parent_person(&p,i);n=(life.generation&&!i)||g->year-p.born>parent_lives(i);
        under[0]='\0';if (n) { text_add(under,"Passed away"); } else { text_add(under,"Age ");text_add_int(under,g->year-p.born); }
        tree_person(146+i*132,62,&p,g->year,i?"Mother":"Father",under,n?GRAY:WHITE,TREEPA+i,n);
    }
    gfx_hline(262,277,105,GOLD);gfx_vline(270,105,166,GOLD);
    /* your father's brother had kids too */
    gfx_hline(270,526,158,GOLD);gfx_vline(526,158,166,GOLD);
    gfx_draw_raw(420,70,"Aunts, uncles and their kids",GRAY);
    gfx_draw_raw(420,86,"Green cousins are in town and you can",GRAY);gfx_draw_raw(420,98,"talk to them about a job.",GRAY);
    /* you and your wife */
    under[0]='\0';text_add(under,"Age ");text_add_int(under,farmer_age(g->year));
    tree_person(house.bond?146:212,166,&life.self,g->year,farmer_name(),under,GOLD,TREEYOU,0);
    if (house.bond) {
        gfx_hline(262,277,209,house.married?RED:GRAY);
        copy_string(under,house.married?"Wife":"Courting");
        tree_person(278,166,&life.town[house.partner].person,g->year,local_name(house.partner),under,RED,TREEWIFE,0);
    }
    gfx_vline(526,166,172,GOLD);
    for (i=0;i<COUSINS;i++) {
        struct cousin* c=&life.cousins[i];
        int here=c->here==g->year,hired=cousin_hired(c);
        x=412+(i%2)*124+(i%2)*4;x=(i<2)?412+i*124:412+(i-2)*124;y=172+(i/2)*92;
        name[0]='\0';add_hand_name(name,c->id);
        tree_person(x,y,&c->person,g->year,name,hired?"Works for you":here?"In town!":"Far away",hired?CYAN:here?GREEN:GRAY,TREECOUSIN+i,0);
    }
    /* kids */
    for (i=0;i<labor.kid_count;i++) { kids++;if (labor.kids[i].status!=KIDGONE) { home++; } }
    y=366;
    if (kids) { gfx_vline(270,house.married?209:252,y-8,GOLD);gfx_hline(UILEFT+20,smaller(760,UILEFT+20+(kids-1)*61),y-8,GOLD); }
    else { gfx_draw_raw(UILEFT,y+20,house.married?"No kids yet.":"No kids yet. Meet somebody at the Tavern first.",GRAY); }
    step=(kids>12)?740/kids:61;
    n=0;
    for (i=0;i<labor.kid_count;i++) {
        struct kid* k=&labor.kids[i];
        x=UILEFT+i*step;
        gfx_vline(x+20,y-8,y,GOLD);
        gfx_rect_fill(x,y,step-4,76,NAVY);gfx_rect(x,y,step-4,76,k->status==KIDGONE?GRAY:WHITE);
        portrait(x+(step-4-34)/2,y+3,2,&k->person,g->year,-1);
        copy_string(name,kid_names[k->name]);if ((int)my_strlen(name)>(step-6)/8) { name[(step-6)/8]='\0'; }
        gfx_draw_raw(x+(step-4-8*(int)my_strlen(name))/2,y+45,name,WHITE);
        under[0]='\0';
        if (k->status==KIDGONE) { text_add(under,"Moved"); } else if (k->status==KIDCOLLEGE) { text_add(under,"School"); } else { text_add_int(under,kid_age(k,g->year)); }
        gfx_draw_raw(x+(step-4-8*(int)my_strlen(under))/2,y+59,under,GRAY);
        if (k->status!=KIDGONE) { add_hitbox(x,y,step-4,76,TREEKID+n);n++; }
    }
    /* kids in town with somebody else */
    x=UILEFT;
    for (i=0;i<LOCALS;i++) {
        struct contact* c=&life.town[i];
        if (!c->support_start) { continue; }
        copy_string(name,kid_names[c->child_name]);text_add(name," / ");text_add(name,local_name(i));
        add_button(x,456,200,32,name,TREEOTHER+i,0,0);x+=210;
    }
    gfx_draw_raw(UILEFT,500,town_note,CYAN);
    add_button(UILEFT,520,180,32,"Back",1,0,0);
    add_button(UILEFT+190,520,180,32,"Workers",TREEWORKERS,0,0);
    ui_hint("Click somebody to see who they are. The gold lines are family.");
}

void farmer_profile(struct game* g,int* ans);

void family_menu(struct game* g,int* ans) {
    int i,n,pick,most;
    char t[200];
    town_note[0]='\0';
    for (;;) {
        gui_basic_utils(g->money,g->year);
        if (gfx_present()) { gui_family_tree(g); }
        n=0;for (i=0;i<labor.kid_count;i++) { if (labor.kids[i].status!=KIDGONE) { n++; } }
        most=TREEKID+n-1;
        t[0]='\0';text_add(t,"\n=== You & family ===\n1-Back\n2-You\n");
        if (house.bond) { text_add(t,"3-");text_add(t,local_name(house.partner));text_add(t,house.married?", your wife\n":", courting\n"); }
        text_add(t,"4-Your father\n5-Your mother\n");print_text(t);
        for (i=0;i<COUSINS;i++) {
            t[0]='\0';text_add_int(t,TREECOUSIN+i);text_add(t,"-Cousin ");add_hand_name(t,life.cousins[i].id);
            text_add(t,cousin_hired(&life.cousins[i])?", works for you\n":life.cousins[i].here==g->year?", in town\n":", far away\n");print_text(t);
        }
        print_int(TREEWORKERS);print_text("-Workers\n");
        for (i=0;i<LOCALS;i++) { if (life.town[i].support_start) { print_int(TREEOTHER+i);print_text("-");print_text(kid_names[life.town[i].child_name]);print_text(", in town\n"); } }
        for (i=0,n=0;i<labor.kid_count;i++) { if (labor.kids[i].status!=KIDGONE) { print_int(TREEKID+n);print_text("-");print_text(kid_names[labor.kids[i].name]);print_text("\n");n++; } }
        pick=wait_for_pick("Who? ",most,ans);
        town_note[0]='\0';
        if (pick==1) { return; }
        if (pick==TREEYOU) { farmer_profile(g,ans); }
        else if (pick==TREEWIFE) { if (house.bond) { household_detail(g,ans); } }
        else if (pick==TREEPA||pick==TREEMA) { meet_parent(g,pick==TREEMA,ans); }
        else if (pick<TREEWORKERS) { meet_cousin(g,&life.cousins[pick-TREECOUSIN],ans); }
        else if (pick==TREEWORKERS) { hiring_menu(g,ans); }
        else if (pick<TREEKID) {
            struct contact* c=&life.town[pick-TREEOTHER];
            const char *choices[1]={ "Back" },*notes[1]={ "Back to the family tree." };
            if (c->support_start) {
                person_menu(g,&c->child,kid_names[c->child_name],c->child.female?"Daughter":"Son","Lives away",-1,
                    g->year-c->support_start>=18?"Grown and living away.":c->pay_support?"Lives with their mother in town. Support continues until 18.":"Lives with their mother in town.",choices,notes,1,ans);
            }
        } else { t[0]='\0';if (visit_member(g,roster.count+pick-TREEKID,ans,t)) { town_result(t); } }
    }
}

#endif
