#ifndef TOWNHALL
#define TOWNHALL

/* The Town button at the farmhouse: what's on this season, who lives here, the town's book and the politics */

#define PEOPLECOLS 9
#define BOOKLINES 15

void town_faces(int x,int y,int who,int year) {
    if (who==TOWNYOU) { portrait(x,y,3,&life.self,year,3); }
    else if (who>=0) { portrait(x,y,3,&town.who[who].person,year,town.who[who].bond); }
}

const char* standing_word() {
    return town.standing>=80?"The town loves you":town.standing>=60?"People like you":town.standing>=40?"People know you":town.standing>=20?"Some people wave":"People cross the street";
}

/* the families of the people you hear about, their feuds and their genes */
void resident_page(struct game* g,int i,int* ans) {
    const char *choices[5]={ "Back" },*notes[5]={ "Back to everybody." };
    struct resident *r=&town.who[i];
    int n=1,k,pick,visit=0,gift=0,mind,peace=0,cost=bigger(1,town_dollars(3)),kids=0,age=resident_age(i,g->year);
    char t[600],name[50],role[70],money[30];
    name[0]='\0';add_resident(name,i);
    copy_string(role,age<18?"Child":resident_work(i));
    if (age>=18) { text_add(role,", ");text_add(role,party_names[r->party]); }
    if (town.mayor==i) { text_add(role,", mayor"); }
    t[0]='\0';
    if (age>=6) { text_add(t,"\"");text_add(t,family_hello[r->person.origin]);text_add(t,"\" "); }
    text_add(t,family_words[r->person.origin]);text_add(t," family. ");
    if (r->spouse!=NOBODY) { town_story(t,"Married to #. ",i,r->spouse); }
    if (r->father!=NOBODY||r->mother!=NOBODY) { town_story(t,"Child of @ and #. ",r->father,r->mother); }
    for (k=0;k<TOWNSPOTS;k++) {
        if (!town.who[k].used||(town.who[k].father!=i&&town.who[k].mother!=i)) { continue; }
        text_add(t,kids?", ":"Kids: ");text_add(t,first_name(k));kids++;
        if (kids==9) { break; }
    }
    if (kids) { text_add(t,". "); }
    if (r->foe!=NOBODY) { town_story(t,"\nFeuding with #. ",i,r->foe); }
    if (r->pal!=NOBODY) { town_story(t,"\nGood friends with #. ",i,r->pal); }
    if (age>=18) { text_add(t,r->money>=80?"\nRich, for around here.":r->money>=25?"\nDoing all right.":"\nCounts every penny."); }
    if (r->owes) { text_add(t," Owes you $");text_add_int(t,r->owes*6/5+1);text_add(t," in ");text_add_int(t,r->due);text_add(t,"."); }
    if (age>=18&&r->bond>=4&&r->job==WORKFARMER) { text_add(t,"\nHelps at your harvest. +1%, for up to 3 friends."); }
    if (age>=18&&!house.evening&&g->year<g->last_year&&farmer_age(g->year)>=18) {
        visit=n+1;choices[n]="Spend the day with them";notes[n++]="+2 bond. -4% next harvest.";
        if (r->foe!=NOBODY) { peace=n+1;choices[n]="Try to end the feud";notes[n++]="Takes the day. Works better when they like you."; }
    }
    if (age>=18) { copy_string(money,"Bring a gift $");text_add_int(money,cost);gift=n+1;choices[n]=money;notes[n++]="+1 bond, once in a while."; }
    mind=n+1;choices[n]="What goes on in there";notes[n++]="What they're like, what they want and who they can't stand.";
    pick=person_menu(g,&r->person,name,role,"",r->bond,t,choices,notes,n,ans);
    if (pick==1) { return; }
    if (pick==mind) { soul_page(g,i,ans);return; }
    t[0]='\0';
    if (pick==visit) {
        house.evening=4;bond_add(i,2);soul_memory(i,MEMGIFT,RECYOU,30);
        text_add(t,"A day with ");text_add(t,name);text_add(t,". You fixed a gate and ate a pie. +2 bond.");
    } else if (pick==gift) {
        if (!town_spend(g,cost,JOBSHOPKEEPERS)) { return; }
        book_add("Gifts",-cost);
        if (r->bond<4) { bond_add(i,1);text_add(t,name);text_add(t," liked the jam. +1 bond."); }
        else { text_add(t,name);text_add(t," has a whole shelf of your jam now."); }
    } else if (pick==peace) {
        house.evening=4;k=r->foe;
        if (rand_range(1,100)<=25+r->bond*9+town.who[k].bond*6+town.standing/5) {
            r->foe=NOBODY;town.who[k].foe=NOBODY;standing_add(7);bond_add(i,1);bond_add(k,1);
            town_story(t,"@ and # shook hands.",i,k);town_log(g->year,GREEN,t);
        } else { bond_add(i,-1);text_add(t,"You talked all day. ");text_add(t,name);text_add(t," is madder than before."); }
    }
    town_result(t);
}

void people_screen(struct game* g,int* ans) {
    int n,x,y,pick,at,list[TOWNSPOTS];
    char t[120];
    for (;;) {
        gui_basic_utils(g->money,g->year);
        print_text("\n=== People in town ===\n1-Back\n");
        if (gfx_present()) { ui_screen("People in town",GOLD); }
        for (n=0,at=0;n<TOWNSPOTS;n++) {
            struct resident *r=&town.who[n];
            if (!r->used) { continue; }
            list[at]=n;x=UILEFT+(at%PEOPLECOLS)*83;y=60+(at/PEOPLECOLS)*89;at++;
            t[0]='\0';text_add_int(t,at+1);text_add(t,"-");add_resident(t,n);text_add(t,", ");text_add_int(t,resident_age(n,g->year));
            text_add(t,resident_age(n,g->year)<18?"":", ");text_add(t,resident_age(n,g->year)<18?"":resident_work(n));text_add(t,"\n");print_text(t);
            if (!gfx_present()) { continue; }
            gfx_rect_fill(x,y,80,86,NAVY);gfx_rect(x,y,80,86,r->foe!=NOBODY?RED:r->bond>=4?GREEN:COLRGB(60,60,110));
            portrait(x+23,y+3,2,&r->person,g->year,r->bond);
            copy_string(t,first_name(n));gfx_draw_raw(x+40-4*(int)my_strlen(t),y+44,t,WHITE);
            copy_string(t,surnames[r->family]);if (my_strlen(t)>9) { t[9]='\0'; }
            gfx_draw_raw(x+40-4*(int)my_strlen(t),y+55,t,WHITE);
            copy_string(t,resident_age(n,g->year)<18?"Age ":resident_work(n));
            if (resident_age(n,g->year)<18) { text_add_int(t,resident_age(n,g->year)); }
            if (my_strlen(t)>9) { t[9]='\0'; }
            gfx_draw_raw(x+40-4*(int)my_strlen(t),y+67,t,GRAY);
            for (pick=0;pick<r->bond;pick++) { gfx_rect_fill(x+16+pick*10,y+79,8,4,GOLD); }
            add_hitbox(x,y,80,86,at+1);
        }
        if (gfx_present()) {
            add_button(UILEFT,518,140,32,"Back",1,0,0);
            gfx_draw_raw(190,522,"Red frame: feuding. Green: good friend. Gold marks: they like you.",GRAY);
            gfx_draw_raw(190,538,town_note[0]?town_note:"Click somebody to see their family.",town_note[0]?CYAN:GRAY);
        }
        town_note[0]='\0';
        pick=wait_for_pick("Who? ",at+1,ans);
        if (pick==1) { return; }
        resident_page(g,list[pick-2],ans);
    }
}

void town_book(struct game* g,int* ans) {
    int back=0,n,y,at,pick;
    char t[TOWNLOGLEN+10];
    for (;;) {
        gui_basic_utils(g->money,g->year);
        print_text("\n=== The town's book ===\n");
        if (gfx_present()) { ui_screen("The town's book",GOLD); }
        y=UITOP;
        for (n=0;n<BOOKLINES;n++) {
            at=town.log_count-1-back-n;
            if (at<0) { break; }
            t[0]='\0';text_add_int(t,town_line_at(at)->year);
            print_text(t);print_text(" ");print_text(town_line_at(at)->text);print_text("\n");
            if (gfx_present()) { gfx_draw_raw(UILEFT,y,t,GOLD);y=gfx_draw_wrapped(UILEFT+48,y,86,town_line_at(at)->text,town_line_at(at)->color)+6; }
        }
        if (gfx_present()) {
            add_button(UILEFT,518,160,32,"Back",1,0,0);
            add_button(UILEFT+176,518,160,32,"Older",2,0,0);
            add_button(UILEFT+352,518,160,32,"Newer",3,0,0);
        }
        pick=wait_for_pick("1-Back, 2-Older, 3-Newer: ",3,ans);
        if (pick==1) { return; }
        back=keep_between(back+(pick==2?BOOKLINES:-BOOKLINES),0,bigger(town.log_count-BOOKLINES,0));
    }
}

/* who lives here, every year since 1750, stacked up to the whole town */
void gui_peoples(int left,int top,int wide,int high,int year) {
    int count=keep_between(year-PEOPLESTART+1,2,PEOPLEYEARS),x,n,index,from,to,sum,step=count>120?25:10;
    char t[20];
    for (x=0;x<wide;x++) {
        index=x*(count-1)/(wide-1);sum=0;
        for (n=0;n<KINDS;n++) {
            from=sum;sum+=peoples.past[n][index];to=sum;
            if (to>from) { gfx_vline(left+x,top+high-to*high/1000,top+high-1-from*high/1000,kind_colors[n]); }
        }
    }
    for (n=0;n<count;n++) {
        if ((PEOPLESTART+n)%step) { continue; }
        x=left+n*(wide-1)/(count-1);
        for (sum=top;sum<top+high;sum+=4) { gfx_put_pixel(x,sum,BLACK); }
        int_to_str(PEOPLESTART+n,t);if (x<left+wide-30) { gfx_draw_raw(x,top+high+6,t,WHITE); }
    }
    for (n=0;n<=4;n++) {
        t[0]='\0';text_add_int(t,n*25);text_add(t,"%");
        gfx_draw_raw(left-8-8*(int)my_strlen(t),top+high-n*high/4-4,t,WHITE);
    }
    gfx_rect(left,top,wide,high,WHITE);
}

void peoples_screen(struct game* g,int* ans) {
    int n,m,y,top[KINDS],k,was,index=keep_between(g->year-PEOPLESTART-20,0,PEOPLEYEARS-1);
    char t[120];
    for (n=0;n<KINDS;n++) { top[n]=n; }
    for (n=0;n<KINDS;n++) { for (m=n+1;m<KINDS;m++) { if (peoples.share[top[m]]>peoples.share[top[n]]) { k=top[n];top[n]=top[m];top[m]=k; } } }
    gui_basic_utils(g->money,g->year);
    print_text("\n=== Who lives here ===\n");
    if (gfx_present()) {
        ui_screen("Who lives here",GOLD);
        gfx_draw_raw(UILEFT+44,UITOP,"Whose families live in town, out of everybody",WHITE);
        gui_peoples(UILEFT+44,UITOP+16,480,330,g->year);
    }
    for (n=0;n<KINDS;n++) {
        k=top[n];y=UITOP+20+n*38;was=peoples.past[k][index];
        t[0]='\0';text_add(t,kind_names[k]);print_text(t);
        if (gfx_present()) { gfx_rect_fill(572,y,12,12,kind_colors[k]);gfx_draw_raw(590,y+2,t,WHITE); }
        t[0]='\0';text_add_tenths(t,peoples.share[k]);text_add(t,"%");
        if (peoples.share[k]>was+5) { text_add(t,"   up from ");text_add_tenths(t,was); }
        if (peoples.share[k]<was-5) { text_add(t,"   down from ");text_add_tenths(t,was); }
        print_text(" ");print_text(t);print_text("\n");
        if (gfx_present()) { gfx_draw_raw(590,y+16,t,peoples.share[k]>was+5?GREEN:peoples.share[k]<was-5?ORANGE:GRAY); }
    }
    if (gfx_present()) {
        copy_string(t,"Most of the town talks ");text_add(t,kind_talk[top[0]]);
        gfx_draw_wrapped(UILEFT,UITOP+380,90,t,GOLD);
        gfx_draw_raw(UILEFT,UITOP+400,"Up and down are against 20 years ago. Every game's newcomers are different.",GRAY);
        add_button(UILEFT,518,160,32,"Back",1,0,0);
    }
    wait_for_pick("1-Back: ",1,ans);
}

/* running for mayor, and what's the law */
void hall_screen(struct game* g,int* ans) {
    int n,y,pick,count,next,fee,cost,on,codes[8],voters[PARTIES];
    char t[400],money[40],money_2[40];
    const char* labels[8];
    town_note[0]='\0';
    for (;;) {
        fee=bigger(2,town_dollars(5));cost=bigger(2,town_dollars(6));
        for (next=g->year+1;!election_year(next);next++) { }
        count=0;
        labels[count]="Back";codes[count++]=1;
        if (farmer_age(g->year)>=21&&next<=g->last_year) {
            if (!town.running) {
                copy_string(money,"Run for mayor $");text_add_int(money,fee);
                labels[count]=money;codes[count++]=2;
            } else {
                labels[count]="Change party";codes[count++]=3;
                if (!house.evening) { labels[count]="Give a speech";codes[count++]=4; }
                copy_string(money_2,"Pie for everybody $");text_add_int(money_2,cost);
                labels[count]=money_2;codes[count++]=5;
                labels[count]="Spread a story about them";codes[count++]=6;
            }
        }
        gui_basic_utils(g->money,g->year);
        print_text("\n=== Town hall ===\nMayor: ");t[0]='\0';add_resident(t,town.mayor);print_text(t);print_text("\n");
        if (gfx_present()) {
            ui_screen("Town hall",GOLD);town_bunting(g->year);
            town_faces(UILEFT,UITOP,town.mayor,g->year);
            gfx_draw_raw(UILEFT+62,UITOP+4,town_word(SAYMAYOR,g->year),GRAY);gfx_draw_raw(UILEFT+62,UITOP+20,t,WHITE);
            if (town.mayor!=NOBODY) { n=race_party(town.mayor);gfx_draw_raw(UILEFT+62,UITOP+36,party_names[n],party_colors[n]); }
            t[0]='\0';text_add(t,"Next election ");text_add_int(t,next);gfx_draw_raw(UILEFT,UITOP+66,t,GOLD);
            t[0]='\0';text_add(t,standing_word());text_add(t,", ");text_add_int(t,town.standing);text_add(t,"/100");
            gfx_draw_raw(UILEFT,UITOP+84,t,WHITE);
            gfx_rect_fill(UILEFT,UITOP+98,250,10,NAVY);gfx_rect_fill(UILEFT,UITOP+98,250*town.standing/100,10,GOLD);
            for (n=0;n<count;n++) { add_button(UILEFT,UITOP+124+n*40,270,32,(char*)labels[n],n+1,0,n==1&&!town.running); }
            if (town.running) {
                t[0]='\0';text_add(t,"You're running for the ");text_add(t,party_names[town.party]);text_add(t,".");
                gfx_draw_wrapped(UILEFT,UITOP+130+count*40,34,t,party_colors[town.party]);
            }
            y=UITOP;
            gfx_draw_string(330,y,"The town's laws",GOLD);y+=18;
        }
        if (world.decree.used) { print_text("There's a sign up: ");print_text(order_table[world.decree.used-1].what);print_text("\n"); }
        print_text("Laws:\n");
        for (on=0,n=0;n<LAWCOUNT;n++) {
            if (!law_on(n)) { continue; }
            on++;t[0]='\0';text_add(t,law_table[n].name);text_add(t,", since ");text_add_int(t,town.laws[n]);
            print_text(t);
            if (gfx_present()) { gfx_draw_raw(330,y,t,WHITE); }
            t[0]='\0';law_effects(t,n);print_text(t);print_text("\n");
            if (gfx_present()) { gfx_draw_raw(322,y+12,t[0]?t:" No effect on the farm.",GRAY);y+=28; }
        }
        if (gfx_present()) {
            if (!on) { gfx_draw_raw(330,y,"None yet. Do what you like.",GRAY);y+=20; }
            t[0]='\0';text_add(t,"Your town taxes: $");text_add_int(t,town_tax(count_farms(g->farms)));text_add(t," a year");
            gfx_draw_raw(330,y+4,t,GOLD);
            if (world.decree.used) { t[0]='\0';text_add(t,"There's a sign up: ");add_order(t,world.decree.used-1);text_add(t,". ");text_add_int(t,world.decree.broke);text_add(t," fined so far.");gfx_draw_wrapped(330,y+22,54,t,CYAN); }
            /* the council's faces, and how many voters every party has */
            gfx_draw_raw(UILEFT,444,"The council",GOLD);
            for (n=0;n<COUNCIL;n++) {
                if (town.council[n]<0) { gfx_draw_raw(UILEFT+8+n*56,474,"Empty",GRAY);continue; }
                portrait(UILEFT+n*56,456,3,&town.who[town.council[n]].person,g->year,town.who[town.council[n]].bond);
                gfx_rect_fill(UILEFT+n*56,514,51,4,party_colors[town.who[town.council[n]].party]);
                t[0]='\0';add_resident(t,town.council[n]);
                add_tip(UILEFT+n*56,456,51,62,t,party_names[town.who[town.council[n]].party]);
            }
            for (n=0;n<PARTIES;n++) { voters[n]=0; }
            for (n=0;n<TOWNSPOTS;n++) { if (can_vote(n,g->year)) { voters[town.who[n].party]+=VOTESEACH; } }
            for (n=0;n<PARTIES;n++) {
                gfx_draw_raw(330,444+n*30,party_names[n],party_colors[n]);
                gfx_rect_fill(480,443+n*30,smaller(voters[n],220),10,party_colors[n]);
                t[0]='\0';text_add_int(t,voters[n]);text_add(t," voters");gfx_draw_raw(488+smaller(voters[n],220),444+n*30,t,WHITE);
                gfx_draw_raw(338,456+n*30,party_about[n],GRAY);
            }
            gfx_draw_raw(UILEFT,544,town_note,CYAN);
            ui_hint("The town votes on a law every couple of years, and the mayor picks which one.");
        }
        town_note[0]='\0';
        for (n=0;n<count;n++) { print_int(n+1);print_text("-");print_text(labels[n]);print_text("\n"); }
        pick=codes[wait_for_pick("What do you do? ",count,ans)-1];
        if (pick==1) { return; }
        if (pick==2&&town_spend(g,fee,JOBSHOPKEEPERS)) {
            book_add("Running for mayor",-fee);town.running=1;town.spent=0;
            town_result("You're running for mayor! Your name is on a barrel in front of the store.");
        }
        if (pick==3) { town.party=(town.party+1)%PARTIES;town.spent-=2;copy_string(t,"You're with the ");text_add(t,party_names[town.party]);text_add(t," now. People noticed.");town_result(t); }
        if (pick==4) {
            house.evening=4;n=gene_sum(&life.self,GENEWITS)+rand_range(-3,4);town.spent+=bigger(n*2+2,1);standing_add(n>=2?4:-2);
            town_result(n>=4?"Best speech since the one about the goat. -4% next harvest.":n>=2?"A good speech. Two babies cried, which is low. -4% next harvest.":"You said the wrong town. -4% next harvest.");
        }
        if (pick==5&&town_spend(g,cost,JOBSHOPKEEPERS)) { book_add("Running for mayor",-cost);town.spent=smaller(town.spent+6,40);standing_add(1);town_result("Everybody ate pie with your name on it. They remember pie."); }
        if (pick==6) {
            if (rand_range(1,100)<=45) { town.spent+=7;town_result("It was about a hat and a duck. People believed all of it."); }
            else { town.spent-=6;standing_add(-6);town_result("Nobody believed it, and the duck's owner was there."); }
        }
    }
}

#include "countyscreen.c"
#include "mindscreen.c"
#include "darkscreen.c"
#include "yardscreen.c"
#include "goingson.c"

#define TOWNROW 47
void town_menu(struct game* g,int* ans) {
    int n,y,at,pick,rows=20;
    char t[TOWNLOGLEN+20],label[60];
    const char *labels[20],*notes[20];
    for (;;) {
        copy_string(label,social_now(g->year)->name);
        labels[0]="Back";labels[1]=label;labels[2]="Town hall";labels[3]="People in town";labels[4]="The town's book";
        labels[5]="Who lives here";labels[6]="Barn & seeds";labels[7]="Land & loans";labels[8]="Sickness";labels[9]="Legends";labels[10]="Woods & river";labels[11]="The county";labels[12]="The streets";
        labels[13]="Go somewhere";labels[14]="The paper";labels[15]="You, inside";labels[16]="The graveyard";labels[17]="Secrets";labels[18]="The yard";labels[19]="What people know";notes[18]="And who owes who";notes[19]="Some of it's true";notes[16]="Who stayed for good";notes[17]="Who's up to something";
        notes[0]="";notes[1]=house.evening?"You already went out":"Costs 4% harvest";
        notes[2]="The mayor, the laws";notes[3]="Friends and feuds";
        notes[4]="What happened when";notes[5]="Where they came from";
        notes[6]="Save crops and seeds";notes[7]="Insurance and gold";
        notes[8]="What's going around";notes[9]="Everybody ever";notes[10]="Who eats who";
        notes[11]="Who hates you";notes[12]="And what's going on";notes[13]="Bring three friends";
        notes[14]="Says the editor";notes[15]="What you want";
        gui_basic_utils(g->money,g->year);
        print_text("\n=== Town ===\n");
        for (n=0;n<rows;n++) { print_int(n+1);print_text("-");print_text(labels[n]);print_text("  ");print_text(notes[n]);print_text("\n"); }
        if (gfx_present()) {
            ui_screen("Town",GOLD);town_bunting(g->year);
            for (n=0;n<rows;n++) {
                add_button(UILEFT+n%2*184,UITOP-4+n/2*TOWNROW,178,24,(char*)labels[n],n+1,0,n==1&&!house.evening&&!house.bond);
                gfx_draw_wrapped(UILEFT+4+n%2*184,UITOP+n/2*TOWNROW+23,21,notes[n],GRAY);
            }
            town_faces(410,UITOP,town.mayor,g->year);
            t[0]='\0';if (town.mayor==TOWNYOU) { text_add(t,"You're the mayor"); } else { text_add(t,town_word(SAYMAYOR,g->year));text_add(t," ");add_resident(t,town.mayor); }
            gfx_draw_raw(472,UITOP+4,t,WHITE);
            gfx_draw_raw(472,UITOP+20,standing_word(),GOLD);
            t[0]='\0';for (n=0,at=0;n<TOWNSPOTS;n++) { at+=town.who[n].used&&town.who[n].foe>n; }
            text_add_int(t,at);text_add(t,at==1?" feud going on":" feuds going on");gfx_draw_raw(472,UITOP+36,t,at?ORANGE:GRAY);
            t[0]='\0';town_greeting(t,g->year);gfx_draw_raw(472,UITOP+52,t,CYAN);
            gfx_draw_string(410,UITOP+74,"Lately",GOLD);
            y=UITOP+92;
            for (n=0;n<8&&y<480;n++) {
                at=town.log_count-1-n;if (at<0) { break; }
                t[0]='\0';text_add_int(t,town_line_at(at)->year);gfx_draw_raw(410,y,t,GRAY);
                y=gfx_draw_wrapped(450,y,40,town_line_at(at)->text,town_line_at(at)->color)+8;
            }
            gfx_draw_wrapped(UILEFT,548,90,town_note,CYAN);
        }
        town_note[0]='\0';
        pick=wait_for_pick("Where to? ",rows,ans);
        switch (pick) {
            case 1: { return; }
            case 2: { social_menu(g,ans);break; }
            case 3: { hall_screen(g,ans);break; }
            case 4: { people_screen(g,ans);break; }
            case 5: { town_book(g,ans);break; }
            case 6: { peoples_screen(g,ans);break; }
            case 7: { barn_menu(g,ans);break; }
            case 8: { land_menu(g,ans);break; }
            case 9: { sick_menu(g,ans);break; }
            case 10: { legends_menu(g,ans);break; }
            case 11: { wild_menu(g,ans);break; }
            case 12: { county_menu(g,ans);break; }
            case 13: { streets_menu(g,ans);break; }
            case 14: { trip_menu(g,ans);break; }
            case 15: { paper_menu(g,ans);break; }
            case 16: { mind_menu(g,ans);break; }
            case 17: { grave_menu(g,ans);break; }
            case 18: { secrets_menu(g,ans);break; }
            case 19: { yard_menu(g,ans);break; }
            default: { ideas_menu(g,ans); }
        }
    }
}

#endif
