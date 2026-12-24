#ifndef KINTREE
#define KINTREE

/*
Anybody's family tree, with them in gold in the middle. From the top: their grandparents, then their parents with the aunts
and uncles, then their brothers and sisters with the cousins, and their kids at the bottom. Every line goes from two parents
down to the kids they had together, so cousins hang from an aunt or an uncle and never from your own parents. Everybody is
only on it once, however many ways they're family.
*/

void kin_open(struct game* g,int i,int* ans);
void resident_page(struct game* g,int i,int* ans);
extern void set_rand(unsigned long seed);

#define TREESPOTS 48
#define TREEMADE 24
#define TREEHIGH 84
#define TREESTEP 107
#define TREETOP 56
#define TREESIBLINGS 5
#define TREECOUSINS 5
#define TREEUNCLES 3
/* the numbers people go by on a tree. Over 0 is a spot in the family book, and under 0 is one of these */
#define KEYTOWN 1         /* and their spot in town */
#define KEYKID 2000       /* a kid at home who isn't in the book */
#define KEYPERSON 3000    /* whoever the tree is about, when no book has them */
#define KEYMADE 4000      /* family from somewhere else */

struct tree_spot {
    int key,row,order,father,mother,died,x;
    const struct person* p;
    char name[24];
    const char* last;
};
struct tree_spot tree[TREESPOTS];
int tree_count,tree_mid;
struct person tree_made[TREEMADE];
int tree_made_count;

int tree_find(int key) { int n;for (n=0;n<tree_count;n++) { if (key&&tree[n].key==key) { return n; } } return -1; }

void tree_add(int key,int row,int order,const struct person* p,const char* name,const char* last,int died,int father,int mother) {
    struct tree_spot *s=&tree[tree_count];
    int n;
    if (!key||tree_count>=TREESPOTS||tree_find(key)>=0) { return; }
    tree_count++;
    s->key=key;s->row=row;s->order=order;s->p=p;s->last=last;s->died=died;s->father=father;s->mother=mother;
    for (n=0;name[n]&&n<23;n++) { s->name[n]=name[n]; }
    s->name[n]='\0';
}
void tree_kin(int i,int row,int order) {
    struct relative *r=kin_at(i);
    if (i>0) { tree_add(i,row,order,&r->person,r->name,surnames[r->last],r->died,r->father,r->mother); }
}
void tree_local(int i,int row,int order) {
    struct resident *r;
    if (i<0||!town.who[i].used) { return; }
    r=&town.who[i];
    tree_add(-KEYTOWN-i,row,order,&r->person,first_name(i),surnames[r->family],0,r->father==NOBODY?0:-KEYTOWN-r->father,r->mother==NOBODY?0:-KEYTOWN-r->mother);
}

/* somebody's father and mother when nobody here ever met them. They always come out the same for the same person, and that
person really did get half of what they are from each */
void tree_strangers(int key,int year) {
    int at=tree_find(key),n,row,order;
    unsigned long before=get_rand();
    const struct person *kid;
    const char *last;
    if (at<0||tree[at].father||tree[at].mother||tree_made_count+2>TREEMADE) { return; }
    kid=tree[at].p;row=tree[at].row-1;last=tree[at].last;order=tree[at].order*2;
    set_rand((unsigned long)kid->born*7919UL+(unsigned long)kid->style*104729UL+(unsigned long)kid->side[0]+(unsigned long)kid->gene[1]);
    for (n=0;n<5;n++) { get_rand(); }
    for (n=0;n<2;n++) {
        struct person *p=&tree_made[tree_made_count];
        int id,died;
        new_neighbor(p,kid->born-rand_range(21,34)+n*2,n,kid->origin);
        p->side[0]=kid->side[n];p->gene[0]=kid->gene[n];p->hidden[0]=kid->hidden[n];
        died=p->born+rand_range(52,84);id=hand_for(n);
        tree_made_count++;
        tree_add(-KEYMADE-tree_made_count,row,order+n,p,hand_first_name(id,p->origin),last,died<year?died:0,0,0);
        if (n) { tree[at].mother=-KEYMADE-tree_made_count; } else { tree[at].father=-KEYMADE-tree_made_count; }
    }
    set_rand(before*2654435UL+(unsigned long)year);
}
/* and the brothers and sisters who stayed wherever that was */
void tree_stayed(int key,int year) {
    int at=tree_find(key),n,count,pa,ma;
    unsigned long before=get_rand();
    if (at<0) { return; }
    pa=tree_find(tree[at].father);ma=tree_find(tree[at].mother);
    if (pa<0||ma<0) { return; }
    set_rand((unsigned long)tree[at].p->style*15485863UL+(unsigned long)tree[at].p->born);
    for (n=0;n<5;n++) { get_rand(); }
    count=rand_range(0,3);
    for (n=0;n<count&&tree_made_count<TREEMADE;n++) {
        struct person *p=&tree_made[tree_made_count];
        int born=tree[at].p->born+(n*3+2)*(n%2?1:-1),female=rand_range(0,1),died=born+rand_range(50,85);
        inherit_person(p,tree[pa].p,tree[ma].p,born,female);
        if (born>=year) { continue; }
        tree_made_count++;
        tree_add(-KEYMADE-tree_made_count,2,100+n,p,hand_first_name(hand_for(female),p->origin),tree[at].last,died<year?died:0,tree[at].father,tree[at].mother);
    }
    set_rand(before*2654435UL+(unsigned long)year);
}

/* one of the four cousins who might come and work for you, or -1 */
int cousin_of_book(int book) { int n;for (n=0;n<COUSINS;n++) { if (book&&life.cousins[n].book==book) { return n; } } return -1; }

/* the aunts and uncles on one side, and some of their kids. at is where that side starts in its row */
void tree_side(int parent,int other,int at,int* cousins) {
    int up[2],list[24],kids[16],uncles[TREEUNCLES],count=0,found,side,n,k,pass;
    up[0]=kin_at(parent)->father;up[1]=kin_at(parent)->mother;
    for (pass=0;pass<2;pass++) {
        for (side=0;side<2;side++) {
            found=up[side]?kin_children(up[side],list,24,0):0;
            for (n=0;n<found&&count<TREEUNCLES;n++) {
                int known=0;
                if (list[n]==parent||list[n]==other||tree_find(list[n])>=0) { continue; }
                for (k=0;k<count&&uncles[k]!=list[n];k++) { }
                if (k<count) { continue; }
                /* the ones with kids you know come first */
                k=kin_children(list[n],kids,16,0);
                while (k-->0) { known|=cousin_of_book(kids[k])>=0||tree_find(kids[k])>=0; }
                if (pass==0&&!known) { continue; }
                uncles[count++]=list[n];
            }
        }
    }
    for (n=0;n<count;n++) { tree_kin(uncles[n],1,at+n); }
    for (pass=0;pass<2;pass++) {
        for (n=0;n<count;n++) {
            found=kin_children(uncles[n],kids,16,0);
            for (k=0;k<found&&*cousins<TREECOUSINS;k++) {
                if (tree_find(kids[k])>=0||(pass==0&&cousin_of_book(kids[k])<0)||(pass==1&&k>1)) { continue; }
                tree_kin(kids[k],2,at*10+n*10+k%10);++*cousins;
            }
        }
    }
}

/* the closest ones get their spots first, so somebody who's two things at once goes by the closer one */
void tree_of_kin(int i,int year) {
    struct relative *r=kin_at(i);
    int list[24],n,pass,count,shown=0,cousins=0,pa=r->father,ma=r->mother;
    tree_count=tree_made_count=0;tree_mid=i;
    tree_kin(i,2,150);tree_kin(r->spouse,2,151);
    tree_kin(pa,1,10);tree_kin(ma,1,11);
    if (!pa&&!ma&&r->person.born>=1750) { tree_strangers(i,year);tree_stayed(i,year); }
    tree_kin(kin_at(pa)->father,0,0);tree_kin(kin_at(pa)->mother,0,1);tree_kin(kin_at(ma)->father,0,2);tree_kin(kin_at(ma)->mother,0,3);
    count=0;
    if (pa) { count=kin_children(pa,list,24,0); } else if (ma) { count=kin_children(ma,list,24,0); }
    for (pass=0;pass<2;pass++) {
        for (n=0;n<count&&shown<TREESIBLINGS;n++) {
            if ((kin.who[list[n]].died!=0)!=pass||tree_find(list[n])>=0) { continue; }
            tree_kin(list[n],2,100+n);shown++;
        }
    }
    tree_side(pa,ma,0,&cousins);tree_side(ma,pa,20,&cousins);
    count=kin_children(i,list,12,0);
    for (n=0;n<count;n++) { tree_kin(list[n],3,n); }
}
void tree_of_local(int i,int year) {
    struct resident *r=&town.who[i];
    int n,pa=r->father,ma=r->mother,kids=0,shown=0;
    tree_count=tree_made_count=0;tree_mid=-KEYTOWN-i;
    tree_local(i,2,150);tree_local(r->spouse,2,151);
    tree_local(pa,1,10);tree_local(ma,1,11);
    if (pa==NOBODY&&ma==NOBODY) { tree_strangers(tree_mid,year);tree_stayed(tree_mid,year); }
    for (n=0;n<TOWNSPOTS;n++) {
        struct resident *k=&town.who[n];
        if (!k->used||n==i) { continue; }
        if ((k->father==i||k->mother==i)&&kids<12) { tree_local(n,3,kids++); }
        else if (((pa!=NOBODY&&k->father==pa)||(ma!=NOBODY&&k->mother==ma))&&shown<TREESIBLINGS) { tree_local(n,2,100+shown++); }
    }
    for (n=0;n<2;n++) {
        int up=n?ma:pa;
        if (up==NOBODY||!town.who[up].used) { continue; }
        tree_local(town.who[up].father,0,n*2);tree_local(town.who[up].mother,0,n*2+1);
        tree_strangers(-KEYTOWN-up,year);
    }
}
/* a worker, a traveler, or anybody else who isn't from here */
void tree_of_person(const struct person* p,const char* name,int year) {
    int n;
    char first[24];
    unsigned long before=get_rand();
    const char *last;
    for (n=0;name[n]&&name[n]!=' '&&n<23;n++) { first[n]=name[n]; }
    first[n]='\0';
    set_rand((unsigned long)p->born*31UL+(unsigned long)p->style*7907UL);
    for (n=0;n<5;n++) { get_rand(); }
    last=surnames[family_surname(p->origin)];set_rand(before*2654435UL+1UL);
    tree_count=tree_made_count=0;tree_mid=-KEYPERSON;
    tree_add(tree_mid,2,150,p,first,last,0,0,0);
    tree_strangers(tree_mid,year);tree_stayed(tree_mid,year);
    tree_strangers(tree[0].father,year);tree_strangers(tree[0].mother,year);
}

/* where everybody goes. Each row is in order, in the middle of the screen */
int tree_wide[4];
#define TREEY(row) (TREETOP+(row)*TREESTEP)
void tree_places(void) {
    int row,n,k,count,pick,last;
    for (row=0;row<4;row++) {
        for (n=0,count=0;n<tree_count;n++) { count+=tree[n].row==row;tree[n].x=tree[n].row==row?-1:tree[n].x; }
        tree_wide[row]=smaller(100,(748-6*(count-1))/bigger(count,1));
        for (k=0,last=0;k<count;k++) {
            for (pick=-1,n=0;n<tree_count;n++) { if (tree[n].row==row&&tree[n].x==-1&&(pick<0||tree[n].order<tree[pick].order)) { pick=n; } }
            tree[pick].x=400-(count*(tree_wide[row]+6)-6)/2+last;last+=tree_wide[row]+6;
        }
    }
}
int tree_middle(int n) { return tree[n].x+tree_wide[tree[n].row]/2; }

/* the lines from every two parents to the kids they had. When a parent ended up in the same row as their own kid, the line
goes over the top */
void tree_lines(void) {
    int n,k,pa,ma,left,right,x,y,lane[4],low;
    unsigned int color;
    for (n=0;n<4;n++) { lane[n]=0; }
    for (n=0;n<tree_count;n++) {
        pa=tree_find(tree[n].father);ma=tree_find(tree[n].mother);
        for (k=0;k<2;k++) {
            int up=k?ma:pa;
            if (up<0||tree[up].row<tree[n].row) { continue; }
            y=TREEY(tree[n].row);
            gfx_vline(tree_middle(up)+8,y-5,TREEY(tree[up].row),ORANGE);gfx_vline(tree_middle(n)+8,y-5,y,ORANGE);
            gfx_hline(smaller(tree_middle(up),tree_middle(n))+8,bigger(tree_middle(up),tree_middle(n))+8,y-5,ORANGE);
            if (k) { ma=-1; } else { pa=-1; }
        }
        if (pa<0&&ma<0) { continue; }
        /* only the first kid of these two draws the line for all of them */
        for (k=0;k<n&&(tree[k].father!=tree[n].father||tree[k].mother!=tree[n].mother||tree[k].row!=tree[n].row);k++) { }
        if (k<n) { continue; }
        if (pa>=0&&ma>=0&&tree[pa].row!=tree[ma].row) { if (tree[pa].row==tree[n].row-1) { ma=-1; } else { pa=-1; } }
        if (pa<0) { pa=ma; } if (ma<0) { ma=pa; }
        color=tree[n].row==2&&tree_find(tree_mid)>=0&&(tree[n].father!=tree[tree_find(tree_mid)].father||tree[n].mother!=tree[tree_find(tree_mid)].mother)?COLRGB(120,150,200):GOLD;
        low=TREEY(tree[pa].row)+TREEHIGH;
        x=(tree_middle(pa)+tree_middle(ma))/2;
        if (pa!=ma) {
            gfx_vline(tree_middle(pa),low,low+4,color);gfx_vline(tree_middle(ma),low,low+4,color);
            gfx_hline(smaller(tree_middle(pa),tree_middle(ma)),bigger(tree_middle(pa),tree_middle(ma)),low+4,color);low+=4;
        }
        y=TREEY(tree[n].row)-5-lane[tree[n].row]++%4*4;
        left=right=x;
        for (k=n;k<tree_count;k++) {
            if (tree[k].father!=tree[n].father||tree[k].mother!=tree[n].mother||tree[k].row!=tree[n].row) { continue; }
            left=smaller(left,tree_middle(k));right=bigger(right,tree_middle(k));
            gfx_vline(tree_middle(k),y,TREEY(tree[k].row),color);
        }
        gfx_vline(x,low,y,color);gfx_hline(left,right,y,color);
    }
}

/* what they are to the one in the middle, like "Uncle" */
void tree_word(char* t,int n) {
    const struct tree_spot *s=&tree[n],*mid=&tree[bigger(tree_find(tree_mid),0)];
    int female=s->p->female;
    if (s==mid) { text_add(t,tree_mid==kin.self?"You":"");return; }
    if (tree_mid>0&&s->key>0) { kin_word(t,tree_mid,s->key);if (t[0]>='a'&&t[0]<='z') { t[0]-=32; } return; }
    if (s->row==0) { text_add(t,female?"Grandmother":"Grandfather"); }
    else if (s->row==1) { text_add(t,female?"Mother":"Father"); }
    else if (s->row==3) { text_add(t,female?"Daughter":"Son"); }
    else if (s->order==151) { text_add(t,female?"Wife":"Husband"); }
    else { text_add(t,female?"Sister":"Brother"); }
}
/* the last line in a box and the color of it. Your own tree says who's in town and who works for you */
unsigned int tree_note(char* t,int n,int year) {
    const struct tree_spot *s=&tree[n];
    int cousin=tree_mid==kin.self&&s->key>0?cousin_of_book(s->key):-1;
    if (s->died) { text_add_int(t,s->p->born);text_add(t,"-");text_add_int(t,s->died);return GRAY; }
    if (cousin>=0&&hand_index(life.cousins[cousin].id)>=0) { text_add(t,"Works here");return CYAN; }
    if (cousin>=0&&life.cousins[cousin].here==year) { text_add(t,"In town!");return GREEN; }
    text_add(t,"Age ");text_add_int(t,year-s->p->born);
    return s->key==tree_mid?GOLD:WHITE;
}

/* the whole tree. Somebody's answer is first plus their spot, and the ones nobody here has met don't have one */
void tree_draw(int first,int year) {
    int n,x,y,wide,mid=tree_find(tree_mid);
    unsigned int color;
    char t[60];
    if (gfx_ready()) {
        tree_places();tree_lines();
        for (n=0;n<tree_count;n++) {
            const struct tree_spot *s=&tree[n];
            x=s->x;y=TREEY(s->row);wide=tree_wide[s->row];
            t[0]='\0';color=tree_note(t,n,year);
            if (s->order==151&&s->row==2&&mid>=0) { gfx_hline(tree[mid].x+tree_wide[2],x,y+30,RED);gfx_hline(tree[mid].x+tree_wide[2],x,y+31,RED); }
            gfx_rect_fill(x,y,wide,TREEHIGH,NAVY);gfx_rect(x,y,wide,TREEHIGH,color);
            if (n==mid) { gfx_rect(x+1,y+1,wide-2,TREEHIGH-2,color); }
            portrait(x+(wide-34)/2,y+3,2,s->p,s->died?s->died:year,-1);
            if (wide>=60) { person_sides(x+4,y+5,wide-8,wide>=78?2:1,wide>=78?2:4,s->p,"",s->died?s->died:year); }
            draw_middle(x+2,y+72,wide-4,t,color);
            t[0]='\0';tree_word(t,n);draw_middle(x+2,y+62,wide-4,t,GOLD);
            draw_middle(x+2,y+42,wide-4,s->name,s->died?GRAY:WHITE);draw_middle(x+2,y+52,wide-4,s->last,s->died?GRAY:WHITE);
            if (s->key>-KEYMADE&&s->key!=-KEYPERSON) { add_hitbox(x,y,wide,TREEHIGH,first+n); }
        }
    }
    for (n=0;n<tree_count;n++) {
        t[0]='\0';text_add_int(t,first+n);text_add(t,"-");text_add(t,tree[n].name);text_add(t," ");print_text(t);print_text(tree[n].last);
        t[0]='\0';text_add(t,", ");tree_word(t,n);text_add(t,", ");tree_note(t,n,year);text_add(t,"\n");print_text(t);
    }
}

/* somebody's tree on a screen of its own. Returns who they clicked, or 0 to go back */
int tree_show(struct game* g,int* ans) {
    int pick;
    char title[80];
    copy_string(title,"The family of ");text_add(title,tree[0].name);text_add(title," ");text_add(title,tree[0].last);
    gui_basic_utils(g->money,g->year);
    print_text("\n=== ");print_text(title);print_text(" ===\n1-Back\n");
    if (gfx_ready()) { ui_screen("Family tree",GOLD);gfx_draw_big_string(190,528,title,my_strlen(title)>36?1:2,GOLD);add_button(UILEFT,520,140,32,"Back",1,0,0);ui_hint("Click somebody to see who they are."); }
    tree_draw(2,g->year);
    do { pick=wait_for_pick("Who? ",tree_count+1,ans);*ans=0; } while (pick>1&&(tree[pick-2].key<=-KEYMADE||tree[pick-2].key==-KEYPERSON));
    return pick==1?0:tree[pick-2].key;
}

/* where somebody is in the family book, or 0 */
int kin_find(const struct person* p) {
    int n;
    for (n=1;n<=kin.count;n++) {
        const struct person *q=&kin.who[n].person;
        if (q->born==p->born&&q->style==p->style&&q->side[0]==p->side[0]&&q->side[1]==p->side[1]&&q->gene[0]==p->gene[0]) { return n; }
    }
    return 0;
}
/* the Family tree button on anybody's page */
void person_tree(struct game* g,const struct person* p,const char* name,int* ans) {
    int n,book,local=NOBODY,key;
    kin_sync(g->year);
    book=kin_find(p);
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&&town.who[n].person==p) { local=n; } }
    for (;;) {
        if (book) { tree_of_kin(book,g->year); } else if (local!=NOBODY) { tree_of_local(local,g->year); } else { tree_of_person(p,name,g->year); }
        key=tree_show(g,ans);
        if (!key||key==book||(local!=NOBODY&&key==-KEYTOWN-local)) { return; }
        if (key>0) { kin_open(g,key,ans); } else { resident_page(g,-key-KEYTOWN,ans); }
        *ans=0;
    }
}

#endif
