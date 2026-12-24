#ifndef FAMILYSCREENS
#define FAMILYSCREENS

#include "farmhouse.c"

/* Family trees, the family book, animals and your friends */

/* ═══ anybody's family tree ═════════════════════════════════════════════ */

/*
Anybody's family tree, with them in gold in the middle. From the top: their grandparents, then their parents with the aunts
and uncles, then their brothers and sisters with the cousins, and their kids at the bottom. Every line goes from two parents
down to the kids they had together, so cousins hang from an aunt or an uncle and never from your own parents. Everybody is
only on it once, however many ways they're family.
*/

void kin_open(struct game* g,int i,int* ans);
void resident_page(struct game* g,int i,int* ans);

#define TREESPOTS 48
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
#define KEYMADE 4000      /* family from somewhere else, and their spot in the old families */

struct tree_spot {
    int key,row,order,father,mother,died,x;
    const struct person* p;
    char name[24];
    const char* last;
};
struct tree_spot tree[TREESPOTS];
int tree_count,tree_mid;

int kin_find(const struct person* p);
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

/* family that nobody here ever met */
int tree_line(int i,int row,int order,int year) {
    const struct line *l=line_at(i);
    if (l==&lines.who[0]) { return 0; }
    tree_add(-KEYMADE-i,row,order,&l->person,line_first(i),line_last(i),l->died<=year?l->died:0,0,0);
    return -KEYMADE-i;
}
/* somebody's father and mother when they aren't from here */
void tree_strangers(int key,int year) {
    int at=tree_find(key),row,order;
    const struct line *l;
    if (at<0||tree[at].father||tree[at].mother) { return; }
    l=line_at(tree[at].p->line);row=tree[at].row-1;order=tree[at].order*2;
    tree[at].father=tree_line(l->father,row,order,year);tree[at].mother=tree_line(l->mother,row,order+1,year);
}
/* and the brothers and sisters who stayed wherever that was */
void tree_stayed(int key,int year) {
    int at=tree_find(key),n,count=0;
    const struct line *l,*kid;
    if (at<0||!tree[at].father) { return; }
    l=line_at(tree[at].p->line);
    for (n=1;n<lines.count&&count<3;n++) {
        kid=&lines.who[n];
        if (n==tree[at].p->line||kid->father!=l->father||kid->mother!=l->mother||!l->father||kid->person.born>year) { continue; }
        if (kin_find(&kid->person)) { continue; }
        tree_line(n,2,100+count,year);
        if (tree_find(-KEYMADE-n)>=0) { tree[tree_find(-KEYMADE-n)].father=tree[at].father;tree[tree_find(-KEYMADE-n)].mother=tree[at].mother;count++; }
    }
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
    tree_count=0;tree_mid=i;
    tree_kin(i,2,150);tree_kin(r->spouse,2,151);
    tree_kin(pa,1,10);tree_kin(ma,1,11);
    if (!pa&&!ma) { tree_strangers(i,year);tree_stayed(i,year); }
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
    tree_count=0;tree_mid=-KEYTOWN-i;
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
    for (n=0;name[n]&&name[n]!=' '&&n<23;n++) { first[n]=name[n]; }
    first[n]='\0';
    tree_count=0;tree_mid=-KEYPERSON;
    tree_add(tree_mid,2,150,p,first,line_last(p->line),0,0,0);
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
            if (s->key!=-KEYPERSON) { add_hitbox(x,y,wide,TREEHIGH,first+n); }
        }
    }
    for (n=0;n<tree_count;n++) {
        t[0]='\0';text_add_int(t,first+n);text_add(t,"-");text_add(t,tree[n].name);text_add(t," ");print_text(t);print_text(tree[n].last);
        t[0]='\0';text_add(t,", ");tree_word(t,n);text_add(t,", ");tree_note(t,n,year);text_add(t,"\n");print_text(t);
    }
}

/* somebody's tree on a screen of its own. Returns who they clicked, or 0 to go back */
#define KEYDEEP -1000000 /* or they want to see all of it */
int tree_show(struct game* g,int* ans) {
    int pick;
    char title[80];
    copy_string(title,"The family of ");text_add(title,tree[0].name);text_add(title," ");text_add(title,tree[0].last);
    gui_basic_utils(g->money,g->year);
    print_text("\n=== ");print_text(title);print_text(" ===\n1-Back\n");print_int(tree_count+2);print_text("-All the way back\n");
    if (gfx_ready()) {
        ui_screen("Family tree",GOLD);
        gfx_draw_big_string(190,528,title,my_strlen(title)>23?1:2,GOLD);
        add_button(UILEFT,520,140,32,"Back",1,0,0);add_button(580,520,190,32,"All the way back",tree_count+2,0,0);
        ui_hint("Click somebody to see who they are.");
    }
    tree_draw(2,g->year);
    do { pick=wait_for_pick("Who? ",tree_count+2,ans);*ans=0; } while (pick>1&&pick<tree_count+2&&tree[pick-2].key==-KEYPERSON);
    return pick==1?0:pick==tree_count+2?KEYDEEP:tree[pick-2].key;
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
void deep_tree(struct game* g,int who,int* ans);
/* the Family tree button on anybody's page */
void person_tree(struct game* g,const struct person* p,const char* name,int* ans) {
    int n,book,local=NOBODY,key;
    char first[LINENAME];
    kin_sync(g->year);
    for (n=0;name[n]&&name[n]!=' '&&n<LINENAME-1;n++) { first[n]=name[n]; }
    first[n]='\0';line_named(p,first);
    book=kin_find(p);
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&&town.who[n].person==p) { local=n; } }
    for (;;) {
        if (book) { tree_of_kin(book,g->year); } else if (local!=NOBODY) { tree_of_local(local,g->year); } else { tree_of_person(p,name,g->year); }
        key=tree_show(g,ans);
        if (!key||key==book||(local!=NOBODY&&key==-KEYTOWN-local)) { return; }
        if (key==KEYDEEP) { deep_tree(g,p->line,ans); }
        else if (key<=-KEYMADE) { deep_tree(g,-key-KEYMADE,ans); }
        else if (key>0) { kin_open(g,key,ans); } else { resident_page(g,-key-KEYTOWN,ans); }
        *ans=0;
    }
}

/* ═══ the whole family, back to the 1400s ═══════════════════════════════ */

/*
Everybody somebody comes from, as far back as anybody wrote it down, with their brothers and sisters next to them and
whoever came after them underneath. How high somebody is on it is the year they were born, so there's a line across every
50 years. Each person is only on it once. When two sides of a family go back to the same people, a thin purple line goes
over to where they already are.
You can drag it, use the arrow keys or the wheel, or click the little map. Click somebody and it says who they were.
*/

#define DEEPMOST 1500
#define DEEPTOP 56
#define DEEPLOW 456      /* where the picture stops */
#define DEEPFIRST 1390   /* the year at the top */
#define DEEPUNIT 256     /* one spot over, in deep_x */
#define NOWHERE 99999999
#define DEEPMAPX 10
#define DEEPMAPY 466
#define DEEPMAPW 290
#define DEEPMAPH 100

/* what the buttons say */
#define DEEPLEFT 2
#define DEEPRIGHT 3
#define DEEPUP 4
#define DEEPDOWN 5
#define DEEPZOOM 6
#define DEEPFOCUS 7      /* the tree of whoever is picked */
#define DEEPKIN 8
#define DEEPLINE 9
#define DEEPGENES 11
#define DEEPMOVED 10     /* they dragged it, so it needs new places to click */
#define DEEPPEOPLE 12    /* the ones on the screen start here */
#define DEEPSHOWN 160

struct deep_spot { int who,x,down,ups,side; }; /* down is the kid who got them on here, or -1. ups is how many people up they are, and side is -1 on the father's side. x is in DEEPUNITs */
struct deep_spot deep[DEEPMOST];
int deep_count,deep_picked,deep_wide,deep_small,deep_x,deep_y,deep_year;
int deep_older,deep_younger; /* where the ones who came after start, and where the brothers and sisters do */
static short deep_spot_of[LINEOLD+LINENEW]; /* spot in deep and 1, or 0 */
static char deep_trail[LINEOLD+LINENEW];    /* 1 for whoever is on the line you're following */
int deep_seen[DEEPSHOWN],deep_seen_count;
static unsigned int deep_top[DEEPTOP][SCREENW];

int deep_step(void) { return deep_small?24:82; }
int deep_tall(void) { return deep_small?2:4; } /* dots for every year */
int deep_px(int n) { return deep[n].x*deep_step()/DEEPUNIT-deep_x; }
int deep_level(int n) { return line_at(deep[n].who)->person.born; }
int deep_py(int n) { return DEEPTOP+(deep_level(n)-DEEPFIRST)*deep_tall()-deep_y; }

int deep_add(int who,int down) {
    if (who<1||who>=lines.count||deep_spot_of[who]||deep_count>=DEEPMOST) { return -1; }
    deep[deep_count].who=who;deep[deep_count].down=down;deep[deep_count].x=NOWHERE;
    deep[deep_count].ups=down>=0?deep[down].ups+1:0;deep[deep_count].side=down>0?deep[down].side:down==0&&deep_count==1?-1:1;
    deep_spot_of[who]=(short)(deep_count+1);
    return deep_count++;
}
/* a spot on the tree for somebody's father or mother, if this is where they go */
int deep_parent(int n,int mother) {
    const struct line *l=line_at(deep[n].who);
    int at=deep_spot_of[mother?l->mother:l->father]-1;
    return at>=0&&deep[at].down==n&&at<deep_older?at:-1;
}
#define DEEPAWAY 16 /* this many years apart, two people fit over each other */
int deep_free(int n,int x) {
    int i,born=deep_level(n);
    for (i=0;i<deep_count;i++) {
        if (deep[i].x!=NOWHERE&&i!=n&&abs_val(deep[i].x-x)<DEEPUNIT&&abs_val(deep_level(i)-born)<DEEPAWAY) { return 0; }
    }
    return 1;
}
/* puts somebody, or two people next to each other, as close as they can get to where they'd like to be. two is the one on
the right, or -1. They look on the outside of the tree first */
void deep_put(int one,int two,int x) {
    int away,side,out=deep[one].side,at;
    if (two>=0) { x-=DEEPUNIT/2; }
    for (away=0;away<DEEPUNIT*DEEPMOST;away+=DEEPUNIT/2) {
        for (side=0;side<2;side++) {
            at=x+(side?-out:out)*away;
            if (deep_free(one,at)&&(two<0||deep_free(two,at+DEEPUNIT))) { deep[one].x=at;if (two>=0) { deep[two].x=at+DEEPUNIT; } return; }
        }
    }
}

void deep_make(int who) {
    const struct line *l=line_at(who);
    int n,i,at,lowest,side,pa,ma,from,to,half;
    mem_set(deep_spot_of,0,sizeof(deep_spot_of));mem_set(deep_trail,0,sizeof(deep_trail));
    deep_count=0;
    deep_add(who,-1);
    for (n=0;n<deep_count;n++) { l=line_at(deep[n].who);deep_add(l->father,n);deep_add(l->mother,n); }
    deep_older=deep_count;
    /* everybody who came after. Kids always have a higher number than their parents */
    for (i=who+1;i<lines.count;i++) {
        l=&lines.who[i];
        if (l->person.born>deep_year) { continue; }
        at=deep_spot_of[l->father]-1;if (at!=0&&at<deep_older) { at=deep_spot_of[l->mother]-1; }
        if (at==0||at>=deep_older) { deep_add(i,at); }
    }
    deep_younger=deep_count;
    l=line_at(who);
    for (i=1,side=0;i<lines.count&&side<12&&l->father;i++) {
        if (lines.who[i].father!=l->father||lines.who[i].mother!=l->mother||lines.who[i].person.born>deep_year) { continue; }
        if (deep_add(i,-2)>=0) { side++; }
    }
    /* closest family first, so they get the best spots */
    deep[0].x=0;
    for (n=deep_younger;n<deep_count;n++) { deep_put(n,-1,n%2?-DEEPUNIT:DEEPUNIT); }
    for (from=0;from<deep_older;from=to) {
        for (to=from;to<deep_older&&deep[to].ups==deep[from].ups;to++) { }
        /* from the middle out. The father's side is the first half of them */
        for (half=from;half<to&&deep[half].side<0;half++) { }
        for (i=from;i<to;i++) {
            n=i<half?half-1-(i-from):i;pa=deep_parent(n,0);ma=deep_parent(n,1);
            if (pa>=0||ma>=0) { deep_put(pa>=0?pa:ma,pa>=0?ma:-1,deep[n].x); }
        }
    }
    for (n=deep_older;n<deep_younger;n++) { deep_put(n,-1,deep[deep[n].down].x); }
    /* it starts at 0 on the left */
    for (n=0,lowest=0;n<deep_count;n++) { lowest=smaller(lowest,deep[n].x); }
    for (n=0,deep_wide=0;n<deep_count;n++) { deep[n].x-=lowest;deep_wide=bigger(deep_wide,deep[n].x+DEEPUNIT); }
    deep_picked=0;
}

int deep_full_w(void) { return deep_wide*deep_step()/DEEPUNIT+20; }
int deep_full_h(void) { return (deep_year-DEEPFIRST)*deep_tall()+80; }
void deep_move(int x,int y) {
    int most=deep_full_w()-SCREENW+10;
    deep_x=most<0?most/2:keep_between(x,-10,most);
    deep_y=keep_between(y,0,bigger(deep_full_h()-(DEEPLOW-DEEPTOP),0));
}
void deep_look_at(int n) { deep_move(deep[n].x*deep_step()/DEEPUNIT-(SCREENW-deep_step())/2,(deep_level(n)-DEEPFIRST)*deep_tall()-(DEEPLOW-DEEPTOP)/2+30); }

/* people get drawn the way they looked when they were about 38 */
int deep_portrait_year(const struct line* l) { return smaller(deep_year,smaller(l->person.born+38,l->died?l->died:deep_year)); }

/* a line, if any of it is on the screen */
void deep_line(int x_1,int y_1,int x_2,int y_2,unsigned int color) {
    if (bigger(x_1,x_2)<0||smaller(x_1,x_2)>=SCREENW||bigger(y_1,y_2)<DEEPTOP||smaller(y_1,y_2)>=DEEPLOW) { return; }
    gfx_line(x_1,y_1,x_2,y_2,color);
}
/* the lines from somebody up to their parents, or from their parent down to them when they came after */
void deep_lines(int n) {
    int half=deep_step()/2,high=deep_small?20:60,pa=deep_parent(n,0),ma=deep_parent(n,1),k,at,bar,x=deep_px(n)+half,y=deep_py(n),x_1,x_2;
    const struct line *l=line_at(deep[n].who);
    unsigned int color=COLRGB(170,144,84);
    if (n>=deep_younger) { /* from the parents they share */
        pa=deep_parent(0,0);ma=deep_parent(0,1);
    } else if (n>=deep_older) {
        at=deep[n].down;deep_line(deep_px(at)+half,deep_py(at)+high,x,y,deep_trail[deep[n].who]&&deep_trail[deep[at].who]?MAGENTA:COLRGB(110,140,190));
        return;
    }
    if (pa>=0||ma>=0) {
        x_1=deep_px(pa>=0?pa:ma)+half;x_2=deep_px(ma>=0?ma:pa)+half;
        bar=bigger(pa>=0?deep_py(pa):-99999,ma>=0?deep_py(ma):-99999)+high+(deep_small?1:2);
        if (pa>=0) { gfx_vline(x_1,deep_py(pa)+high-4,bar,color); }
        if (ma>=0) { gfx_vline(x_2,deep_py(ma)+high-4,bar,color); }
        gfx_hline(x_1,x_2,bar,color);
        if (deep_trail[deep[n].who]&&((pa>=0&&deep_trail[deep[pa].who])||(ma>=0&&deep_trail[deep[ma].who]))) { color=MAGENTA; }
        deep_line((x_1+x_2)/2,bar,x,y,color);
    }
    for (k=0;k<2&&n<deep_older;k++) {
        at=deep_spot_of[k?l->mother:l->father]-1;
        if (at<0||at==(k?ma:pa)) { continue; }
        deep_line(deep_px(at)+half,deep_py(at)+high,x,y,deep_trail[deep[n].who]&&deep_trail[deep[at].who]?MAGENTA:COLRGB(110,64,150)); /* they're already on here, somewhere else */
    }
}

void deep_person(int n) {
    const struct line *l=line_at(deep[n].who);
    int step=deep_step(),x=deep_px(n),y=deep_py(n),high=deep_small?20:60,s=deep_small?1:2,face=x+(step-17*s)/2;
    char t[20];
    unsigned int color=n==deep_picked?WHITE:deep_trail[deep[n].who]?MAGENTA:0;
    if (x<=-step||x>=SCREENW||y<=DEEPTOP-high||y>=DEEPLOW) { return; }
    gfx_rect_fill(x+2,y,step-4,high-1,n==deep_picked?COLRGB(56,70,150):n==0?COLRGB(84,66,20):NAVY);
    if (color) { gfx_rect(x+2,y,step-4,high-1,color); }
    portrait(face,y+(deep_small?0:2),s,&l->person,deep_portrait_year(l),-1);
    if (!deep_small&&x>=0&&x+step<=SCREENW) {
        draw_middle(x+3,y+41,step-6,line_first(deep[n].who),l->died&&l->died<=deep_year?COLRGB(200,196,184):WHITE);
        t[0]='\0';text_add_int(t,l->person.born);draw_middle(x+3,y+50,step-6,t,GRAY);
    }
}

/* the part you drag around */
void deep_picture(void) {
    int n,y,year;
    char t[12];
    gfx_rect_fill(0,DEEPTOP,SCREENW,DEEPLOW-DEEPTOP,BLACK);
    for (year=1400;year<=deep_year;year+=50) {
        y=DEEPTOP+(year-DEEPFIRST)*deep_tall()-deep_y;
        if (y<DEEPTOP||y>=DEEPLOW-10) { continue; }
        gfx_hline(0,SCREENW-1,y,COLRGB(36,40,74));
        t[0]='\0';text_add_int(t,year);gfx_draw_raw(4,y+3,t,COLRGB(110,118,170));
    }
    for (n=0;n<deep_count;n++) { deep_lines(n); }
    for (n=0;n<deep_count;n++) { deep_person(n); }
    /* faces stick out over the edges, so the top goes back where it was */
    for (y=0;y<DEEPTOP;y++) { my_memcpy(frame_buffer+y*SCREENW,deep_top[y],4*SCREENW); }
    gfx_rect_fill(0,DEEPLOW,SCREENW,SCREENH-DEEPLOW,BLACK);
    gfx_hline(0,SCREENW-1,DEEPLOW,GRAY);
}

/* the little map. The box is what's on the screen */
void deep_map(void) {
    int n,x,y,w,wide=bigger(deep_full_w(),SCREENW),high=bigger(deep_full_h(),DEEPLOW-DEEPTOP);
    gfx_rect_fill(DEEPMAPX,DEEPMAPY,DEEPMAPW,DEEPMAPH,COLRGB(10,12,30));
    for (n=0;n<deep_count;n++) {
        x=DEEPMAPX+2+(deep[n].x*deep_step()/DEEPUNIT+deep_step()/2)*(DEEPMAPW-5)/wide;y=DEEPMAPY+2+(deep_level(n)-DEEPFIRST)*deep_tall()*(DEEPMAPH-5)/high;
        gfx_rect_fill(x,y,2,2,n==deep_picked?WHITE:deep_trail[deep[n].who]?MAGENTA:n==0?GOLD:COLRGB(120,130,170));
    }
    x=DEEPMAPX+bigger(deep_x,0)*DEEPMAPW/wide;y=DEEPMAPY+deep_y*DEEPMAPH/high;w=smaller(SCREENW*DEEPMAPW/wide,DEEPMAPW);
    gfx_rect(x,y,smaller(w,DEEPMAPX+DEEPMAPW-x),smaller((DEEPLOW-DEEPTOP)*DEEPMAPH/high,DEEPMAPY+DEEPMAPH-y),YELLOW);
    gfx_rect(DEEPMAPX,DEEPMAPY,DEEPMAPW,DEEPMAPH,GRAY);
}

int deep_held=0,deep_moving,deep_from_x,deep_from_y,deep_was_x,deep_was_y;
int deep_drag(int* ans) {
    int wide,high;
    if (arrow_x||arrow_y||wheel_turn) {
        deep_move(deep_x+arrow_x*120,deep_y+arrow_y*80+wheel_turn*80);
        arrow_x=arrow_y=wheel_turn=0;*ans=DEEPMOVED;return 1;
    }
    if (deep_held) {
        if (!deep_moving&&abs_val(mouse_x-deep_from_x)+abs_val(mouse_y-deep_from_y)>5) { deep_moving=1; }
        if (deep_moving&&mouse_x>=0&&mouse_y>=0&&(deep_x!=deep_was_x+deep_from_x-mouse_x||deep_y!=deep_was_y+deep_from_y-mouse_y)) {
            wide=deep_x;high=deep_y;deep_move(deep_was_x+deep_from_x-mouse_x,deep_was_y+deep_from_y-mouse_y);
            if (wide!=deep_x||high!=deep_y) { tip_hide();deep_picture();deep_map(); }
        }
        if (!mouse_down) {
            deep_held=0;
            if (deep_moving) { click_x=click_y=0;*ans=DEEPMOVED; } else { button_detect(ans); }
        }
        return 1;
    }
    if (!click_x&&!click_y) { return 0; }
    if (click_x>=DEEPMAPX&&click_x<DEEPMAPX+DEEPMAPW&&click_y>=DEEPMAPY&&click_y<DEEPMAPY+DEEPMAPH) {
        wide=bigger(deep_full_w(),SCREENW);high=bigger(deep_full_h(),DEEPLOW-DEEPTOP);
        deep_move((click_x-DEEPMAPX)*wide/DEEPMAPW-SCREENW/2,(click_y-DEEPMAPY)*high/DEEPMAPH-(DEEPLOW-DEEPTOP)/2);
        click_x=click_y=0;*ans=DEEPMOVED;return 1;
    }
    if (mouse_down&&click_y>=DEEPTOP&&click_y<DEEPLOW) {
        deep_held=1;deep_moving=0;deep_from_x=click_x;deep_from_y=click_y;deep_was_x=deep_x;deep_was_y=deep_y;
        return 1;
    }
    return 0;
}

/* ─── how two people are related ────────────────────────────────── */

static short up_a[LINEOLD+LINENEW],up_b[LINEOLD+LINENEW]; /* how many people up from each of them, and 1 */
static int up_from_a[LINEOLD+LINENEW],up_from_b[LINEOLD+LINENEW]; /* and whose parent they are on the way */
static int up_list[LINEOLD+LINENEW];

void climb(int who,short* up,int* from) {
    int n,k,at,count=1;
    mem_set(up,0,sizeof(up_a));
    if (who<1) { return; }
    up_list[0]=who;up[who]=1;from[who]=0;
    for (n=0;n<count;n++) {
        for (k=0;k<2;k++) {
            at=k?lines.who[up_list[n]].mother:lines.who[up_list[n]].father;
            if (!at||up[at]) { continue; }
            up[at]=(short)(up[up_list[n]]+1);from[at]=up_list[n];up_list[count++]=at;
        }
    }
}
/* the closest person both of them come from, or 0. shared gets how many there are, and both is 1 when it's a couple */
int climb_meet(int a,int b,int* shared,int* both) {
    int n,best=0,kid_a,kid_b;
    climb(a,up_a,up_from_a);climb(b,up_b,up_from_b);
    *shared=0;*both=0;
    for (n=1;n<lines.count;n++) {
        if (!up_a[n]||!up_b[n]) { continue; }
        ++*shared;
        if (!best||up_a[n]+up_b[n]<up_a[best]+up_b[best]) { best=n; }
    }
    if (!best) { return 0; }
    kid_a=up_from_a[best];kid_b=up_from_b[best];
    if (kid_a&&kid_b) { *both=lines.who[kid_a].father==lines.who[kid_b].father&&lines.who[kid_a].mother==lines.who[kid_b].mother; }
    return best;
}

void text_add_nth(char* t,int n) {
    text_add_int(t,n);
    text_add(t,n%100>10&&n%100<14?"th":n%10==1?"st":n%10==2?"nd":n%10==3?"rd":"th");
}
/* "great-grand", or "6x great-grand" when it would take all day to say */
void text_add_greats(char* t,int greats) {
    if (greats>2) { text_add_int(t,greats);text_add(t,"x great-"); }
    else { while (greats-->0) { text_add(t,"great-"); } }
}
/* what somebody is to somebody else, from how many people up the one they share is. a is whose, b is who */
void climb_word(char* t,int a,int b,int both,int female) {
    int near=smaller(a,b),far=abs_val(a-b);
    if (!a&&!b) { text_add(t,"the same person");return; }
    if (!a||!b) {
        if (far>1) { text_add_greats(t,far-2);text_add(t,"grand"); }
        text_add(t,a?(female?"mother":"father"):(female?"daughter":"son"));return;
    }
    if (!both) { text_add(t,"half-"); }
    if (a==1&&b==1) { text_add(t,female?"sister":"brother");return; }
    if (near==1) { text_add_greats(t,far-1);text_add(t,a==1?(female?"niece":"nephew"):(female?"aunt":"uncle"));return; }
    text_add_nth(t,near-1);text_add(t," cousin");
    if (far==1) { text_add(t,", once removed"); }
    else if (far==2) { text_add(t,", twice removed"); }
    else if (far) { text_add(t,", ");text_add_int(t,far);text_add(t," times removed"); }
}
void line_years(char* t,int i,int year) {
    const struct line *l=line_at(i);
    text_add_int(t,l->person.born);
    if (l->died&&l->died<=year) { text_add(t," to ");text_add_int(t,l->died); }
}

/* both sides, from whoever they share down to each of them */
void deep_kin(struct game* g,int who,int* ans) {
    int shared,both,a=life.self.line,meet=climb_meet(a,who,&shared,&both),k,at,n,count,y,x,step,skip,partner=0;
    char t[200];
    gui_basic_utils(g->money,g->year);
    copy_string(t,"");line_full(t,who);
    print_text("\n=== You and ");print_text(t);print_text(" ===\n");
    if (gfx_ready()) { ui_screen("How you're related",GOLD); }
    copy_string(t,"");line_full(t,who);
    if (!meet) { 
        text_add(t," isn't related to you, as far as anybody wrote down. Your family goes back to ");
        for (n=1,k=at=9999;n<lines.count;n++) { if (up_a[n]) { k=smaller(k,lines.who[n].person.born); } if (up_b[n]) { at=smaller(at,lines.who[n].person.born); } }
        text_add_int(t,k);text_add(t," and theirs goes back to ");text_add_int(t,at);text_add(t,".");
    }
    else {
        text_add(t," is your ");climb_word(t,up_a[meet]-1,up_b[meet]-1,both,line_at(who)->person.female);
        text_add(t,".");
        if (up_a[meet]>1&&up_b[meet]>1) { text_add(t," You both come from "); }
        if (up_a[meet]==1||up_b[meet]==1) { } else if (shared==1) { text_add(t,"the same person."); } else { text_add_int(t,shared);text_add(t," of the same people."); }
    }
    print_text(t);print_text("\n");
    if (meet&&both) { partner=lines.who[up_from_a[meet]].father==meet?lines.who[up_from_a[meet]].mother:lines.who[up_from_a[meet]].father; }
    if (gfx_ready()) {
        gfx_draw_wrapped(UILEFT,UITOP,92,t,WHITE);
        if (meet) {
            count=bigger(up_a[meet],up_b[meet])-1;step=count?smaller(368/count,58):58;
            for (n=0;n<1+(partner>0);n++) {
                at=n?partner:meet;x=partner?(n?410:250):330;
                portrait(x,84,2,&line_at(at)->person,deep_portrait_year(line_at(at)),-1);
                gfx_draw_raw(x+42,92,line_first(at),GOLD);t[0]='\0';line_years(t,at,g->year);gfx_draw_raw(x+42,103,t,GRAY);
            }
            gfx_hline(120,680,128,GOLD);
            for (k=0;k<2;k++) {
                const short *up=k?up_b:up_a;
                const int *from=k?up_from_b:up_from_a;
                x=k?480:60;y=132;
                for (at=from[meet];at;at=from[at]) {
                    skip=step<42;
                    gfx_vline(x+60+(skip?9:17)-(skip?17:17),y-4,y,GOLD);
                    portrait(x+(skip?52:43),y,skip?1:2,&line_at(at)->person,deep_portrait_year(line_at(at)),-1);
                    t[0]='\0';line_full(t,at);
                    draw_fitted(x+84,y+(skip?1:8),180,t,at==(k?who:a)?GOLD:WHITE);
                    t[0]='\0';line_years(t,at,g->year);
                    if (step>=20) { gfx_draw_raw(x+84,y+(skip?11:20),t,GRAY); }
                    y+=step;
                }
                if (up[meet]==1) { gfx_draw_raw(x+60,140,k?"That's them.":"That's you.",GOLD); }
            }
        }
        add_button(UILEFT,540,140,32,"Back",1,0,0);
    }
    wait_for_pick("1-Back: ",1,ans);*ans=0;
}

/* ─── following a line ──────────────────────────────────────────── */

/* Marks the people a gene came down through, starting with the copy they have on one side. Returns the first one who had
it. It's new in them if their parents are on here too */
int deep_follow_gene(int who,int gene,int side) {
    const struct line *l;
    int up;
    for (;;) {
        deep_trail[who]=1;l=&lines.who[who];up=side?l->mother:l->father;
        if (!up) { return who; }
        side=(l->took[side]>>gene)&1;
        if (!((lines.who[up].person.gene[side]>>gene)&1)) { return who; }
        who=up;
    }
}
/* the father's line, the mother's line, and then every trait they have a copy of. Picks the next one and says it */
void deep_follow(int which,int who,char* t) {
    int n,side,at,count=2;
    mem_set(deep_trail,0,sizeof(deep_trail));
    for (n=0;n<BORNCOUNT;n++) { if (born_table[n].gene<GENECOUNT&&born_table[n].gene>=0&&born_table[n].gene!=NOGENE) { for (side=0;side<2;side++) { count+=(lines.who[who].person.gene[side]>>born_table[n].gene)&1; } } }
    which%=count;t[0]='\0';
    if (which<2) {
        for (at=who;at;at=which?lines.who[at].mother:lines.who[at].father) { deep_trail[at]=1;n=at; }
        text_add(t,which?"The mothers go back to ":"The fathers go back to ");line_full(t,n);text_add(t,", born ");text_add_int(t,lines.who[n].person.born);text_add(t,".");
        return;
    }
    which-=2;
    for (n=0;n<BORNCOUNT;n++) {
        if (born_table[n].gene>=GENECOUNT||born_table[n].gene<0||born_table[n].gene==NOGENE) { continue; }
        for (side=0;side<2;side++) {
            if (!((lines.who[who].person.gene[side]>>born_table[n].gene)&1)||which--) { continue; }
            at=deep_follow_gene(who,born_table[n].gene,side);
            text_add(t,born_table[n].name);text_add(t,lines.who[at].father?" was new in ":" came from ");line_full(t,at);text_add(t,", born ");text_add_int(t,lines.who[at].person.born);text_add(t,".");
            return;
        }
    }
}

/* ─── the screen ────────────────────────────────────────────────── */

void deep_panel(const char* said) {
    const struct line *l=line_at(deep[deep_picked].who);
    int who=deep[deep_picked].who,n,kids=0;
    char t[120];
    portrait(312,464,3,&l->person,deep_portrait_year(l),-1);
    t[0]='\0';line_full(t,who);draw_fitted(374,466,250,t,GOLD);
    t[0]='\0';line_years(t,who,deep_year);text_add(t,", ");text_add(t,line_place(who));draw_fitted(374,480,300,t,WHITE);
    for (n=1;n<lines.count;n++) { kids+=(lines.who[n].father==who||lines.who[n].mother==who)&&lines.who[n].person.born<=deep_year; }
    t[0]='\0';text_add_int(t,kids);text_add(t,kids==1?" kid you know of":" kids you know of");gfx_draw_raw(374,492,t,GRAY);
    draw_born(374,504,1,640,&l->person,deep_portrait_year(l));
    if (said[0]) { draw_fitted(312,524,476,said,MAGENTA); }
    add_button(312,538,66,28,"Back",1,0,0);
    if (deep_picked) { add_button(384,538,110,28,"Their tree",DEEPFOCUS,0,0); }
    if (who!=life.self.line) { add_button(500,538,94,28,"Related?",DEEPKIN,0,0); }
    add_plain_button(600,538,56,28,"Genes",DEEPGENES,0);
    add_button(662,538,132,28,"Follow a line",DEEPLINE,0,0);
    gfx_draw_raw(DEEPMAPX,572,"Drag to look around. Purple: on both sides.",GRAY);
    /* the arrows are plain buttons, since they do the same thing as the arrow keys */
    add_plain_button(716,462,28,20,"^",DEEPUP,0);add_plain_button(716,486,28,20,"v",DEEPDOWN,0);
    add_plain_button(684,474,28,20,"<",DEEPLEFT,0);add_plain_button(748,474,28,20,">",DEEPRIGHT,0);
    add_plain_button(684,509,92,14,deep_small?"Bigger":"Smaller",DEEPZOOM,0);
}

void deep_tree(struct game* g,int who,int* ans) {
    int n,pick,x,y,high,follow=0;
    char said[160],t[120];
    if (who<1||who>=lines.count) { return; }
    deep_year=g->year;deep_small=0;said[0]='\0';
    deep_make(who);deep_look_at(0);
    for (;;) {
        gui_basic_utils(g->money,g->year);
        deep_seen_count=0;high=deep_small?20:60;
        if (gfx_ready()) {
            ui_screen("All the way back",GOLD);
            for (y=0;y<DEEPTOP;y++) { my_memcpy(deep_top[y],frame_buffer+y*SCREENW,4*SCREENW); }
            deep_picture();
        }
        print_text("\n=== All the way back ===\n1-Back, 2-Left, 3-Right, 4-Up, 5-Down, 6-Bigger or smaller\n");
        t[0]='\0';line_full(t,deep[deep_picked].who);text_add(t,", ");line_years(t,deep[deep_picked].who,deep_year);print_text(t);print_text("\n7-Their tree, 8-Are they related to you, 9-Follow a line, 11-Genes\n");
        if (said[0]) { print_text(said);print_text("\n"); }
        for (n=0;n<deep_count&&deep_seen_count<DEEPSHOWN;n++) {
            x=deep_px(n);y=deep_py(n);
            if (x+deep_step()/2<0||x+deep_step()/2>=SCREENW||y+high/2<DEEPTOP||y+high/2>=DEEPLOW) { continue; }
            if (gfx_ready()) { add_hitbox(bigger(x+2,0),bigger(y,DEEPTOP),smaller(deep_step()-4,SCREENW-bigger(x+2,0)),smaller(y+high,DEEPLOW)-bigger(y,DEEPTOP),DEEPPEOPLE+deep_seen_count); }
            t[0]='\0';text_add_int(t,DEEPPEOPLE+deep_seen_count);text_add(t,"-");line_full(t,deep[n].who);text_add(t,", ");line_years(t,deep[n].who,deep_year);text_add(t,"\n");print_text(t);
            deep_seen[deep_seen_count++]=n;
        }
        if (gfx_ready()) { deep_map();deep_panel(said); }
        deep_held=0;ui_drag=deep_drag;
        pick=wait_for_pick("Who? ",DEEPPEOPLE+deep_seen_count-1,ans);
        ui_drag=NULL;*ans=0;
        if (pick==1) { return; }
        if (pick>=DEEPLEFT&&pick<=DEEPDOWN) { deep_move(deep_x+(pick==DEEPRIGHT?400:pick==DEEPLEFT?-400:0),deep_y+(pick==DEEPDOWN?240:pick==DEEPUP?-240:0)); }
        else if (pick==DEEPZOOM) { deep_small=!deep_small;deep_look_at(deep_picked); }
        else if (pick==DEEPFOCUS) { said[0]='\0';follow=0;deep_make(deep[deep_picked].who);deep_look_at(0); }
        else if (pick==DEEPGENES) { t[0]='\0';line_full(t,deep[deep_picked].who);n=line_at(deep[deep_picked].who)->died;gene_page(g,&line_at(deep[deep_picked].who)->person,t,n?smaller(n,deep_year):deep_year,ans); }
        else if (pick==DEEPKIN) { deep_kin(g,deep[deep_picked].who,ans); }
        else if (pick==DEEPLINE) { deep_follow(follow++,deep[deep_picked].who,said); }
        else if (pick>=DEEPPEOPLE) { if (deep_picked!=deep_seen[pick-DEEPPEOPLE]) { follow=0;said[0]='\0';mem_set(deep_trail,0,sizeof(deep_trail)); } deep_picked=deep_seen[pick-DEEPPEOPLE]; }
    }
}

/* ═══ your family tree ══════════════════════════════════════════════════ */

/*
You & family: everybody you're related to on one tree. Click somebody to see who they are. Cousins live all over, and
they come through town now and then. You can hire one who's in town and wants the job.
*/

#define TREEWORKERS 2
#define TREETRAITS 3
#define TREEBOOK 4
#define TREEDEEP 5
#define TREEMORE 6                    /* cousins who aren't on the tree */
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
            copy_string(wage,"Wage ");text_add_cost(wage,pay_rate());text_add(wage," per year, starting next harvest.");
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
    add_button(UILEFT,520,90,32,"Back",1,0,0);
    add_button(UILEFT+98,520,130,32,"Workers",TREEWORKERS,0,0);
    add_button(UILEFT+236,520,160,32,"Family traits",TREETRAITS,0,0);
    add_button(UILEFT+404,520,150,32,"Family book",TREEBOOK,0,0);
    add_button(UILEFT+562,520,180,32,"All the way back",TREEDEEP,0,0);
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
int kin_shows(const struct kin_column* kin,int count,int spot,int trait,int year) {
    int n,gene=born_table[trait].gene;
    if (born_shows(kin[spot].p,trait,year)) { return 2; }
    if (gene==NOGENE||gene==GENEBLOOD||!trait_copies(kin[spot].p,gene)) { return 0; }
    /* nobody can tell about the ones that take one copy */
    if (trait>=BORNMORE&&born_table[trait].how!=HOWTWO&&born_table[trait].how!=HOWX) { return 0; }
    for (n=0;n<count;n++) {
        if ((n==kin[spot].father||n==kin[spot].mother||kin[n].father==spot||kin[n].mother==spot)&&born_shows(kin[n].p,trait,year)) { return 1; }
    }
    return 0;
}

#define KINROWS 12
void family_traits(struct game* g,int* ans) {
    static int list[BORNCOUNT];
    struct kin_column kin[KINCOLUMNS];
    const char* sums[4]={ "Strength","Wits","Health","Long life" };
    const unsigned int colors[4]={ GREEN,YELLOW,CYAN,GOLD };
    char t[TIPTEXT],name[12];
    int count=kin_columns(kin),n,row,x,y,i,had,shows,pips,found=0,page=0,pages,usual;
    /* the rare things first */
    for (usual=0;usual<2;usual++) { for (row=0;row<BORNCOUNT;row++) {
        for (had=0,n=0;n<count;n++) { had+=born_table[row].usual==usual&&kin_shows(kin,count,n,row,g->year)>0; }
        if (had) { list[found++]=row; }
    } }
    pages=bigger((found+KINROWS-1)/KINROWS,1);
again:
    gui_basic_utils(g->money,g->year);
    print_text("\n=== What runs in the family ===\n");
    for (n=0;n<count;n++) {
        print_text(kin[n].name);print_text(":");
        for (row=0;row<4;row++) { print_text(" ");print_text(sums[row]);print_text(" ");print_int(gene_sum(kin[n].p,row*3));print_text("/6"); }
        for (row=0;row<BORNCOUNT;row++) {
            shows=kin_shows(kin,count,n,row,g->year);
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
        for (n=page*KINROWS;n<smaller(found,(page+1)*KINROWS);n++) {
            row=list[n];y=206+(n-page*KINROWS)*22;
            trait_icon(UILEFT,y,2,born_table[row].icon,born_table[row].color);
            draw_fitted(UILEFT+22,y+4,116,born_table[row].name,WHITE);
            born_text(t,row);add_tip(UILEFT,y-2,136,20,born_table[row].name,t);
            for (i=0;i<count;i++) {
                shows=kin_shows(kin,count,i,row,g->year);
                if (shows==2) { trait_icon(183+i*50,y,2,born_table[row].icon,born_table[row].color); }
                else if (shows==1) { gfx_rect(188+i*50,y+5,6,6,born_table[row].color); }
            }
            gfx_hline(UILEFT,770,y+18,COLRGB(18,18,46));
        }
        if (!found) { gfx_draw_raw(UILEFT,206,"Nothing out of the ordinary.",GRAY); }
        gfx_draw_wrapped(UILEFT,478,90,"Kids get half from each parent. A picture means they have it. An empty square means it's hiding in them and their kids could still get it.",GRAY);
        add_button(UILEFT,520,140,32,"Back",1,0,0);
        if (pages>1) {
            add_button(UILEFT+150,520,140,32,"More of them",2,0,0);
            t[0]='\0';text_add(t,"Page ");text_add_int(t,page+1);text_add(t," of ");text_add_int(t,pages);gfx_draw_raw(UILEFT+304,532,t,GRAY);
        }
    }
    wait_for_pick(pages>1?"1-Back 2-More of them: ":"1-Back: ",pages>1?2:1,ans);
    if (*ans==2) { page=(page+1)%pages;*ans=0;goto again; }
}

/* everything somebody was born with, a part of the body at a time. Click through from their page or the big tree */
#define GENEROWS 21
struct gene_row { int trait,group; };
void gene_page(struct game* g,const struct person* p,const char* name,int year,int* ans) {
    static struct gene_row rows[BORNCOUNT+GENEGROUPS+1];
    const struct line *l=line_at(p->line);
    const struct person *dad=l->father?&line_at(l->father)->person:NULL,*mom=l->mother?&line_at(l->mother)->person:NULL;
    char t[TIPTEXT],title[80];
    int n,i,x,y,count,found,page=0,pages,group,last,had;
    for (count=found=n=0,last=-1;n<BORNCOUNT;n++) {
        if (!born_shows(p,n,year)) { continue; }
        for (group=0,i=0;i<GENEGROUPS;i++) { if (n>=gene_groups[i].from) { group=i+1; } }
        /* no heading at the bottom of a column */
        if (count%GENEROWS==GENEROWS-1&&group!=last) { rows[count].trait=NOGENE;rows[count++].group=NOGENE; }
        if (group!=last) { rows[count].trait=NOGENE;rows[count++].group=group;last=group; }
        rows[count].trait=n;rows[count++].group=group;found++;
    }
    pages=bigger((count+GENEROWS*3-1)/(GENEROWS*3),1);
again:
    gui_basic_utils(g->money,g->year);
    copy_string(title,"The genes of ");text_add(title,name);
    print_text("\n=== ");print_text(title);print_text(" ===\n");
    if (gfx_ready()) {
        ui_screen(title,GOLD);
        copy_string(t,"You can see ");text_add_int(t,found);text_add(t," of the ");text_add_int(t,BORNCOUNT);text_add(t," things that run in families on them. Hover over one to see how it gets passed on.");
        gfx_draw_wrapped(UILEFT,UITOP,92,t,GRAY);
    }
    for (n=0;n<count;n++) {
        if (rows[n].group==NOGENE) { continue; }
        if (rows[n].trait==NOGENE) { print_text("\n");print_text(rows[n].group?gene_groups[rows[n].group-1].name:"Main traits");print_text(": "); }
        else { print_text(born_table[rows[n].trait].name);print_text(", "); }
        if (!gfx_ready()||n/(GENEROWS*3)!=page) { continue; }
        x=UILEFT+n/GENEROWS%3*250;y=94+n%GENEROWS*20;
        if (rows[n].trait==NOGENE) { gfx_draw_raw(x,y+4,rows[n].group?gene_groups[rows[n].group-1].name:"Main traits",GOLD);continue; }
        i=rows[n].trait;
        trait_icon(x+8,y,2,born_table[i].icon,born_table[i].color);gfx_draw_raw(x+30,y+4,born_table[i].name,born_table[i].usual?GRAY:WHITE);
        born_text(t,i);
        if (born_table[i].how) { text_add(t," ");text_add(t,how_text[born_table[i].how]); }
        if (dad!=NULL&&mom!=NULL) {
            had=born_shows(dad,i,year)+2*born_shows(mom,i,year);
            text_add(t,had==3?" Both parents had it.":had==2?" Their mother had it.":had?" Their father had it.":" Neither parent had it.");
        }
        add_tip(x,y-2,236,20,born_table[i].name,t);
    }
    print_text("\n");
    if (gfx_ready()) {
        add_button(UILEFT,530,140,30,"Back",1,0,0);
        if (pages>1) { add_button(UILEFT+150,530,140,30,"More of them",2,0,0); }
    }
    wait_for_pick(pages>1?"1-Back 2-More of them: ":"1-Back: ",pages>1?2:1,ans);
    if (*ans==2) { page=(page+1)%pages;*ans=0;goto again; }
    *ans=0;
}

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
        text_add_int(t,TREETRAITS);text_add(t,"-Family traits\n");text_add_int(t,TREEBOOK);text_add(t,"-Family book\n");text_add_int(t,TREEDEEP);text_add(t,"-All the way back\n");print_text(t);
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
        else if (pick==TREEDEEP) { deep_tree(g,life.self.line,ans); }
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
            else if (key<=-KEYMADE) { deep_tree(g,-key-KEYMADE,ans); }
            else if (house.bond&&(key==-KEYPERSON||key==life.town[house.partner].book)) { household_detail(g,ans); }
            else if (key==parent_book(0)||key==parent_book(1)) { meet_parent(g,key==parent_book(1),ans); }
            else if (key>0&&cousin_of_book(key)>=0) { meet_cousin(g,&life.cousins[cousin_of_book(key)],ans); }
            else if (row>=0) { t[0]='\0';if (visit_member(g,roster.count+row,ans,t)) { town_result(t); } }
            else if (key>0) { kin_open(g,key,ans); }
        }
        *ans=0;
    }
}

/* ═══ reading the family book ═══════════════════════════════════════════ */

/* The family book on the screen: a list of everybody, a page for each of them, where you come from, the family's story, what
gets handed down, and the numbers */

#define BOOKROWS2 18
#define BOOKVIEWS 5
const char* book_views[BOOKVIEWS]={ "Living","Everybody","Grudges","Secrets","Gone" };

void kin_years(char* t,int i) {
    text_add_int(t,kin.who[i].person.born);text_add(t,"-");if (kin.who[i].died) { text_add_int(t,kin.who[i].died); }
}
void cut_text(char* t,int most) { if ((int)my_strlen(t)>most) { t[most]='\0'; } }
/* "Great-great-great-nephew" is "3x great-nephew" when there's no room */
void short_greats(char* t) {
    int n=0;
    char rest[100];
    while ((t[n*6]=='G'||t[n*6]=='g')&&t[n*6+1]=='r'&&t[n*6+2]=='e'&&t[n*6+3]=='a'&&t[n*6+4]=='t'&&t[n*6+5]=='-') { n++; }
    if (n<3) { return; }
    copy_string(rest,t+n*6);t[0]='\0';text_add_int(t,n);text_add(t,"x great-");text_add(t,rest);
}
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
        t[0]='\0';kin_full(t,h->maker);draw_fitted(286,y,148,t,WHITE);
        t[0]='\0';if (!h->owner) { text_add(t,"Lost"); } else if (h->owner==kin.self) { text_add(t,"You"); } else { kin_full(t,h->owner); }
        draw_fitted(440,y,154,t,!h->owner?GRAY:h->stolen?RED:h->owner==kin.self?GOLD:WHITE);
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
            if (next==KEYDEEP) { deep_tree(g,kin.who[-i].person.line,ans); }
            else if (next<=-KEYMADE) { deep_tree(g,-next-KEYMADE,ans); }
            else if (next<0) { resident_page(g,-next-KEYTOWN,ans); }
            *ans=0;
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
            t[0]='\0';kin_title(t,at);short_greats(t);draw_fitted(236,y+6,160,t,r->died?GRAY:WHITE);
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

/* ═══ Farm Life ═════════════════════════════════════════════════════════ */

int trade_in=0,trade_out=0;
/* every bit of money in and out, from Income & costs at the farmhouse */
void money_menu(struct game* g,int* ans) {
    gui_basic_utils(g->money,g->year);
    book_rest("Main traits");
    print_books(&this_year);
    if (gfx_ready()) {
        ui_screen("Income & costs",GOLD);
        gui_books(&this_year,g->money,UITOP);
        add_button(UILEFT,530,180,32,"Back",1,0,0);
        gfx_draw_raw(230,543,"This year so far. The This Year tab shows it any time.",GRAY);
    }
    wait_for_pick("1-Back: ",1,ans);
}

/* ═══ animals ═══════════════════════════════════════════════════════════ */

/*
Everything about farm animals on one screen, from Animals at the farmhouse: what's in the pens, what's in the pantry,
what everything costs and what it sells for. Animals grow for 7 seasons and then only eat. The butcher pays a little
less for every load of meat you bring him in the same season.
*/

#define FARMKINDS 3              /* hens, pigs and calves */
#define EXOTICFIRST 4            /* and from here on they came off a boat */
#define EXOTICS 28
#define ANIMALKINDS ANIMALMOST   /* 3 and 28 */
#define EXOTICSTOCK 6            /* how many the animal dealer brings */
#define ANIMALROWS 9
#define GROWSEASONS 7
#define SAWCOST 6
#define ORCHARDCOST 80
#define BUTCHERFULL 10 /* he pays a dollar less after this many portions */

struct animal_info {
    const char* name;
    int cost;       /* dollars in 1800 */
    int feed;       /* dollars every season */
    int weight;     /* portions of meat when it's grown, besides the first one */
    unsigned int color,second;
    const char* about;
    const char* rows[ANIMALROWS];
};
/* Begin comma spacing override so lots of rows fit on a line */
const struct animal_info animal_table[ANIMALKINDS+1]={
    { "Empty",0,0,0,GRAY,GRAY,"", { "","","","","","","","","" } },
    { "Hen",3,0,3,WHITE,RED,"Eats bugs and scraps, so feeding one is free.",
        { "........o...",".......XXo..",".X.....XX...",".XX...XXX...",".XXXXXXXX...","..XXXXXXX...","...XXXXX....",".....o.o....","....oo.oo..." } },
    { "Pig",9,1,8,MAGENTA,BLACK,"Eats anything. Mostly your corn.",
        { "............","..........X.","X..XXXXXXXX.",".XXXXXXXXoXX","..XXXXXXXXXX","..XXXXXXXXX.","..XXXXXXXX..","..XX...XX...","..XX...XX..." } },
    { "Calf",18,1,15,BROWN,WHITE,"Takes a while and turns into a cow.",
        { "..........oo","X.........XX","X.XXXXXXXXXX","XXXooXXXXXXX",".XXoooXXX.XX",".XXXXXXXX...",".XX....XX...",".XX....XX...",".oo....oo..." } },
    { "Camel",110,2,18,GOLD,BROWN,"The circus is done with it. It bites, and it's not sorry.",
        { "....X.....XX","...XXX....XX","..XXXXX..XX.",".XXXXXXXXXX.",".XXXXXXXXX..",".XXXXXXXX...",".X.X..X.X...",".X.X..X.X...",".o.o..o.o..." } },
    { "Llama",60,1,8,COLRGB(230,220,200),BROWN,"It hums. It spits when you hum back.",
        { "..........X.",".........XXX","..........X.","..XXXXXXXXX.",".XXXXXXXXXX.",".XXXXXXXXX..","..X.X..X.X..","..X.X..X.X..","..o.o..o.o.." } },
    { "Ostrich",45,1,7,COLRGB(90,80,90),COLRGB(240,180,160),"Faster than your horse. It knows.",
        { ".........oo.",".........o..",".........o..","..XXXXX..o..",".XXXXXXXXo..","..XXXXXXX...","....o.o.....","....o..o....","...oo.oo...." } },
    { "Peacock",12,0,2,COLRGB(40,120,200),COLRGB(60,190,110),"It screams at four in the morning, and then it's beautiful.",
        { "..o.o.o.o...",".ooooooooo..","ooooooooooo.","ooooXoooooo.",".oooXXooooo.","...XXXX.....","....XX......","....XX......","...X..X....." } },
    { "Elephant",400,9,60,COLRGB(150,150,165),WHITE,"It remembers what you said about it.",
        { "...XXXXXX...","..XXXXXXXXX.",".XXXXXXXXXXX",".XXXXXXXX.XX",".XXXXXXXXoXX",".XXXXXXXX..X",".XX.XX.XX..X",".XX.XX.XX..X",".XX.XX.XX.XX" } },
    { "Giraffe",320,6,40,COLRGB(230,180,70),BROWN,"It eats the top of the barn.",
        { "........oXX.","........XXX.","........Xo..",".......oX...","..XoXXXXX...",".XXXoXXoX...",".XoXXXXX....",".X.X..X.X...",".o.o..o.o..." } },
    { "Zebra",140,2,16,WHITE,BLACK,"You can't put a saddle on it. People have tried, and there's a list.",
        { ".........o.X","........oXXX","..XoXoXoXXoX",".oXoXoXoXo..","o.XoXoXoX...","..XoXoXoX...","..X.X..X.X..","..o.o..o.o..","..X.X..X.X.." } },
    { "Kangaroo",70,1,9,COLRGB(190,120,70),COLRGB(230,190,150),"It hit the mailman. The mailman says it was fair.",
        { "......X.X...","......XXX...","......XXXX..",".....XXX....","....XXXoX...","...XXXoo....","X..XXXX.....",".XXXXXX.....","....XXXXX..." } },
    { "Monkey",25,1,2,COLRGB(130,80,45),COLRGB(240,200,160),"It's learned how the door works, and the stove.",
        { "....XXXX....","...XooooX...","...XoXoXX...","....ooo.....","X..XXXXX....","X.XXoooXX...","X.X.XXX.X...",".XX.X.X.....","...XX.XX...." } },
    { "Parrot",9,0,1,COLRGB(220,40,40),COLRGB(250,210,60),"It used to live with a sailor. Send the children out first.",
        { "....XXXX....","...XXWXoo...","...XXXXXo...","...XXXX.....","..oXXXXX....","..ooXXXX....","...oXXX.....","....XX......","....XX......" } },
    { "Tiger",220,8,14,COLRGB(240,140,40),BLACK,"It's a big cat, and you're a slow mouse.",
        { "............",".........X.X","XX.......XXX",".X.XoXoXXoXX","..XXoXoXoXXX","..XXoXoXoXX.","..XXXXXXXX..","..XX....XX..","..XX....XX.." } },
    { "Lion",240,8,14,COLRGB(220,170,80),COLRGB(130,70,30),"It sleeps twenty hours a day, and you don't, anymore.",
        { "........ooo.",".......ooooo","o......oXXXo",".X.XXXXoXXXo","..XXXXXoooo.","..XXXXXXoo..","..XXXXXXX...","..XX....XX..","..XX....XX.." } },
    { "Rhino",350,7,50,COLRGB(130,130,130),WHITE,"It can't see well, so it runs first and then finds out.",
        { "............","..........o.","..XXXXX...oo",".XXXXXXXXXXo","XXXXXXXXXXXX",".XXXXXXXXXXX",".XXXXXXXX...",".XX.XX.XX...",".XX.XX.XX..." } },
    { "Hippo",330,8,48,COLRGB(150,110,140),COLRGB(250,190,200),"It lives in your pond. It's its pond.",
        { "............",".......X.X..","..XXXXXXXXX.",".XXXXXXXXXXX","XXXXXXXXXXXX","XXXXXXXXoooo",".XXXXXXXXXX.",".XX.XX.XX...",".XX.XX.XX..." } },
    { "Penguin",30,1,3,COLRGB(40,40,60),WHITE,"It loves the winter. In July it sits in the well.",
        { "....XXX.....","...XXoXX....","...XXXXYY...","...XooXX....","..XXoooXX...","..XXoooXX...","...XoooX....","....ooo.....","...YY.YY...." } },
    { "Tortoise",40,0,6,COLRGB(90,130,60),COLRGB(170,160,90),"It's 140 years old and it's met better farmers.",
        { "............","............","...XXXXX....","..XXoXoXX...",".XXoXoXoXX..",".XXXXXXXXXoo",".ooooooooooo","..oo...oo...","............" } },
    { "Alligator",35,2,10,COLRGB(60,110,60),WHITE,"It hasn't moved since Tuesday. Don't check.",
        { "............","............","............","...X.X.X....","..XXXXXXXXX.","XXXXXXXXXXXX",".XXXXXXXooo.","..XX...XX...","............" } },
    { "Yak",90,1,20,COLRGB(70,50,40),COLRGB(200,190,170),"It's a cow that's given up on being looked at.",
        { "............",".........o.o",".XXXXXXXXooo","XXXXXXXXXXXX","XXXXXXXXXXXX","XXXXXXXXXXX.","XXXXXXXXX...","X.XX.XX.X...","..XX.XX....." } },
    { "Reindeer",55,1,12,COLRGB(150,110,80),COLRGB(230,215,190),"The kids ask it questions about its job.",
        { ".......o.o.o",".......oo.oo","........ooo.",".........XX.","..XXXXXXXXXX",".XXXXXXXXo..","..XXXXXXX...","..X.X..X.X..","..X.X..X.X.." } },
    { "Walrus",180,7,40,COLRGB(150,100,80),WHITE,"It smells like the whole sea, all at once.",
        { "............","......XXXX..",".....XXXXXX.","....XXXXXXXX","...XXXXXoXo.","..XXXXXXoXo.",".XXXXXXXXX..","XXXXXXXXXXX.","XX.XX...XX.." } },
    { "Polar bear",260,8,30,WHITE,BLACK,"The butcher won't deliver anymore.",
        { "............",".........X.X","..XXXXXXXXXX",".XXXXXXXXXXo",".XXXXXXXXXX.",".XXXXXXXXX..",".XXX..XXX...",".XX....XX...",".XX....XX..." } },
    { "Flamingo",28,1,3,COLRGB(250,130,160),BLACK,"It stands on one leg and waits. Nobody knows for what.",
        { ".......XX...","......X.Xo..","......X.....",".......X....","...XXXXX....","..XXXXXX....","....X.......","....X.......","....XX......" } },
    { "Python",20,0,2,COLRGB(110,120,50),COLRGB(210,190,90),"It ate in March. It'll eat again when it's ready.",
        { "............",".......XXX..",".......XoXXR",".......XX...","..XoXoXoX...",".Xo.....oX..",".XoXoXoXoX..","..XoXoXoXX..","...........X" } },
    { "Anteater",65,1,7,COLRGB(100,90,90),WHITE,"You don't have ants anymore. You didn't mind the ants.",
        { "............","XX..........","XXX.XXXXX...","XXXXXXXXXX..",".XXXXoooXXX.","..XXXXXX.XXX","..XX.XX....X","..XX.XX.....","............" } },
    { "Sloth",35,0,3,COLRGB(150,130,100),COLRGB(230,210,180),"It started coming over to say hello last spring.",
        { "BBBBBBBBBBBB","..X.....X...","..X.....X...","..XX...XXoo.","..XXXXXXooXo","...XXXXXXoo.","....XXXX....","............","............" } },
    { "Armadillo",10,0,2,COLRGB(160,140,130),COLRGB(220,190,170),"It rolls into a ball, and then it rolls into the road.",
        { "............","............","...XXXXX....","..XoXoXoX.o.",".XXoXoXoXXoo","XXXXXXXXXXXo",".o.oo..oo...","............","............" } },
    { "Porcupine",8,0,2,COLRGB(90,80,70),WHITE,"The dog has met it four times.",
        { "............","..o.o.o.o...",".oXoXoXoXo..","oXoXoXoXoX..",".XXXXXXXXXX.","oXXXXXXXXXXX","..XX...XX...","............","............" } },
    { "Octopus",15,1,1,COLRGB(200,70,110),WHITE,"It came in a barrel. It got out of the barrel, and back in, and put the lid on. Two would be octopodes.",
        { "....XXXX....","...XXXXXX...","...XoXXoX...","...XXXXXX...","..XXXXXXXX..",".X.X.XX.X.X.",".X.X.XX.X.X.","X..X.XX.X..X","..X..X.X..X." } }
};
/* out of 100, how likely a winter here is too much for them */
const int exotic_winter[EXOTICS]={ 72,6,35,12,22,45,30,28,48,18,16,30,26,38,0,10,55,1,1,4,0,50,60,40,52,30,2,44 };
/* End comma spacing override */

const char* horse_rows[ANIMALROWS]={ ".........oX.","........ooXX",".......ooXXX","XXXXXXXXXX.X","XXXXXXXXXX..","oXXXXXXXX...","o.XX...XX...",".XX.....XX..",".oo.....oo.." };
/* the horses aren't in a pen. They're out working */
void draw_horse(int x,int y,int scale) {
    int row,col;
    for (row=0;row<ANIMALROWS;row++) { for (col=0;horse_rows[row][col];col++) { if (horse_rows[row][col]!='.') { gfx_rect_fill(x+col*scale,y+row*scale,scale,scale,horse_rows[row][col]=='X'?COLRGB(150,90,50):COLRGB(70,45,30)); } } }
}
void draw_animal(int x,int y,int scale,int kind) {
    int row,col;
    char dot;
    for (row=0;row<ANIMALROWS&&kind>0;row++) {
        for (col=0;animal_table[kind].rows[row][col];col++) {
            dot=animal_table[kind].rows[row][col];
            if (dot!='.') { gfx_rect_fill(x+col*scale,y+row*scale,scale,scale,dot=='X'?animal_table[kind].color:dot=='Y'?ORANGE:dot=='W'?WHITE:dot=='R'?RED:dot=='B'?BROWN:animal_table[kind].second); }
        }
    }
}

/* "a camel" */
void animal_low(char* text,int kind) {
    const char* name=animal_table[kind].name;
    text_add_char(text,(char)(name[0]>='A'&&name[0]<='Z'?name[0]+32:name[0]));text_add(text,name+1);
}
/* for when there's more than one. An octopus is Greek */
void animal_many(char* text,int kind) {
    const char* name=animal_table[kind].name;
    int end=(int)my_strlen(name)-1;
    if (same_text(name,"Octopus")) { text_add(text,"octopodes");return; }
    animal_low(text,kind);
    if (!same_text(name,"Reindeer")) { text_add(text,name[end]=='s'||(name[end]=='h'&&name[end-1]=='c')?"es":"s"); }
}
const char* vowel_word(const char* name) { return name[0]=='A'||name[0]=='E'||name[0]=='I'||name[0]=='O'||name[0]=='U'?"an":"a"; }
int is_exotic(int kind) { return kind>=EXOTICFIRST; }
/* what the dealer has this season */
int exotic_stock(int year,int n) { return EXOTICFIRST+((year*4+life.season)*5+n)*11%EXOTICS; }
/* people pay a penny to look over the fence, and after a few animals they've seen it */
int exotic_gate() {
    int n,sum=0,count=0;
    for (n=0;n<PENS;n++) { if (is_exotic(life.animal[n])) { sum+=animal_table[life.animal[n]].cost*5/(++count); } }
    return town_dollars(sum)/100;
}

int animal_cost(int kind) { return bigger(1,town_dollars(animal_table[kind].cost)); }
int animal_feed(int kind) { return animal_table[kind].feed?bigger(1,town_dollars(animal_table[kind].feed)):0; }

/* what the butcher pays for the next portion */
int meat_price(int year) { return bigger(1,town_dollars(2+((year*4+life.season)/2)%4)*(10-smaller(life.sold/BUTCHERFULL*2,8))/10); }
int meat_worth(int year,int portions) {
    int sold=life.sold,sum=0;
    for (;portions>0;portions--) { sum+=meat_price(year);life.sold++; }
    life.sold=sold;
    return sum;
}
/* ─── what an animal is made of. The same 12 spots a seed has, and they mean size, health and what it gives you ── */

const char* pen_names[PENNAMES]={ "Button","Duchess","Gravy","Pickles","Old Tom","Sunday","Biscuit","Mud","Queenie","Turnip","Mister","Boots","Clover","Governor","Dumpling","Pearl",
    "Trouble","Moses","Peaches","Bucket","Lady","Whistle","Smokey","Tuesday","Butter","General","Plum","Noodle","Judge","Freckles","Hobo","Hazel" };
#define ANIMALTRAITS 3
const char* animal_traits[ANIMALTRAITS]={ "Size","Health","Eggs, milk & babies" };

/* percent of a plain one's meat */
int beast_size(const struct seed* s) { return keep_between(100+(seed_sum(s,SEEDYIELD)-3)*8+(seed_mixed(s)-5)*2,60,155); }
/* out of 100, how likely the winter gets it */
int beast_winter(int kind,const struct seed* s) { return is_exotic(kind)?keep_between(exotic_winter[kind-EXOTICFIRST]-(seed_sum(s,SEEDDRY)-3)*(exotic_winter[kind-EXOTICFIRST]>9?5:0),0,95):bigger(5-seed_sum(s,SEEDDRY),0); }
/* out of 100 every season, for a grown female */
int beast_gives(int kind,const struct seed* s) { return kind==1||kind==3?seed_sum(s,SEEDTOUGH)*9+10:0; }
/* the judge adds it all up. A plain one gets about 40 out of 100 */
int beast_points(const struct seed* s) { return (seed_sum(s,0)*2+seed_sum(s,1)+seed_sum(s,2)+seed_mixed(s)/2)*100/38; }
/* somebody breeds for years, so the ones for sale get a little better too */
struct seed market_beast(int year,int better) {
    struct seed s;
    int n;
    s.side[0]=new_seed_side();s.side[1]=new_seed_side();
    for (n=0;n<(year-1800)/30+better;n++) { s.side[rand_range(0,1)]|=1<<rand_range(0,SEEDLOCI*SEEDTRAITS-1); }
    return s;
}

int animal_meat(int kind,int age) {
    static const int growth[]={ 0,25,45,68,83,93,98,100 };
    return (kind&&age>0)?1+animal_table[kind].weight*growth[smaller(age,GROWSEASONS)]/100:0;
}
int pen_meat(int n,int age) { int plain=animal_meat(life.animal[n],age);return plain?bigger(plain*beast_size(&life.pen_seed[n])/100,1):0; }
int grown_age(int kind) { return kind==1?2:kind==2?3:4; }
int pen_grown(int n) { return life.animal[n]&&life.age[n]>=grown_age(life.animal[n]); }

void fill_pen(int n,int kind,const struct seed* s,int female) {
    int i,tries;
    life.animal[n]=kind;life.age[n]=0;life.pen_seed[n]=*s;life.pen_female[n]=female;life.pen_due[n]=0;
    for (tries=0;tries<20;tries++) {
        life.pen_name[n]=rand_range(0,PENNAMES-1);
        for (i=0;i<PENS;i++) { if (i!=n&&life.animal[i]&&life.pen_name[i]==life.pen_name[n]) { break; } }
        if (i==PENS) { break; }
    }
}
int empty_pen() {
    int n;
    for (n=0;n<PENS;n++) { if (!life.animal[n]) { return n; } }
    return -1;
}

void earn(struct game* g,int amount,const char* what) {
    char t[120];
    g->money+=amount;t[0]='\0';text_add(t,what);text_add(t," +$");text_add_int(t,amount);town_result(t);
}

void sell_meat(struct game* g,int portions) {
    int worth;
    portions=smaller(portions,life.meat);
    worth=meat_worth(g->year,portions);
    life.meat-=portions;life.sold+=portions;
    earn(g,worth,"Sold meat");
}

const char* beast_word(int n) {
    /* Begin comma spacing override so lots of rows fit on a line */
    const char* words[FARMKINDS+1][2]={ { "","" }, { "rooster","hen" }, { "boar","sow" }, { "bull","cow" } };
    /* End comma spacing override */
    static char low[24];
    if (is_exotic(life.animal[n])) { low[0]='\0';animal_low(low,life.animal[n]);return low; }
    return words[life.animal[n]][life.pen_female[n]!=0];
}

/* the babies come. The best ones stay as long as there are pens, and the neighbors buy the rest */
void litter(struct game* g,int mother) {
    struct seed young[8],swap;
    int n,k,kind=life.animal[mother],count,kept=0,lost=0,money=0,pen;
    char t[200];
    const char* called[FARMKINDS+1]={ "","chicks","piglets","calves" };
    count=kind==1?3+seed_sum(&life.pen_seed[mother],SEEDTOUGH)/3:kind==2?2+seed_sum(&life.pen_seed[mother],SEEDTOUGH)/2:rand_range(1,100)<=4+seed_sum(&life.pen_seed[mother],SEEDTOUGH)*3?2:1;
    for (n=0;n<count;) {
        young[n]=cross_seeds(&life.pen_seed[mother],&life.pen_mate[mother]);
        /* the same family over and over, and some of them come out wrong */
        if (seed_mixed(&young[n])<=2&&rand_range(1,3)==1) { count--;lost++; } else { n++; }
    }
    for (n=0;n<count;n++) { for (k=n+1;k<count;k++) { if (beast_points(&young[k])>beast_points(&young[n])) { swap=young[n];young[n]=young[k];young[k]=swap; } } }
    for (n=0;n<count;n++) {
        pen=empty_pen();
        if (pen>=0) { fill_pen(pen,kind,&young[n],rand_range(0,1));kept++; }
        else {
            /* the neighbors only need so many, and the butcher sees them too */
            money+=animal_table[kind].cost*beast_points(&young[n])*(10-smaller(life.sold/BUTCHERFULL*2,8));life.sold+=4;
        }
    }
    money=town_dollars(money/1500);
    t[0]='\0';text_add(t,pen_names[life.pen_name[mother]]);
    if (!count) { text_add(t," lost them all. Both sides of that family are the same family."); }
    else {
        text_add(t," had ");text_add_int(t,count);text_add(t," ");text_add(t,count==1&&kind==3?"calf":called[kind]);text_add(t,". ");
        text_add_int(t,kept);text_add(t,kept==1?" is in your pens":" are in your pens");
        if (count>kept&&!money) { text_add(t," and the rest went to the neighbors, who didn't ask for them"); }
        else if (count>kept) { text_add(t," and the rest sold for $");text_add_int(t,money); }
        text_add(t,".");if (lost) { text_add(t," ");text_add_int(t,lost);text_add(t," came out wrong."); }
    }
    if (money) { g->money+=money;town_pay(JOBFARMHANDS,-money);book_add("Young animals sold",money); }
    town_result(t);
}

void next_season(struct game* g) {
    int n,feed=0;
    char t[120];
    if (life.season<3) {
        life.carry=keep_between(life.carry+evening_work(),-60,30); /* the rest of the bonus gets added at the harvest */
        house.evening=0;
    }
    life.season++;life.sold=0;
    if (life.meat) { life.meat=bigger(0,life.meat-(life.gear&1?1:3)); }
    for (n=0;n<PENS;n++) {
        if (!life.animal[n]) { continue; }
        life.age[n]++;feed+=animal_feed(life.animal[n]);
        if (life.season==1&&rand_range(1,100)<=beast_winter(life.animal[n],&life.pen_seed[n])) {
            t[0]='\0';text_add(t,pen_names[life.pen_name[n]]);text_add(t," the ");text_add(t,beast_word(n));text_add(t," did not survive the freeze.");
            life.animal[n]=0;town_result(t);continue;
        }
        if (life.pen_female[n]&&pen_grown(n)&&rand_range(1,100)<=beast_gives(life.animal[n],&life.pen_seed[n])) { life.meat=smaller(100,life.meat+1); }
        if (life.pen_due[n]&&--life.pen_due[n]==0) { litter(g,n); }
    }
    if (life.season==3&&horse_help()) {
        feed+=(freight.horses-2)*bigger(1,town_dollars(2));life.carry=keep_between(life.carry+horse_help(),-60,30);
        t[0]='\0';text_add(t,"Your extra horses pulled a second plow: ");text_add_int(t,horse_help());text_add(t,"% more crops.");town_result(t);
    }
    if (life.season==3&&(n=exotic_gate())>0) { g->money+=n;town_pay(JOBSHOPKEEPERS,-n);book_add("Pennies to see the animals",n);t[0]='\0';text_add(t,"People paid to look at your animals. +$");text_add_int(t,n);town_result(t); }
    if (feed) { g->money-=feed;town_pay(JOBSHOPKEEPERS,feed);book_add("Animal feed",-feed);t[0]='\0';text_add(t,"Animal feed -$");text_add_int(t,feed);town_result(t); }
    if (life.orchard&&life.season==1) {
        int sheltered=life.orchard==2;
        life.orchard=0;
        if (sheltered||rand_range(1,20)==1) { earn(g,145,"Winter oranges"); }
        else { town_result("Frost killed the orange trees."); }
    }
    if (life.ad==1&&rand_range(1,100)<=70) { life.ad=2;town_result("Someone answered the flier. Open Workers to meet them."); }
}

/* "Gravy the sow, 3 seasons old. 7 portions now, 9 when it's grown. $21 at the butcher" */
void pen_text(char* t,int n,int year) {
    int kind=life.animal[n],now=pen_meat(n,life.age[n]);
    t[0]='\0';
    if (!kind) { text_add(t,"Empty");return; }
    text_add(t,pen_names[life.pen_name[n]]);text_add(t," the ");text_add(t,beast_word(n));text_add(t,", ");text_add_int(t,life.age[n]);text_add(t,life.age[n]==1?" season old. ":" seasons old. ");
    text_add_int(t,now);text_add(t," portions now, ");text_add_int(t,pen_meat(n,GROWSEASONS));text_add(t," when it's grown. $");
    text_add_int(t,meat_worth(year,now));text_add(t," at the butcher today.");
}

/* both strands, one over the other. Green is a good copy. Two different ones over each other is a mixed spot */
void beast_strands(int x,int y,const struct seed* s) {
    const unsigned int colors[SEEDTRAITS]={ GREEN,CYAN,GOLD };
    int n,i,at;
    for (n=0;n<SEEDLOCI*SEEDTRAITS;n++) {
        at=x+n*15+(n/SEEDLOCI)*14;
        for (i=0;i<2;i++) { gfx_rect_fill(at,y+i*13,12,10,(s->side[i]>>n)&1?colors[n/SEEDLOCI]:NAVY);gfx_rect(at,y+i*13,12,10,GRAY); }
    }
}

void slaughter(int n) {
    char t[160];
    int meat=pen_meat(n,life.age[n]);
    t[0]='\0';text_add_int(t,meat);text_add(t," portions of ");
    text_add(t,life.animal[n]==1?"chicken":life.animal[n]==2?"pork":life.animal[n]==3?"beef":beast_word(n));text_add(t," went in the pantry. Goodbye, ");text_add(t,pen_names[life.pen_name[n]]);text_add(t,".");
    life.meat=smaller(100,life.meat+meat);life.animal[n]=0;life.pen_due[n]=0;town_result(t);
}

int stud_fee(int kind,int champion) { return bigger(1,town_dollars(animal_table[kind].cost*(champion?90:25)/100)); }

/* one animal: what it's made of, and who it could have babies with */
#define PENCHOICES 12
void pen_page(struct game* g,int n,int* ans) {
    int pick,i,k,count,does[PENCHOICES],mate[PENCHOICES],kind,y,live;
    char t[300],labels[PENCHOICES][60];
    struct seed *s=&life.pen_seed[n],father;
    unsigned int color;
    for (;;) {
        kind=life.animal[n];if (!kind) { return; }
        live=is_exotic(kind)?animal_cost(kind)/2:bigger(1,animal_cost(kind)*beast_points(s)*smaller(life.age[n]+2,8)/400);
        count=0;
        copy_string(labels[count],"Back");does[count++]=0;
        if (life.age[n]) { copy_string(labels[count],"Slaughter, ");text_add_int(labels[count],pen_meat(n,life.age[n]));text_add(labels[count]," meat");does[count++]=1; }
        copy_string(labels[count],"Sell alive $");text_add_int(labels[count],live);does[count++]=2;
        if (!is_exotic(kind)&&life.pen_female[n]&&pen_grown(n)&&!life.pen_due[n]) {
            for (i=0;i<PENS;i++) {
                if (life.animal[i]!=kind||life.pen_female[i]||!pen_grown(i)) { continue; }
                copy_string(labels[count],"Breed with ");text_add(labels[count],pen_names[life.pen_name[i]]);mate[count]=i;does[count++]=3;
            }
            copy_string(labels[count],"The neighbor's $");text_add_int(labels[count],stud_fee(kind,0));does[count++]=4;
            copy_string(labels[count],"A prize one $");text_add_int(labels[count],stud_fee(kind,1));does[count++]=5;
        }
        gui_basic_utils(g->money,g->year);
        print_text("\n=== ");print_text(pen_names[life.pen_name[n]]);print_text(" ===\n");pen_text(t,n,g->year);print_text(t);print_text("\n");
        for (i=0;i<count;i++) { print_int(i+1);print_text("-");print_text(labels[i]);print_text("\n"); }
        if (gfx_ready()) {
            ui_screen("Farm animals",GREEN);
            gfx_rect_fill(UILEFT,62,150,110,COLRGB(24,40,24));gfx_rect(UILEFT,62,150,110,BROWN);draw_animal(UILEFT+15,72,10,kind);
            t[0]='\0';text_add(t,pen_names[life.pen_name[n]]);text_add(t," the ");text_add(t,beast_word(n));gfx_draw_big_string(196,64,t,2,GOLD);
            pen_text(t,n,g->year);y=gfx_draw_wrapped(196,90,71,t,WHITE)+6;
            if (life.pen_due[n]) { t[0]='\0';text_add(t,"Babies in ");text_add_int(t,life.pen_due[n]);text_add(t,life.pen_due[n]==1?" season.":" seasons.");gfx_draw_raw(196,y,t,GREEN); }
            else if (is_exotic(kind)) { copy_string(t,"There isn't another ");text_add(t,beast_word(n));text_add(t," in the state, so no babies.");gfx_draw_raw(196,y,t,GRAY); }
            else if (!pen_grown(n)) { t[0]='\0';text_add(t,"Old enough for babies in ");text_add_int(t,grown_age(kind)-life.age[n]);text_add(t,grown_age(kind)-life.age[n]==1?" season.":" seasons.");gfx_draw_raw(196,y,t,GRAY); }
            else if (!life.pen_female[n]) { gfx_draw_raw(196,y,"Click a female to breed them.",GRAY); }
            else { gfx_draw_raw(196,y,"Old enough for babies. Pick a father.",GREEN); }
            t[0]='\0';text_add(t,"The fair would give it ");text_add_int(t,beast_points(s));text_add(t," points out of 100");gfx_draw_raw(196,y+16,t,GOLD);
            gfx_draw_raw(UILEFT,192,"What it's made of",GOLD);
            for (i=0;i<ANIMALTRAITS;i++) { gfx_draw_raw(230+i*74,192,i==2?"Gives":animal_traits[i],i==0?GREEN:i==1?CYAN:GOLD); }
            gfx_draw_raw(UILEFT,210,"From its mother",GRAY);gfx_draw_raw(UILEFT,223,"From its father",GRAY);
            beast_strands(230,208,s);
            for (i=0;i<ANIMALTRAITS;i++) {
                k=seed_sum(s,i);color=k>=5?GREEN:k>=3?WHITE:ORANGE;
                gfx_draw_raw(UILEFT,246+i*14,animal_traits[i],WHITE);
                gfx_rect_fill(230,246+i*14,160,8,NAVY);gfx_rect_fill(230,246+i*14,k*20,8,color);
                t[0]='\0';
                if (i==0) { text_add_int(t,beast_size(s));text_add(t,"% of a plain one's meat"); }
                else if (i==1) { text_add_int(t,beast_winter(kind,s));text_add(t,"% likely to die in a winter"); }
                else if (beast_gives(kind,s)) { text_add(t,life.pen_female[n]?"":"Daughters: ");text_add_int(t,beast_gives(kind,s));text_add(t,"% for 1 portion a season"); } else { text_add(t,"More babies"); }
                gfx_draw_raw(400,246+i*14,t,color);
            }
            t[0]='\0';text_add_int(t,seed_mixed(s));text_add(t," of 12 spots are mixed. ");
            text_add(t,seed_mixed(s)<=3?"That's low. The same family over and over makes small, sick babies.":"Mixed spots make it bigger. A father from somewhere else mixes more.");
            gfx_draw_raw(UILEFT,292,t,seed_mixed(s)<=3?ORANGE:GRAY);
            for (i=0;i<count;i++) {
                y=316+(i/2)*40;
                add_button(UILEFT+(i%2)*250,y,240,32,labels[i],i+1,0,0);
            }
            gfx_draw_raw(UILEFT,506,town_note,CYAN);
            ui_hint("Babies get one strand from each side, mixed up. A bad copy can hide under a good one.");
        }
        pick=wait_for_pick("What do you do? ",count,ans)-1;*ans=0;
        town_note[0]='\0';
        if (does[pick]==0) { return; }
        if (does[pick]==1) { slaughter(n);return; }
        if (does[pick]==2) {
            t[0]='\0';text_add(t,"You sold ");text_add(t,pen_names[life.pen_name[n]]);text_add(t," for $");text_add_int(t,live);text_add(t,". It looked back once.");
            life.animal[n]=0;g->money+=live;town_pay(JOBFARMHANDS,-live);book_add("Animals sold",live);town_result(t);return;
        }
        if (does[pick]==3) { father=life.pen_seed[mate[pick]]; }
        else {
            if (!town_spend(g,stud_fee(kind,does[pick]==5),JOBFARMHANDS)) { continue; }
            book_rest("Breeding animals");father=market_beast(g->year,does[pick]==5?6:0);
        }
        life.pen_mate[n]=father;life.pen_due[n]=kind==1?1:kind==2?2:3;
        t[0]='\0';text_add(t,pen_names[life.pen_name[n]]);text_add(t,"'s babies come in ");text_add_int(t,life.pen_due[n]);text_add(t,life.pen_due[n]==1?" season.":" seasons.");town_result(t);
    }
}

/* the county fair's animal tent. Once a year, and only when you have one worth washing */
void animal_fair(struct game* g,int* ans) {
    struct event_info e;
    int n,best=-1,points,rival,prize,pick,sum=0;
    char text[EVENTTEXTLEN],a[60],b[60];
    const char* options[3];
    const char* judges[4]={ "a man who once saw a pig in France","the preacher, who's afraid of cows","two brothers who never agree","a very old woman with a very big stick" };
    for (n=0;n<PENS;n++) { if (pen_grown(n)&&!is_exotic(life.animal[n])&&(best<0||beast_points(&life.pen_seed[n])>beast_points(&life.pen_seed[best]))) { best=n; } }
    if (best<0||life.fair_year==g->year||rand_range(1,100)>38) { return; }
    life.fair_year=g->year;points=beast_points(&life.pen_seed[best]);
    rival=rand_range(38,62)+(g->year-1800)/8;prize=bigger(2,town_dollars(20+animal_table[life.animal[best]].cost));
    labor_event(&e,"The animal tent",GOLD);
    copy_string(text,"The county fair has a tent for the best animal. The judge is ");text_add(text,judges[g->year%4]);text_add(text,". ");
    text_add(text,pen_names[life.pen_name[best]]);text_add(text," the ");text_add(text,beast_word(best));text_add(text," would get about ");text_add_int(text,points);
    text_add(text," points. Somebody from over the ridge has one that gets about ");text_add_int(text,rival);text_add(text,". First prize is $");text_add_int(text,prize);text_add(text,".");
    copy_string(a,"Wash ");text_add(a,pen_names[life.pen_name[best]]);text_add(a,", -2% harvest");
    copy_string(b,"Give the judge a pie $");text_add_int(b,bigger(1,town_dollars(1)));
    options[0]=a;options[1]=b;options[2]="Stay home";
    pick=show_event(&e,text,options,3,ans);
    if (pick==3) { return; }
    if (pick==1) { labor.bonus-=2;sum=6; }
    else { n=bigger(1,town_dollars(1));g->money-=n;year_cost_add("Pie for the judge",n);town_pay(JOBSHOPKEEPERS,n);sum=rand_range(0,1)?14:-10; }
    copy_string(text,pen_names[life.pen_name[best]]);
    if (points+sum+rand_range(-8,8)>=rival) {
        life.ribbons++;g->money+=prize;town_pay(JOBSHOPKEEPERS,-prize);book_add("Fair prize",prize);
        text_add(text," won! $");text_add_int(text,prize);text_add(text," and a ribbon, which got eaten.");life.self.mood=smaller(100,life.self.mood+8);remember_home(text,GREEN);history_add(GREEN,text);
    } else { text_add(text,sum<0?" came last. The judge doesn't like pie, or you.":" came second. The one that won couldn't fit through the tent door.");remember_home(text,GRAY); }
}

#define ANSPEN 2
#define ANSBUY (ANSPEN+PENS)
#define ANSEXOTIC (ANSBUY+FARMKINDS)
#define ANSHORSE (ANSEXOTIC+1)      /* buy one, and the next one sells one */
#define ANSSELL (ANSHORSE+2)
#define ANSSELLSOME (ANSSELL+1)
#define ANSSAW (ANSSELL+2)
#define ANSORCHARD (ANSSELL+3)

void gui_animals(struct game* g) {
    int n,x,y,now,grown,here,room=empty_pen()>=0;
    struct farm *farm;
    char t[160];
    ui_screen("Farm animals",GREEN);
    t[0]='\0';text_add(t,"The butcher pays $");text_add_int(t,meat_price(g->year));
    text_add(t," a portion today. It goes down as you sell and changes with the seasons.");
    gfx_draw_raw(UILEFT,62,t,GOLD);
    for (n=0;n<PENS;n++) {
        int kind=life.animal[n];
        x=UILEFT+n*124;y=82;
        gfx_rect_fill(x,y,118,128,COLRGB(24,40,24));gfx_rect(x,y,118,128,life.pen_due[n]?GREEN:BROWN);
        for (now=0;now<118;now+=20) { gfx_vline(x+now,y+4,y+12,BROWN); }
        gfx_hline(x,x+117,y+7,BROWN);
        if (!kind) { gfx_draw_raw(x+22,y+58,"Empty pen",GRAY);continue; }
        draw_animal(x+41,y+18,3,kind);
        now=pen_meat(n,life.age[n]);grown=pen_meat(n,GROWSEASONS);
        copy_string(t,pen_names[life.pen_name[n]]);gfx_draw_raw(x+59-4*(int)my_strlen(t),y+50,t,WHITE);
        t[0]='\0';text_add(t,beast_word(n));text_add(t,", ");text_add_int(t,beast_points(&life.pen_seed[n]));gfx_draw_raw(x+59-4*(int)my_strlen(t),y+62,t,GOLD);
        gfx_rect_fill(x+9,y+76,100,6,BLACK);gfx_rect_fill(x+9,y+76,100*now/bigger(grown,1),6,now==grown?GREEN:ORANGE);
        t[0]='\0';text_add_int(t,now);text_add(t," of ");text_add_int(t,grown);text_add(t," meat");gfx_draw_raw(x+59-4*(int)my_strlen(t),y+86,t,WHITE);
        add_button(x+7,y+98,104,26,life.pen_due[n]?"Babies":"Look",ANSPEN+n,0,now==grown);
    }
    y=222;
    gfx_draw_big_string(UILEFT,y,"Buy an animal",2,GOLD);
    gfx_draw_raw(UILEFT+230,y+4,room?"The drover brings it to your farm.":"All your pens are full.",room?GRAY:ORANGE);
    y+=24;
    gfx_draw_raw(UILEFT+190,y,"Feed",GRAY);gfx_draw_raw(UILEFT+290,y,"Meat when grown",GRAY);gfx_draw_raw(UILEFT+430,y,"Would sell for",GRAY);
    for (n=1;n<=FARMKINDS;n++) {
        y=258+(n-1)*32;
        gfx_rect_fill(UILEFT,y,740,30,NAVY);
        draw_animal(UILEFT+8,y+2,3,n);
        gfx_draw_string(UILEFT+56,y+13,animal_table[n].name,WHITE);
        t[0]='\0';text_add(t,"$");text_add_int(t,animal_cost(n));gfx_draw_raw(UILEFT+120,y+13,t,GOLD);
        t[0]='\0';
        if (animal_feed(n)) { text_add(t,"$");text_add_int(t,animal_feed(n));text_add(t," a season"); } else { text_add(t,"Free"); }
        gfx_draw_raw(UILEFT+190,y+13,t,WHITE);
        grown=animal_meat(n,GROWSEASONS);
        t[0]='\0';text_add_int(t,grown);text_add(t," portions");gfx_draw_raw(UILEFT+290,y+13,t,WHITE);
        t[0]='\0';text_add(t,"$");text_add_int(t,meat_worth(g->year,grown));gfx_draw_raw(UILEFT+430,y+13,t,GREEN);
        add_tip(UILEFT,y,560,30,animal_table[n].name,animal_table[n].about);
        if (room&&g->money>=animal_cost(n)) { t[0]='\0';text_add(t,"Buy ");text_add(t,animal_table[n].name);add_button(UILEFT+580,y+1,156,28,t,ANSBUY+n-1,0,0); }
        else { gfx_draw_raw(UILEFT+590,y+13,room?"Can't afford it":"No room",GRAY); }
    }
    y=354;
    gfx_rect_fill(UILEFT,y,740,30,NAVY);draw_horse(UILEFT+8,y+2,3);
    t[0]='\0';text_add(t,"You own ");text_add_int(t,freight.horses);text_add(t,freight.horses==1?" horse":" horses");gfx_draw_string(UILEFT+56,y+6,t,GOLD);
    gfx_draw_raw(UILEFT+56,y+18,freight.team==TEAMHORSES?"2 pull the wagon. Up to 4 more plow: +1% crops each":"Every one past 2 plows for you: +1% crops, up to 4",WHITE);
    t[0]='\0';text_add(t,"Sell $");text_add_int(t,horse_price()*3/4);
    if (freight.horses>(freight.team==TEAMHORSES?2:0)) { add_button(UILEFT+478,y+1,98,28,t,ANSHORSE+1,0,0); }
    t[0]='\0';text_add(t,"Buy a horse $");text_add_int(t,horse_price());
    if (g->money>=horse_price()&&freight.horses<HORSEMOST) { add_button(UILEFT+580,y+1,156,28,t,ANSHORSE,0,0); } else { gfx_draw_raw(UILEFT+590,y+11,freight.horses<HORSEMOST?"Can't afford it":"The barn's full",GRAY); }
    y=386;
    gfx_rect_fill(UILEFT,y,740,30,NAVY);draw_animal(UILEFT+8,y+2,3,exotic_stock(g->year,0));
    gfx_draw_raw(UILEFT+56,y+11,"The animal dealer's in town. None of it is from around here.",WHITE);
    add_button(UILEFT+580,y+1,156,28,"Exotic animals",ANSEXOTIC,0,0);
    y=422;
    gfx_draw_big_string(UILEFT,y,"Pantry",2,GOLD);
    t[0]='\0';text_add_int(t,life.meat);text_add(t," portions of meat, worth $");text_add_int(t,meat_worth(g->year,life.meat));text_add(t," today.");
    gfx_draw_raw(UILEFT+120,y+4,t,WHITE);
    gfx_draw_raw(UILEFT,y+24,life.gear&1?"Your ice keeps it cold. 1 portion spoils every season.":"3 portions spoil every season. With an ice saw it's only 1, and you can fish in winter.",GRAY);
    if (life.meat) { add_button(UILEFT,460,180,32,"Sell all the meat",ANSSELL,0,0);add_button(UILEFT+190,460,180,32,"Sell 5 portions",ANSSELLSOME,0,0); }
    if (!(life.gear&1)) { t[0]='\0';text_add(t,"Ice saw $");text_add_int(t,SAWCOST);add_button(UILEFT+380,460,170,32,t,ANSSAW,0,0); }
    if (life.orchard) { gfx_draw_raw(UILEFT+572,473,"Orange trees planted",ORANGE); }
    else { t[0]='\0';text_add(t,"Orange trees $");text_add_int(t,ORCHARDCOST);add_button(UILEFT+560,460,180,32,t,ANSORCHARD,0,0); }
    /* the tools in the barn */
    t[0]='\0';
    for (n=0;n<ITEMCOUNT;n++) {
        here=g->items.owned[n];
        for (farm=g->farms;farm!=NULL;farm=farm->next_farm) { here|=(farm->upgrades>>n)&1; }
        if (!here) { continue; }
        if ((int)my_strlen(t)+(int)my_strlen(items_table[n].name)>78) { text_add(t," ...");break; }
        if (t[0]) { text_add(t,", "); }
        text_add(t,items_table[n].name);
    }
    gfx_draw_raw(UILEFT+190,532,"In the barn",GOLD);gfx_draw_wrapped(UILEFT+190,545,68,t[0]?t:"No tools yet. The smith sells them on Market day.",WHITE);
    gfx_draw_raw(UILEFT,506,town_note,CYAN);
    add_button(UILEFT,526,180,32,"Back",1,0,0);
}

/* a wagon full of things from somewhere else. It's six different ones every season */
void exotic_menu(struct game* g,int* ans) {
    int n,x,y,pick,kind,at;
    struct seed s;
    char t[300];
    town_note[0]='\0';
    for (;;) {
        gui_basic_utils(g->money,g->year);print_text("\n=== Exotic animals ===\n1-Back\n");
        if (gfx_ready()) {
            ui_screen("Exotic animals",GREEN);
            gfx_draw_raw(UILEFT,62,"There are six of them this season, and six others the next. They need a pen too.",WHITE);
            gfx_draw_raw(UILEFT,76,"Nobody gets rich off an elephant, but people pay a penny to come and look.",GOLD);
        }
        for (n=0;n<EXOTICSTOCK;n++) {
            kind=exotic_stock(g->year,n);x=UILEFT+(n%3)*248;y=94+(n/3)*190;
            t[0]='\0';text_add_int(t,n+2);text_add(t,"-");text_add(t,animal_table[kind].name);text_add(t," $");text_add_int(t,animal_cost(kind));text_add(t,". ");text_add(t,animal_table[kind].about);text_add(t,"\n");print_text(t);
            if (!gfx_ready()) { continue; }
            gfx_rect_fill(x,y,242,184,NAVY);gfx_rect_fill(x+6,y+6,72,54,COLRGB(24,40,24));gfx_rect(x+6,y+6,72,54,BROWN);draw_animal(x+12,y+11,5,kind);
            gfx_draw_string(x+86,y+10,animal_table[kind].name,WHITE);
            t[0]='\0';text_add(t,"$");text_add_int(t,animal_cost(kind));gfx_draw_raw(x+86,y+26,t,GOLD);
            t[0]='\0';text_add(t,"Eats $");text_add_int(t,animal_feed(kind));text_add(t," a season");gfx_draw_raw(x+86,y+40,animal_feed(kind)?t:"Eats what it finds",GRAY);
            t[0]='\0';text_add_int(t,exotic_winter[kind-EXOTICFIRST]);text_add(t,"% die in a winter");gfx_draw_raw(x+86,y+52,t,exotic_winter[kind-EXOTICFIRST]>=40?RED:exotic_winter[kind-EXOTICFIRST]>=15?ORANGE:GREEN);
            gfx_draw_wrapped(x+8,y+72,28,animal_table[kind].about,WHITE);
            if (empty_pen()>=0&&g->money>=animal_cost(kind)) { copy_string(t,"Buy the ");animal_low(t,kind);add_button(x+8,y+148,226,30,t,n+2,0,0); }
            else { gfx_draw_raw(x+8,y+160,empty_pen()<0?"All your pens are full":"Can't afford it",GRAY); }
        }
        if (gfx_ready()) {
            t[0]='\0';
            for (kind=EXOTICFIRST,at=0;kind<EXOTICFIRST+EXOTICS;kind++) {
                for (n=0,x=0;n<PENS;n++) { x+=life.animal[n]==kind; }
                if (!x) { continue; }
                /* "Noodle and Old Tom the octopodes" */
                text_add(t,at?", ":"You have ");at+=x;
                for (n=0,y=0;n<PENS;n++) { if (life.animal[n]==kind) { text_add(t,!y?"":y==x-1?" and ":", ");text_add(t,pen_names[life.pen_name[n]]);y++; } }
                text_add(t," the ");if (x>1) { animal_many(t,kind); } else { animal_low(t,kind); }
            }
            if (at&&!exotic_gate()) { text_add(t,". Nobody's paying to look yet."); }
            else if (at) { text_add(t,at==1?". It brings in $":". They bring in $");text_add_int(t,exotic_gate());text_add(t," a year from people looking."); }
            gfx_draw_wrapped(UILEFT,480,92,t,WHITE);gfx_draw_raw(UILEFT,508,town_note,CYAN);add_button(UILEFT,524,180,32,"Back",1,0,0);
        }
        pick=wait_for_pick("Which one? ",EXOTICSTOCK+1,ans);town_note[0]='\0';
        if (pick==1) { return; }
        kind=exotic_stock(g->year,pick-2);n=empty_pen();
        if (n<0) { town_result("All your pens are full.");continue; }
        if (!town_spend(g,animal_cost(kind),JOBSHOPKEEPERS)) { continue; }
        s=market_beast(g->year,0);fill_pen(n,kind,&s,rand_range(0,1));book_rest("Animals bought");
        life.self.mood=smaller(life.self.mood+5,100);standing_add(2);
        copy_string(t,"You own ");text_add(t,vowel_word(animal_table[kind].name));text_add(t," ");text_add(t,beast_word(n));text_add(t," now. It's called ");text_add(t,pen_names[life.pen_name[n]]);text_add(t,". Everybody came out to watch it walk home.");town_result(t);
    }
}

void animals_menu(struct game* g,int* ans) {
    int pick,n;
    struct seed buy;
    char t[200];
    town_note[0]='\0';
    for (;;) {
        gui_basic_utils(g->money,g->year);
        if (gfx_ready()) { gui_animals(g); }
        t[0]='\0';text_add(t,"\n=== Farm animals ===\nMeat sells for $");text_add_int(t,meat_price(g->year));text_add(t," a portion. Pantry: ");text_add_int(t,life.meat);text_add(t,"\n1-Back\n");print_text(t);
        for (n=0;n<PENS;n++) { print_int(ANSPEN+n);print_text("-Look: ");pen_text(t,n,g->year);print_text(t);print_text("\n"); }
        for (n=1;n<=FARMKINDS;n++) {
            t[0]='\0';text_add_int(t,ANSBUY+n-1);text_add(t,"-Buy ");text_add(t,animal_table[n].name);text_add(t," $");text_add_int(t,animal_cost(n));
            text_add(t,", feed $");text_add_int(t,animal_feed(n));text_add(t," a season, ");text_add_int(t,animal_meat(n,GROWSEASONS));text_add(t," portions when grown\n");print_text(t);
        }
        print_int(ANSEXOTIC);print_text("-Exotic animals\n");t[0]='\0';text_add(t,"You own ");text_add_int(t,freight.horses);text_add(t," horses. ");text_add_int(t,ANSHORSE);text_add(t,"-Buy a horse $");text_add_int(t,horse_price());text_add(t,", ");text_add_int(t,ANSHORSE+1);text_add(t,"-Sell a horse $");text_add_int(t,horse_price()*3/4);text_add(t,"\n");print_text(t);print_int(ANSSELL);print_text("-Sell all the meat, ");print_int(ANSSELLSOME);print_text("-Sell 5, ");print_int(ANSSAW);print_text("-Ice saw $6, ");print_int(ANSORCHARD);print_text("-Orange trees $80\n");
        pick=wait_for_pick("What do you do? ",ANSORCHARD,ans);
        if (pick==1) { return; }
        if (pick<ANSBUY) {
            n=pick-ANSPEN;
            if (!life.animal[n]) { town_result("That pen is empty.");continue; }
            pen_page(g,n,ans);
        } else if (pick==ANSEXOTIC) { exotic_menu(g,ans);
        } else if (pick==ANSHORSE) {
            if (freight.horses>=HORSEMOST) { town_result("The barn's full of horses.");continue; }
            if (!town_spend(g,horse_price(),JOBFARMHANDS)) { continue; }
            horses_add(1);book_rest("Horses");copy_string(t,"You own ");text_add_int(t,freight.horses);text_add(t,freight.horses==1?" horse now.":" horses now.");town_result(t);
        } else if (pick==ANSHORSE+1) {
            if (freight.horses<=(freight.team==TEAMHORSES?2:0)) { town_result(freight.horses?"Those two pull your wagon. Get another team at Shipping first.":"You don't have any horses.");continue; }
            horses_add(-1);earn(g,horse_price()*3/4,"Sold a horse");book_rest("Horses");
        } else if (pick<ANSSELL) {
            n=empty_pen();
            if (n<0) { town_result("All your pens are full.");continue; }
            if (!town_spend(g,animal_cost(pick-ANSBUY+1),JOBFARMHANDS)) { continue; }
            buy=market_beast(g->year,0);fill_pen(n,pick-ANSBUY+1,&buy,rand_range(1,100)<=60);book_rest("Animals bought");
            t[0]='\0';text_add(t,"You bought ");text_add(t,pen_names[life.pen_name[n]]);text_add(t," the ");text_add(t,beast_word(n));text_add(t," for $");text_add_int(t,animal_cost(life.animal[n]));text_add(t,". It's in a pen.");town_result(t);
        } else if (pick==ANSSELL||pick==ANSSELLSOME) {
            if (!life.meat) { town_result("There's no meat in the pantry.");continue; }
            sell_meat(g,pick==ANSSELL?life.meat:5);book_rest("Meat sold");
        } else if (pick==ANSSAW) {
            if (life.gear&1) { town_result("You already have an ice saw.");continue; }
            if (town_spend(g,SAWCOST,JOBSHOPKEEPERS)) { life.gear|=1;book_rest("Ice saw");town_result("The ice saw is in the barn. Meat keeps longer and you can fish in winter."); }
        } else if (pick==ANSORCHARD) {
            if (life.orchard) { town_result("You already planted them.");continue; }
            if (!town_spend(g,ORCHARDCOST,JOBSHOPKEEPERS)) { continue; }
            life.orchard=1;book_rest("Orange trees");town_result("You planted orange trees. Everybody in town says you're crazy.");
            if (rand_range(1,12)==1) {
                const char* omen[]={ "Plant by the barn","Try the old spring" };
                if (menu_screen("The drover's dream","He saw golden fruit under snow, beside the warm spring. He insists you plant there.",omen,NULL,2,ans)==2) { life.orchard=2; }
            }
        }
    }
}

/* ═══ Farm Life ═════════════════════════════════════════════════════════ */

void outing(struct game* g,int* ans,int fish) {
    const char* choices[]={ "Head home","Smith - equipment","Fertilizer $4","Postmaster - workers" };
    int p,i;
    if (g->year>=g->last_year) { town_result("This was the final harvest.");return; }
    if (house.evening) { town_result("You used this season's outing. Advance to the next season.");return; }
    if (fish&&life.season==1&&!(life.gear&1)) { town_result("Buy an ice saw under Animals before fishing in winter.");return; }
    house.evening=4;
    if (fish) { earn(g,bigger(rand_range(1,life.season==1?9:5)*(50+world.wild.now[WILDFISH]/10)/100,1),"Fish sold");return; }
    gui_basic_utils(g->money,g->year);
    if (gfx_ready()) {
        ui_screen("Market day",GOLD);
        gfx_draw_big_string(30,75,"Market day",2,GOLD);
        gfx_draw_raw(30,112,"You have time for one stop. You're here and not in your field, so 4% less grows this year.",WHITE);
        for (i=0;i<3;i++) {
            struct person seller=life.self;
            seller.side[0]=234578+i*1152911;seller.side[1]=4015331+i*993301;
            seller.style=33+i*53;seller.born=g->year-35-i*7;seller.female=0;
            gfx_rect_fill(30+i*250,144,230,146,NAVY);
            portrait_stand(145+i*250,290,5,125,&seller,g->year,2);
            gfx_rect_fill(30+i*250,144,230,15,i==1?GREEN:BROWN);
            add_hitbox(30+i*250,144,230,146,i+2);
            add_button(30+i*250,292,230,32,(char*)choices[i+1],i+2,0,0);
        }
        add_button(30,398,230,32,"Head home",1,0,0);
        gfx_draw_raw(30,450,"Want an animal? Go to Animals at the Farmhouse. They get walked to your farm.",WHITE);
        gfx_draw_raw(30,470,"Fertilizer puts a little of every mineral back in the ground at Farm A.",WHITE);
    }
    p=wait_for_pick("1 Home 2 Equipment 3 Fertilizer 4 Workers ",4,ans);
    if (p==2) {
        g->items.in_stock[ITEMMULE]=g->items.in_stock[ITEMSEEDDRILL]=1;
        general_store(g,ans);
    }
    if (p==4) { life.ad=2;hiring_menu(g,ans); }
    if (p==3&&town_spend(g,4,JOBSHOPKEEPERS)) {
        int amount=rand_range(1,20)==1?5:1;
        for(i=0;i<MINERALCOUNT;i++) { add_mineral(g->farms,i,amount); }
        town_result(amount==5?"Exceptional fertilizer! +5 of every mineral.":"Fertilized your first farm.");
    }
}
void ground_year(struct game* g) {
    struct farm* f;
    for(f=g->farms;f;f=f->next_farm) {
        int i=f->name-'A',crop=f->current_crop;
        int water=wetness[i]+(weather.rain[home_area()]-90)/3+(crop==FARMRESTING?20:4-4*(crop%4))+(i==0?dig_well():0);
        wetness[i]=keep_between(water,0,100);
        if ((world.your_ideas>>3&1)&&(g->year+i)%3==0) { add_mineral(f,0,1); } /* you turn the fields */
        if (water<15&&crop!=FARMRESTING) { add_mineral(f,0,-1);add_early_news("Dust stripped nitrogen from dry fields. Rest them to recover moisture."); }
    }
}

/* ═══ friends in town ═══════════════════════════════════════════════════ */

/* Whatever's on in town this season. It takes the day, and it's where you meet the women in town */

struct social { const char* name;const char* text;unsigned int floor,wall; };
/* Begin comma spacing override so lots of rows fit on a line */
const struct social social_table[4][3]={
    { { "Harvest dance","Lanterns, straw bales and a fiddler who only knows fast songs.",BROWN,COLRGB(60,34,20) },
      { "Box supper","Everybody bids on a supper in a box without knowing who cooked it. Everybody knows who cooked it.",BROWN,COLRGB(40,30,60) },
      { "County fair","Prize pigs, a pie table and a man who'll guess your weight and be wrong on purpose.",LANDGREEN,COLRGB(40,70,110) } },
    { { "Pond skating","The ice is fine. Everybody says the ice is fine.",COLRGB(170,200,220),COLRGB(40,60,90) },
      { "Quilting bee","Forty people, one quilt and more gossip than the paper prints in a year.",BROWN,COLRGB(80,40,50) },
      { "Christmas social","Paper chains, a goose, and the preacher in a red coat he won't explain.",BROWN,COLRGB(30,60,40) } },
    { { "Church picnic","Blankets on the hill and eleven kinds of potato salad.",LANDGREEN,COLRGB(60,110,160) },
      { "Barn dance","A new barn needs dancing in before the cows get it.",BROWN,COLRGB(70,40,24) },
      { "May Day","Ribbons on a pole. By the end a farmer is tied to it.",LANDGREEN,COLRGB(80,120,170) } },
    { { "Ice cream social","Somebody carried ice from a cave. You have about nine minutes.",LANDGREEN,COLRGB(90,130,170) },
      { "July 4th picnic","Speeches, a parade of six people, and fireworks that mostly go up.",LANDGREEN,COLRGB(20,20,60) },
      { "Band concert","The band has three tubas. That's the band.",LANDGREEN,COLRGB(100,80,110) } }
};
/* and what each kind of town does instead, one for every season: fall, winter, spring, summer */
const struct social social_ours[KINDS][4]={
    { { "Harvest home","They carry the last sheaf in on a chair, and the chair gets a drink.",BROWN,COLRGB(60,34,20) }, { "Twelfth Night","There's a bean in the cake. Whoever gets it is king and has to do the dishes.",BROWN,COLRGB(70,30,40) },
      { "Cheese rolling","A cheese goes down the hill and so does everybody. It's done in nine seconds and talked about all year.",LANDGREEN,COLRGB(80,120,170) }, { "Cricket match","It's the third day. Nobody has said what the score is and it would be rude to ask.",LANDGREEN,COLRGB(100,140,180) } },
    { { "Oktoberfest","Long tables, longer sausages, and a tuba at each end so nobody's left out.",BROWN,COLRGB(60,60,100) }, { "Christmas market","Gingerbread, tin stars, and a man dressed as Krampus who's very sorry about last year.",BROWN,COLRGB(30,50,40) },
      { "Maypole raising","Sixty feet of pole and forty opinions about how it goes up.",LANDGREEN,COLRGB(80,120,170) }, { "Shooting club feast","They shoot a wooden eagle off a stick. The one who does is king until next year and buys.",LANDGREEN,COLRGB(60,100,60) } },
    { { "Matchmaking fair","An old man with a big book looks you up and down and writes something.",BROWN,COLRGB(24,60,40) }, { "Saint Stephen's Day","Boys in straw hats go door to door singing about a wren until they're paid to stop.",BROWN,COLRGB(30,50,40) },
      { "Shamrock parade","It goes round the block four times, because it's a small block and a long parade.",LANDGREEN,COLRGB(30,90,50) }, { "Crossroads dance","A fiddle, a door laid flat to dance on, and the preacher behind a hedge, watching.",LANDGREEN,COLRGB(60,70,120) } },
    { { "Grape stomp","Everybody's in the vat. You try not to think about it later, when you're drinking it.",BROWN,COLRGB(60,30,70) }, { "Mardi Gras","Masks, sugar pie and a chicken they've let go on purpose. You have to catch it for the soup.",BROWN,COLRGB(60,30,90) },
      { "Sugaring off","Hot maple syrup poured on the snow, and you eat it with a stick, and then you eat more.",COLRGB(170,200,220),COLRGB(60,80,110) }, { "St. John's bonfire","The biggest fire they can build, and an argument about whether it's bigger than last year's.",BROWN,COLRGB(20,20,50) } },
    { { "Wild rice harvest","Canoes in, rice out, and dancing on it in clean moccasins to get the husks off.",LANDGREEN,COLRGB(120,90,60) }, { "Snow snake","You throw a long stick down a track in the ice. It goes a mile. Yours went into a tree.",COLRGB(170,200,220),COLRGB(60,80,110) },
      { "Maple camp","Everybody's out in the sugar trees with a kettle, telling the stories you only tell in snow.",COLRGB(170,200,220),COLRGB(80,70,60) }, { "Lacrosse game","A hundred on a side and no edges. It went through your corn, and somebody waved.",LANDGREEN,COLRGB(90,130,170) } },
    { { "Camp meeting","Four days of singing in the trees, and the ham's better than the sermon.",LANDGREEN,COLRGB(60,40,70) }, { "Watch night","Everybody stays up together till midnight, and then nobody wants to go home.",BROWN,COLRGB(30,24,60) },
      { "Cakewalk","The best walkers in the county go round in their best clothes. There's a cake. It's about the walk.",BROWN,COLRGB(80,40,70) }, { "Emancipation picnic","Red soda, barbecue, long speeches and a long table, and nobody's late for it.",LANDGREEN,COLRGB(120,40,50) } },
    { { "Butcher's supper","It's all in one pot. Don't ask about the pot.",BROWN,COLRGB(50,34,30) }, { "Saint Lucia","A girl comes in with candles on her head, and everybody's very calm about it.",BROWN,COLRGB(30,40,70) },
      { "Church road skiing","You go when the sexton says. The sexton can't see the bottom from there.",COLRGB(170,200,220),COLRGB(60,90,130) }, { "Midsummer","They dance around a pole like frogs. They know it looks like that.",LANDGREEN,COLRGB(100,150,190) } },
    { { "Harvest crown","A crown made of wheat, taller than whoever has to wear it.",BROWN,COLRGB(80,50,20) }, { "Christmas Eve supper","Twelve dishes, no meat, and one empty chair in case somebody comes.",BROWN,COLRGB(40,40,70) },
      { "Wet Monday","The boys throw a bucket on the girls. The girls have been filling a trough since Friday.",LANDGREEN,COLRGB(90,140,180) }, { "Three-day name day","It's somebody's name day. It's always somebody's name day.",BROWN,COLRGB(80,30,40) } }
};
/* End comma spacing override */

/* they have the same picnic up north, for no reason in particular */
const struct social north_picnic={ "July picnic","Speeches, a parade of six people, and somebody sings for a long time.",LANDGREEN,COLRGB(20,20,60) };
/* they only dance about the harvest when it rained right and nothing of yours burned, blew away or got eaten */
int good_harvest(void) {
    int n;
    for (n=0;n<this_year.harvest_count;n++) { if (this_year.harvest[n].ruined) { return 0; } }
    return this_year.harvest_count>0&&weather.rain[home_area()]>=98&&weather.rain[home_area()]<=FLOODRAIN;
}
const struct social lean_supper={ "Lean year supper","Nobody's dancing about this harvest. Everybody brings what they have, and it's mostly turnips.",BROWN,COLRGB(44,34,34) };
const struct social* social_now(int year) {
    const struct social *s=&social_table[life.season%4][(year*7+life.season*5+year/3)%3];
    if (life.season%4==0&&!good_harvest()) { return year%2?&lean_supper:&social_table[0][1]; }
    if (year<1917&&(year+life.season)%3) { return &social_ours[native_town(year)?KINDNATIVE:town_culture(year)][life.season%4]; }
    return home_foreign()&&same_text(s->name,"July 4th picnic")?&north_picnic:s;
}

const char* social_name(int year) { return social_now(year)->name; }

void social_menu(struct game* g,int* ans) {
    const struct social *s=social_now(g->year);
    int who[LOCALS],count=0,i,x,y,pick,friend_i;
    char t[200];
    if (farmer_age(g->year)<18) { town_result("You had cake. You can meet people here once you're 18.");return; }
    if (g->year>=g->last_year) { town_result("This was the final harvest.");return; }
    if (house.evening) { town_result("You already went out this season. Go to the next season.");return; }
    if (life.social_year==g->year) { town_result("There's only so much going on in one small town. You already went to something this year.");return; }
    house.evening=5;life.social_year=g->year;
    standing_add(2);mind_need(NEEDCOMPANY,25);mind_calm(8);
    friend_i=pick_resident(g->year,0,NOBODY);bond_add(friend_i,1);
    t[0]='\0';text_add(t,s->name);text_add(t,". You ended up talking to ");add_resident(t,friend_i);text_add(t," for an hour. +1 bond.");
    town_result(t);
    for (i=0;i<LOCALS;i++) {
        if ((house.married&&house.partner==i)||life.town[i].support_start||g->year-life.town[i].person.born<18) { continue; }
        who[count++]=i;
    }
    for (;;) {
        gui_basic_utils(g->money,g->year);
        print_text("\n=== ");print_text(s->name);print_text(" ===\n");print_text(s->text);print_text("\n1-Go home\n");
        if (gfx_ready()) {
            ui_screen(s->name,GOLD);town_bunting(g->year);
            gfx_draw_big_string(30,70,s->name,2,GOLD);
            gfx_draw_wrapped(30,94,92,s->text,WHITE);
            gfx_draw_raw(30,121,town_note[0]?town_note:"You're here and not farming, so 4% less grows.",town_note[0]?CYAN:ORANGE);
            gfx_rect_fill(30,136,740,201,s->wall);
            gfx_rect_fill(30,270,740,67,s->floor);
            /* a string of flags */
            for (x=0;x<18;x++) { for (y=0;y<9;y++) { gfx_hline(48+x*40+y/2,62+x*40-y/2,146+y,x%3==0?RED:x%3==1?GOLD:WHITE); } }
            gfx_hline(30,769,145,WHITE);
        }
        for (i=0;i<count;i++) {
            struct contact* c=&life.town[who[i]];
            t[0]='\0';text_add_int(t,i+2);text_add(t,"-Talk to ");text_add(t,local_name(who[i]));text_add(t,"\n");print_text(t);
            if (!gfx_ready()) { continue; }
            x=400+(2*i-count+1)*120;
            portrait_stand(x,287,5,125,&c->person,g->year,c->bond);
            gfx_rect_fill(x-90,287,180,46,NAVY);
            gfx_draw_raw(x-4*(int)my_strlen(local_name(who[i])),291,local_name(who[i]),GOLD);
            for (y=0;y<5;y++) { gfx_rect_fill(x-29+12*y,323,9,7,y<c->bond?GOLD:BLACK); }
            add_hitbox(x-90,150,180,184,i+2);person_strip(x,302,2,176,&c->person,local_traits[who[i]],g->year);
            copy_string(t,"Talk to ");text_add(t,local_name(who[i]));add_button(x-90,352,180,32,t,i+2,0,0);
        }
        if (house.married) { print_int(count+2);print_text("-Dance with your wife\n"); }
        if (gfx_ready()) {
            add_button(30,410,236,32,"Go home",1,0,0);
            if (house.married) { add_button(282,410,236,32,"Dance with your wife",count+2,0,1); }
            ui_hint("You can go out once a season. The town thinks a little better of you for it.");
        }
        pick=wait_for_pick("What do you do? ",count+1+(house.married!=0),ans);
        if (pick==1) { return; }
        if (pick==count+2) {
            house.bond=smaller(5,house.bond+1);life.town[house.partner].bond=house.bond;life.trust=smaller(5,life.trust+1);life.last_supper=g->year;
            town_result("You danced until your shoes gave up. +1 bond and +1 trust at home.");return;
        }
        meet_woman(g,who[pick-2],s->name,ans);
        if (*ans) { return; }
    }
}

#endif
