#ifndef DIVORCE
#define DIVORCE

/*
When it's really over with your wife. It depends on your church: Lutherans, Reformed and Baptists can go see the judge.
Catholics and Anglicans can't, so they get a wall down the middle of the bedroom, a letter to Rome, or a new church.
*/

/* she lives on, somewhere else, and she's still the kids' mother */
void marriage_ends(struct game* g) {
    int i=house.partner,book=life.town[i].book;
    kin.who[kin.self].spouse=0;
    if (book) { kin.who[book].spouse=0;kin.who[book].live=LIVEFAR;kin.who[book].bond=1;kin_log(g->year,ORANGE,"@ and # got divorced.",kin.self,book,0); }
    life.widowed=0;life.trust=0;house.married=house.bond=0;labor.more_kids=0;
    life.self.mood=bigger(life.self.mood-15,0);mind_calm(-15);
    new_contact(i,g->year,(life.town[i].name+3)%12);
}
int divorce_talk(struct game* g,int asked,int* ans) {
    struct event_info e;
    int creed=your_creed(),pick,fee=bigger(3,town_dollars(9)),half,letter=bigger(4,town_dollars(14)),allowed=creed_table[creed].divorce;
    const char* yes[3]={ "","Sleep in the barn until spring","Fix the porch and say sorry" };
    const char* no[4]={ "","Leave the church over it","Put a wall down the middle of the bedroom","Fix the porch and say sorry" };
    char text[420],money[60],line[200];
    const char *name=local_name(house.partner);
    if (labor.baby_due) { remember_home("There's a baby coming. Nobody's going anywhere until it's here.",GRAY);return 1; }
    text[0]='\0';text_add(text,name);
    text_add(text,asked?" put her hat on the table and said it out loud. She wants to go. ":" was already awake when you said it. She said it too, at the same time. ");
    if (allowed) {
        half=g->money/4;text_add(text,"The judge does it for a fee, and she gets a quarter of what's in the box. The kids stay on the farm and see her on Sundays.");
        copy_string(money,"See the judge $");text_add_int(money,fee+half);yes[0]=money;
        town_event(&e,"It's over",ORANGE);scene_now="Walking Off";
        pick=show_event(&e,text,yes,3,ans);scene_now=NULL;
        if (pick==1&&cant_pay(g,fee+half)) { return 1; }
        if (pick==1) {
            pay_town(g,fee+half,"The divorce");standing_add(-4);
            text[0]='\0';text_add(text,name);text_add(text," took the good chair, the clock and the quiet. The judge shook everybody's hand twice. You can meet somebody again.");
            marriage_ends(g);deed_add(DEEDLEFTYOU,RECYOU,0,-1);remember_home(text,ORANGE);return 1;
        }
    } else {
        text_add(text,"Then you both went to see ");text_add(text,creed_table[creed].preacher);text_add(text,world.your_sect?" ":" somebody at your family's church");if (world.your_sect) { add_record(text,world.sect[world.your_sect-1].preacher); }
        text_add(text,creed==CREEDCATHOLIC?". He says there's no such thing. He can write to Rome, but Rome is slow, and it has a price.":". He says the King had to start a whole church to get one, and you're not the King. He can write to the bishop.");
        copy_string(money,"Have him write the letter $");text_add_int(money,letter);no[0]=money;
        town_event(&e,"It's over",ORANGE);scene_now="Walking Off";
        pick=show_event(&e,text,no,4,ans);scene_now=NULL;
        if (pick==1&&cant_pay(g,letter)) { return 1; }
        if (pick==1) {
            pay_town(g,letter,"A letter about your marriage");
            if (rand_range(1,100)<=30) {
                text[0]='\0';text_add(text,"It came back with a ribbon on it. You were never married. ");text_add(text,name);text_add(text," read it twice, laughed for the first time in years, and moved to her sister's.");
                marriage_ends(g);deed_add(DEEDLEFTYOU,RECYOU,0,-1);remember_home(text,ORANGE);
            } else { life.trust=smaller(life.trust+1,5);remember_home("The letter came back in Latin. It says no. You read it to each other in funny voices.",GRAY); }
            return 1;
        }
        if (pick==2) {
            line[0]='\0';
            for (creed=0;creed<TOWNSPOTS;creed++) { if (world.your_sect&&town.who[creed].used&&world.soul[creed].faith==world.your_sect) { bond_add(creed,-1); } }
            world.your_sect=0;world.left_church=1;standing_add(-8);
            text_add(line,"You walked out in the middle of the sermon. The judge doesn't care what Rome says. You can ask for a divorce now, and half the town crosses the street.");remember_home(line,ORANGE);return 1;
        }
        if (pick==3) { life.trust=smaller(life.trust+1,5);house.bond=1;life.town[house.partner].bond=1;life.self.mood=bigger(life.self.mood-6,0);remember_home("It's a good wall. You talk through it now, more than you used to.",GRAY);return 1; }
        pick=3;
    }
    if (pick==2) { life.self.mood=bigger(life.self.mood-4,0);mind_need(NEEDQUIET,30);remember_home("The cows are good listeners. In spring the door was open, a little.",GRAY);if (rand_range(0,1)) { life.trust=smaller(life.trust+1,5); } return 1; }
    labor.bonus-=1;life.trust=smaller(life.trust+2,5);remember_home("It was never about the porch. But it was a little about the porch. -1% harvest.",GREEN);
    return 1;
}
/* a marriage nobody works on wears down */
void marriage_year(struct game* g) {
    int gap=g->year-life.last_supper,chance=gap<=2?0:gap<=5?12:25;
    if (!house.married) { return; }
    /* nobody leaves because of one night at the tavern. It's the year she ate alone */
    if (gap>1&&g->year-life.last_outing<=1) { chance+=15; }
    if (rand_range(1,100)>chance) { return; }
    if (house.bond>2&&rand_range(0,2)==0) { house.bond--;life.town[house.partner].bond=house.bond; }
    if (life.trust>0) { life.trust--;if (life.trust==1) { history_add(ORANGE,"She's stopped asking where you've been. Have supper together sometime."); } }
}

#endif
