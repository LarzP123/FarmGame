#ifndef KINSCREEN
#define KINSCREEN

/* The family book on the screen: a list of everybody, a page for each of them, where you come from, the family's story, what
gets handed down, and the numbers */

#define BOOKROWS2 18
#define BOOKVIEWS 5
const char* book_views[BOOKVIEWS]={ "Living","Everybody","Grudges","Secrets","Gone" };

void kin_years(char* t,int i) {
    text_add_int(t,kin.who[i].person.born);text_add(t,"-");if (kin.who[i].died) { text_add_int(t,kin.who[i].died); }
}
void cut_text(char* t,int most) { if ((int)my_strlen(t)>most) { t[most]='\0'; } }
void kin_title(char* t,int i) {
    if (i==kin.self) { text_add(t,"You");return; }
    kin_word(t,kin.self,i);if (t[0]>='a'&&t[0]<='z') { t[0]-=32; }
}
/* the last thing worth knowing about somebody, short enough for a row */
unsigned int kin_note(char* t,int i,int year) {
    struct relative *r=&kin.who[i];
    if (r->died) { text_add(t,cause_names[r->cause]);text_add(t,", ");text_add_int(t,r->died-r->person.born);return GRAY; }
    if (r->grudge==kin.self) { text_add(t,"Mad at you");return RED; }
    if (r->grudge) { text_add(t,"Mad at ");text_add(t,kin_at(r->grudge)->name);return ORANGE; }
    if (r->secret&&r->known) { text_add(t,r->known==2?"It came out":"You know it");return MAGENTA; }
    if (heirlooms_of(i)) { text_add(t,"Has an heirloom");return GOLD; }
    if (is_sick(&r->person,year)) { text_add(t,"Sick");return OLIVE; }
    text_add(t,r->money>=150?"Rich":r->money>=60?"Doing well":r->money>=15?"Gets by":"Broke");return r->money>=60?GREEN:r->money>=15?WHITE:GRAY;
}
int kin_in_view(int i,int view) {
    struct relative *r=&kin.who[i];
    switch (view) {
        case 0: { return !r->died; }
        case 1: { return 1; }
        case 2: { return !r->died&&r->grudge; }
        case 3: { return r->secret&&r->known; }
        default: { return r->died!=0; }
    }
}

/* somebody small enough to click on: a face, a name and what they are */
void kin_box(int x,int y,int i,const char* what,int code,int year) {
    struct relative *r=kin_at(i);
    char t[60];
    gfx_rect_fill(x,y,166,44,NAVY);gfx_rect(x,y,166,44,!i?COLRGB(50,50,80):r->died?GRAY:i==kin.self?GOLD:WHITE);
    if (!i) { gfx_draw_raw(x+44,y+10,"Nobody knows",GRAY);copy_string(t,what);cut_text(t,15);gfx_draw_raw(x+44,y+26,t,GRAY);return; }
    portrait(x+4,y+3,2,&r->person,r->died?r->died:year,-1);
    draw_fitted(x+44,y+3,118,r->name,r->died?GRAY:WHITE);draw_fitted(x+44,y+13,118,surnames[r->last],r->died?GRAY:WHITE);
    t[0]='\0';kin_years(t,i);gfx_draw_raw(x+44,y+23,t,GRAY);person_row(x+122,y+23,1,42,&r->person,"",r->died?r->died:year);
    copy_string(t,what);cut_text(t,15);gfx_draw_raw(x+44,y+33,t,GOLD);
    add_hitbox(x,y,166,44,code);
}

void kin_about(char* t,int i,int year) {
    struct relative *r=&kin.who[i];
    const struct person *p=&r->person;
    int n,x;
    text_add(t,r->died?"Was ":"Is ");
    if (i==kin.self) { text_add(t,"a farmer"); }
    else if (r->job) { x=kin_jobs[r->job].name[0];text_add(t,x=='A'||x=='O'?"an ":"a ");for (n=0;kin_jobs[r->job].name[n];n++) { text_add_char(t,n?kin_jobs[r->job].name[n]:(char)(kin_jobs[r->job].name[0]+32)); } }
    else { text_add(t,kin_age(i,year)<18?"a kid":!r->person.female?(kin_age(i,year)>=60?"retired":"looking for work"):r->spouse&&!kin_alive(r->spouse)?"a widow":r->kids&&r->spouse?"a mom at home":r->spouse?"a wife at home":"at home with the family"); }
    text_add(t,same_text(kin_jobs[r->job].name,"Farmer")&&kin_age(i,year)>=18&&!(r->live==LIVEHOME||r->live==LIVEYOU)?" near ":" in ");text_add(t,r->live==LIVEHOME||r->live==LIVEYOU?"your county":kin_places[r->place]);text_add(t,". ");
    text_add(t,r->died?"Liked ":"Likes ");text_add(t,kin_like(p->style,0));text_add(t,", ");text_add(t,kin_like(p->style,1));
    text_add(t," and ");text_add(t,kin_like(p->style,2));text_add(t,r->died?". Couldn't stand ":". Can't stand ");text_add(t,kin_hates[p->style%KINHATES]);text_add(t,". ");
    text_add(t,quirk_table[p->quirks[0]].name);text_add(t," and ");text_add(t,quirk_table[p->quirks[1]].name);text_add(t,". ");
    if (hidden_sum(p,HIDTEMPER)>=4) { text_add(t,r->died?"Had a temper you could cook on. ":"Has a temper you could cook on. "); }
    if (gene_sum(p,GENEWITS)>=5) { text_add(t,i==kin.self?"Quick with numbers. ":r->died?"Was quicker than you. ":"Quicker than you. "); }
    if (gene_sum(p,GENEMUSCLE)>=5) { text_add(t,r->died?"Could lift a calf. ":"Can lift a calf. "); }
}

/* everything about one person. Returns the next person to look at, or 0 to go back. Under 0 is somebody's family tree */
int kin_page(struct game* g,int i,int* ans) {
    int n,x,y,pick,count,shown=0,codes[24],used=1,list[12],shared;
    struct relative *r=&kin.who[i];
    char t[700],line[200];
    unsigned int color;
    codes[0]=0;
    gui_basic_utils(g->money,g->year);
    t[0]='\0';kin_full(t,i);
    print_text("\n=== ");print_text(t);print_text(" ===\n1-Back\n");
    if (gfx_ready()) {
        ui_screen("The family book",GOLD);
        gfx_rect_fill(30,62,102,109,NAVY);gfx_rect(30,62,102,109,r->died?GRAY:GOLD);
        portrait_stand(81,170,5,105,&r->person,r->died?r->died:g->year,-1);
        gfx_draw_big_string(146,64,t,2,GOLD);
        t[0]='\0';kin_title(t,i);text_add(t,"   ");kin_years(t,i);text_add(t,r->died?"   Lived to ":"   Age ");text_add_int(t,kin_age(i,g->year));
        if (i!=kin.self&&!r->died) { text_add(t,"   Bond ");text_add_int(t,r->bond);text_add(t,"/5   Mood ");text_add_int(t,r->mood); }
        gfx_draw_raw(146,90,t,WHITE);
        t[0]='\0';kin_about(t,i,g->year);y=gfx_draw_wrapped(146,106,77,t,WHITE);
        line[0]='\0';color=kin_note(line,i,g->year);
        t[0]='\0';text_add(t,line);
        shared=kin_shared(r->father,r->mother,9);
        if (shared) { text_add(t,"   Same genes from both sides: ");text_add_tenths(t,shared*1000/1024);text_add(t,"%"); }
        gfx_draw_raw(146,y+2,t,color);
        person_row(560,154,2,206,&r->person,"",r->died?r->died:g->year);
        gfx_hline(UILEFT,770,177,NAVY);
        /* parents, who they married, and the kids */
        kin_box(30,186,r->father,"Father",used+1,g->year);codes[used++]=r->father;
        kin_box(30,234,r->mother,"Mother",used+1,g->year);codes[used++]=r->mother;
        if (r->spouse) { copy_string(line,kin_at(r->spouse)->person.female?"Wife, ":"Husband, ");text_add_int(line,r->wed);kin_box(30,282,r->spouse,line,used+1,g->year);codes[used++]=r->spouse; }
        if (r->grudge) { copy_string(line,"Can't stand");kin_box(30,330,r->grudge,line,used+1,g->year);codes[used++]=r->grudge; }
        count=kin_children(i,list,12,0);
        t[0]='\0';text_add(t,count?"Kids":"No kids");if (count) { text_add(t,"  ");text_add_int(t,count); }
        gfx_draw_raw(210,186,t,GOLD);
        for (n=0;n<count&&n<9;n++) { t[0]='\0';kin_title(t,list[n]);kin_box(210+(n%3)*180,202+(n/3)*50,list[n],t,used+1,g->year);codes[used++]=list[n]; }
        /* what they're known for */
        gfx_draw_raw(210,360,"What the book says",GOLD);y=376;
        if (r->grudge) { t[0]='\0';kin_story(t,grudge_table[r->why],i,r->grudge,0);text_add(t," Since ");text_add_int(t,r->mad);text_add(t,".");if (t[0]>='a'&&t[0]<='z') { t[0]-=32; } y=gfx_draw_wrapped(210,y,69,t,ORANGE)+4; }
        if (r->secret&&r->known) { t[0]='\0';kin_story(t,secret_table[r->secret].text,i,0,secret_money(i));y=gfx_draw_wrapped(210,y,69,t,MAGENTA)+4; }
        for (n=0;n<HEIRLOOMS&&y<500;n++) { if (kin.things[n].made&&kin.things[n].owner==i) { t[0]='\0';text_add(t,"Has ");text_add(t,heirloom_name(n));text_add(t," from ");text_add_int(t,kin.things[n].made);text_add(t,kin.things[n].stolen?", and took it without asking.":".");y=gfx_draw_wrapped(210,y,69,t,GOLD)+4; } }
        for (n=kin.log_count-1;n>=0&&y<500;n--) {
            struct kin_line *said=kin_line_at(n);
            if (said->a!=i&&said->b!=i) { continue; }
            t[0]='\0';text_add_int(t,said->year);gfx_draw_raw(210,y,t,GRAY);
            y=gfx_draw_wrapped(250,y,64,said->text,said->color)+4;shown++;
        }
        if (!shown) { gfx_draw_raw(210,y,"Nothing anybody wrote down.",GRAY); }
        add_button(UILEFT,520,140,32,"Back",1,0,0);add_button(UILEFT+150,520,160,32,"Family tree",used+1,0,0);
        ui_hint("Click a face to go to their page.");
    } else {
        t[0]='\0';kin_about(t,i,g->year);print_text(t);print_text("\n");
        codes[used++]=r->father;codes[used++]=r->mother;if (r->spouse) { codes[used++]=r->spouse; }
        if (r->grudge) { codes[used++]=r->grudge; }
        count=kin_children(i,list,12,0);for (n=0;n<count&&n<9;n++) { codes[used++]=list[n]; }
    }
    codes[used++]=-i;t[0]='\0';text_add_int(t,used);text_add(t,"-Family tree\n");print_text(t);
    for (n=1;n<used;n++) { if (codes[n]>0) { t[0]='\0';text_add_int(t,n+1);text_add(t,"-");kin_full(t,codes[n]);text_add(t,"\n");print_text(t); } }
    for (x=0;!x;) { pick=wait_for_pick("Who next? ",used,ans);*ans=0;x=pick==1||codes[pick-1]; }
    return codes[pick-1];
}

/* you, your parents, their parents and theirs. Four generations back, or as far as anybody wrote down */
#define ROOTSMOST 31
#define ROOTWIDE 130
struct root { int who,deep,y,seen; };
/* everybody somebody comes from, once each, however many ways there are to get to them. Returns how many */
int find_roots(struct root* list,int from,int most) {
    int n,k,side,up,count=1,again=1;
    list[0].who=from;list[0].deep=0;
    for (;again;) {
        again=0;
        for (n=0;n<count;n++) {
            if (list[n].deep>=most) { continue; }
            for (side=0;side<2;side++) {
                up=side?kin.who[list[n].who].mother:kin.who[list[n].who].father;
                if (!up) { continue; }
                for (k=0;k<count&&list[k].who!=up;k++) { }
                if (k==count) { if (count>=ROOTSMOST) { continue; } list[count].who=up;list[count++].deep=list[n].deep+1;again=1; }
                /* they go as far back as the longest way there */
                else if (list[k].deep<=list[n].deep) { list[k].deep=list[n].deep+1;again=1; }
            }
        }
    }
    return count;
}
int root_spot(const struct root* list,int count,int who) {
    int n;
    for (n=0;n<count;n++) { if (who&&list[n].who==who) { return n; } }
    return -1;
}
/* every column goes in the order of the kids in the one before it, so the lines cross as little as they can. When there
are fewer people than kids, the two sides are coming back together, and so do they */
void place_roots(struct root* list,int count,int most) {
    int deep,n,k,sum,kids,here,before=1,gap,pick,row;
    list[0].y=282;
    for (deep=1;deep<=most;deep++) {
        here=0;
        for (n=0;n<count;n++) {
            if (list[n].deep!=deep) { continue; }
            here++;sum=kids=0;
            for (k=0;k<count;k++) { if (list[k].deep<deep&&(kin.who[list[k].who].father==list[n].who||kin.who[list[k].who].mother==list[n].who)) { sum+=list[k].y;kids++; } }
            list[n].seen=sum*4/bigger(kids,1)+kin.who[list[n].who].person.female;
        }
        gap=440/bigger(here,1);if (here<=before) { gap=smaller(gap,64); }
        for (row=0;row<here;row++) {
            pick=-1;
            for (n=0;n<count;n++) { if (list[n].deep==deep&&list[n].seen>=0&&(pick<0||list[n].seen<list[pick].seen)) { pick=n; } }
            list[pick].seen=-1;list[pick].y=282+(2*row-here+1)*gap/2;
        }
        before=here;
    }
}
int kin_roots(struct game* g,int from,int* ans) {
    struct root list[ROOTSMOST];
    int count,most=4,wide,n,k,x,y,pa,ma,pick,mixed=0; /* mixed is when somebody is two generations at once */
    const char* names[5]={ "","Parents","Grandparents","Great","Great-great" };
    char t[60];
    count=find_roots(list,from,most);
    for (n=k=0;n<count;n++) { k+=list[n].deep==4; }
    if (k>8) { count=find_roots(list,from,--most); }
    for (most=n=0;n<count;n++) { most=bigger(most,list[n].deep); }
    place_roots(list,count,most);
    wide=most>3?156:most>2?205:240;
    gui_basic_utils(g->money,g->year);
    print_text("\n=== Where you come from ===\n1-Back\n");
    if (gfx_ready()) {
        ui_screen("Where you come from",GOLD);
        /* a line from every couple to every kid they had */
        for (n=0;n<count;n++) {
            pa=root_spot(list,count,kin.who[list[n].who].father);ma=root_spot(list,count,kin.who[list[n].who].mother);
            if (pa>=0&&list[pa].deep<=list[n].deep) { pa=-1; }
            if (ma>=0&&list[ma].deep<=list[n].deep) { ma=-1; }
            if (pa<0&&ma<0) { continue; }
            if (pa<0) { pa=ma; } if (ma<0) { ma=pa; }
            mixed|=list[pa].deep!=list[n].deep+1||list[ma].deep!=list[n].deep+1;
            x=22+smaller(list[pa].deep,list[ma].deep)*wide-10;y=(list[pa].y+list[ma].y)/2;
            /* a long one goes straight over whoever's in between, and then down to them */
            k=22+list[n].deep*wide+ROOTWIDE;
            pick=bigger(22+(smaller(list[pa].deep,list[ma].deep)-1)*wide+ROOTWIDE,k);
            gfx_hline(k,pick,list[n].y,GOLD);
            for (k=0;k<2;k++) { gfx_line(pick,list[n].y+k,x,y+k,GOLD); }
            gfx_vline(x,smaller(list[pa].y,list[ma].y),bigger(list[pa].y,list[ma].y),GOLD);
            gfx_hline(x,22+list[pa].deep*wide,list[pa].y,GOLD);gfx_hline(x,22+list[ma].deep*wide,list[ma].y,GOLD);
        }
        for (n=1;n<=most&&!mixed;n++) { gfx_draw_raw(22+n*wide+ROOTWIDE/2-4*(int)my_strlen(names[n]),502,names[n],GRAY); }
        for (n=0;n<count;n++) {
            struct relative *r=&kin.who[list[n].who];
            x=22+list[n].deep*wide;y=list[n].y-22;
            gfx_rect_fill(x,y,ROOTWIDE,44,NAVY);gfx_rect(x,y,ROOTWIDE,44,list[n].who==kin.self?GOLD:r->died?GRAY:WHITE);
            portrait(x+3,y+3,2,&r->person,r->died?r->died:g->year,-1);
            draw_fitted(x+41,y+3,ROOTWIDE-43,r->name,r->died?GRAY:WHITE);draw_fitted(x+41,y+13,ROOTWIDE-43,surnames[r->last],r->died?GRAY:WHITE);
            t[0]='\0';kin_years(t,list[n].who);gfx_draw_raw(x+41,y+23,t,GRAY);person_row(x+41,y+34,1,ROOTWIDE-43,&r->person,"",r->died?r->died:g->year);
            add_hitbox(x,y,ROOTWIDE,44,n+2);
        }
        add_button(UILEFT,520,140,32,"Back",1,0,0);
        ui_hint("Click somebody to put them at the front.");
    }
    for (n=0;n<count;n++) { t[0]='\0';text_add_int(t,n+2);text_add(t,"-");kin_full(t,list[n].who);text_add(t,"\n");print_text(t); }
    pick=wait_for_pick("Who? ",count+1,ans);*ans=0;
    return pick==1?0:list[pick-2].who==from?-from:list[pick-2].who;
}


void kin_stories(struct game* g,int* ans) {
    int back=0,n,y,at,pick;
    char t[20];
    for (;;) {
        gui_basic_utils(g->money,g->year);print_text("\n=== The family's story ===\n");
        if (gfx_ready()) { ui_screen("The family's story",GOLD); }
        for (n=0,y=UITOP;n<19;n++) {
            at=kin.log_count-1-back-n;if (at<0) { break; }
            t[0]='\0';text_add_int(t,kin_line_at(at)->year);print_text(t);print_text(" ");print_text(kin_line_at(at)->text);print_text("\n");
            if (gfx_ready()) { gfx_draw_raw(UILEFT,y,t,GOLD);y=gfx_draw_wrapped(UILEFT+48,y,86,kin_line_at(at)->text,kin_line_at(at)->color)+5; }
            if (y>496) { n++;break; }
        }
        if (gfx_ready()) { add_button(UILEFT,520,140,32,"Back",1,0,0);add_button(UILEFT+150,520,140,32,"Older",2,0,0);add_button(UILEFT+300,520,140,32,"Newer",3,0,0); }
        pick=wait_for_pick("1-Back, 2-Older, 3-Newer: ",3,ans);*ans=0;
        if (pick==1) { return; }
        back=keep_between(back+(pick==2?n:-19),0,bigger(kin.log_count-6,0));
    }
}

void heirloom_page(struct game* g,int* ans) {
    int n,y=UITOP+18;
    char t[200];
    gui_basic_utils(g->money,g->year);print_text("\n=== What gets handed down ===\n");
    if (gfx_ready()) {
        ui_screen("What gets handed down",GOLD);
        gfx_draw_raw(UILEFT,UITOP,"Heirloom",GRAY);gfx_draw_raw(236,UITOP,"Made",GRAY);gfx_draw_raw(286,UITOP,"First owner",GRAY);gfx_draw_raw(440,UITOP,"Who has it",GRAY);gfx_draw_raw(600,UITOP,"Since",GRAY);gfx_draw_raw(656,UITOP,"Owners",GRAY);gfx_draw_raw(716,UITOP,"Worth",GRAY);
    }
    for (n=0;n<HEIRLOOMS;n++) {
        struct heirloom *h=&kin.things[n];
        if (!h->made) { continue; }
        print_text(heirloom_name(n));print_text(": ");print_text(h->owner?kin_at(h->owner)->name:"lost");print_text("\n");
        if (!gfx_ready()) { continue; }
        gfx_draw_raw(UILEFT,y,heirloom_name(n),h->owner==kin.self?GOLD:WHITE);
        t[0]='\0';text_add_int(t,h->made);gfx_draw_raw(236,y,t,WHITE);
        t[0]='\0';kin_full(t,h->maker);cut_text(t,18);gfx_draw_raw(286,y,t,WHITE);
        t[0]='\0';if (!h->owner) { text_add(t,"Lost"); } else if (h->owner==kin.self) { text_add(t,"You"); } else { kin_full(t,h->owner); }
        cut_text(t,19);gfx_draw_raw(440,y,t,!h->owner?GRAY:h->stolen?RED:h->owner==kin.self?GOLD:WHITE);
        t[0]='\0';text_add_int(t,h->since);gfx_draw_raw(600,y,t,WHITE);
        t[0]='\0';text_add_int(t,h->hands);gfx_draw_raw(672,y,t,WHITE);
        t[0]='\0';text_add(t,"$");text_add_int(t,bigger(town_dollars(heirloom_table[h->kind].worth*(g->year-h->made)/60),1));gfx_draw_raw(716,y,t,GREEN);
        gfx_draw_raw(UILEFT+10,y+13,heirloom_table[h->kind].about,GRAY);
        y+=33;
    }
    if (gfx_ready()) {
        gfx_draw_wrapped(UILEFT,470,90,"They go to the oldest kid most of the time, and somebody always minds. Red means it was taken without asking. The ones you have cheer you up a little every year.",GRAY);
        add_button(UILEFT,520,140,32,"Back",1,0,0);
    }
    wait_for_pick("1-Back: ",1,ans);*ans=0;
}

/* a record holder: who has the most of something */
int kin_most(int what,int year,int* amount) {
    int n,k,best=0,value;
    *amount=-1;
    for (n=1;n<=kin.count;n++) {
        struct relative *r=&kin.who[n];
        switch (what) {
            case 0: { value=kin_age(n,year);break; }
            case 1: { value=r->kids;break; }
            case 2: { value=r->died?-1:r->money;break; }
            case 3: { for (k=1,value=0;k<=kin.count;k++) { value+=kin.who[k].grudge==n&&!kin.who[k].died; } break; }
            case 4: { value=r->spouse?((r->died&&(!kin_at(r->spouse)->died||r->died<kin_at(r->spouse)->died))?r->died:kin_at(r->spouse)->died?kin_at(r->spouse)->died:year)-r->wed:-1;break; }
            default: { value=kin_shared(r->father,r->mother,9)*1000/1024; }
        }
        if (value>*amount) { *amount=value;best=n; }
    }
    return best;
}

void kin_numbers(struct game* g,int* ans) {
    const char* most[6]={ "Lived the longest","Most kids","Richest","Most people mad at them","Longest marriage","Same genes from both sides" };
    const unsigned int colors[CAUSES]={ BLACK,GRAY,ORANGE,MAGENTA,GREEN,RED,YELLOW,CYAN,BLUE,WHITE,OLIVE };
    const unsigned int line_colors[2]={ GREEN,ORANGE };
    unsigned int one[1];
    int values[KINYEARS*2],slices[CAUSES],n,x,y,count=keep_between(g->year-KINSTART+1,2,KINYEARS),alive=0,dead=0,age=0,amount,who,first=bigger(count-90,0),span=count-first;
    char t[200],name[60];
    one[0]=CYAN;
    for (n=0;n<CAUSES;n++) { slices[n]=0; }
    for (n=1;n<=kin.count;n++) { if (kin.who[n].died) { dead++;age+=kin.who[n].died-kin.who[n].person.born;slices[kin.who[n].cause]++; } else { alive++; } }
    gui_basic_utils(g->money,g->year);
    t[0]='\0';text_add_int(t,alive);text_add(t," alive, ");text_add_int(t,dead);text_add(t," gone. On average they lived to ");text_add_int(t,age/bigger(dead,1));text_add(t,". ");
    text_add_int(t,kin_feuds());text_add(t," not speaking. ");text_add_int(t,kin.secrets_told);text_add(t," secrets out.");
    print_text("\n=== The family in numbers ===\n");print_text(t);print_text("\n");
    if (gfx_ready()) {
        ui_screen("The family in numbers",GOLD);
        gfx_draw_raw(UILEFT,UITOP,t,WHITE);
        gfx_draw_raw(UILEFT+40,UITOP+20,"Family alive",CYAN);
        small_graph(UILEFT+40,UITOP+34,330,130,kin.alive+first,1,span,one,KINSTART+first,"",0);
        /* births and deaths, over ten years, since most years don't have any */
        for (n=0;n<span;n++) { int k,b=0,d=0;for (k=0;k<10;k++) { if (first+n-k>=0) { b+=kin.born[first+n-k];d+=kin.gone[first+n-k]; } } values[n]=b;values[span+n]=d; }
        gfx_draw_raw(UILEFT+40,UITOP+194,"Born",GREEN);gfx_draw_raw(UILEFT+84,UITOP+194,"and",GRAY);gfx_draw_raw(UILEFT+120,UITOP+194,"died",ORANGE);gfx_draw_raw(UILEFT+160,UITOP+194,"over ten years",GRAY);
        small_graph(UILEFT+40,UITOP+208,330,130,values,2,span,line_colors,KINSTART+first,"",0);
        gfx_draw_raw(440,UITOP+20,"What got them",GOLD);
        gfx_pie(490,UITOP+90,48,slices,CAUSES,colors);
        for (n=1,y=UITOP+38;n<CAUSES;n++) {
            if (!slices[n]) { continue; }
            gfx_rect_fill(556,y,8,8,colors[n]);t[0]='\0';text_add(t,cause_names[n]);gfx_draw_raw(570,y,t,WHITE);
            t[0]='\0';text_add_int(t,slices[n]);gfx_draw_raw(700,y,t,WHITE);y+=13;
        }
        gfx_draw_raw(440,UITOP+180,"Records",GOLD);y=UITOP+198;
    }
    for (n=0;n<6;n++) {
        who=kin_most(n,g->year,&amount);if (!who||amount<=0) { continue; }
        name[0]='\0';kin_full(name,who);t[0]='\0';
        if (n==2) { text_add(t,"$");text_add_int(t,town_dollars(amount)); } else if (n==5) { text_add_tenths(t,amount);text_add(t,"%"); } else { text_add_int(t,amount);text_add(t,n==0||n==4?" years":""); }
        print_text(most[n]);print_text(": ");print_text(name);print_text(", ");print_text(t);print_text("\n");
        if (gfx_ready()) { gfx_draw_raw(440,y,most[n],GRAY);x=766-8*(int)my_strlen(t);gfx_draw_raw(x,y+13,t,GREEN);gfx_draw_raw(450,y+13,name,WHITE);y+=30; }
    }
    if (gfx_ready()) {
        t[0]='\0';text_add(t,"The book has ");text_add_int(t,kin.count);text_add(t," people in it and goes back to ");text_add_int(t,kin.who[1].person.born);
        text_add(t,". You've been to ");text_add_int(t,kin.parties);text_add(t,kin.parties==1?" wedding or funeral.":" weddings and funerals.");
        gfx_draw_wrapped(UILEFT,UITOP+372,90,t,GRAY);
        add_button(UILEFT,520,140,32,"Back",1,0,0);
    }
    wait_for_pick("1-Back: ",1,ans);*ans=0;
}

void kin_open(struct game* g,int i,int* ans) {
    int next;
    while (i) {
        if (i>0) { i=kin_page(g,i,ans);continue; }
        /* a tree always goes back to the page of whoever it's about */
        do {
            tree_of_kin(-i,g->year);next=tree_show(g,ans);
            if (next<0) { resident_page(g,-next-KEYTOWN,ans); }
        } while (next<0);
        i=next?next:-i;
    }
}

void family_book(struct game* g,int* ans) {
    int view=0,page=0,n,k,y,count,rows,list[RELATIVES],pick,swap,at;
    char t[160];
    unsigned int color;
    kin_sync(g->year);
    for (;;) {
        for (n=1,count=0;n<=kin.count;n++) { if (kin_in_view(n,view)) { list[count++]=n; } }
        /* the living go by how close they are to you, and everybody else by when they were born */
        for (n=1;n<count;n++) { for (k=n;k>0;k--) {
            int a=list[k-1],b=list[k];
            if (view==0?kin_close(a)>=kin_close(b):kin.who[a].person.born<=kin.who[b].person.born) { break; }
            swap=list[k];list[k]=list[k-1];list[k-1]=swap;
        } }
        page=keep_between(page,0,bigger((count-1)/BOOKROWS2,0));
        rows=keep_between(count-page*BOOKROWS2,0,BOOKROWS2);
        gui_basic_utils(g->money,g->year);print_text("\n=== The family book ===\n");
        if (gfx_ready()) {
            ui_screen("The family book",GOLD);
            for (n=0;n<BOOKVIEWS;n++) { add_button(UILEFT+n*124,58,118,26,(char*)book_views[n],n+2,0,view==n); }
            t[0]='\0';text_add_int(t,count);text_add(t,count==1?" person":" people");gfx_draw_raw(660,67,t,GRAY);
            gfx_draw_raw(54,92,"Name",GRAY);gfx_draw_raw(236,92,"To you",GRAY);gfx_draw_raw(400,92,"Lived",GRAY);gfx_draw_raw(484,92,"Work",GRAY);gfx_draw_raw(604,92,"Bond",GRAY);gfx_draw_raw(646,92,"Lately",GRAY);
        }
        for (n=0;n<rows;n++) {
            struct relative *r;
            at=list[page*BOOKROWS2+n];r=&kin.who[at];y=106+n*22;
            t[0]='\0';text_add_int(t,n+14);text_add(t,"-");kin_full(t,at);print_text(t);print_text("\n");
            if (!gfx_ready()) { continue; }
            if (n%2) { gfx_rect_fill(UILEFT-4,y-1,748,21,COLRGB(14,14,34)); }
            portrait(UILEFT+4,y,1,&r->person,r->died?r->died:g->year,-1);
            t[0]='\0';kin_full(t,at);cut_text(t,22);gfx_draw_raw(54,y+2,t,at==kin.self?GOLD:r->died?GRAY:WHITE);person_row(54,y+12,1,176,&r->person,"",r->died?r->died:g->year);
            t[0]='\0';kin_title(t,at);cut_text(t,20);gfx_draw_raw(236,y+6,t,r->died?GRAY:WHITE);
            t[0]='\0';kin_years(t,at);gfx_draw_raw(400,y+6,t,GRAY);
            copy_string(t,kin_age(at,g->year)<18?"Kid":at==kin.self?"Farmer":kin_job_name(at));cut_text(t,14);gfx_draw_raw(484,y+6,t,r->died?GRAY:WHITE);
            if (at!=kin.self&&!r->died) { for (k=0;k<5;k++) { gfx_rect_fill(604+k*7,y+6,5,8,k<r->bond?GOLD:NAVY); } }
            t[0]='\0';color=kin_note(t,at,g->year);cut_text(t,15);gfx_draw_raw(646,y+6,t,color);
            add_hitbox(UILEFT-4,y-1,748,21,n+14);
        }
        if (gfx_ready()) {
            add_button(UILEFT,520,84,32,"Back",1,0,0);
            add_button(UILEFT+92,520,60,32,"<",7,0,0);add_button(UILEFT+158,520,60,32,">",8,0,0);
            add_button(UILEFT+230,520,120,32,"Roots",9,0,0);add_button(UILEFT+356,520,120,32,"The story",10,0,0);
            add_button(UILEFT+482,520,120,32,"Heirlooms",11,0,0);add_button(UILEFT+608,520,120,32,"Numbers",12,0,0);
            ui_hint("Everybody you've ever been related to. Click somebody to read their page.");
        }
        pick=wait_for_pick("1-Back, 2 to 6-Show, 7-Page back, 8-Next page, 9-Roots, 10-Story, 11-Heirlooms, 12-Numbers, or a person: ",13+rows,ans);*ans=0;
        if (pick==1) { return; }
        if (pick<=6) { view=pick-2;page=0; }
        else if (pick==7) { page--; } else if (pick==8) { page++; }
        else if (pick==9) { for (n=kin.self;n>0;) { n=kin_roots(g,n,ans); } if (n<0) { kin_open(g,-n,ans); } }
        else if (pick==10) { kin_stories(g,ans); } else if (pick==11) { heirloom_page(g,ans); } else if (pick==12) { kin_numbers(g,ans); }
        else if (pick>=14) { kin_open(g,list[page*BOOKROWS2+pick-14],ans); }
    }
}

#endif
