#ifndef SOULSCREEN
#define SOULSCREEN

/* The legends: everybody who ever lived here, the things and animals with names, who did what and who can't stand who.
Nobody has to look at any of this */

#define LEGENDROWS 21
#define LEGENDTABS 12
const char* legend_tabs[LEGENDTABS]={ "Everybody","Things","Animals","Crimes","Talk","Clubs","Opinions","How it is","Churches","Songs","Holidays","Fights" };

const char* nature_word(int i,int n) { return world.soul[i].nature[n]>=70?nature_high[n]:world.soul[i].nature[n]<=30?nature_low[n]:""; }
const char* skill_word(int level) { return level>=18?"Legendary":level>=SKILLMASTER?"Master":level>=10?"Very good":level>=6?"Good":level>=3?"Learning":"Bad at it"; }
const char* feel_word(int n) { return n>=80?"loves":n>=45?"really likes":n>=15?"likes":n>-15?"doesn't mind":n>-45?"doesn't like":n>-80?"can't stand":"hates"; }
const char* stress_word(int n) { return n>=80?"About to throw a chair":n>=60?"Worn thin":n>=40?"Getting by":n>=20?"Doing fine":"Whistles all day"; }

/* a bar with its name in front. Returns the next line down */
int soul_bar(int x,int y,const char* name,int value,int most,unsigned int color) {
    gfx_draw_raw(x,y,name,WHITE);
    gfx_rect_fill(x+92,y,102,8,NAVY);gfx_rect_fill(x+93,y+1,value*100/most,6,color);
    return y+13;
}

/* one line of somebody's life or the town's, with the year in front */
int deed_line(int x,int y,int wide,const struct deed* d) {
    char t[300];
    t[0]='\0';text_add_int(t,d->year);
    print_text(t);print_text(" ");
    if (gfx_ready()) { gfx_draw_raw(x,y,t,GRAY); }
    t[0]='\0';deed_text(t,d);print_text(t);print_text("\n");
    return gfx_ready()?gfx_draw_wrapped(x+42,y,wide,t,deed_table[d->kind].color)+4:y;
}

/* what goes on inside somebody */
void soul_page(struct game* g,int i,int* ans) {
    const struct soul *s=&world.soul[i];
    char t[300],name[60];
    int n,k,y,yy,best,used[TOWNSPOTS];
    name[0]='\0';add_resident(name,i);
    gui_basic_utils(g->money,g->year);
    print_text("\n=== ");print_text(name);print_text(" ===\n");
    if (gfx_ready()) { ui_screen(name,GOLD);portrait(UILEFT,UITOP,4,&town.who[i].person,g->year,town.who[i].bond);person_row(560,UITOP+75,2,208,&town.who[i].person,"",g->year); }
    copy_string(t,stress_word(s->stress));
    if (s->jail) { text_add(t,". In jail until ");text_add_int(t,s->jail); }
    print_text(t);print_text("\n");
    if (gfx_ready()) {
        gfx_draw_raw(UILEFT+80,UITOP+2,t,s->stress>=60?RED:s->stress>=40?YELLOW:GREEN);
        soul_bar(UILEFT+80,UITOP+18,"Stress",s->stress,100,s->stress>=60?RED:ORANGE);
        t[0]='\0';text_add(t,"Loves ");text_add(t,thing_name(s->likes));text_add(t,". Won't touch ");text_add(t,thing_name(s->hates));text_add(t,".");
        gfx_draw_raw(UILEFT+80,UITOP+34,t,WHITE);
        t[0]='\0';text_add(t,s->wish_year?"Got to ":"Wants to ");text_add(t,wish_names[s->wish]);if (s->wish_year) { text_add(t," in ");text_add_int(t,s->wish_year); } text_add(t,".");
        if (my_strlen(t)>47) { t[45]=t[46]='.';t[47]='\0'; } gfx_draw_raw(UILEFT+80,UITOP+48,t,s->wish_year?GREEN:CYAN);
        if (s->faith) { t[0]='\0';add_sect(t,s->faith-1);text_add(t,".");gfx_draw_raw(UILEFT+80,UITOP+75,t,GOLD); }
        if (s->club) { copy_string(t,world.club[s->club-1].leader==s->rec?"Runs the ":"In the ");text_add(t,club_names[world.club[s->club-1].name]);text_add(t,".");gfx_draw_raw(UILEFT+80,UITOP+62,t,GOLD); }
    }
    /* what they're like */
    y=156;
    if (gfx_ready()) { gfx_draw_string(UILEFT,y,"What they're like",GOLD); }
    for (n=0,y+=15;n<NATURES;n++) {
        print_text(nature_names[n]);print_text(" ");print_int(s->nature[n]);print_text("  ");print_text(nature_word(i,n));print_text("\n");
        if (gfx_ready()) { yy=y;y=soul_bar(UILEFT,y,nature_names[n],s->nature[n],100,s->nature[n]>=70?GREEN:s->nature[n]<=30?RED:GRAY);gfx_draw_raw(UILEFT+202,yy,nature_word(i,n),GRAY); }
    }
    y+=6;
    if (gfx_ready()) { gfx_draw_string(UILEFT,y,"What they need",GOLD); }
    for (n=0,y+=15;n<NEEDS;n++) {
        print_text(need_names[n]);print_text(" ");print_int(s->need[n]);print_text("\n");
        if (gfx_ready()) { y=soul_bar(UILEFT,y,need_names[n],s->need[n],100,s->need[n]<25?RED:s->need[n]<50?YELLOW:GREEN); }
    }
    y+=6;
    if (gfx_ready()) { gfx_draw_string(UILEFT,y,"On their mind",GOLD);y+=15; }
    for (n=0;n<MEMORIES;n++) {
        if (abs_val(s->weight[n])<6) { continue; }
        t[0]='\0';world_story(t,memory_text[s->memory[n]],s->about[n],0,XNOTHING,0);print_text(t);print_text("\n");
        if (gfx_ready()&&y<510) { yy=y;y=gfx_draw_wrapped(UILEFT+42,y,43,t,s->weight[n]>0?GREEN:ORANGE)+3;t[0]='\0';text_add_int(t,s->when[n]);gfx_draw_raw(UILEFT,yy,t,GRAY); }
    }
    for (n=0;n<WOUNDS;n++) {
        if (!s->wound[n]) { continue; }
        copy_string(t,"Has ");text_add(t,wound_names[s->wound[n]]);text_add(t,".");print_text(t);print_text("\n");
        if (gfx_ready()&&y<510) { gfx_draw_raw(UILEFT+42,y,t,RED);y+=13; }
    }
    /* what they're good at, and who they like */
    y=UITOP;
    if (gfx_ready()) { gfx_draw_string(494,y,"What they're good at",GOLD);y+=15; }
    for (n=0;n<SKILLS;n++) {
        print_text(skill_names[n]);print_text(" ");print_text(skill_word(s->skill[n]));print_text("\n");
        if (gfx_ready()) { yy=y;y=soul_bar(494,y,skill_names[n],s->skill[n],SKILLMOST,s->skill[n]>=SKILLMASTER?GOLD:CYAN);gfx_draw_raw(696,yy,skill_word(s->skill[n]),GRAY); }
    }
    for (n=0;n<TOWNSPOTS;n++) { used[n]=!town.who[n].used||n==i||!world.feel[i][n]; }
    y+=6;
    if (gfx_ready()) { gfx_draw_string(494,y,"What they think of people",GOLD);y+=15; }
    for (k=0;k<8;k++) {
        for (best=-1,n=0;n<TOWNSPOTS;n++) { if (!used[n]&&(best<0||(k<4?world.feel[i][n]>world.feel[i][best]:world.feel[i][n]<world.feel[i][best]))) { best=n; } }
        if (best<0) { break; }
        used[best]=1;copy_string(t,feel_word(world.feel[i][best]));t[0]=(char)(t[0]-32);text_add(t," ");add_resident(t,best);
        print_text(t);print_text("\n");
        if (gfx_ready()) { gfx_draw_raw(494,y,t,world.feel[i][best]>=15?GREEN:world.feel[i][best]<=-15?RED:GRAY);y+=13; }
    }
    y+=6;
    if (gfx_ready()) { gfx_draw_string(494,y,"What they did",GOLD);y+=15; }
    for (n=world.deeds-1,k=0;n>=bigger(world.deeds-DEEDS,0)&&k<6&&y<490;n--) {
        const struct deed *d=deed_at(n);
        if (d==NULL||(d->a!=s->rec&&d->b!=s->rec)||(deed_table[d->kind].loud==0&&d->kind!=DEEDWED&&d->kind!=DEEDJOINED)) { continue; }
        y=deed_line(494,y,29,d);k++;
    }
    if (gfx_ready()) { add_button(UILEFT,524,140,30,"Back",1,0,0); }
    wait_for_pick("1-Back: ",1,ans);
}

/* somebody's whole life, even if it's over */
void record_page(struct game* g,int rec,int* ans) {
    const struct record *r=&world.rec[rec];
    char t[400],name[60];
    int n,y,kids=0,page=0,pick,shown,skip,year;
    name[0]='\0';add_record(name,rec);
    if (spot_of(rec)!=NOBODY) { soul_page(g,spot_of(rec),ans);return; }
    for (;;) {
        gui_basic_utils(g->money,g->year);
        print_text("\n=== ");print_text(name);print_text(" ===\n");
        year=smaller(r->person.born+38,bigger(r->gone,r->person.born+1));
        if (gfx_ready()) { ui_screen(name,GOLD);portrait(UILEFT,UITOP,5,&r->person,year,2);person_row(UILEFT,UITOP+100,2,220,&r->person,"",year); }
        t[0]='\0';text_add_int(t,r->person.born);text_add(t," to ");
        if (r->fate==FATEDEAD) { text_add_int(t,r->gone); } else { text_add(t,"nobody knows. ");text_add(t,r->fate==FATEPRISON?"Went to the state prison in ":"Left town in ");text_add_int(t,r->gone); }
        text_add(t,". ");text_add(t,family_words[r->person.origin]);text_add(t," family. ");
        if (r->gone-r->person.born>=16) { text_add(t,r->job==WORKHOME&&!r->person.female?"Odd jobs":work_table[r->job].name);text_add(t,". ");if (r->skill%100>=3) { text_add(t,"Best at ");text_add(t,skill_names[r->skill/100%SKILLS]);text_add(t,": ");text_add(t,skill_word(r->skill%100));text_add(t,". "); } }
        if (r->from) { text_add(t,"Came from ");text_add(t,near_name(r->from-1));text_add(t,". "); }
        if (r->went) { text_add(t,"Went to ");text_add(t,near_name(r->went-1));text_add(t,". "); }
        if (r->father&&r->mother) { world_story(t,"Child of @ and #. ",r->father,r->mother,XNOTHING,0); }
        else if (r->father||r->mother) { world_story(t,"Child of @. ",r->father?r->father:r->mother,0,XNOTHING,0); }
        if (r->spouse) { world_story(t,"Married @. ",r->spouse,0,XNOTHING,0); }
        for (n=0;n<RECORDS&&kids<10;n++) { if (world.rec[n].used&&(world.rec[n].father==rec||world.rec[n].mother==rec)) { text_add(t,kids++?", ":"Kids: ");text_add(t,person_first(&world.rec[n].person,world.rec[n].name)); } }
        if (kids) { text_add(t,"."); }
        kids=0;print_text(t);print_text("\n");
        y=186;
        if (gfx_ready()) { gfx_draw_wrapped(UILEFT+104,UITOP+2,78,t,WHITE);gfx_draw_string(UILEFT,y,"What people still tell",GOLD);y+=18; }
        for (n=bigger(world.deeds-DEEDS,0),shown=0,skip=page*14;n<world.deeds&&shown<14&&y<490;n++) {
            const struct deed *d=deed_at(n);
            if (d->a!=rec&&d->b!=rec) { continue; }
            if (skip>0) { skip--;continue; }
            y=deed_line(UILEFT,y,86,d);shown++;
        }
        if (!shown&&gfx_ready()) { gfx_draw_raw(UILEFT,y,page?"That's all of it.":"Nothing. They kept to themselves.",GRAY); }
        if (gfx_ready()) { add_button(UILEFT,524,140,30,"Back",1,0,0);add_button(UILEFT+156,524,140,30,"More",2,0,0); }
        pick=wait_for_pick("1-Back, 2-More: ",2,ans);
        if (pick==1) { return; }
        page=shown==14?page+1:0;
    }
}

int legend_everybody(int page,int* list) {
    int n,k,at=0,count=0,x,y,born=9999,last=RECORDS,best;
    char t[120];
    for (n=RECYOU+1;n<RECORDS;n++) { count+=world.rec[n].used; }
    /* the youngest first */
    for (at=0;at<count&&at<page*36+36;at++) {
        const struct record *r;
        for (best=0,k=RECYOU+1;k<RECORDS;k++) {
            int b=world.rec[k].person.born;
            if (!world.rec[k].used||b>born||(b==born&&k>=last)) { continue; }
            if (!best||b>world.rec[best].person.born||(b==world.rec[best].person.born&&k>best)) { best=k; }
        }
        if (!best) { break; }
        n=best;r=&world.rec[n];born=r->person.born;last=n;
        if (at<page*36) { continue; }
        x=UILEFT+(at-page*36)%3*248;y=112+(at-page*36)/3*32;list[at-page*36]=n;
        t[0]='\0';add_record(t,n);
        print_int(at-page*36+16);print_text("-");print_text(t);print_text("\n");
        if (gfx_ready()) {
            gfx_rect_fill(x,y,244,29,NAVY);portrait(x+4,y+4,1,&r->person,smaller(r->person.born+38,r->fate==FATEHERE?world.now:r->gone),2);
            gfx_draw_raw(x+28,y+4,t,r->fate==FATEHERE?WHITE:GRAY);
            t[0]='\0';text_add_int(t,r->person.born);text_add(t,"-");if (r->fate!=FATEHERE) { text_add_int(t,r->gone);text_add(t,r->fate==FATEDEAD?"":r->fate==FATEPRISON?" prison":" left"); }
            gfx_draw_raw(x+28,y+16,t,GRAY);person_row(x+164,y+16,1,78,&r->person,"",smaller(r->person.born+38,r->fate==FATEHERE?world.now:r->gone));add_hitbox(x,y,244,29,at-page*36+16);
        }
    }
    at-=page*36;
    if (gfx_ready()) { copy_string(t,"");text_add_int(t,count);text_add(t," people since the wagons stopped. The gray ones are gone.");gfx_draw_raw(UILEFT,500,t,GRAY); }
    return bigger(at,0);
}

void legend_things(int page) {
    int n,at=0,y=112;
    char t[500];
    for (n=0;n<RELICS;n++) {
        const struct thing *h=&world.thing[n];
        if (!h->used||at++<page*9||y>470) { continue; }
        t[0]='\0';add_thing(t,n);text_add(t,". ");text_add(t,quality_names[h->quality]);text_add(t,". ");
        print_text(t);print_text("\n");
        if (gfx_ready()) { gfx_draw_raw(UILEFT,y,t,h->owner==RECYOU?GREEN:h->quality>=4?GOLD:WHITE); }
        t[0]='\0';world_story(t,h->kind==THINGRUG?"@ got it in ":"@ made it in ",h->maker,0,XNOTHING,0);text_add_int(t,h->year);text_add(t,h->owner?". It belongs to ":". It's lost");if (h->owner) { add_record(t,h->owner); } text_add(t,". ");
        if (deed_at(h->shows)!=NULL) { text_add(t,"It has a picture on it: ");deed_text(t,deed_at(h->shows)); }
        if (gfx_ready()) { y=gfx_draw_wrapped(UILEFT+20,y+13,88,t,GRAY)+7; }
    }
    if (!at) { say("Nobody made anything worth a name yet.\n");if (gfx_ready()) { gfx_draw_raw(UILEFT,y,"Nobody made anything worth a name yet.",GRAY); } }
    if (gfx_ready()) { gfx_draw_raw(UILEFT,500,"Green is yours. Each shovel you own is +1% harvest, up to 3. A rifle helps with animals.",GRAY); }
}
void legend_beasts() {
    int n,y=112,at=0;
    char t[400];
    for (n=0;n<BEASTS;n++) {
        const struct beast *b=&world.beast[n];
        if (!b->used) { continue; }
        at++;t[0]='\0';add_beast(t,n);print_text(t);print_text("\n");
        if (gfx_ready()) { gfx_draw_raw(UILEFT,y,t,b->gone?GRAY:RED); }
        t[0]='\0';text_add(t,b->gone?"Lived at ":"Lives at ");text_add(t,lair_names[b->lair]);text_add(t,". Came in ");text_add_int(t,b->came);text_add(t,". Farms raided: ");text_add_int(t,b->raids);
        if (b->kills) { text_add(t,". People killed: ");text_add_int(t,b->kills); }
        text_add(t,". ");
        if (b->gone) { if (b->killer) { add_record(t,b->killer);text_add(t," got it in "); } else { text_add(t,"Nobody has seen it since "); } text_add_int(t,b->gone);text_add(t,"."); }
        if (gfx_ready()) { y=gfx_draw_wrapped(UILEFT+20,y+13,88,t,WHITE)+7; }
    }
    if (!at&&gfx_ready()) { gfx_draw_raw(UILEFT,y,"It's been quiet.",GRAY); }
}
void legend_crimes(int page) {
    int n,k,y=112,at=0,year;
    char t[400];
    for (year=world.now;year>world.now-120&&y<470;year--) {
        for (n=0;n<CRIMES;n++) {
            const struct crime *c=&world.crime[n];
            if (!c->used||c->year!=year||at++<page*11||y>=470) { continue; }
            t[0]='\0';text_add_int(t,c->year);text_add(t," ");text_add(t,crime_names[c->kind]);print_text(t);
            if (gfx_ready()) { gfx_draw_raw(UILEFT,y,t,c->kind==4?RED:ORANGE); }
            copy_string(t,"Happened to ");add_record(t,c->victim);text_add(t,". ");text_add(t,crime_states[c->state]);
            /* the page only knows what the town knows */
            if (c->suspect&&c->state!=CRIMETOLD) { text_add(t,": ");add_record(t,c->suspect); }
            if (c->state==CRIMETOLD) { text_add(t,": ");add_record(t,c->who);if (c->suspect&&c->suspect!=c->who) { text_add(t,". ");add_record(t,c->suspect);text_add(t," got blamed for it first"); } }
            text_add(t,".");print_text("  ");print_text(t);print_text("\n");
            if (gfx_ready()) { y=gfx_draw_wrapped(UILEFT+20,y+13,88,t,WHITE)+6; }
        }
    }
    for (k=0,n=0;n<TOWNSPOTS;n++) { k+=town.who[n].used&&world.soul[n].jail>world.now; }
    if (!at&&gfx_ready()) { gfx_draw_raw(UILEFT,y,"Nobody did anything. That anybody knows of.",GRAY); }
    if (gfx_ready()) { t[0]='\0';text_add_int(t,k);text_add(t," in jail now. What the jury says and what happened aren't always the same.");gfx_draw_raw(UILEFT,500,t,GRAY); }
}
void legend_talk() {
    int n,y=112,at=0;
    char t[300];
    for (n=0;n<RUMORS;n++) {
        const struct rumor *r=&world.rumor[n];
        if (!r->used) { continue; }
        at++;t[0]='\0';world_story(t,"@ %.",r->about,0,XRUMOR,r->kind);print_text(t);print_text("\n");
        if (!gfx_ready()) { continue; }
        gfx_draw_raw(UILEFT,y,t,rumor_bite[r->kind]<0?ORANGE:GREEN);
        gfx_rect_fill(520,y,200,8,NAVY);gfx_rect_fill(520,y,rumor_count(r)*200/bigger(town_count(),1),8,YELLOW);
        t[0]='\0';text_add_int(t,rumor_count(r));gfx_draw_raw(728,y,t,WHITE);y+=22;
    }
    if (gfx_ready()) { gfx_draw_raw(UILEFT,500,at?"The bar is how many people heard it. Some of it's even true.":"Nobody's talking.",GRAY); }
}
void legend_clubs() {
    int n,i,x,y=112,at=0;
    char t[300];
    for (n=0;n<CLUBS;n++) {
        const struct club *c=&world.club[n];
        if (!c->used) { continue; }
        at++;copy_string(t,club_names[c->name]);text_add(t,"  ");text_add_int(t,c->year);text_add(t,"-");if (c->gone) { text_add_int(t,c->gone); }
        print_text(t);print_text("\n");
        if (!gfx_ready()) { continue; }
        gfx_draw_raw(UILEFT,y,t,c->gone?GRAY:world.your_club==n+1?GREEN:GOLD);
        t[0]='\0';world_story(t,c->gone?"Started by @.":"Started by @. # runs it.",c->founder,c->leader,XNOTHING,0);if (c->after) { text_add(t," They split off over a chair."); }
        gfx_draw_raw(UILEFT+20,y+13,t,WHITE);
        for (i=0,x=UILEFT+20;i<TOWNSPOTS&&x<750;i++) {
            if (!town.who[i].used||world.soul[i].club!=n+1) { continue; }
            portrait(x,y+25,1,&town.who[i].person,world.now,2);t[0]='\0';add_resident(t,i);
                { char marks[TIPTEXT];marks[0]='\0';person_words(marks,&town.who[i].person,"",world.now);add_tip(x,y+25,17,19,t,marks); }
                x+=20;
        }
        y+=50;if (y>450) { break; }
    }
    if (!at&&gfx_ready()) { gfx_draw_raw(UILEFT,y,"No clubs. People eat supper at home.",GRAY); }
}
/* one square for what every person thinks of every other one */
void legend_web() {
    int a,b,n,count=0,list[TOWNSPOTS],size;
    char t[160],name[60];
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used) { list[count++]=n; } }
    if (!gfx_ready()||!count) { print_text("A picture of who likes who.\n");return; }
    size=390/count;
    for (a=0;a<count;a++) {
        for (b=0;b<count;b++) {
            n=world.feel[list[a]][list[b]];
            gfx_rect_fill(UILEFT+b*size,112+a*size,size-1,size-1,a==b?BLACK:n>=80?COLRGB(80,230,110):n>=45?COLRGB(50,160,80):n>=15?COLRGB(36,90,56):n>-15?COLRGB(40,40,60):n>-45?COLRGB(110,50,40):n>-80?COLRGB(180,50,40):COLRGB(250,60,50));
        }
        name[0]='\0';add_resident(name,list[a]);
        /* the tips go by rows of 4 squares, because there's only so many */
        for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&world.feel[list[a]][n]<=-80) { break; } }
        copy_string(t,"What the town thinks of them: ");n=town_opinion(list[a]);text_add_int(t,n);text_add(t,", from -100 to 100. ");text_add(t,stress_word(world.soul[list[a]].stress));text_add(t,".");
        add_tip(UILEFT,112+a*size,count*size,size,name,t);
    }
    n=UILEFT+count*size+20;
    gfx_draw_wrapped(n,112,38,"Every row is one person, and every square is what they think of somebody. Green is good and red is bad. Point at a row to see whose it is.",WHITE);
    for (a=0;a<5;a++) {
        const unsigned int colors[5]={ COLRGB(80,230,110),COLRGB(36,90,56),COLRGB(40,40,60),COLRGB(110,50,40),COLRGB(250,60,50) };
        const int feels[5]={ 90,20,0,-20,-90 };
        gfx_rect_fill(n,190+a*16,10,10,colors[a]);copy_string(t,feel_word(feels[a]));t[0]=(char)(t[0]-32);gfx_draw_raw(n+18,191+a*16,t,WHITE);
    }
}
void legend_now() {
    int n,k,sum,count,y=112;
    char t[200];
    if (!gfx_ready()) { print_text("How the town is doing.\n");return; }
    gfx_draw_string(UILEFT,y,"What the town needs, on average",GOLD);
    for (n=0,y+=18;n<NEEDS;n++) { for (sum=0,count=0,k=0;k<TOWNSPOTS;k++) { if (town.who[k].used&&resident_age(k,world.now)>=6) { sum+=world.soul[k].need[n];count++; } } sum/=bigger(count,1);y=soul_bar(UILEFT,y,need_names[n],sum,100,sum<35?RED:sum<55?YELLOW:GREEN); }
    y+=10;gfx_draw_string(UILEFT,y,"What people are like, on average",GOLD);
    for (n=0,y+=18;n<NATURES;n++) { for (sum=0,count=0,k=0;k<TOWNSPOTS;k++) { if (town.who[k].used) { sum+=world.soul[k].nature[n];count++; } } sum/=bigger(count,1);y=soul_bar(UILEFT,y,nature_names[n],sum,100,CYAN); }
    y=112;gfx_draw_string(390,y,"The best in town",GOLD);
    for (n=0,y+=18;n<SKILLS;n++) { k=best_at(n);if (k==NOBODY) { continue; } gfx_draw_raw(390,y,skill_names[n],WHITE);t[0]='\0';add_resident(t,k);gfx_draw_raw(480,y,t,world.soul[k].skill[n]>=SKILLMASTER?GOLD:WHITE);gfx_draw_raw(680,y,skill_word(world.soul[k].skill[n]),GRAY);y+=14; }
    y+=10;gfx_draw_string(390,y,"Closest to throwing a chair",GOLD);y+=18;
    for (sum=101,count=0;count<6&&sum>0;sum--) { for (k=0;k<TOWNSPOTS&&count<6;k++) { if (town.who[k].used&&world.soul[k].stress==sum) { t[0]='\0';add_resident(t,k);y=soul_bar(390,y,"",sum,100,sum>=60?RED:ORANGE);gfx_draw_raw(590,y-13,t,WHITE);count++; } } }
}

#include "culturescreen.c"

void legends_menu(struct game* g,int* ans) {
    int tab=0,page=0,pick,n,shown=0,list[40];
    for (;;) {
        gui_basic_utils(g->money,g->year);
        print_text("\n=== Legends ===\n1-Back\n");
        if (gfx_ready()) { ui_screen("Legends",GOLD); }
        for (n=0;n<LEGENDTABS;n++) {
            print_int(n+2);print_text("-");print_text(legend_tabs[n]);print_text("\n");
            if (gfx_ready()) { add_button(UILEFT+n%6*124,UITOP-4+n/6*24,120,21,(char*)legend_tabs[n],n+2,0,n==tab); }
        }
        print_text("14-Older\n15-Newer\n");
        shown=0;
        switch (tab) {
            case 0: { shown=legend_everybody(page,list);break; }
            case 1: { legend_things(page);break; }
            case 2: { legend_beasts();break; }
            case 3: { legend_crimes(page);break; }
            case 4: { legend_talk();break; }
            case 5: { legend_clubs();break; }
            case 6: { legend_web();break; }
            case 7: { legend_now();break; }
            case 8: { legend_sects();break; }
            case 9: { legend_songs();break; }
            case 10: { legend_feasts();break; }
            default: { legend_fights(page); }
        }
        if (gfx_ready()) {
            add_button(UILEFT,524,140,30,"Back",1,0,0);
            if (tab==0||tab==1||tab==3||tab==11) { add_button(UILEFT+156,524,100,30,"More",14,0,0);add_button(UILEFT+272,524,100,30,"Less",15,0,0); }
        }
        pick=wait_for_pick("Look at: ",15+shown,ans);
        if (pick==1) { return; }
        if (pick<=13) { tab=pick-2;page=0; }
        else if (pick==14) { page=page<10&&(tab!=0||shown==36)?page+1:0; }
        else if (pick==15) { page=bigger(page-1,0); }
        else { record_page(g,list[pick-16],ans); }
    }
}

#endif
