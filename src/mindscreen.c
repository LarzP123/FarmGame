#ifndef MINDSCREEN
#define MINDSCREEN

/* You from the inside, where to go with a wagon, and the paper */

#define INK COLRGB(40,36,30)
#define NEWSPRINT COLRGB(226,218,194)

void mind_menu(struct game* g,int* ans) {
    const struct mind *m=&world.mind;
    int n,y,pick;
    char t[300];
    for (;;) {
        gui_basic_utils(g->money,g->year);
        print_text("\n=== You, inside ===\n");
        for (n=0;n<SKILLS;n++) { print_text(skill_names[n]);print_text(" ");print_int(m->skill[n]);print_text("\n"); }
        print_text("Stress ");print_int(m->stress);print_text("\nYou always wanted to: ");print_text(wish_you[m->wish]);print_text("\n1-Back\n");
        if (gfx_ready()) {
            ui_screen("You, inside",GOLD);
            portrait(UILEFT,UITOP,6,&life.self,g->year,3);person_row(150,UITOP+94,2,460,&life.self,farmer_traits[labor.farmer].name,g->year);
            gfx_draw_string(150,UITOP+4,"You always wanted to",GOLD);gfx_draw_string(150,UITOP+18,wish_you[m->wish],WHITE);
            t[0]='\0';
            if (m->wish_year) { text_add(t,"You did, in ");text_add_int(t,m->wish_year);text_add(t,"."); }
            else { text_add_int(t,wish_now(m->wish));text_add(t," of ");text_add_int(t,wish_goal(m->wish));text_add(t," so far."); }
            gfx_draw_raw(150,UITOP+32,t,m->wish_year?GREEN:CYAN);
            t[0]='\0';text_add(t,"Trips: ");text_add_int(t,m->trips);text_add(t,"   Towns you've seen: ");text_add_int(t,towns_seen());text_add(t,"   Wishes done: ");text_add_int(t,m->wishes);gfx_draw_raw(150,UITOP+50,t,GRAY);
            t[0]='\0';if (world.your_sect) { text_add(t,"You go to ");add_the_sect(t,world.your_sect-1);text_add(t,"."); } else { text_add(t,"You pray at home, mostly for rain."); } gfx_draw_raw(150,UITOP+64,t,GRAY);
            t[0]='\0';text_add(t,"All of it together: ");text_add_signed(t,mind_harvest());text_add(t," harvest");gfx_draw_raw(150,UITOP+82,t,mind_harvest()<0?ORANGE:GREEN);
            y=196;gfx_draw_string(UILEFT,y,"What you need",GOLD);y+=18;
            for (n=0;n<NEEDS;n++) { if (m->fed[n]) { y=soul_bar(UILEFT,y,need_names[n],m->need[n],100,m->need[n]<20?RED:m->need[n]<45?YELLOW:GREEN); } else { gfx_draw_raw(UILEFT,y,need_names[n],GRAY);gfx_draw_raw(UILEFT+92,y,"You don't miss it",GRAY);y+=13; } }
            y+=8;soul_bar(UILEFT,y,"Stress",m->stress,100,m->stress>=70?RED:m->stress>=50?YELLOW:GREEN);gfx_draw_raw(UILEFT+204,y,stress_word(m->stress),WHITE);y+=16;
            if (m->hurt>=10) { soul_bar(UILEFT,y,"Hurt",m->hurt,100,RED);gfx_draw_raw(UILEFT+204,y,m->hurt>=50?"You limp":"It's sore when it rains",WHITE); }
            y=196;gfx_draw_string(440,y,"What you're good at",GOLD);y+=18;
            for (n=0;n<SKILLS;n++) { gfx_draw_raw(642,y,skill_word(m->skill[n]),GRAY);y=soul_bar(440,y,skill_names[n],m->skill[n],SKILLMOST,m->skill[n]>=SKILLMASTER?GOLD:CYAN); }
            y=372;
            y=gfx_draw_wrapped(UILEFT,y,90,"Once you've had something you can miss it. The tavern gives you company and a drink, a church gives you church, trips give you quiet, and a good friend counts every year. At 70 stress you sit down in the field.",GRAY)+4;
            gfx_draw_wrapped(UILEFT,y,90,"Every 4 points of Farming is 1% more harvest. Your kid starts with half of what you know.",GRAY);
            add_button(UILEFT,524,140,30,"Back",1,0,0);
        }
        pick=wait_for_pick("Back? ",1,ans);
        if (pick==1) { return; }
    }
}

#define TRIPPLACES (NEARS+BEASTS)
#define TRIPFRIENDS 12
void trip_menu(struct game* g,int* ans) {
    int sort[TRIPPLACES],which[TRIPPLACES],places,friends[TRIPFRIENDS],taken[TRIPFRIENDS],count=0,n,k,x,y,pick,at=0,cost=bigger(1,town_dollars(3)),party;
    char t[300],name[100];
    for (n=0;n<TOWNSPOTS&&count<TRIPFRIENDS;n++) { if (town.who[n].used&&town.who[n].bond>=2&&resident_age(n,g->year)>=18&&resident_age(n,g->year)<=68&&!world.soul[n].jail) { taken[count]=0;friends[count++]=n; } }
    for (n=0;n<smaller(count,PARTYMOST);n++) { taken[n]=1; }
    copy_string(t,"Pick a place, and up to three friends. Whoever's best at something does it.");
    for (;;) {
        for (places=0,n=1;n<NEARS;n++) { if (world.near[n].used) { sort[places]=world.near[n].gone?1:0;which[places++]=n; } }
        for (n=0;n<BEASTS;n++) { if (world.beast[n].used&&!world.beast[n].gone) { sort[places]=2;which[places++]=n; } }
        for (party=0,n=0;n<count;n++) { party+=taken[n]; }
        gui_basic_utils(g->money,g->year);
        print_text("\n=== Go somewhere ===\n1-Back\n2-Go (a day off the farm, so 4% less grows)\n");
        if (gfx_ready()) { ui_screen("Go somewhere",GOLD);gfx_draw_string(UILEFT,UITOP,"Where",GOLD);gfx_draw_string(420,UITOP,"Who's coming",GOLD); }
        for (n=0,y=UITOP+18;n<places;n++) {
            name[0]='\0';
            if (sort[n]==2) { world_story(name,"%, at ",0,0,XBEAST,pack_beast(which[n]));text_add(name,lair_names[world.beast[which[n]].lair]); }
            else { text_add(name,near_name(which[n]));text_add(name,sort[n]?", which is empty":world.bell==which[n]?". They have your bell":(world.mind.seen>>which[n])&1?". You've been":""); }
            print_int(n+3);print_text("-");print_text(name);print_text("\n");
            if (!gfx_ready()) { continue; }
            gfx_rect_fill(UILEFT,y-3,370,18,n==at?COLRGB(40,50,110):COLRGB(16,20,46));gfx_draw_raw(UILEFT+6,y+1,name,sort[n]==2?ORANGE:sort[n]?GRAY:WHITE);add_hitbox(UILEFT,y-3,370,18,n+3);y+=21;
        }
        if (gfx_ready()&&places&&y<360) {
            y+=8;t[0]='\0';k=which[at<places?at:0];
            if (sort[at]==2) {
                const struct beast *b=&world.beast[k];
                text_add(t,"It came in ");text_add_int(t,b->came);text_add(t,". Farms it's been to: ");text_add_int(t,b->raids);text_add(t,". People it got: ");text_add_int(t,b->kills);
                text_add(t,b->size>=5?". It's as big as a shed.":b->size>=3?". It's bigger than it should be.":". It's not that big, but it's angry.");text_add(t," You have to get it three times before it gets you three times.");
            } else if (sort[at]) {
                text_add(t,"Nobody since ");text_add_int(t,world.near[k].gone);text_add(t,". They left some things, and maybe one of them left something of yours.");
            } else {
                text_add(t,near_kinds[world.near[k].kind]);text_add(t,". ");text_add_int(t,world.near[k].people);text_add(t," people. They ");
                n=world.near[k].feel[NEARHOME];text_add(t,n>=50?"love your town.":n>=20?"like your town.":n>-20?"don't think about your town much.":n>-50?"don't like your town.":"hate your town.");
                if (trip_old_friend(k,1)) { text_add(t," Somebody you knew lives there."); }
            }
            gfx_draw_wrapped(UILEFT,y,46,t,CYAN);
        }
        for (n=0;n<count;n++) {
            const struct soul *s=&world.soul[friends[n]];
            for (pick=0,k=1;k<SKILLS;k++) { if (s->skill[k]>s->skill[pick]) { pick=k; } }
            name[0]='\0';add_resident(name,friends[n]);
            print_int(n+3+TRIPPLACES);print_text(taken[n]?"-[x] ":"-[ ] ");print_text(name);print_text("\n");
            if (!gfx_ready()) { continue; }
            x=420;y=UITOP+18+n*31;
            gfx_rect_fill(x,y-3,350,28,taken[n]?COLRGB(30,80,50):COLRGB(16,20,46));portrait(x+4,y,1,&town.who[friends[n]].person,g->year,3);
            gfx_draw_raw(x+30,y+1,name,WHITE);t[0]='\0';
            { char best[60];copy_string(best,skill_names[pick]);text_add(best,": ");text_add(best,skill_word(s->skill[pick]));gfx_draw_raw(x+30,y+13,best,GRAY); }
            person_row(x+212,y+3,2,72,&town.who[friends[n]].person,"",g->year);
            gfx_draw_raw(x+290,y+7,taken[n]?"Coming":"",GREEN);add_hitbox(x,y-3,350,28,n+3+TRIPPLACES);
        }
        if (gfx_ready()) {
            if (!count) { gfx_draw_wrapped(420,UITOP+18,42,"Nobody likes you enough yet. You need 2 bond with somebody in town. You can go by yourself.",GRAY); }
            /* what your wagon can do */
            trip.count=0;for (n=0;n<count;n++) { if (taken[n]) { trip.spot[trip.count++]=friends[n]; } }
            gfx_draw_string(UILEFT,430,"What the wagon's good at",GOLD);
            for (n=0;n<SKILLS;n++) { k=trip_skill(trip_best(n),n);soul_bar(UILEFT+n%3*250,448+n/3*14,skill_names[n],k,SKILLMOST,k>=SKILLMASTER?GOLD:k>=8?GREEN:CYAN); }
            gfx_draw_raw(UILEFT+250,490,house.evening?"You already went out this season.":"Bring food, somebody who shoots and somebody who talks.",house.evening?ORANGE:GRAY);
            name[0]='\0';text_add(name,"Go $");text_add_int(name,cost);text_add(name,", 4% less crops");
            add_button(UILEFT,524,140,30,"Back",1,0,0);add_button(UILEFT+156,524,240,30,name,2,0,!house.evening);
            gfx_draw_wrapped(UILEFT+412,526,42,town_note,CYAN);
        }
        town_note[0]='\0';
        pick=wait_for_pick("Where to? ",2+TRIPPLACES+TRIPFRIENDS,ans);
        if (pick==1) { return; }
        if (pick==2) {
            if (g->year>=g->last_year) { town_result("This was the final harvest.");continue; }
            if (farmer_age(g->year)<18) { town_result("Your mother said no.");continue; }
            if (house.evening) { town_result("You already went out this season. Go to the next season.");continue; }
            if (!places) { continue; }
            if (g->money<cost) { town_result("You can't pay for the food.");continue; }
            pay_town(g,cost,"Food for a trip");house.evening=4;
            trip.count=0;for (n=0;n<count;n++) { if (taken[n]) { trip.spot[trip.count++]=friends[n]; } }
            trip_go(g,sort[at],which[at],ans);outcome_show(ans);return;
        }
        if (pick>=3&&pick<3+places) { at=pick-3; }
        else if (pick>=3+TRIPPLACES&&pick<3+TRIPPLACES+count) {
            n=pick-3-TRIPPLACES;
            if (!taken[n]&&party>=PARTYMOST) { town_result("The wagon has three seats and a bucket."); } else { taken[n]=!taken[n]; }
        }
    }
}

/* one front page. This year's is still being written. The rest come off the shelf the way they were printed */
void paper_page(struct game* g,int year,int* ans) {
    int n,k,y,x,pick,used[8],count,editor,first=bigger(world.near[NEARHOME].since,1760),title,kind,boss;
    const char* const* w;
    char t[400],line[300];
    for (;;) {
        const struct front *s=&world.issue[keep_between(year-PEOPLESTART,0,PAPERYEARS-1)];
        int old=year<g->year;
        boss=paper_editor();title=old?s->title:boss==NOBODY?0:world.paper_title;editor=old?s->editor:boss==NOBODY?0:rec_of(boss);kind=paper_kind(title);w=news_words[kind];
        gui_basic_utils(g->money,g->year);
        t[0]='\0';add_paper(t,title);print_text("\n=== ");print_text(t);print_text(" ");print_int(year);print_text(" ===\n1-Back\n2-Older\n3-Newer\n");
        if (gfx_ready()) {
            ui_screen("The paper",GOLD);gfx_rect_fill(UILEFT,UITOP-6,740,450,year<1860?NEWSPRINT:COLRGB(236,230,214));
            gfx_draw_big_string(UILEFT+370-(int)my_strlen(t)*12,UITOP+2,t,3,INK);
            line[0]='\0';if (paper_means(title)[0]) { text_add(line,"(");text_add(line,paper_means(title));text_add(line,")  -  "); }
            text_add_int(line,year);
            if (!editor) { text_add(line,"  -  Nobody ran it that year, so this one's from the next town"); } else { text_add(line,"  -  Editor: ");add_record(line,editor); }
            gfx_draw_raw(UILEFT+370-(int)my_strlen(line)*4,UITOP+32,line,INK);
            gfx_rect_fill(UILEFT+10,UITOP+43,720,2,news_stripes[kind][0]);gfx_rect_fill(UILEFT+10,UITOP+46,720,2,news_stripes[kind][1]);gfx_vline(UILEFT+490,UITOP+52,UITOP+432,INK);
        }
        for (count=0,y=UITOP+56;count<(old?PAPERLEADS:7)&&y<UITOP+404;count++) {
            struct deed d;
            int slant;
            if (old) { if (!s->kind[count]) { break; } d.kind=s->kind[count]-1;d.a=s->a[count];d.b=s->b[count];d.thing=s->x[count];slant=s->slant[count]; }
            else { n=paper_next(year,used,count);if (n<0) { break; } used[count]=n;d=*deed_at(n);slant=paper_slant(boss,d.a); }
            if (slant>0&&(deed_table[d.kind].color==ORANGE||deed_table[d.kind].color==RED)) { slant=0; }
            line[0]='\0';if (slant) { text_add(line,w[slant<0?NEWSSHAME:NEWSGOOD]); }
            copied_deed(line,d.kind,d.a,d.b,d.thing);print_text(line);print_text("\n");
            if (!gfx_ready()) { continue; }
            if (!count) {
                gfx_draw_big_string(UILEFT+12,y,w[slant<0?NEWSBAD:deed_table[d.kind].loud>=90?NEWSHUGE:deed_table[d.kind].loud>=50?NEWSHAPPENED:NEWSQUIET],2,INK);y+=22;
                if (d.a) { const struct person *p=d.a==RECYOU?&life.self:&world.rec[d.a].person;int i=spot_of(d.a);if (i!=NOBODY) { p=&town.who[i].person; } gfx_rect(UILEFT+12,y,76,82,INK);portrait(UILEFT+16,y+3,4,p,year,3); }
                k=gfx_draw_wrapped(UILEFT+98,y+4,47,line,INK);y=bigger(k,y+82)+10;
            } else { y=gfx_draw_wrapped(UILEFT+12,y,58,line,INK)+4; }
            gfx_hline(UILEFT+12,UILEFT+478,y,COLRGB(170,160,136));y+=7;
        }
        if (!count&&gfx_ready()) { gfx_draw_big_string(UILEFT+12,y,w[NEWSNOTHING],2,INK); }
        if (gfx_ready()) {
            x=UILEFT+500;y=UITOP+56;
            gfx_draw_raw(x,y,w[NEWSCOUNTY],INK);y+=14;
            for (n=bigger(world.near_told-NEARNEWS,0),k=0;n<world.near_told&&k<3;n++) {
                const struct near_news *d=&world.near_log[n%NEARNEWS];
                if (d->year!=year) { continue; }
                line[0]='\0';near_story(line,near_words(d),d->a,d->b);y=gfx_draw_wrapped(x,y,28,line,INK)+5;k++;
            }
            if (!k) { y=gfx_draw_wrapped(x,y,28,"The road was out.",INK)+5; }
            if (editor&&(editor+year)%3==0) { gfx_hline(x,UILEFT+730,y,INK);y=gfx_draw_wrapped(x,y+7,28,paper_fakes[(year*7+editor)%PAPERFAKES],INK)+5; }
            gfx_hline(x,UILEFT+730,y,INK);y+=7;gfx_draw_raw(x,y,w[NEWSBUY],INK);y+=14;
            for (n=0,k=0;n<PLOTS&&k<3&&y<UITOP+370;n++) {
                const struct building *p=&world.plot[(n+year*7)%PLOTS];
                if (!p->used||p->closed||!p->owner||!plot_table[p->used-1].shop||p->built>year) { continue; }
                line[0]='\0';plot_name(line,(n+year*7)%PLOTS);text_add(line," ");text_add(line,paper_ads[(year+n)%PAPERADS]);y=gfx_draw_wrapped(x,y,28,line,INK)+5;k++;
            }
            line[0]='\0';text_add(line,year%2?"WANTED: ":"FREE: ");text_add(line,town_word(year%3?SAYFOOD:SAYPIE,year));text_add(line,year%2?", any amount. Ask for Otto.":", slightly sat on.");if (y<UITOP+410) { gfx_draw_wrapped(x,y,28,line,INK); }
            add_button(UILEFT,524,140,30,"Back",1,0,0);add_button(UILEFT+156,524,110,30,"Older",2,0,0);add_button(UILEFT+274,524,110,30,"Newer",3,0,0);
            gfx_draw_raw(UILEFT+400,528,"All of it really happened. How it sounds",GRAY);gfx_draw_raw(UILEFT+400,540,"depends on who the editor likes.",GRAY);
        }
        pick=wait_for_pick("Turn the page? ",3,ans);
        if (pick==1) { return; }
        if (pick==2&&year>first) { year--; }
        if (pick==3&&year<g->year) { year++; }
    }
}
/* every paper there ever was, stacked up in the back */
#define SHELFROWS 20
void paper_menu(struct game* g,int* ans) {
    int top=g->year,n,k,y,pick,year,first=1750;
    char t[300],line[300];
    paper_page(g,g->year,ans);
    for (;;) {
        gui_basic_utils(g->money,g->year);print_text("\n=== Old papers ===\n1-Back\n2-Older\n3-Newer\n");
        if (gfx_ready()) { ui_screen("Old papers",GOLD);gfx_draw_raw(UILEFT,UITOP,"Year",GRAY);gfx_draw_raw(UILEFT+50,UITOP,"The paper",GRAY);gfx_draw_raw(UILEFT+300,UITOP,"What was in it",GRAY); }
        for (n=0;n<SHELFROWS;n++) {
            const struct front *s;
            year=top-n;if (year<first) { break; }
            s=&world.issue[keep_between(year-PEOPLESTART,0,PAPERYEARS-1)];y=UITOP+16+n*21;
            t[0]='\0';line[0]='\0';
            if (year==g->year) { add_paper(t,paper_editor()==NOBODY?0:world.paper_title);text_add(line,"Still being written."); }
            else { add_paper(t,s->title);if (s->kind[0]) { copied_deed(line,s->kind[0]-1,s->a[0],s->b[0],s->x[0]); } else { text_add(line,"Nothing. The whole page was a drawing of a horse."); } }
            for (k=0;line[k];k++) { if (k==51) { line[k]=line[k+1]=line[k+2]='.';line[k+3]='\0';break; } }
            print_int(n+4);print_text("-");print_int(year);print_text(" ");print_text(t);print_text(" ");print_text(line);print_text("\n");
            if (!gfx_ready()) { continue; }
            if (s->editor&&year<g->year) { gfx_rect_fill(UILEFT-8,y-4,4,16,news_stripes[paper_kind(s->title)][1]); }
            gfx_rect_fill(UILEFT,y-4,740,18,n%2?NAVY:BLACK);
            gfx_draw_raw(UILEFT+50,y,t,WHITE);gfx_draw_raw(UILEFT+300,y,line,s->title||year==g->year?WHITE:GRAY);t[0]='\0';text_add_int(t,year);gfx_draw_raw(UILEFT+4,y,t,GOLD);
            add_hitbox(UILEFT,y-4,740,18,n+4);
        }
        if (gfx_ready()) {
            add_button(UILEFT,524,140,30,"Back",1,0,0);add_button(UILEFT+156,524,110,30,"Older",2,0,0);add_button(UILEFT+274,524,110,30,"Newer",3,0,0);
            gfx_draw_raw(UILEFT+400,534,"Click one to read it.",GRAY);
        }
        pick=wait_for_pick("Which one? ",SHELFROWS+3,ans);
        if (pick==1) { return; }
        if (pick==2) { top=bigger(top-SHELFROWS,first+SHELFROWS-1); }
        else if (pick==3) { top=smaller(top+SHELFROWS,g->year); }
        else if (top-(pick-4)>=first) { paper_page(g,top-(pick-4),ans); }
    }
}

#endif
