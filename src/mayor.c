#ifndef MAYORC
#define MAYORC

/*
Who runs the town. There's one mayor, and nobody votes. When one dies or gets tired of it, the town hands the hat to
whoever they respect most, and that can be you if they like you enough. The mayor decides what's a law.
*/

void town_result(const char* text);

int soul_likes_law(int i,int law) {
    const int *n=world.soul[i].nature;
    int push=-(n[NATUREGREED]-50)*law_table[law].tax/8;
    if (law==LAWSUNDAY||law==LAWSPIT) { push+=(n[NATUREFAITH]-50)/2; }
    if (law==LAWSUNDAY) { push-=(100-world.soul[i].need[NEEDDRINK])/8; }
    if (law==LAWWATCH&&world.great_fire&&world.now-world.great_fire<15) { push+=25; }
    if (law==LAWDOCTOR||law==LAWTENHOURS) { push+=(n[NATUREKIND]-50)/2; }
    if (law==LAWSCHOOL||law==LAWRAILROAD) { push+=(n[NATUREWONDER]-50)/2; }
    if (law==LAWCROWS) { push+=(world.wild.now[WILDCROWS]-400)/20; }
    return keep_between(push,-30,30);
}
int law_ready(int law,int year) { return year>=law_table[law].first_year; }

/* what the mayor does next: a law they'd like, or getting rid of one they can't stand. Fewer than five laws and they
make more, more than that and they start throwing some out */
int pick_law(int year) {
    int n,best=-1,like,score,most=0,on=0;
    for (n=0;n<LAWCOUNT;n++) { on+=law_on(n)!=0; }
    for (n=0;n<LAWCOUNT;n++) {
        if (!law_ready(n,year)||(law_on(n)&&year-town.laws[n]<8)) { continue; }
        like=law_table[n].like+soul_likes_law(town.mayor,n);
        score=(law_on(n)?90-like:like)+rand_range(0,45)+(on-5)*(law_on(n)?9:-9);
        if (score>most) { most=score;best=n; }
    }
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

/* turns a law on or off, and it goes in the town's book */
void law_change(int law,int year) {
    char text[200];
    int ends=law_on(law);
    text[0]='\0';add_resident(text,town.mayor);
    text_add(text,ends?" got rid of a law: ":" made a new law: ");text_add(text,law_table[law].name);text_add(text,".");
    town_log(year,ends?GRAY:GREEN,text);
    town.laws[law]=ends?0:year;
    if (tab_game!=NULL&&!watching&&year==history_year&&town.mayor!=TOWNYOU) { law_effects(text,law);remember_home(text,ends?GRAY:GREEN); }
}

/* the mayor's list, when that's you. One change a year */
void mayor_laws(struct game* g,int* ans) {
    int n,count=1,pick,list[LAWCOUNT+1];
    char t[200];
    gui_basic_utils(g->money,g->year);
    print_text("\n=== The laws ===\nYou're the mayor. You can make or end one law a year.\n1-Back\n");
    if (gfx_ready()) {
        ui_screen("The laws",GOLD);
        gfx_draw_raw(UILEFT,UITOP,"You're the mayor. You can make or end one law a year. Hover over a law to see what it is.",WHITE);
        add_button(UILEFT,UITOP+20,250,28,"Back",1,0,0);
    }
    for (n=0;n<LAWCOUNT;n++) {
        if (!law_ready(n,g->year)) { continue; }
        list[count++]=n;
        t[0]='\0';text_add(t,law_on(n)?"End ":"");text_add(t,law_table[n].name);
        print_int(count);print_text("-");print_text(t);
        if (gfx_ready()) { add_button(UILEFT,UITOP+20+(count-1)*34,250,28,t,count,0,law_on(n)); }
        t[0]='\0';law_effects(t,n);print_text(t);print_text("\n");
        if (gfx_ready()) {
            add_tip(UILEFT,UITOP+20+(count-1)*34,250,28,law_table[n].name,law_table[n].about);
            gfx_draw_raw(UILEFT+254,UITOP+30+(count-1)*34,t[0]?t:" No effect on the farm.",GOLD);
        }
    }
    pick=wait_for_pick("Which one? ",count,ans);*ans=0;
    if (pick==1) { return; }
    n=list[pick-1];
    standing_add(law_on(n)?(law_table[n].like>=55?-4:4):law_table[n].like>=55?4:-4);
    law_change(n,g->year);town.law_year=g->year;
    copy_string(t,law_table[n].name);text_add(t,law_on(n)?" is the law now.":" isn't a law anymore.");town_result(t);
}

/* whoever people think the most of: a bit of money, a bit of age and not too many enemies */
int next_mayor(int year,int not_him) {
    int n,k,score,most=-1000,best=NOBODY,age;
    for (n=0;n<TOWNSPOTS;n++) {
        const struct resident *r=&town.who[n];
        age=r->used?resident_age(n,year):0;
        if (!r->used||n==not_him||age<28||age>66||world.soul[n].jail||r->person.female) { continue; }
        score=smaller(r->money,60)/2+smaller(age-28,25)+world.soul[n].nature[NATUREPROUD]/4+rand_range(0,30);
        for (k=0;k<TOWNSPOTS;k++) { if (town.who[k].used&&k!=n) { score+=world.feel[k][n]/12; } }
        if (score>most) { most=score;best=n; }
    }
    return best;
}
void mayor_year(struct game* g,int year,int* ans) {
    const char* options[2]={ "Take the hat","Give it to somebody else" };
    struct event_info e;
    char text[300];
    int was=town.mayor,left=0,age;
    text[0]='\0';
    if (was!=NOBODY) {
        age=was==TOWNYOU?farmer_age(year):resident_age(was,year);
        left=age>74||rand_range(1,100)<=(was==TOWNYOU?0:7)||(was==TOWNYOU?town.standing<18:world.soul[was].jail!=0);
        if (!left) {
            if (was>=0&&year>=1785&&rand_range(1,100)<=22) { age=pick_law(year);if (age>=0) { law_change(age,year); } }
            return;
        }
        add_resident(text,was);text_add(text,was==TOWNYOU&&town.standing<18?" had to give back the mayor's hat. Nobody was listening anymore.":" got tired of being mayor and gave back the hat.");
        town_log(year,YELLOW,text);
        if (was==TOWNYOU&&g!=NULL) { remember_home(text,ORANGE); }
        town.mayor=NOBODY;
    }
    if (g!=NULL&&was!=TOWNYOU&&farmer_age(year)>=25&&farmer_age(year)<=70&&town.standing>=60&&year-town.asked>=5&&!turn_events&&rand_range(1,100)<=60) {
        town.asked=year;
        town_event(&e,"The town needs a mayor",YELLOW);
        if (show_event(&e,"The old mayor is gone, and six people are on your porch with the mayor's hat. They want you to do it. You'd get paid a little every year, and you'd decide the town's laws.",options,2,ans)==1) {
            town.mayor=TOWNYOU;standing_add(5);town_log(year,YELLOW,"You are the mayor now.");
            remember_home("You're the mayor. The laws are under Town, in the Town hall.",GOLD);return;
        }
        remember_home("They thanked you and went next door with the hat.",WHITE);
    }
    town.mayor=next_mayor(year,was);
    if (town.mayor==NOBODY) { return; }
    text[0]='\0';add_resident(text,town.mayor);text_add(text," is the new mayor.");town_log(year,YELLOW,text);
    if (g!=NULL) { remember_home(text,YELLOW); }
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
            if (pick==2) { standing_add(5);remember_home("You gave the whiskey man his money back. He left his coat too, by accident.",GREEN); }
            else if (pick==3) { standing_add(9);remember_home("The school's new stove has a small brass whiskey bottle on it. Nobody asks.",GREEN); }
            else {
                g->money+=cost;book_add("An envelope",cost);town_pay(JOBSHOPKEEPERS,-cost);
                if (rand_range(1,100)<=45) { standing_add(-22);remember_home("Everybody knows you took the whiskey man's money. It was in the paper before you counted it.",RED); }
                else { standing_add(-2);remember_home("Nobody saw you take the whiskey man's money. The stairs creaked, though.",GOLD); }
            }
            return;
        }
        case 1: {
            text_add(text,"Two brothers both say they own the same cow. The cow is here too. It's in your office.");
            options[0]="Cut the hay in half and see who the cow follows";options[1]="The cow belongs to the town now";options[2]="Ask the cow";
            pick=show_event(&e,text,options,3,ans);
            if (pick==1) { standing_add(gene_sum(&life.self,GENEWITS)>=3?8:3);remember_home("The cow followed the younger brother. People still talk about how smart that was.",GREEN); }
            else if (pick==2) { standing_add(-4);life.meat=smaller(life.meat+6,100);remember_home("The town ate the brothers' cow at a cookout. 6 portions of meat came home with you.",ORANGE); }
            else { standing_add(rand_range(-3,7));remember_home("You asked the cow whose it was. The cow said moo, and you ruled on it.",GOLD); }
            return;
        }
        case 2: {
            text_add(text,"The bridge fell in the river. Nobody was on it. The town has no money for a new one.");
            text_add(money,"Pay for it yourself $");text_add_int(money,cost);
            options[0]=money;options[1]="Ask everybody to bring a board";options[2]="Call it a ferry";
            pick=show_event(&e,text,options,3,ans);
            if (pick==1&&g->money>=cost) { pay_town(g,cost,"A bridge");standing_add(16);remember_home("The new bridge has your name on it. Twice, because they ran out of ideas.",GREEN); }
            else if (pick==2) { labor.bonus-=3;standing_add(town.standing>=40?10:2);remember_home("The new bridge took nine days and the boards don't match. It holds. -3% harvest.",GREEN); }
            else { standing_add(-8);remember_home("The town's ferry is a door. It's a good door.",ORANGE); }
            return;
        }
        default: {
            text_add(text,"The new street needs a name. There are nine people in your office about it, and they've been there for eleven hours.");
            options[0]="Name it after yourself";options[1]="Name it after the first wagon that broke";options[2]="Go home";
            pick=show_event(&e,text,options,3,ans);
            if (pick==1) { standing_add(-5);life.self.mood=smaller(100,life.self.mood+15);remember_home("The new street is named after you. Your mood is better. Theirs isn't.",GOLD); }
            else if (pick==2) { standing_add(6);remember_home("The new street is Broken Wagon Road. Everybody clapped.",GREEN); }
            else { remember_home("Nobody could pick a name, so the new street is called Street.",GRAY); }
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
    mayor_year(g,year,ans);
    if (g!=NULL&&town.mayor==TOWNYOU) {
        top=bigger(1,town_dollars(9));g->money+=top;town_pay(JOBSHOPKEEPERS,-top);book_add("Mayor's pay",top);
    }
    if (g==NULL) { tales_alone(year,0); }
    if (year%3==0) { town.standing+=town.standing>40?-1:town.standing<25?1:0; }
}

#endif
