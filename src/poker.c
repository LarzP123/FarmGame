#ifndef POKER
#define POKER

/*
Five card draw with the men at the Copper Hen. Everybody puts a dollar in, you swap the cards you don't want, and then
you bet, call or fold. How they play goes by who they are: gamblers bluff, preachers don't, and bold men raise.
*/

#define HANDSIZE 5
#define SEATS 4          /* you and three men */
#define DECK 52
#define POKERROUNDS 4

const char* hand_ranks[9]={ "nothing","a pair","two pairs","three of a kind","a straight","a flush","a full house","four of a kind","a straight flush" };
const char* card_names[13]={ "2","3","4","5","6","7","8","9","10","J","Q","K","A" };

/* suits as 7 by 7 dots: spade, heart, club, diamond */
/* Begin comma spacing override so lots of rows fit on a line */
const unsigned char suit_dots[4][7]={
    { 8,28,62,127,127,8,28 }, { 54,127,127,127,62,28,8 }, { 28,28,107,127,107,8,28 }, { 8,28,62,127,62,28,8 }
};
/* End comma spacing override */

struct poker {
    int deck[DECK],at;
    int cards[SEATS][HANDSIZE];
    int who[SEATS];      /* the first seat is you */
    int in[SEATS];
    int pot,ante;
};

int card_rank(int card) { return card%13; }

/* for two hands of the same kind: the cards there are most of count first, then the high ones */
int hand_score(const int* cards) {
    int count[13],n,m,score=0,size;
    mem_set(count,0,sizeof(count));
    for (n=0;n<HANDSIZE;n++) { count[card_rank(cards[n])]++; }
    /* an ace can go under a 2, and then it's the lowest straight there is */
    if (count[12]==1&&count[0]==1&&count[1]==1&&count[2]==1&&count[3]==1) { return 3; }
    for (size=4;size>0;size--) { for (n=12;n>=0;n--) { if (count[n]==size) { score=score*13+n; } } }
    for (n=0,m=0;n<13;n++) { m+=count[n]>0; }
    for (;m<HANDSIZE;m++) { score*=13; }
    return score;
}
/* a spot in hand_ranks */
int hand_kind(const int* cards) {
    int count[13],n,m,best=0,pairs=0,threes=0,flush=1,straight=0;
    mem_set(count,0,sizeof(count));
    for (n=0;n<HANDSIZE;n++) { count[card_rank(cards[n])]++;if (cards[n]/13!=cards[0]/13) { flush=0; } }
    for (n=0;n<13;n++) { best=bigger(best,count[n]);threes+=count[n]==3;pairs+=count[n]==2; }
    for (n=0;n+4<13;n++) { for (m=0;m<5&&count[n+m]==1;m++) { } straight|=m==5; }
    straight|=count[12]==1&&count[0]==1&&count[1]==1&&count[2]==1&&count[3]==1;
    return straight&&flush?8:best==4?7:threes&&pairs?6:flush?5:straight?4:threes?3:pairs;
}
int beats(const int* a,const int* b) {
    int x=hand_kind(a),y=hand_kind(b);
    return x!=y?x>y:hand_score(a)>hand_score(b);
}

void draw_card(int x,int y,int card,int hidden,int swapped) {
    int i,j;
    unsigned int color=(card/13)%2?RED:BLACK;
    gfx_rect_fill(x,y,58,82,hidden?BROWN:swapped?GRAY:WHITE);gfx_rect(x,y,58,82,swapped?YELLOW:GRAY);
    if (hidden) { gfx_rect_hatch(x+5,y+5,48,72,ORANGE,4);return; }
    gfx_draw_big_string(x+6,y+7,card_names[card_rank(card)],2,color);
    for (i=0;i<7;i++) { for (j=0;j<7;j++) { if (suit_dots[card/13][i]&(64>>j)) { gfx_rect_fill(x+15+j*4,y+38+i*4,4,4,color); } } }
}

void poker_table(struct game* g,struct poker* p,const int* swap,int shown,const char* line) {
    int n,x,i;
    char t[60];
    ui_screen("Poker club",GOLD);
    gfx_draw_big_string(UILEFT,UITOP-4,"The back table",2,GOLD);
    t[0]='\0';text_add(t,"Pot $");text_add_int(t,p->pot);gfx_draw_big_string(560,UITOP-4,t,2,GREEN);
    gfx_rect_fill(UILEFT,UITOP+20,740,362,COLRGB(18,60,34));gfx_rect(UILEFT,UITOP+20,740,362,BROWN);
    for (n=1;n<SEATS;n++) {
        x=UILEFT+18+(n-1)*240;
        portrait(x,UITOP+28,3,&town.who[p->who[n]].person,g->year,town.who[p->who[n]].bond);
        t[0]='\0';add_resident(t,p->who[n]);if (my_strlen(t)>21) { t[21]='\0'; }
        gfx_draw_raw(x+58,UITOP+36,t,p->in[n]?WHITE:GRAY);
        gfx_draw_raw(x+58,UITOP+52,p->in[n]?resident_work(p->who[n]):"Folded",p->in[n]?GOLD:GRAY);
        person_row(x+58,UITOP+80,1,160,&town.who[p->who[n]].person,"",g->year);
        if (shown&&p->in[n]) { gfx_draw_raw(x+58,UITOP+68,hand_ranks[hand_kind(p->cards[n])],CYAN); }
        for (i=0;i<HANDSIZE;i++) { draw_card(x+i*40,UITOP+94,p->cards[n][i],!shown||!p->in[n],0); }
    }
    gfx_draw_raw(UILEFT+18,UITOP+196,line,WHITE);
    for (i=0;i<HANDSIZE;i++) {
        draw_card(UILEFT+150+i*80,UITOP+228,p->cards[0][i],0,swap!=NULL&&swap[i]);
        if (swap!=NULL) { add_hitbox(UILEFT+150+i*80,UITOP+228,58,82,i+3);gfx_draw_raw(UILEFT+175+i*80,UITOP+316,swap[i]?"X":"-",swap[i]?YELLOW:GRAY); }
    }
    t[0]='\0';text_add(t,"You have ");text_add(t,hand_ranks[hand_kind(p->cards[0])]);text_add(t,".");
    gfx_draw_raw(UILEFT+150,UITOP+340,t,GOLD);
}

void print_hand(const int* cards) {
    const char* suits[4]={ " of spades"," of hearts"," of clubs"," of diamonds" };
    int i;
    for (i=0;i<HANDSIZE;i++) { print_int(i+3);print_text(": ");print_text(card_names[card_rank(cards[i])]);print_text(suits[cards[i]/13]);print_text("  "); }
    print_text("\n");
}

/* what a man keeps: anything he has two of, or his best card */
void man_draws(struct poker* p,int seat) {
    int count[13],i,best=0;
    if (hand_kind(p->cards[seat])>=4) { return; }
    mem_set(count,0,sizeof(count));
    for (i=0;i<HANDSIZE;i++) { count[card_rank(p->cards[seat][i])]++;best=bigger(best,card_rank(p->cards[seat][i])); }
    for (i=0;i<HANDSIZE;i++) {
        int rank=card_rank(p->cards[seat][i]);
        if (count[rank]>=2||(rank==best&&hand_kind(p->cards[seat])==0)) { continue; }
        p->cards[seat][i]=p->deck[p->at++];
    }
}

/* how good a man acts like his hand is, 0 to 100 */
int man_nerve(struct poker* p,int seat) {
    const struct resident *r=&town.who[p->who[seat]];
    int kind=hand_kind(p->cards[seat]),sure=kind==0?12:kind==1?46:kind==2?70:90;
    if (r->job==WORKGAMBLER&&rand_range(1,100)<=30) { sure=88; }
    if (r->job==WORKPREACHER) { sure-=8; }
    return keep_between(sure+rand_range(-16,16)+(r->person.style%3==1?8:0),0,100);
}

/* one hand. Returns 0 when you've had enough */
int poker_hand(struct game* g,struct poker* p,int round,int* ans) {
    int n,i,j,swap[HANDSIZE]={ 0,0,0,0,0 },pick,win,raise=0,bet=p->ante*2,paid=0;
    char line[300],label[4][40];
    for (n=0;n<DECK;n++) { p->deck[n]=n; }
    for (n=DECK-1;n>0;n--) { i=rand_range(0,n);j=p->deck[n];p->deck[n]=p->deck[i];p->deck[i]=j; }
    p->at=0;p->pot=0;
    for (n=0;n<SEATS;n++) { p->in[n]=1;p->pot+=p->ante;for (i=0;i<HANDSIZE;i++) { p->cards[n][i]=p->deck[p->at++]; } }
    g->money-=p->ante;paid=p->ante;
    for (;;) {
        gui_basic_utils(g->money,g->year);
        print_text("\nYour cards. X means you're swapping it.\n");print_hand(p->cards[0]);
        for (i=0;i<HANDSIZE;i++) { if (swap[i]) { print_text("X on ");print_int(i+3);print_text(" "); } }
        if (gfx_ready()) {
            poker_table(g,p,swap,0,"Click the cards you don't want, then swap them.");
            add_button(UILEFT,UITOP+396,220,32,"Swap the X cards",1,0,1);
            add_button(UILEFT+234,UITOP+396,220,32,"Fold",2,0,0);
        }
        pick=wait_for_pick("1-Swap the X cards, 2-Fold, 3 to 7 marks a card: ",7,ans);*ans=0;
        if (pick>2) { swap[pick-3]=!swap[pick-3];continue; }
        break;
    }
    if (pick==2) { p->in[0]=0; }
    else { for (i=0;i<HANDSIZE;i++) { if (swap[i]) { p->cards[0][i]=p->deck[p->at++]; } } }
    for (n=1;n<SEATS;n++) { man_draws(p,n); }
    if (p->in[0]) {
        copy_string(label[0],"Bet $");text_add_int(label[0],bet);
        gui_basic_utils(g->money,g->year);
        print_hand(p->cards[0]);print_text(hand_ranks[hand_kind(p->cards[0])]);print_text("\n");
        if (gfx_ready()) {
            poker_table(g,p,NULL,0,"Everybody looks at you.");
            add_button(UILEFT,UITOP+396,220,32,"Wait and see",1,0,0);
            add_button(UILEFT+234,UITOP+396,220,32,label[0],2,0,0);
            add_button(UILEFT+468,UITOP+396,220,32,"Fold",3,0,0);
        }
        pick=wait_for_pick("1-Wait and see, 2-Bet, 3-Fold: ",3,ans);*ans=0;
        if (pick==2&&g->money>=bet) { raise=1;g->money-=bet;p->pot+=bet;paid+=bet; }
        if (pick==3) { p->in[0]=0; }
    }
    /* the men call, fold, or bet if nobody has */
    line[0]='\0';
    for (n=1;n<SEATS;n++) {
        i=man_nerve(p,n);
        if (raise) {
            if (i<44) { p->in[n]=0; } else { p->pot+=bet; }
        } else if (i>=76) {
            raise=2;p->pot+=bet;
            text_add(line,first_name(p->who[n]));text_add(line," bets $");text_add_int(line,bet);text_add(line,". ");
            for (j=1;j<n;j++) { if (p->in[j]&&man_nerve(p,j)<48) { p->in[j]=0; } else if (p->in[j]) { p->pot+=bet; } }
        }
    }
    if (raise==2&&p->in[0]) {
        text_add(line,"Are you in?");
        copy_string(label[1],"Call $");text_add_int(label[1],bet);
        gui_basic_utils(g->money,g->year);
        print_text(line);print_text("\n");
        if (gfx_ready()) {
            poker_table(g,p,NULL,0,line);
            add_button(UILEFT,UITOP+396,220,32,label[1],1,0,0);
            add_button(UILEFT+234,UITOP+396,220,32,"Fold",2,0,0);
        }
        pick=wait_for_pick("1-Call, 2-Fold: ",2,ans);*ans=0;
        if (pick==1&&g->money>=bet) { g->money-=bet;p->pot+=bet;paid+=bet; } else { p->in[0]=0; }
    }
    win=-1;
    for (n=0;n<SEATS;n++) { if (p->in[n]&&(win<0||beats(p->cards[n],p->cards[win]))) { win=n; } }
    if (win<0) { win=rand_range(1,SEATS-1);p->in[win]=1; }
    line[0]='\0';
    if (win==0) {
        g->money+=p->pot;town_pay(JOBDRIFTERS,paid-p->pot);book_add("Poker",p->pot-paid);
        text_add(line,"You win $");text_add_int(line,p->pot);text_add(line," with ");text_add(line,hand_ranks[hand_kind(p->cards[0])]);text_add(line,"!");
    } else {
        town_pay(JOBDRIFTERS,paid);book_add("Poker",-paid);
        add_resident(line,p->who[win]);text_add(line," wins with ");text_add(line,hand_ranks[hand_kind(p->cards[win])]);text_add(line,".");
        town.who[p->who[win]].money+=2;
    }
    history_add(win==0?GREEN:ORANGE,line);
    gui_basic_utils(g->money,g->year);
    print_text(line);print_text("\n");
    if (gfx_ready()) {
        poker_table(g,p,NULL,1,line);
        add_button(UILEFT,UITOP+396,220,32,round<POKERROUNDS?"Another hand":"Go home",1,0,1);
        if (round<POKERROUNDS) { add_button(UILEFT+234,UITOP+396,220,32,"That's enough",2,0,0); }
    }
    pick=wait_for_pick(round<POKERROUNDS?"1-Another hand, 2-That's enough: ":"1-Go home: ",round<POKERROUNDS?2:1,ans);*ans=0;
    return pick==1;
}

void poker_club(struct game* g,const int* men,int count,int* ans) {
    struct poker p;
    int n,round,before=g->money;
    char t[160];
    p.ante=bigger(1,town_dollars(1));
    if (count<SEATS-1) { town_result("Not enough men for a game tonight.");return; }
    for (n=1;n<SEATS;n++) { p.who[n]=men[n-1]; }
    p.who[0]=TOWNYOU;
    for (round=1;round<=POKERROUNDS;round++) {
        if (g->money<p.ante*3) { town_result("They don't deal to people who can't pay.");break; }
        if (!poker_hand(g,&p,round,ans)) { break; }
    }
    for (n=1;n<SEATS;n++) { if (rand_range(0,1)) { bond_add(p.who[n],1); } }
    t[0]='\0';text_add(t,g->money>=before?"Up $":"Down $");text_add_int(t,abs_val(g->money-before));text_add(t," at the poker table. They'll save you a chair.");
    town_result(t);
}

#endif
