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
#define TREETRAITS (TREEWORKERS+1)
#define TREEBOOK (TREETRAITS+1)
#define TREEOTHER (TREEBOOK+1)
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
    *p=life.parent[mother];p->mood=60;
}
int parent_book(int mother) { return mother?kin.who[kin.self].mother:kin.who[kin.self].father; }
int parent_gone(int mother) { return !kin_alive(parent_book(mother)); }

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
    if (ask_cousin(g,(int)(c-life.cousins),t)) { text_add(t," -4% next harvest.");town_result(t);family_says(g,ans); }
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
    copy_string(t,cousin_lives[(c->id+c->person.style)%COUSINLIVES]);
    if (cousin_hired(c)) { text_add(t,"\nThey work for you. Visit them under Workers."); }
    else if (here) {
        text_add(t,"\nThey're at the boarding house in town this year.\n");
        text_add(t,willing?"\"I could use the work. And you could use the help, I saw your fence.\"":"\"Work for you? We'd fight by Tuesday. Maybe if we knew each other better, or if you paid better.\"");
        if (!house.evening&&g->year<g->last_year) { supper=n+1;choices[n]="Have supper together";notes[n++]="Takes this season's evening. +2 bond."; }
        if (can_court(g,c)) { court=n+1;choices[n]="Ask to court her";notes[n++]="Takes the day. -4% next harvest."; }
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
    const char *choices[1]={ "Back" },*notes[1]={ "Back to the family tree." };
    char t[300];
    parent_person(&p,mother);
    t[0]='\0';
    if (life.generation) { text_add(t,mother?"She raised you on this farm.":"He ran this farm before you did."); }
    else { text_add(t,mother?"She told you not to go west and then packed you enough bread for a month.":"He gave you $50 and a handshake when you left. Both were firm."); }
    text_add(t,"\n");
    if (parent_gone(mother)) { text_add(t,mother?"She's gone now.":"He's gone now."); }
    else { text_add(t,mother?"She writes every Christmas and asks about your socks.":"He writes when the weather is bad, to say he told you so."); }
    text_add(t,"\nYou got half of what you look like from each of your parents.");
    person_menu(g,&p,mother?"Your mother":"Your father",mother?"Mother":"Father","",-1,t,choices,notes,1,ans);
}

/* names in a box this wide. The letters scoot together when it's a long one */
void draw_fitted(int x,int y,int wide,const char* text,unsigned int color) {
    int n,count=(int)my_strlen(text),step=8;
    char one[2];
    one[1]='\0';
    while (step>6&&count*step>wide) { step--; }
    for (n=0;n<count&&(n+1)*step<=wide+1;n++) { one[0]=text[n];gfx_draw_raw(x+n*step,y,one,color); }
}
void draw_middle(int x,int y,int wide,const char* text,unsigned int color) { draw_fitted(x+bigger(wide-8*(int)my_strlen(text),0)/2,y,wide,text,color); }

/* one person on the tree. The box fits a face, both names and a line under them */
#define TREEWIDE 116
void tree_person(int x,int y,const struct person* p,int year,const char* name,const char* last,const char* under,unsigned int color,int code,int gone) {
    gfx_rect_fill(x,y,TREEWIDE,88,NAVY);gfx_rect(x,y,TREEWIDE,88,color);
    portrait(x+32,y+2,3,p,year,-1);
    draw_middle(x+3,y+60,TREEWIDE-6,name,gone?GRAY:WHITE);draw_middle(x+3,y+69,TREEWIDE-6,last,gone?GRAY:WHITE);
    draw_middle(x+3,y+78,TREEWIDE-6,under,color);
    add_hitbox(x,y,TREEWIDE,88,code);
}
/* somebody's last name, or nothing when they aren't in the book yet */
const char* last_name(int book) { return book?surnames[kin.who[book].last]:""; }

void gui_family_tree(struct game* g) {
    struct person p;
    char name[40],under[40];
    int i,n,x,y,kids=0,home=0,step;
    ui_screen("You & family",GOLD);
    /* your father and mother */
    for (i=0;i<2;i++) {
        parent_person(&p,i);n=parent_gone(i);
        copy_string(under,i?"Mother, ":"Father, ");if (n) { text_add(under,"gone"); } else { text_add_int(under,g->year-p.born); }
        tree_person(146+i*132,62,&p,n&&kin_at(parent_book(i))->died?kin_at(parent_book(i))->died:g->year,kin_at(parent_book(i))->name,last_name(parent_book(i)),under,n?GRAY:WHITE,TREEPA+i,n);
    }
    gfx_hline(262,277,105,GOLD);gfx_vline(270,105,166,GOLD);
    /* the two of them were family before they were married, so the line goes all the way around */
    if (kin_steps(parent_book(0),parent_book(1),&i,&n)) { gfx_hline(204,336,56,GOLD);gfx_vline(204,56,62,GOLD);gfx_vline(336,56,62,GOLD); }
    /* your father's brother had kids too */
    gfx_hline(270,526,158,GOLD);gfx_vline(526,158,166,GOLD);
    gfx_draw_raw(420,70,"Aunts, uncles and their kids",GRAY);
    gfx_draw_raw(420,86,"Green cousins are in town and you can",GRAY);gfx_draw_raw(420,98,"talk to them about a job.",GRAY);
    /* you and your wife */
    copy_string(under,"You, ");text_add_int(under,farmer_age(g->year));
    tree_person(house.bond?146:212,166,&life.self,g->year,kin_at(kin.self)->name,last_name(kin.self),under,GOLD,TREEYOU,0);
    if (house.bond) {
        gfx_hline(262,277,209,house.married?RED:GRAY);
        copy_string(under,house.married?"Wife":"Courting");
        tree_person(278,166,&life.town[house.partner].person,g->year,local_name(house.partner),last_name(life.town[house.partner].book),under,RED,TREEWIFE,0);
    }
    gfx_vline(526,166,172,GOLD);
    for (i=0;i<COUSINS;i++) {
        struct cousin* c=&life.cousins[i];
        int here=c->here==g->year,hired=cousin_hired(c);
        x=412+(i%2)*124+(i%2)*4;x=(i<2)?412+i*124:412+(i-2)*124;y=172+(i/2)*92;
        name[0]='\0';add_hand_name(name,c->id);
        tree_person(x,y,&c->person,g->year,name,last_name(c->book),hired?"Works for you":here?"In town!":"Far away",hired?CYAN:here?GREEN:GRAY,TREECOUSIN+i,0);
    }
    /* kids */
    for (i=0;i<labor.kid_count;i++) { kids++;if (labor.kids[i].status!=KIDGONE) { home++; } }
    y=366;step=kids?smaller(112,740/kids):61; /* the fewer there are the more room they get */
    if (kids) { gfx_vline(270,house.married?209:252,y-8,GOLD);gfx_hline(UILEFT+20,UILEFT+20+(kids-1)*step,y-8,GOLD); }
    else { gfx_draw_raw(UILEFT,y+20,house.married?"No kids yet.":"No kids yet. Meet somebody in Town first.",GRAY); }
    n=0;
    for (i=0;i<labor.kid_count;i++) {
        struct kid* k=&labor.kids[i];
        x=UILEFT+i*step;
        gfx_vline(x+20,y-8,y,GOLD);
        gfx_rect_fill(x,y,step-4,76,NAVY);gfx_rect(x,y,step-4,76,k->status==KIDGONE?GRAY:WHITE);
        portrait(x+(step-4-34)/2,y+3,2,&k->person,g->year,-1);
        draw_middle(x+2,y+43,step-8,kid_names[k->name],WHITE);draw_middle(x+2,y+53,step-8,last_name(k->book?k->book:kin.self),WHITE);
        under[0]='\0';
        if (k->status==KIDGONE) { text_add(under,"Moved"); } else if (k->status==KIDCOLLEGE) { text_add(under,"School"); } else if (k->status==KIDWAR) { text_add(under,"At war"); } else { text_add_int(under,kid_age(k,g->year)); }
        gfx_draw_raw(x+(step-4-8*(int)my_strlen(under))/2,y+64,under,GRAY);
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
    add_button(UILEFT+380,520,180,32,"Family traits",TREETRAITS,0,0);
    add_button(UILEFT+570,520,170,32,"Family book",TREEBOOK,0,0);
    ui_hint("Click somebody to see who they are. The gold lines are family.");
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
    if (gfx_present()) {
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
        print_int(TREEWORKERS);print_text("-Workers\n");print_int(TREETRAITS);print_text("-Family traits\n");print_int(TREEBOOK);print_text("-Family book\n");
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
        else if (pick==TREETRAITS) { family_traits(g,ans); }
        else if (pick==TREEBOOK) { family_book(g,ans); }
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
