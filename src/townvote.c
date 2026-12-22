#ifndef TOWNVOTE
#define TOWNVOTE

/*
Who runs the town. An election every four years, a council of five, and a town meeting where one law gets voted on.
Everybody votes for themselves: for their party, their friends and their family, against whoever they're feuding with,
and for you if you've been good to them. You can speak at meetings, run for mayor, and pick the laws once you win.
*/

#define TERM 4
#define CANDIDATES 3
#define VOTESEACH 10     /* everybody on the list stands for about this many people */

void portrait(int x,int y,int s,const struct person* p,int year,int bond);

int election_year(int year) { return year%TERM==2; }
int can_vote(int i,int year) {
    const struct resident *r=&town.who[i];
    return r->used&&resident_age(i,year)>=21&&(!r->person.female||law_on(LAWWOMEN)||nation.happened[THINGVOTE]);
}
/* somebody who can hold office */
int pick_voter(int year,int party) {
    int n,count=0,list[TOWNSPOTS];
    for (n=0;n<TOWNSPOTS;n++) { if (can_vote(n,year)&&resident_age(n,year)<=74&&(party<0||town.who[n].party==party)) { list[count++]=n; } }
    return count?list[rand_range(0,count-1)]:NOBODY;
}

void fill_council(int year,int all) {
    int n,m,i,tries;
    for (n=0;n<COUNCIL;n++) {
        if (!all&&town.council[n]!=NOBODY) { continue; }
        town.council[n]=NOBODY;
        for (tries=0;tries<20;tries++) {
            i=pick_voter(year,-1);
            for (m=0;m<COUNCIL&&town.council[m]!=i;m++) { }
            if (i!=NOBODY&&m==COUNCIL&&i!=town.mayor) { town.council[n]=i;break; }
        }
    }
}

/* who they are matters as much as the party does */
int soul_vote(int i,int law) {
    const int *n=world.soul[i].nature;
    int push=-(n[NATUREGREED]-50)*law_table[law].tax/8;
    if (law==LAWSUNDAY||law==LAWSPIT) { push+=(n[NATUREFAITH]-50)/3; }
    if (law==LAWSUNDAY) { push-=(100-world.soul[i].need[NEEDDRINK])/8; }
    if (law==LAWWATCH&&world.great_fire&&world.now-world.great_fire<15) { push+=25; }
    if (law==LAWDOCTOR||law==LAWTENHOURS) { push+=(n[NATUREKIND]-50)/3; }
    if (law==LAWSCHOOL||law==LAWRAILROAD||law==LAWWOMEN) { push+=(n[NATUREWONDER]-50)/3; }
    if (law==LAWCROWS) { push+=(world.wild.now[WILDCROWS]-400)/20; }
    return keep_between(push,-25,25);
}

/* how likely somebody on the council is to vote yes, in percent. Everybody has a few ideas of their own */
int member_likes(int i,int law,int repeal) {
    const struct resident *r=&town.who[i];
    int like=law_table[law].likes[r->party]+(r->name*7+law*13+r->family*5)%37-18+soul_vote(i,law);
    return keep_between(repeal?100-like:like,2,98);
}

int law_ready(int law,int year) { return year>=law_table[law].first_year; }

/* what the mayor would bring up: something their party likes, or getting rid of something it can't stand */
int pick_law(int party,int year,int* repeal) {
    int n,best=-1,score,most=0,on=0;
    *repeal=0;
    for (n=0;n<LAWCOUNT;n++) { on+=law_on(n)!=0; }
    for (n=0;n<LAWCOUNT;n++) {
        if (!law_ready(n,year)) { continue; }
        score=(law_on(n)?90-law_table[n].likes[party]:law_table[n].likes[party])+rand_range(0,45)+(on-5)*(law_on(n)?9:-9)-(law_on(n)&&year-town.laws[n]<8?60:0);
        if (score>most) { most=score;best=n; }
    }
    if (best>=0) { *repeal=law_on(best); }
    return best;
}

/* "Harvest +3%. Costs $2 a farm every year. Land +5%." */
void law_effects(char* text,int law) {
    const struct law_info *info=&law_table[law];
    if (info->harvest) { text_add(text,info->harvest>0?" Harvest +":" Harvest ");text_add_int(text,info->harvest);text_add(text,"%."); }
    if (info->tax) { text_add(text," Costs $");text_add_int(text,bigger(1,town_dollars(info->tax)));text_add(text," a farm every year."); }
    if (info->morale) { text_add(text,info->morale>0?" Workers' morale +":" Workers' morale ");text_add_int(text,info->morale);text_add(text,"."); }
    if (info->land) { text_add(text," Land +");text_add_int(text,info->land);text_add(text,"%."); }
}

/* five faces and what each of them thinks. votes is NULL before the vote */
void gui_council(int y,int law,int repeal,int push,const int* votes,int year) {
    int n,x,i,likes;
    char name[60];
    for (n=0;n<COUNCIL;n++) {
        i=town.council[n];x=UILEFT+n*150;
        gfx_rect_fill(x,y,140,122,NAVY);
        if (i<0) { gfx_draw_raw(x+30,y+50,"Empty seat",GRAY);continue; }
        likes=keep_between(member_likes(i,law,repeal)+push,0,100);
        gfx_rect(x,y,140,122,votes?(votes[n]?GREEN:RED):party_colors[town.who[i].party]);
        portrait(x+44,y+5,3,&town.who[i].person,year,town.who[i].bond);
        name[0]='\0';add_resident(name,i);if (my_strlen(name)>17) { name[17]='\0'; }
        gfx_draw_raw(x+70-4*(int)my_strlen(name),y+68,name,WHITE);
        gfx_draw_raw(x+70-4*(int)my_strlen(party_names[town.who[i].party]),y+82,party_names[town.who[i].party],party_colors[town.who[i].party]);
        copy_string(name,votes?(votes[n]?"YES":"NO"):likes>=62?"Likes it":likes<=38?"Hates it":"Not sure");
        gfx_draw_raw(x+70-4*(int)my_strlen(name),y+102,name,votes?(votes[n]?GREEN:RED):likes>=62?GREEN:likes<=38?RED:YELLOW);
    }
}

/* the council votes. push is how much you helped it along. The mayor breaks it when somebody's chair is empty */
int council_vote(int law,int repeal,int push,int* votes) {
    int n,yes=0,no=0;
    for (n=0;n<COUNCIL;n++) {
        votes[n]=0;
        if (town.council[n]<0) { continue; }
        votes[n]=keep_between(member_likes(town.council[n],law,repeal)+push,0,100)>rand_range(32,68);
        if (votes[n]) { yes++; } else { no++; }
    }
    return yes==no?town.mayor==TOWNYOU||rand_range(0,1):yes>no;
}

void law_done(int law,int repeal,int passed,int year) {
    char text[200];
    copy_string(text,passed?"The town voted yes: ":"The town voted no: ");
    text_add(text,repeal?"get rid of ":"");text_add(text,law_table[law].name);text_add(text,".");
    town_log(year,passed?GREEN:GRAY,text);
    if (passed) { town.laws[law]=repeal?0:year; }
}

/* the mayor's list, when that's you. Returns the law, or -1 */
int mayor_picks(struct game* g,int* repeal,int* ans) {
    int n,count=1,pick,list[LAWCOUNT+1];
    char t[200];
    gui_basic_utils(g->money,g->year);
    print_text("\n=== Town meeting ===\nYou're the mayor. What does the town vote on this year?\n1-Nothing this year\n");
    if (gfx_present()) {
        ui_screen("Town meeting",GOLD);
        gfx_draw_raw(UILEFT,UITOP,"You're the mayor. What does the town vote on this year? Hover over a law to see what it is.",WHITE);
        add_button(UILEFT,UITOP+20,250,28,"Nothing this year",1,0,0);
    }
    for (n=0;n<LAWCOUNT;n++) {
        if (!law_ready(n,g->year)) { continue; }
        list[count++]=n;
        t[0]='\0';text_add(t,law_on(n)?"End ":"");text_add(t,law_table[n].name);
        print_int(count);print_text("-");print_text(t);
        if (gfx_present()) { add_button(UILEFT,UITOP+20+(count-1)*34,250,28,t,count,0,law_on(n)); }
        t[0]='\0';law_effects(t,n);print_text(t);print_text("\n");
        if (gfx_present()) {
            add_tip(UILEFT,UITOP+20+(count-1)*34,250,28,law_table[n].name,law_table[n].about);
            gfx_draw_raw(UILEFT+254,UITOP+30+(count-1)*34,t[0]?t:" No effect on the farm.",GOLD);
        }
    }
    pick=wait_for_pick("Which one? ",count,ans);*ans=0;
    if (pick==1) { return -1; }
    *repeal=law_on(list[pick-1]);
    return list[pick-1];
}

void town_meeting(struct game* g,int year,int* ans) {
    const char* opts[4]={ "Stay quiet","Speak for it","Speak against it","" };
    int law,repeal=0,push=0,votes[COUNCIL],passed,pick,n,y,cost,yes=0;
    char text[500],t[60];
    fill_council(year,0);
    if (g!=NULL&&town.mayor==TOWNYOU) { outcome_show(ans);law=mayor_picks(g,&repeal,ans);push=town.standing/4; }
    else { law=pick_law(town.mayor>=0?town.who[town.mayor].party:rand_range(0,PARTIES-1),year,&repeal); }
    if (law<0) { return; }
    if (g==NULL) { passed=council_vote(law,repeal,0,votes);law_done(law,repeal,passed,year);return; }
    outcome_show(ans);
    cost=bigger(2,town_dollars(8));
    text[0]='\0';text_add(text,repeal?"Should the town get rid of this? ":"Should the town have this? ");
    text_add(text,law_table[law].about);law_effects(text,law);
    copy_string(t,"Buy the council supper $");text_add_int(t,cost);opts[3]=t;
    gui_basic_utils(g->money,year);
    print_text("\n*** Town meeting: ");print_text(repeal?"End ":"");print_text(law_table[law].name);print_text(" ***\n");print_text(text);print_text("\n");
    if (gfx_present()) {
        ui_screen("Town meeting",GOLD);
        gfx_draw_big_string(UILEFT,UITOP,law_table[law].name,2,repeal?ORANGE:GOLD);
        y=gfx_draw_wrapped(UILEFT,UITOP+26,90,text,WHITE);
        gui_council(y+14,law,repeal,push,NULL,year);
        for (n=0;n<4;n++) { add_button(UILEFT+(n%2)*290,y+154+(n/2)*42,280,32,(char*)opts[n],n+1,0,0); }
        ui_hint("People who like you listen to you more. So does everybody when the town thinks well of you.");
    }
    for (n=0;n<4;n++) { print_int(n+1);print_text("-");print_text(opts[n]);print_text("\n"); }
    pick=wait_for_pick("What do you do? ",4,ans);*ans=0;
    if (pick==4&&g->money<cost) { pick=1;remember_home("You patted your pockets and sat back down.",GRAY); }
    if (pick==2) { push+=8+town.standing/5; }
    if (pick==3) { push-=8+town.standing/5; }
    if (pick==4) { pay_town(g,cost,"Supper for the council");push+=24;if (rand_range(1,100)<=20) { standing_add(-9);remember_home("The paper wrote about the supper. All five courses.",RED); } }
    passed=council_vote(law,repeal,push,votes);law_done(law,repeal,passed,year);
    for (n=0;n<COUNCIL;n++) {
        yes+=votes[n];
        if (pick==2||pick==3) { bond_add(town.council[n],votes[n]==(pick==2)?rand_range(0,1):0); }
    }
    if (town.mayor==TOWNYOU) { standing_add(passed?4:-3); }
    text[0]='\0';text_add(text,passed?"It passed, ":"It failed, ");text_add_int(text,yes);text_add(text," to ");text_add_int(text,COUNCIL-yes);
    text_add(text,". ");text_add(text,law_table[law].name);text_add(text,passed?(repeal?" is over.":" starts now."):(repeal?" stays.":" will have to wait."));
    if (passed&&!repeal) { law_effects(text,law); }
    gui_basic_utils(g->money,year);
    print_text(text);print_text("\n");history_add(passed?GREEN:ORANGE,text);
    if (gfx_present()) {
        ui_screen("The vote",passed?GREEN:RED);
        gfx_draw_big_string(UILEFT,UITOP,law_table[law].name,2,passed?GREEN:RED);
        y=gfx_draw_wrapped(UILEFT,UITOP+26,90,text,WHITE);
        gui_council(y+14,law,repeal,push,votes,year);
        add_button(UILEFT,y+154,200,32,"Okay",1,0,1);
    }
    wait_for_pick("1-Okay: ",1,ans);*ans=0;
}

/* ─── elections ─────────────────────────────────────────────────── */

struct race { int count,who[CANDIDATES],votes[CANDIDATES]; };

int race_party(int who) { return who==TOWNYOU?town.party:town.who[who].party; }

/* how much somebody likes a candidate */
int vote_score(int voter,int who) {
    const struct resident *r=&town.who[voter];
    int score=rand_range(0,45);
    if (race_party(who)==r->party) { score+=30; }
    if (who==TOWNYOU) { return score+r->bond*11+town.standing/2+town.spent-14; }
    if (voter==who) { return 1000; }
    if (r->foe==who) { score-=60; }
    if (r->pal==who||r->spouse==who) { score+=40; }
    if (town.who[who].family==r->family) { score+=30; }
    return score+smaller(town.who[who].money/4,22)+(town.mayor==who?10:0);
}

void run_race(struct race* race,int year,int nod) {
    int n,c,best,score,most;
    for (c=0;c<race->count;c++) { race->votes[c]=0; }
    for (n=0;n<TOWNSPOTS;n++) {
        if (!can_vote(n,year)) { continue; }
        best=0;most=-1000;
        for (c=0;c<race->count;c++) {
            score=vote_score(n,race->who[c])+(c==nod?town.standing/6+town.who[n].bond*2:0);
            if (score>most) { most=score;best=c; }
        }
        race->votes[best]+=VOTESEACH+rand_range(-3,3);
    }
}

/* the faces, and the votes as bars once they're counted */
void gui_race(struct race* race,int y,int counted,int year) {
    int c,x,most=1,who;
    char name[60];
    const struct person *p;
    for (c=0;c<race->count;c++) { most=bigger(most,race->votes[c]); }
    for (c=0;c<race->count;c++) {
        who=race->who[c];x=UILEFT+c*250;p=who==TOWNYOU?&life.self:&town.who[who].person;
        gfx_rect_fill(x,y,234,counted?250:176,NAVY);gfx_rect(x,y,234,counted?250:176,party_colors[race_party(who)]);
        portrait_tall(x+74,y+20,5,p,year,3);
        name[0]='\0';add_resident(name,who);
        gfx_draw_raw(x+117-4*(int)my_strlen(name),y+130,name,WHITE);
        gfx_draw_raw(x+117-4*(int)my_strlen(party_names[race_party(who)]),y+144,party_names[race_party(who)],party_colors[race_party(who)]);
        copy_string(name,who==TOWNYOU?"Farmer":resident_work(who));if (who==town.mayor) { text_add(name,", mayor now"); }
        gfx_draw_raw(x+117-4*(int)my_strlen(name),y+158,name,GRAY);
        if (!counted) { continue; }
        name[0]='\0';text_add_int(name,race->votes[c]);text_add(name," votes");
        gfx_draw_raw(x+16,y+186,name,WHITE);
        gfx_rect_fill(x+16,y+202,200,22,BLACK);
        gfx_rect_fill(x+16,y+202,200*race->votes[c]/most,22,party_colors[race_party(who)]);
    }
}

void town_election(struct game* g,int year,int* ans) {
    struct race race;
    int n,c,pick,nod=-1,win=0,tries,was=town.mayor;
    char text[400],line[200];
    const char *names[CANDIDATES];
    static char labels[CANDIDATES][60];
    race.count=0;
    if (town.mayor>=0&&resident_age(town.mayor,year)<74&&rand_range(1,100)<=75) { race.who[race.count++]=town.mayor; }
    if (g!=NULL&&town.running) { race.who[race.count++]=TOWNYOU; }
    for (tries=0;tries<60&&race.count<(g!=NULL&&town.running?3:2);tries++) {
        n=pick_voter(year,tries<40?rand_range(0,PARTIES-1):-1);
        for (c=0;c<race.count&&race.who[c]!=n&&(tries>=30||race_party(race.who[c])!=(n==NOBODY?-1:town.who[n].party));c++) { }
        if (n!=NOBODY&&c==race.count) { race.who[race.count++]=n; }
    }
    if (race.count==0) { return; }
    for (c=0;c<CANDIDATES;c++) { race.votes[c]=0; }
    if (g!=NULL&&farmer_age(year)>=21) {
        outcome_show(ans);
        text[0]='\0';text_add(text,town.running?"It's election day and your name is on the ballot. Shake some hands, or stand by somebody else.":"It's election day. You get one vote, and people ask who you like.");
        gui_basic_utils(g->money,year);
        print_text("\n*** Election day ***\n");print_text(text);print_text("\n");
        if (gfx_present()) { ui_screen("Election day",GOLD);gfx_draw_wrapped(UILEFT,UITOP,90,text,WHITE);gui_race(&race,UITOP+30,0,year); }
        for (c=0;c<race.count;c++) {
            labels[c][0]='\0';text_add(labels[c],"Vote for ");if (race.who[c]==TOWNYOU) { text_add(labels[c],"yourself"); } else { text_add(labels[c],first_name(race.who[c])); }
            names[c]=labels[c];
            print_int(c+1);print_text("-");print_text(names[c]);print_text(", ");print_text(party_names[race_party(race.who[c])]);print_text("\n");
            if (gfx_present()) { add_button(UILEFT+c*250,UITOP+216,234,32,labels[c],c+1,0,0); }
        }
        print_int(race.count+1);print_text("-Go fishing instead\n");
        if (gfx_present()) {
            add_button(UILEFT,UITOP+262,234,32,"Go fishing instead",race.count+1,0,0);
            for (n=0;n<PARTIES;n++) { gfx_draw_raw(UILEFT,UITOP+318+n*16,party_names[n],party_colors[n]);gfx_draw_raw(UILEFT+150,UITOP+318+n*16,party_about[n],WHITE); }
        }
        pick=wait_for_pick("Who gets your vote? ",race.count+1,ans);*ans=0;
        if (pick<=race.count) {
            nod=pick-1;
            for (c=0;c<race.count;c++) { if (race.who[c]>=0) { bond_add(race.who[c],c==nod?1:rand_range(1,100)<=35?-1:0); } }
        }
    }
    run_race(&race,year,nod);
    for (c=1;c<race.count;c++) { if (race.votes[c]>race.votes[win]) { win=c; } }
    town.mayor=race.who[win];
    fill_council(year,1);
    line[0]='\0';add_resident(line,town.mayor);
    text_add(line,town.mayor==TOWNYOU?" won the election. You're the mayor. The ":" is the mayor. The ");
    text_add(line,party_names[race_party(town.mayor)]);text_add(line," set off fireworks indoors.");
    town_log(year,YELLOW,line);
    if (g!=NULL&&farmer_age(year)>=21) {
        if (town.mayor==TOWNYOU) { town.terms++;standing_add(5); }
        else if (town.running) { text_add(line," You lost. People were nice about it, which was worse.");standing_add(-3); }
        if (was==TOWNYOU&&town.mayor!=TOWNYOU) { text_add(line," You cleaned out your desk. It was mostly pie."); }
        history_add(YELLOW,line);
        gui_basic_utils(g->money,year);
        print_text(line);print_text("\n");
        if (gfx_present()) {
            ui_screen("The votes are in",YELLOW);
            gfx_draw_wrapped(UILEFT,UITOP,90,line,WHITE);gui_race(&race,UITOP+44,1,year);
            add_button(UILEFT,UITOP+310,200,32,"Okay",1,0,1);
        }
        for (c=0;c<race.count;c++) { text[0]='\0';add_resident(text,race.who[c]);text_add(text," ");text_add_int(text,race.votes[c]);text_add(text," votes\n");print_text(text); }
        wait_for_pick("1-Okay: ",1,ans);*ans=0;
    }
    town.running=0;town.spent=0;
}

/* people who want something from the mayor */
void mayor_visitors(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "","","" };
    char text[EVENTTEXTLEN],money[60];
    int cost=bigger(3,town_dollars(rand_range(8,20))),pick;
    text[0]='\0';money[0]='\0';
    town_event(&e,"The mayor's office",YELLOW);
    switch (rand_range(0,3)) {
        case 0: {
            text_add(text,"A man in a purple coat puts an envelope on your desk. \"For the children,\" he says. He sells whiskey. There's $");text_add_int(text,cost);text_add(text," in it.");
            options[0]="Take it";options[1]="Give it back";options[2]="Buy the school a stove with it";
            pick=show_event(&e,text,options,3,ans);
            if (pick==2) { standing_add(5);remember_home("He left the coat too, by accident.",GREEN); }
            else if (pick==3) { standing_add(9);remember_home("The stove has a small brass whiskey bottle on it. Nobody asks.",GREEN); }
            else {
                g->money+=cost;book_add("An envelope",cost);town_pay(JOBSHOPKEEPERS,-cost);
                if (rand_range(1,100)<=45) { standing_add(-22);remember_home("The paper counted the money before you did. Everybody knows.",RED); }
                else { standing_add(-2);remember_home("Nobody saw. The stairs creaked, though.",GOLD); }
            }
            return;
        }
        case 1: {
            text_add(text,"Two brothers both say they own the same cow. The cow is here too. It's in your office.");
            options[0]="Cut the hay in half and see who the cow follows";options[1]="The cow belongs to the town now";options[2]="Ask the cow";
            pick=show_event(&e,text,options,3,ans);
            if (pick==1) { standing_add(gene_sum(&life.self,GENEWITS)>=3?8:3);remember_home("It followed the younger one. People still talk about how smart that was.",GREEN); }
            else if (pick==2) { standing_add(-4);life.meat=smaller(life.meat+6,100);remember_home("The town had a cookout. 6 portions of meat came home with you.",ORANGE); }
            else { standing_add(rand_range(-3,7));remember_home("The cow said moo. You ruled on it.",GOLD); }
            return;
        }
        case 2: {
            text_add(text,"The bridge fell in the river. Nobody was on it. The town has no money for a new one.");
            text_add(money,"Pay for it yourself $");text_add_int(money,cost);
            options[0]=money;options[1]="Ask everybody to bring a board";options[2]="Call it a ferry";
            pick=show_event(&e,text,options,3,ans);
            if (pick==1&&g->money>=cost) { pay_town(g,cost,"A bridge");standing_add(16);remember_home("It has your name on it. Twice, because they ran out of ideas.",GREEN); }
            else if (pick==2) { labor.bonus-=3;standing_add(town.standing>=40?10:2);remember_home("It took nine days and doesn't match. It holds. -3% harvest.",GREEN); }
            else { standing_add(-8);remember_home("The ferry is a door. It's a good door.",ORANGE); }
            return;
        }
        default: {
            text_add(text,"The council wants to name the new street. They've been in there for eleven hours.");
            options[0]="Name it after yourself";options[1]="Name it after the first wagon that broke";options[2]="Go home";
            pick=show_event(&e,text,options,3,ans);
            if (pick==1) { standing_add(-5);life.self.mood=smaller(100,life.self.mood+15);remember_home("It's a nice street. Your mood is better. Theirs isn't.",GOLD); }
            else if (pick==2) { standing_add(6);remember_home("Everybody clapped. Broken Wagon Road.",GREEN); }
            else { remember_home("It's called Street.",GRAY); }
        }
    }
}

/* one year of the town. Without a game it's the years before you came, or a game you're only watching */
void tales_alone(int year,int rest);
void town_turn(struct game* g,int year,int* ans) {
    int top;
    char text[200];
    party_count=0;
    sickness_year(g,year,ans);
    town_life_year(year);
    top=year>=1800?peoples_year(year):-1;
    if (top>=0) {
        copy_string(text,"Most of the town talks ");text_add(text,kind_talk[top]);
        town_log(year,kind_colors[top],text);
        if (g!=NULL) { remember_home(text,CYAN); }
    }
    if (election_year(year)) { town_election(g,year,ans); }
    else if (year<1785) { } /* too small to have laws */
    else if (year%TERM==0) { town_meeting(g,year,ans); }
    else if (year%2==1&&(town.mayor==TOWNYOU?g!=NULL&&year%TERM==3:rand_range(0,2)==0)) { town_meeting(town.mayor==TOWNYOU?g:NULL,year,ans); }
    if (g!=NULL&&town.mayor==TOWNYOU) {
        top=bigger(1,town_dollars(9));g->money+=top;town_pay(JOBSHOPKEEPERS,-top);book_add("Mayor's pay",top);
    }
    if (g==NULL) { tales_alone(year,0); }
    if (year%3==0) { town.standing+=town.standing>40?-1:town.standing<25?1:0; }
}

#endif
