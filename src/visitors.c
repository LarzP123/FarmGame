#ifndef VISITORS
#define VISITORS

/*
People from the Native nations around the farm, while it's still their land. They speak their own language, so you see
what they say and need a translator to know what it means. Around the Great Lakes that's Ojibwe, and out on the Plains
it's Lakota.
*/

#define TRANSLATORCOST 2

const char* native_people[2]={ "Ojibwe","Lakota" };
/* Lakota men say Hau and women say Han */
/* Begin comma spacing override so lots of rows fit on a line */
const char* native_hello[2][2]={ { "Boozhoo! Niwii-anokii.","Boozhoo! Niwii-anokii." }, { "Hau!","Han!" } };
/* End comma spacing override */
const char* native_thanks[2]={ "Miigwech!","Pilamaya!" };

int native_origin() {
    const char* state=my_home()->name;
    return same_text(state,"Kansas")||same_text(state,"Nebraska")||same_text(state,"South Dakota")||same_text(state,"North Dakota")?LAKOTA:OJIBWE;
}

void native_visit(struct game* game,int* ans) {
    struct event_info shown;
    const char* options[3];
    char text[EVENTTEXTLEN],hire[60];
    int cost=bigger(1,town_dollars(TRANSLATORCOST)),pick,which,understood=0;
    if (nation.status[home_region()]!=STATUSNATIVE||life.ad||!crew_space()||rand_range(1,100)>14) { return; }
    new_applicant(roster.next,game->year);
    life.applicant.origin=native_origin();
    life.applicant.style|=1;
    which=life.applicant.origin-OJIBWE;
    copy_string(hire,"Hire a translator  (-$");text_add_int(hire,cost);text_add(hire,")");
    options[0]=hire;options[1]="Try hand signs  (-2% harvest)";options[2]="Wave and go back to work";
    labor_event(&shown,"Visitors at the crossing",GOLD);
    text[0]='\0';text_add(text,"A trading party of ");text_add(text,native_people[which]);
    text_add(text," people stopped by the river. This is their country, and they know it a lot better than you do. One of them walks over and talks to you. You don't know a word of it.");
    event_speaker=&life.applicant;event_speech=native_hello[which][life.applicant.female];
    pick=show_event(&shown,text,options,3,ans);
    event_speaker=NULL;
    if (pick==1) {
        if (game->money>=cost) {
            game->money-=cost;year_cost_add("Translator",cost);town_pay(JOBSHOPKEEPERS,cost);understood=1;
            outcome_say("The fur trader from down the road came along to translate. He says they're saying hello, and they're looking for work.");
        } else { outcome_say("You couldn't pay the translator, so you tried hand signs.");pick=2; }
    }
    if (pick==2) {
        labor.bonus-=2;
        understood=rand_range(1,100)<=55;
        outcome_say(understood?"It took all afternoon and a lot of pointing at the plow, but you got it: they're looking for work.":
            "You pointed at things until the sun went down. You traded some corn for maple sugar and never found out what they wanted.");
    }
    if (pick==3) { outcome_say("They waved back and moved on down the river.");return; }
    if (!understood) { return; }
    life.ad=2;
    text[0]='\0';text_add(text,"\"");text_add(text,native_thanks[which]);text_add(text,"\" ");add_hand_name(text,roster.next);
    text_add(text," is waiting to meet you. Open Workers at the Farmhouse to hire them.");
    history_add(GOLD,text);
}

#endif
