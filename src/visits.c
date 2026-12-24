#ifndef VISITS
#define VISITS

#include "town.c"

/* Everybody who comes to your door, and what they want */

/* ═══ your own head ═════════════════════════════════════════════════════ */

/*
You have insides too. You get good at what you do, you need things you've had before, it all wears on you, and there's one
thing you always wanted to do. When you're gone, your kid starts over with half of what you knew.
*/

#define YOURWISHES 9
/* Begin comma spacing override so lots of rows fit on a line */
const char* wish_you[YOURWISHES]={ "See every town in the county","Own four things with names","Be in a song","Kill an animal with a name","Raise three kids","Be a master at something","Own part of two shops","Have a holiday named after what you did","Have five real friends in town" };
/* End comma spacing override */

void mind_need(int need,int amount) { world.mind.need[need]=keep_between(world.mind.need[need]+amount,0,100);if (amount>0) { world.mind.fed[need]=1; } }
void mind_calm(int amount) { world.mind.stress=keep_between(world.mind.stress-amount,0,100); }
void mind_learn(int skill,int odds) {
    int *s=&world.mind.skill[skill];
    if (*s>=SKILLMOST||rand_range(1,100)>odds*(SKILLMOST+2-*s)/SKILLMOST) { return; }
    (*s)++;if (*s==SKILLMASTER) { deed_add(DEEDMASTER,RECYOU,0,skill); }
}
/* what it does to the harvest, in percent */
int mind_harvest() {
    const struct mind *m=&world.mind;
    return m->skill[SKILLFARM]/4+(m->stress>=80?-3:m->stress>=60?-1:m->stress<20?1:0)-(m->hurt>=50?2:m->hurt>=20?1:0);
}
void mind_start() {
    struct mind *m=&world.mind;
    int n;
    mem_set(m,0,sizeof(*m));
    for (n=0;n<SKILLS;n++) { m->skill[n]=rand_range(0,3); }
    m->skill[SKILLFARM]+=2;m->skill[SKILLSHOOT]+=gene_sum(&life.self,GENEMUSCLE)/3;m->skill[SKILLTALK]+=gene_sum(&life.self,GENEWITS)/3;
    for (n=0;n<NEEDS;n++) { m->need[n]=50; }
    m->stress=30;m->wish=rand_range(0,YOURWISHES-1);
}
void mind_heir() {
    struct mind old=world.mind;
    int n;
    mind_start();
    for (n=0;n<SKILLS;n++) { world.mind.skill[n]=bigger(world.mind.skill[n],old.skill[n]/2); }
    if (old.wish_year==0&&rand_range(0,1)) { world.mind.wish=old.wish; } /* "your father always wanted to" */
}

int towns_seen() { int n,count=0;for (n=1;n<NEARS;n++) { count+=near_here(n)&&((world.mind.seen>>n)&1); } return count; }
int towns_left() { int n,count=0;for (n=1;n<NEARS;n++) { count+=near_here(n)&&!((world.mind.seen>>n)&1); } return count; }
/* how far along the wish is */
int wish_now(int wish) {
    int n,count=0;
    switch (wish) {
        case 0: { return towns_seen(); }
        case 1: { return your_things(-1); }
        case 2: { for (n=0;n<SONGS;n++) { count+=world.song[n].used&&world.song[n].a==RECYOU; } return count; }
        case 3: { for (n=0;n<BEASTS;n++) { count+=world.beast[n].used&&world.beast[n].gone&&world.beast[n].killer==RECYOU; } return count; }
        case 4: { return labor.kid_count; }
        case 5: { for (n=0;n<SKILLS;n++) { count=bigger(count,world.mind.skill[n]); } return count; }
        case 6: { for (n=0;n<PLOTS;n++) { count+=world.plot[n].used&&world.plot[n].yours; } return count; }
        case 7: { for (n=0;n<FEASTS;n++) { count+=world.feast[n].used&&world.feast[n].a==RECYOU; } return count; }
    }
    for (n=0;n<TOWNSPOTS;n++) { count+=town.who[n].used&&town.who[n].bond>=4; }
    return count;
}
int wish_goal(int wish) {
    switch (wish) { case 0: { return towns_seen()+towns_left(); } case 1: { return 4; } case 4: { return 3; } case 5: { return SKILLMASTER; } case 6: { return 2; } case 8: { return 5; } }
    return 1;
}

/* they picked the one that costs money, and there isn't any. Nothing else happens */
int cant_pay(struct game* g,int cost) {
    if (g->money>=cost) { return 0; }
    remember_home("You turned out your pockets. There was a button. You can't pay for that, so nothing happened.",GRAY);
    return 1;
}

int mind_visit(int* ans) {
    struct event_info e;
    struct mind *m=&world.mind;
    const char* tired[3]={ "Sit there until it's better (-6% harvest)","Go fishing with nobody (-3% harvest)","Get up" };
    const char* idea[3]={ "Lock the barn door (-6% harvest)","Draw it on the wall for later","Go back to sleep" };
    int pick,n,k,best=0;
    char text[EVENTTEXTLEN],line[300];
    text[0]='\0';line[0]='\0';
    if (m->stress>=70) {
        for (n=1;n<NEEDS;n++) { if (m->fed[n]&&m->need[n]<m->need[best]) { best=n; } }
        text_add(text,"You sat down in the middle of the field and didn't get up. The crows came and stood around. What you're missing most is ");
        text_add(text,best==NEEDCOMPANY?"other people":best==NEEDCHURCH?"church":best==NEEDDRINK?"a drink":best==NEEDWORK?"work you're proud of":best==NEEDQUIET?"some quiet":"your family");text_add(text,".");
        town_event(&e,"You sat down in the field",GRAY);
        pick=show_event(&e,text,tired,3,ans);
        if (pick==1) { labor.bonus-=6;mind_calm(45);mind_need(NEEDQUIET,40);remember_home("It took until Thursday. Then you were hungry, and that's how you knew.",GREEN); }
        else if (pick==2) { labor.bonus-=3;mind_calm(22);mind_need(NEEDQUIET,25);remember_home("You caught one fish and let it go, and it looked at you like it understood.",GREEN); }
        else if (rand_range(1,100)<=40) { m->hurt=55;labor.bonus-=2;remember_home("You got up, and then you walked into the plow. You'll limp for a few years. -2% harvest.",RED); }
        else { mind_calm(5);remember_home("You got up. Some years that's the whole harvest.",WHITE); }
        return 1;
    }
    if (rand_range(1,100)>20) { return 0; }
    for (k=1;k<THINGKINDS-1;k++) { if (m->skill[thing_skill[k]]>m->skill[thing_skill[best]]) { best=k; } }
    text_add(text,"You woke up at three in the morning and you know exactly how to make ");text_add(text,best==THINGTOOL?"a tool":"a ");if (best!=THINGTOOL) { n=(int)my_strlen(text);text_add(text,thing_nouns[best]);if (text[n]>='A'&&text[n]<='Z') { text[n]=(char)(text[n]+32); } }
    text_add(text,". Nobody's ever made one like it. It's all in your head, and it's starting to leak out.");
    town_event(&e,"You had an idea",CYAN);
    pick=show_event(&e,text,idea,3,ans);
    if (pick==1) {
        labor.bonus-=6;
        if (rand_range(1,100)<=45+m->skill[thing_skill[best]]*4) {
            n=new_thing(best,RECYOU,RECYOU,m->skill[thing_skill[best]]+4);deed_add(DEEDMADE,RECYOU,0,pack_thing(n));
            mind_learn(thing_skill[best],100);mind_learn(thing_skill[best],100);mind_need(NEEDWORK,60);mind_calm(30);standing_add(5);
            world_story(line,"You came out after nine days with %. The dog didn't know you.",0,0,XTHING,pack_thing(n));remember_home(line,GOLD);
        } else { m->stress=smaller(m->stress+20,100);mind_learn(thing_skill[best],100);deed_add(DEEDNOTHING,RECYOU,0,-1);remember_home("It was so clear in the dark. In the light it's mostly nails.",ORANGE); }
    } else if (pick==2) { mind_learn(thing_skill[best],100);remember_home("You can't read it in the morning, but your hands remember some.",CYAN); }
    else { m->stress=smaller(m->stress+6,100);remember_home("You slept. Somewhere, somebody else woke up.",GRAY); }
    return 1;
}

/* once a year, after the harvest */
void mind_year(struct game* g) {
    struct mind *m=&world.mind;
    int n,low=0,sum=0,count=0,friends=0;
    char line[200];
    for (n=0;n<TOWNSPOTS;n++) { friends+=town.who[n].used&&town.who[n].bond>=3; }
    if (friends) { mind_need(NEEDCOMPANY,smaller(friends*3,15)); }
    if (world.your_sect) { mind_need(NEEDCHURCH,18+world.soul[bigger(spot_of(world.sect[world.your_sect-1].preacher),0)].skill[SKILLTALK]/2); }
    if (house.married||labor.kid_count) { mind_need(NEEDFAMILY,(house.married?10:0)+smaller(labor.kid_count,3)*4); }
    mind_need(NEEDWORK,8+m->skill[SKILLFARM]/2);mind_need(NEEDQUIET,labor.kid_count>=4?4:labor.kid_count>=2?10:14);
    for (n=0;n<NEEDS;n++) {
        if (!m->fed[n]) { continue; }
        m->need[n]=keep_between(m->need[n]-12,0,100);sum+=m->need[n];count++;low+=m->need[n]<20;
    }
    m->stress=keep_between(m->stress+low*2+(count?(45-sum/count)/6:0)+2+(m->hurt>=40?3:0)+(g->money<=0?6:0)+rand_range(-3,3),0,100);
    m->hurt=bigger(m->hurt-10,0);
    mind_learn(SKILLFARM,34);if (house.married||labor.hired) { mind_learn(SKILLTALK,8); } mind_learn(rand_range(1,SKILLS-1),14);
    if (m->wish_year&&g->year-m->wish_year>=4) { m->wish=(m->wish+rand_range(1,YOURWISHES-1))%YOURWISHES;m->wish_year=0; }
    if (!m->wish_year&&wish_now(m->wish)>=wish_goal(m->wish)) {
        m->wish_year=g->year;m->wishes++;mind_calm(40);standing_add(6);labor.bonus+=3;deed_add(DEEDDREAM,RECYOU,0,m->wish);
        copy_string(line,"You did it: ");text_add(line,wish_you[m->wish]);text_add(line,". You stood in the yard for a while. +3% harvest.");remember_home(line,GOLD);
    }
}

int mind_fine() {
    int n;
    for (n=0;n<SKILLS;n++) { if (!in_range(world.mind.skill[n],SKILLMOST+1)) { return 0; } }
    for (n=0;n<NEEDS;n++) { if (!in_range(world.mind.need[n],101)) { return 0; } }
    return in_range(world.mind.stress,101)&&in_range(world.mind.hurt,101)&&in_range(world.mind.wish,YOURWISHES);
}

/* ═══ trips ═════════════════════════════════════════════════════════════ */

/*
You can take three friends and a wagon and go somewhere: another town, a town where nobody's left, or wherever the thing with
teeth lives. Every day something's in the way. Whoever's best at it tries it, so it matters who you bring, and they can get
hurt for real. When the food's gone you turn around.
*/

#define TRIPNONE 0
#define TRIPMONEY 1
#define TRIPTHING 2
#define TRIPHURT 3
#define TRIPFOOD 4
#define TRIPCALM 5
#define TRIPFRIEND 6
#define TRIPSKIP 7
#define TRIPSTAND 8
#define TRIPSKILL 9
#define TRIPCOUPLE 10

#define ONROAD 1
#define ONWOODS 2
#define ONRIVER 4
#define ONEMPTY 8
#define ONLAIR 16
struct trip_choice { const char* text;int skill,hard;const char* win;int win_kind,win_n;const char* lose;int lose_kind,lose_n; };
struct trip_row { int where;const char* text;struct trip_choice choice[3]; };
#define TRIPROWS 20
/* Begin comma spacing override so lots of rows fit on a line */
const struct trip_row trip_table[TRIPROWS]={
    { ONROAD|ONWOODS,"The bridge is out. There's a man next to it who says he didn't do it.", {
        { "Build something",SKILLWOOD,10,"It held. Mostly by being surprised.",TRIPSKILL,0,"It held the first wagon wheel.",TRIPFOOD,-1 },
        { "Ask the man",SKILLTALK,8,"He knew a shallow place, and who did it.",TRIPSKIP,1,"He talked until dark. It was him.",TRIPFOOD,-1 },
        { "Wade",SKILLFARM,12,"Cold, but you're clean now.",TRIPCALM,4,"Somebody's boot is in the river now, with some of their foot's skin.",TRIPHURT,20 } } },
    { ONROAD,"A wagon is stuck in the mud with a piano on it. The woman on top is playing it anyway.", {
        { "Push",SKILLFARM,7,"It came out with a noise like a kiss. She paid you.",TRIPMONEY,3,"It rolled back and thought about it on somebody's leg.",TRIPHURT,25 },
        { "Sing along",SKILLMUSIC,9,"You did nine songs. Other people came and pushed.",TRIPFRIEND,1,"The horses left.",TRIPSTAND,-1 },
        { "Fix the wheel",SKILLSMITH,11,"She gave you one of the strings and some money.",TRIPMONEY,4,"Now it's a sled.",TRIPNONE,0 } } },
    { ONROAD,"Three men on the road want to know what's in the wagon. One of them has your cousin's hat.", {
        { "Show them the gun",SKILLSHOOT,11,"They remembered something they had to do.",TRIPTHING,6,"Theirs was bigger.",TRIPMONEY,-6 },
        { "Deal them in",SKILLCARDS,10,"You won the hat, and then the rest.",TRIPMONEY,7,"You lost the wagon cover, and then the good soup pot.",TRIPMONEY,-4 },
        { "Talk fast",SKILLTALK,12,"They thanked you. They're not sure what for.",TRIPNONE,0,"They let you finish and then took the food.",TRIPFOOD,-2 } } },
    { ONROAD|ONEMPTY,"There's a kid sitting on a trunk by the road, reading a map upside down.", {
        { "Turn it over",SKILLTALK,4,"The kid's going to Chicago to be a judge. You got a real handshake.",TRIPCALM,6,"The kid turned it back.",TRIPNONE,0 },
        { "Feed the kid",SKILLCOOK,6,"The kid's father caught up and wouldn't let go of your hand.",TRIPSTAND,4,"The kid ate everything. All of it.",TRIPFOOD,-2 },
        { "Play cards for the trunk",SKILLCARDS,14,"It's full of forks. Good forks.",TRIPMONEY,3,"You now owe a child money.",TRIPMONEY,-2 } } },
    { ONROAD|ONWOODS,"Rain. It's coming in sideways and then up.", {
        { "Make a roof",SKILLWOOD,8,"You slept dry and felt smart.",TRIPCALM,8,"It was a good roof for the horse.",TRIPCALM,-6 },
        { "Sew the wagon cover shut",SKILLSEW,8,"Not one drop.",TRIPSKILL,0,"You sewed somebody in.",TRIPCALM,-4 },
        { "Keep going",SKILLFARM,13,"You made two days in one.",TRIPSKIP,1,"The beans got wet and started growing.",TRIPFOOD,-1 } } },
    { ONWOODS,"Something big is breathing on the other side of the fire.", {
        { "Shoot at the sound",SKILLSHOOT,11,"It was dinner.",TRIPFOOD,2,"It was the horse. The horse is fine. The horse won't look at you.",TRIPCALM,-8 },
        { "Throw it the bacon",SKILLCOOK,7,"It took the bacon and stayed to guard you.",TRIPCALM,6,"It liked the bacon and then it liked the rest.",TRIPFOOD,-2 },
        { "Play the fiddle at it",SKILLMUSIC,10,"It listened to the whole thing. In the morning there were tracks as big as pans.",TRIPSTAND,3,"It has opinions about music.",TRIPHURT,35 } } },
    { ONWOODS,"There are bees in a hollow tree. You can smell the honey from here.", {
        { "Smoke them out",SKILLCOOK,9,"Forty pounds of honey and one sting.",TRIPMONEY,5,"The smoke made them faster.",TRIPHURT,15 },
        { "Cut the tree down",SKILLWOOD,10,"It fell the right way. You have honey and a table.",TRIPMONEY,6,"It fell the other way.",TRIPHURT,40 },
        { "Leave them alone",SKILLFARM,1,"They left you alone too.",TRIPCALM,5,"They left you alone too.",TRIPCALM,5 } } },
    { ONWOODS|ONRIVER,"A trapper has a fever and a very full cabin. He thinks you're his mother.", {
        { "Doctor him",SKILLDOCTOR,9,"He got better and gave you the furs. He still calls you Mother.",TRIPMONEY,8,"He got better by himself. Now you have it.",TRIPHURT,20 },
        { "Be his mother",SKILLTALK,8,"You told him he did fine. He slept, and in the morning he gave you something.",TRIPTHING,7,"He wanted to know why you left.",TRIPCALM,-8 },
        { "Make soup",SKILLCOOK,7,"He sat up. You've never been so proud of a carrot.",TRIPFRIEND,1,"He said it needed salt, and he was right.",TRIPFOOD,-1 } } },
    { ONWOODS,"You've passed this rock three times. It looks pleased.", {
        { "Follow the moss",SKILLFARM,9,"Moss knows.",TRIPSKIP,1,"Moss doesn't know.",TRIPFOOD,-1 },
        { "Climb a tree",SKILLWOOD,9,"You could see everything, even home.",TRIPCALM,7,"You could see everything, very quickly, on the way down.",TRIPHURT,35 },
        { "Sit down and argue",SKILLTALK,10,"Everybody agreed on a direction. It's a miracle.",TRIPFRIEND,1,"Now nobody's talking and you're still by the rock.",TRIPCALM,-6 } } },
    { ONRIVER,"The river is wider than it said it was.", {
        { "Build a raft",SKILLWOOD,11,"It floated like a door, because it was one.",TRIPSKIP,1,"It floated like a stove.",TRIPFOOD,-2 },
        { "Pay the ferryman in cards",SKILLCARDS,9,"Free ride, and he owes you one.",TRIPNONE,0,"You rowed. He sat.",TRIPCALM,-5 },
        { "Swim with a rope",SKILLFARM,12,"People will ask about this and you'll say it was nothing.",TRIPSTAND,3,"You're across. The rope isn't.",TRIPHURT,25 } } },
    { ONRIVER,"There's a steamboat on the bottom, and the water's low enough to see the name.", {
        { "Dive",SKILLFARM,12,"The cook's safe was still shut. Not anymore.",TRIPMONEY,12,"There's a catfish in there and it's the captain now.",TRIPHURT,35 },
        { "Fish for it with a hook",SKILLSMITH,11,"You pulled up something with a name on it.",TRIPTHING,0,"You pulled up a boot, and another boot. They don't match.",TRIPNONE,0 },
        { "Sell the story to a man in a suit",SKILLTALK,12,"He's coming back with a crane. You're going home with his money.",TRIPMONEY,8,"He was already here for it.",TRIPNONE,0 } } },
    { ONRIVER,"The catfish here are longer than the boat.", {
        { "Fish",SKILLCOOK,8,"You ate for two days and there was some left.",TRIPFOOD,2,"One of them is towing you.",TRIPSKIP,1 },
        { "Shoot at one",SKILLSHOOT,12,"You hit it. It took six people to be happy about it.",TRIPMONEY,4,"You hit the boat.",TRIPFOOD,-2 },
        { "Sit very still",SKILLMUSIC,4,"You could hear them thinking. It's mostly about mud.",TRIPCALM,9,"One of them came up and looked at you. You looked away first.",TRIPCALM,-3 } } },
    { ONEMPTY,"A door is banging in the wind. There's no wind.", {
        { "Go in",SKILLSHOOT,10,"It's a goat. The goat runs the place, and it's got good things.",TRIPTHING,4,"It's a goat. It wasn't happy.",TRIPHURT,25 },
        { "Fix the door",SKILLWOOD,7,"It stopped. You heard somebody say thanks. Everybody did.",TRIPCALM,5,"You fixed it shut, with your hammer inside.",TRIPNONE,0 },
        { "Say hello",SKILLTALK,9,"An old man came out. He's been waiting to tell somebody all of it.",TRIPSTAND,3,"Something said hello back, one second too early.",TRIPCALM,-10 } } },
    { ONEMPTY,"There's still a table set for six, with dust on the plates.", {
        { "Look under the floor",SKILLWOOD,10,"A jar of coins, and a note that says sorry.",TRIPMONEY,7,"There's no floor under the floor.",TRIPHURT,30 },
        { "Sit down and eat",SKILLCOOK,6,"You brought your own. It felt right.",TRIPCALM,8,"The chair remembered somebody else.",TRIPCALM,-4 },
        { "Take the plates",SKILLCARDS,8,"They're worth something in town.",TRIPMONEY,4,"You put them back. You're not sure why you had to run.",TRIPCALM,-7 } } },
    { ONEMPTY,"The church is empty but the clock's right.", {
        { "Climb up",SKILLSMITH,10,"Somebody's been winding it. They left you a bottle and a chair.",TRIPCALM,9,"The ladder was older than the clock.",TRIPHURT,35 },
        { "Read the names in the book",SKILLTALK,6,"One of them's in your family.",TRIPSTAND,2,"The last page is today.",TRIPCALM,-9 },
        { "Play the organ",SKILLMUSIC,11,"Something had been living in there. A lot of somethings, and they danced.",TRIPFRIEND,1,"It only knows one note, and you woke it up.",TRIPCALM,-4 } } },
    { ONLAIR|ONWOODS,"There are bones here. Some of them have buttons.", {
        { "Look closer",SKILLDOCTOR,9,"It's old. You learned how it hunts.",TRIPSKILL,0,"It's not old.",TRIPCALM,-10 },
        { "Bury them",SKILLFARM,5,"Somebody said something short. It was enough.",TRIPFRIEND,1,"There's more under them.",TRIPCALM,-6 },
        { "Follow the tracks",SKILLSHOOT,10,"You're close, and it doesn't know.",TRIPSKIP,1,"You're close, and it knows.",TRIPHURT,25 } } },
    { ONLAIR,"It left something on the path, on purpose.", {
        { "Go around",SKILLFARM,9,"You went through the thorns and came out behind it.",TRIPSKIP,1,"The thorns are its friends.",TRIPHURT,15 },
        { "Set your own trap",SKILLSMITH,11,"In the morning there was fur in it, and you slept better.",TRIPCALM,6,"In the morning your trap was on the wagon.",TRIPCALM,-8 },
        { "Sing loudly",SKILLMUSIC,8,"Something big went the other way for a while.",TRIPSKILL,0,"It's coming to see who's singing.",TRIPHURT,20 } } },
    { ONROAD|ONWOODS|ONEMPTY,"Two of your friends aren't speaking. It's about a spoon.", {
        { "Settle it",SKILLTALK,9,"They cried and then ate with the spoon, both of them.",TRIPFRIEND,1,"Now it's about you.",TRIPCALM,-8 },
        { "Make another spoon",SKILLWOOD,6,"It's a better spoon.",TRIPSKILL,0,"It's a worse spoon, and now they agree on something.",TRIPFRIEND,1 },
        { "Cook something without spoons",SKILLCOOK,7,"Ribs. Nobody said a word until they were gone.",TRIPCALM,7,"Soup was a mistake.",TRIPFOOD,-1 } } },
    { ONROAD,"A man is selling bottles off a wagon. He drank one and he's bald, but proud.", {
        { "Smell it",SKILLDOCTOR,8,"It's vinegar and a frog. You told people, and they thanked you.",TRIPSTAND,4,"You can't smell anything now. He says that's how you know it works.",TRIPCALM,-3 },
        { "Buy the frog",SKILLTALK,9,"It jumps when it rains. That's worth more than the bottles.",TRIPMONEY,3,"It's his partner.",TRIPNONE,0 },
        { "Play him for the wagon",SKILLCARDS,13,"You have a wagon. You sold it by lunch.",TRIPMONEY,10,"You have nine bottles.",TRIPMONEY,-3 } } },
    { ONROAD|ONRIVER,"A family's going the other way with everything they own. The grandmother is asking about work.", {
        { "Tell them about your town",SKILLTALK,6,"They're going to go have a look.",TRIPCOUPLE,0,"They'd already heard about it. That's why they're going this way.",TRIPSTAND,-1 },
        { "Feed them",SKILLCOOK,6,"The grandmother gave you a recipe and it's a good one.",TRIPSKILL,0,"There were eleven more behind the wagon.",TRIPFOOD,-2 },
        { "Mend the baby's coat",SKILLSEW,7,"It has pockets now. The baby put you in one, sort of.",TRIPCALM,8,"It has three arms now.",TRIPNONE,0 } } }
};
/* End comma spacing override */

#define PARTYMOST 3
struct trip { int spot[PARTYMOST],count,food,days,earned,done[TRIPROWS]; };
struct trip trip;

/* the best one at it on this trip, which might be you */
int trip_best(int skill) {
    int n,best=TOWNYOU,most=world.mind.skill[skill];
    for (n=0;n<trip.count;n++) { if (world.soul[trip.spot[n]].skill[skill]>most) { most=world.soul[trip.spot[n]].skill[skill];best=trip.spot[n]; } }
    return best;
}
int trip_skill(int who,int skill) { return who==TOWNYOU?world.mind.skill[skill]:world.soul[who].skill[skill]; }
int trip_odds(int skill,int hard) { int who=trip_best(skill);return keep_between(62-hard*3+trip_skill(who,skill)*4+(skill==SKILLSHOOT?your_things(THINGGUN)*8:0)+(who==TOWNYOU&&world.mind.stress>=70?-10:0),8,95); }
void trip_learn(int skill,int odds) { int who=trip_best(skill);if (who==TOWNYOU) { mind_learn(skill,odds); } else { learn(who,skill,odds); } }

/* what happened, and it really happens */
void trip_effect(struct game* g,char* text,int kind,int amount,int skill) {
    int n,k;
    switch (kind) {
        case TRIPMONEY: {
            k=town_dollars(abs_val(amount));if (k<1) { k=1; }
            if (amount<0) { k=smaller(k,bigger(g->money,0));if (k) { pay_town(g,k,"Lost on a trip"); } text_add(text," -$");text_add_int(text,k); }
            else { g->money+=k;town_pay(JOBSHOPKEEPERS,-k);book_add("Found on a trip",k);text_add(text," +$");text_add_int(text,k); }
            text_add(text,".");break;
        }
        case TRIPTHING: { n=new_thing(amount,0,RECYOU,rand_range(4,18));world_story(text," You have % now.",0,0,XTHING,pack_thing(n));break; }
        case TRIPHURT: {
            n=rand_range(0,trip.count);
            if (n==trip.count) { world.mind.hurt=bigger(world.mind.hurt,amount+20);text_add(text," You're hurt."); }
            else { k=rand_range(0,2);hurt_person(trip.spot[n],k==0?5:k==1?7:2,amount+15);text_add(text," ");add_resident(text,trip.spot[n]);text_add(text," is hurt.");feel_add(trip.spot[n],TOWNYOU,-3); }
            break;
        }
        case TRIPFOOD: { trip.food=bigger(trip.food+amount,0);text_add(text,amount<0?" You lost food.":" You have more food.");break; }
        case TRIPCALM: { mind_calm(amount*2);for (n=0;n<trip.count;n++) { world.soul[trip.spot[n]].stress=keep_between(world.soul[trip.spot[n]].stress-amount*2,0,100); } break; }
        case TRIPFRIEND: { if (trip.count) { n=trip.spot[rand_range(0,trip.count-1)];bond_add(n,1);text_add(text," +1 bond with ");add_resident(text,n);text_add(text,"."); } mind_calm(4);break; }
        case TRIPSKIP: { trip.days--;text_add(text," You saved a day.");trip.food++;break; }
        case TRIPSTAND: { standing_add(amount);break; }
        case TRIPSKILL: { trip_learn(skill,100);trip_learn(skill,100);text_add(text," Somebody got better at ");add_what(text,XSKILL,skill);text_add(text,".");break; }
        case TRIPCOUPLE: { new_couple(g->year,1);text_add(text," A new family moved to town.");break; }
    }
}

const char* trip_title(int where) { return where==ONEMPTY?"The empty town":where==ONLAIR?"Where it lives":where==ONRIVER?"Down the river":where==ONWOODS?"In the woods":"On the road"; }
/* option texts say who'd do it and how likely it is */
void trip_option(char* text,const char* what,int skill,int hard) {
    int who=trip_best(skill);
    copy_string(text,what);text_add(text," (");
    if (who==TOWNYOU) { text_add(text,"you"); } else { text_add(text,person_first(&town.who[who].person,town.who[who].name)); }
    text_add(text,", ");text_add_int(text,trip_odds(skill,hard));text_add(text,"%)");
}
void trip_status(char* text) { text_add(text," Food for ");text_add_int(text,trip.food);text_add(text,trip.food==1?" more day.":" more days."); }

/* one day. so_far is what happened yesterday, and comes back with what happened today */
void trip_day(struct game* g,int where,char* so_far,int first,int* ans) {
    struct event_info e;
    char text[EVENTTEXTLEN],labels[3][100];
    const char* options[3];
    int n,k,pick,row,tries;
    for (row=rand_range(0,TRIPROWS-1),tries=0;tries<TRIPROWS&&(trip.done[row]||!(trip_table[row].where&where));tries++) { row=(row+1)%TRIPROWS; }
    if (tries==TRIPROWS) { return; }
    trip.done[row]=1;
    for (n=0;n<3;n++) { trip_option(labels[n],trip_table[row].choice[n].text,trip_table[row].choice[n].skill,trip_table[row].choice[n].hard);options[n]=labels[n]; }
    copy_string(text,so_far);if (text[0]) { text_add(text,"\n\n"); }
    text_add(text,trip_table[row].text);trip_status(text);
    town_event(&e,trip_title(where),YELLOW);if (!first) { outcome_more(); }
    pick=show_event(&e,text,options,3,ans)-1;
    k=rand_range(1,100)<=trip_odds(trip_table[row].choice[pick].skill,trip_table[row].choice[pick].hard);
    copy_string(so_far,k?trip_table[row].choice[pick].win:trip_table[row].choice[pick].lose);
    trip_learn(trip_table[row].choice[pick].skill,k?35:60);
    if (k) { trip_effect(g,so_far,trip_table[row].choice[pick].win_kind,trip_table[row].choice[pick].win_n,trip_table[row].choice[pick].skill); }
    else { trip_effect(g,so_far,trip_table[row].choice[pick].lose_kind,trip_table[row].choice[pick].lose_n,trip_table[row].choice[pick].skill); }
}

/* somebody who used to live in your town and went there, or 0. alive is 1 when they have to answer the door */
int trip_old_friend(int place,int alive) {
    int n,list[RECORDS],count=0;
    for (n=2;n<RECORDS;n++) { if (world.rec[n].used&&world.rec[n].went==place+1&&(!alive||world.now-world.rec[n].person.born<82)) { list[count++]=n; } }
    return count?list[rand_range(0,count-1)]:0;
}

void trip_town(struct game* g,int place,char* so_far,int* ans) {
    struct event_info e;
    char text[EVENTTEXTLEN],labels[3][100],line[400];
    const char* options[3];
    int pick,old=trip_old_friend(place,1),bell=world.bell==place,pay,odds;
    struct near *t=&world.near[place];
    world.mind.seen|=1<<place;
    copy_string(text,so_far);text_add(text,"\n\nThis is ");text_add(text,near_name(place));text_add(text,". ");text_add_int(text,t->people);text_add(text," people. ");
    if (t->feel[NEARHOME]<=-30) { text_add(text,"They know where you're from and they moved their chairs inside. "); }
    if (old) { world_story(text,"@ lives here now, since ",old,0,XNOTHING,0);text_add_int(text,world.rec[old].gone);text_add(text,". "); }
    if (bell) { text_add(text,"Your bell is up there. You'd know it anywhere. "); }
    trip_option(labels[0],"Sell things in the square",SKILLTALK,9);
    if (bell) { trip_option(labels[1],"Take the bell home",SKILLSMITH,13); } else { trip_option(labels[1],"Play cards with the mayor",SKILLCARDS,10); }
    trip_option(labels[2],old?"Find your old neighbor and eat with them":"Cook for the whole street",SKILLCOOK,old?3:7);
    options[0]=labels[0];options[1]=labels[1];options[2]=labels[2];
    town_event(&e,"A town you don't know",GOLD);outcome_more();
    pick=show_event(&e,text,options,3,ans);line[0]='\0';
    odds=trip_odds(pick==1?SKILLTALK:pick==2?(bell?SKILLSMITH:SKILLCARDS):SKILLCOOK,pick==1?9:pick==2?(bell?13:10):old?3:7);
    trip_learn(pick==1?SKILLTALK:pick==2?(bell?SKILLSMITH:SKILLCARDS):SKILLCOOK,60);
    if (rand_range(1,100)<=odds) {
        if (pick==1) {
            pay=bigger(town_dollars(4+smaller(t->people/250,8)),2);g->money+=pay;town_pay(JOBSHOPKEEPERS,-pay);book_add("Sold things in another town",pay);near_feel(place,NEARHOME,8);
            text_add(line,"You sold everything but the horse, and there was an offer on the horse. +$");text_add_int(line,pay);text_add(line,".");
        } else if (pick==2&&bell) { world.bell=NEARHOME;near_tell(NEWSBELLBACK,place,NEARHOME);near_feel(place,NEARHOME,-25);standing_add(15);text_add(line,"You took it apart and put it in nine flour sacks. It's home. The preacher kissed it, and then you.");deed_add(DEEDTRIP,RECYOU,0,t->name); }
        else if (pick==2) { near_feel(place,NEARHOME,12);standing_add(3);trip_effect(g,line,TRIPMONEY,6,0);text_add(line," The mayor laughed the whole time. That's rarer than money."); }
        else if (old) {
            world_story(line,"@ cried into the potatoes and wanted to hear everything. You told it until the lamp went out.",old,0,XNOTHING,0);mind_calm(25);mind_need(NEEDCOMPANY,30);near_feel(place,NEARHOME,15);
            text_add(line," ");text_add(line,near_name(place));text_add(line," likes your town better now.");
        } else { near_feel(place,NEARHOME,30);standing_add(4);text_add(line,"They brought chairs, and then other chairs. ");text_add(line,near_name(place));text_add(line," likes your town a lot better now."); }
        remember_home(line,GOLD);
    } else {
        if (pick==2&&bell) { near_feel(place,NEARHOME,-20);world.mind.hurt=bigger(world.mind.hurt,40);text_add(line,"It rang. You were under it at the time. You can still hear it in one ear."); }
        else if (pick==1) { text_add(line,"They already have one of those. All of those."); }
        else if (pick==2) { trip_effect(g,line,TRIPMONEY,-5,0);text_add(line," The mayor cheats, and the sheriff's his sister."); }
        else { near_feel(place,NEARHOME,-5);text_add(line,"The stew got away from you. They'll remember it as weather."); }
        remember_home(line,ORANGE);
    }
}

void trip_ruin(struct game* g,int place,char* so_far,int* ans) {
    struct event_info e;
    char text[EVENTTEXTLEN],labels[3][100],line[400];
    const char* options[3];
    int pick,old=trip_old_friend(place,0),n,win;
    copy_string(text,so_far);text_add(text,"\n\nThis was ");text_add(text,near_name(place));text_add(text,". It started in ");text_add_int(text,world.near[place].since);text_add(text," and the last ones left in ");text_add_int(text,world.near[place].gone);text_add(text,". The sign's still up, and somebody planted flowers under it. ");
    if (old) { world_story(text,"The name on one of the houses is @, from your town.",old,0,XNOTHING,0); }
    trip_option(labels[0],old?"Look in the house":"Look in the biggest house",SKILLWOOD,8);trip_option(labels[1],"Open the bank with a hammer",SKILLSMITH,12);trip_option(labels[2],"Sit on the steps and listen",SKILLMUSIC,3);
    options[0]=labels[0];options[1]=labels[1];options[2]=labels[2];
    town_event(&e,"The empty town",GRAY);outcome_more();
    pick=show_event(&e,text,options,3,ans);line[0]='\0';
    win=rand_range(1,100)<=trip_odds(pick==1?SKILLWOOD:pick==2?SKILLSMITH:SKILLMUSIC,pick==1?8:pick==2?12:3);
    if (win&&pick==1) {
        n=new_thing(rand_range(0,THINGKINDS-2),old,RECYOU,rand_range(8,20));
        world_story(line,old?"It was under the bed in a blanket. @ made it, and somebody wrote the name inside. You have % now.":"It was under the bed in a blanket. You have % now.",old,0,XTHING,pack_thing(n));deed_add(DEEDFOUND,RECYOU,0,pack_thing(n));
    } else if (win&&pick==2) { trip_effect(g,line,TRIPMONEY,14,0);text_add(line," There was a note in it from the banker, and it wasn't an apology."); }
    else if (win) { mind_calm(35);mind_need(NEEDQUIET,40);mind_learn(SKILLMUSIC,100);text_add(line,"You could almost hear the store and the kids and somebody yelling at a goose. You went home and were nicer to people."); }
    else if (pick==3) { mind_need(NEEDQUIET,25);text_add(line,"It's just quiet. That's something too."); }
    else { world.mind.hurt=bigger(world.mind.hurt,35);text_add(line,pick==1?"The stairs were waiting for somebody. You're hurt.":"The hammer came back. You're hurt."); }
    remember_home(line,win?GOLD:ORANGE);
}

/* three good ones before three bad ones */
void trip_hunt(struct game* g,int n,char* so_far,int* ans) {
    struct event_info e;
    char text[EVENTTEXTLEN],labels[3][100],line[400];
    const char* options[3];
    int good=0,bad=0,round,pick,skill,hard=10+world.beast[n].size*2+world.beast[n].kills,k;
    hard=smaller(hard,22);
    for (round=0;good<3&&bad<3;round++) {
        copy_string(text,so_far);text_add(text,"\n\n");
        if (!round) { world_story(text,"There it is. % is bigger than they said, and they said big. ",0,0,XBEAST,pack_beast(n)); }
        text_add(text,"You: ");text_add_int(text,good);text_add(text," of 3. It: ");text_add_int(text,bad);text_add(text," of 3.");
        trip_option(labels[0],"Shoot",SKILLSHOOT,hard);trip_option(labels[1],"Drop a tree on it",SKILLWOOD,hard+1);trip_option(labels[2],"Put supper in a trap",SKILLCOOK,hard+1);
        options[0]=labels[0];options[1]=labels[1];options[2]=labels[2];
        town_event(&e,"Where it lives",RED);outcome_more();
        pick=show_event(&e,text,options,3,ans);skill=pick==1?SKILLSHOOT:pick==2?SKILLWOOD:SKILLCOOK;
        if (rand_range(1,100)<=trip_odds(skill,hard+(pick>1))) { good++;copy_string(so_far,pick==1?"You heard it hit, and then you heard what it thought about that.":pick==2?"The tree landed on most of it.":"It put its foot in the pot, and the pot shut."); }
        else { bad++;copy_string(so_far,pick==1?"It moved. Things that size shouldn't be able to do that.":pick==2?"You have a clearing now.":"It ate supper and it liked it.");trip_effect(g,so_far,TRIPHURT,rand_range(15,45),0); }
        trip_learn(skill,45);
    }
    line[0]='\0';
    if (good==3) {
        world_story(line,"You got %. You carried it home on two wagons, and people walked next to it the whole way.",0,0,XBEAST,pack_beast(n));
        beast_dies(n,RECYOU,NOBODY);k=new_thing(THINGRUG,RECYOU,RECYOU,10+world.beast[n].kills*3);world_story(line," You have % now.",0,0,XTHING,pack_thing(k));
        standing_add(18);mind_need(NEEDWORK,30);remember_home(line,GOLD);
    } else { world.beast[n].size=smaller(world.beast[n].size+1,5);standing_add(-2);world_story(line,"% watched you go. It didn't even follow. It knows you'll tell people.",0,0,XBEAST,pack_beast(n));remember_home(line,RED); }
}

/* sort: 0 a town with people in it, 1 an empty one, 2 an animal */
void trip_go(struct game* g,int sort,int which,int* ans) {
    int day,where,days=2,n;
    char so_far[400],line[300];
    trip.food=4;trip.days=days;trip.earned=0;for (n=0;n<TRIPROWS;n++) { trip.done[n]=0; }
    if (trip_skill(trip_best(SKILLCOOK),SKILLCOOK)>=8) { trip.food++; }
    world.mind.trips++;mind_need(NEEDQUIET,10);if (trip.count) { mind_need(NEEDCOMPANY,trip.count*8); }
    so_far[0]='\0';
    for (day=0;day<trip.days&&trip.food>0;day++) {
        where=sort==2?(day?ONLAIR:ONWOODS):sort==1&&day?ONEMPTY:rand_range(0,2)==0?ONRIVER:rand_range(0,1)?ONWOODS:ONROAD;
        trip_day(g,where,so_far,!day,ans);trip.food--;
    }
    for (n=0;n<trip.count;n++) { feel_add(trip.spot[n],TOWNYOU,10);soul_memory(trip.spot[n],MEMTRIP,RECYOU,30);if (rand_range(1,100)<=45) { bond_add(trip.spot[n],1); } }
    if (trip.food<=0) {
        copy_string(line,so_far);text_add(line," You ate the last bean, looked at each other and turned around.");remember_home(line,ORANGE);return;
    }
    if (sort==0) { trip_town(g,which,so_far,ans); } else if (sort==1) { trip_ruin(g,which,so_far,ans); } else { trip_hunt(g,which,so_far,ans); }
    if (sort<2) { deed_add(DEEDTRIP,RECYOU,trip.count?world.soul[trip.spot[0]].rec:0,world.near[which].name); }
}

/* ═══ divorce ═══════════════════════════════════════════════════════════ */

/*
When it's really over with your wife. It depends on your church: Lutherans, Reformed and Baptists can go see the judge.
Catholics and Anglicans can't, so they get a wall down the middle of the bedroom, a letter to Rome, or a new church.
*/

/* she lives on, somewhere else, and she's still the kids' mother */
void marriage_ends(struct game* g) {
    int i=house.partner,book=life.town[i].book;
    kin.who[kin.self].spouse=0;
    if (book) { kin.who[book].spouse=0;kin.who[book].live=LIVEFAR;kin.who[book].bond=1;kin_log(g->year,ORANGE,"@ and # got divorced.",kin.self,book,0); }
    life.widowed=0;life.trust=0;house.married=house.bond=0;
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
        half=bigger(g->money,0)/4;text_add(text,"The judge does it for a fee, and she gets a quarter of what's in the box. The kids stay on the farm and see her on Sundays.");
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
        text_add(text,"Then you both went to see ");text_add(text,world.your_sect?creed_table[creed].preacher:"the preacher at your family's church");if (world.your_sect) { text_add(text," "); add_record(text,world.sect[world.your_sect-1].preacher); }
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

/* ═══ visits about the other towns ══════════════════════════════════════ */

/* What the other towns and the buildings in this one do to you */

int town_friends(int year) {
    int n,count=0;
    for (n=0;n<TOWNSPOTS;n++) { count+=town.who[n].used&&town.who[n].bond>=3&&resident_age(n,year)>=16; }
    return count;
}

int bell_gone(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "","Go get it tonight","Ring a cowbell instead" };
    char text[300],money[60];
    int n,pick,cost=bigger(3,town_dollars(9)),friends=town_friends(g->year),thief=-1,away=world.bell!=NEARHOME;
    if (away) { thief=world.bell; }
    else for (n=1;n<NEARS;n++) { if (near_here(n)&&world.near[n].feel[NEARHOME]<=-15&&(thief<0||world.near[n].feel[NEARHOME]<world.near[thief].feel[NEARHOME])) { thief=n; } }
    if (thief<0) { return 0; }
    text[0]='\0';near_story(text,away?"Your bell still hangs in @. They ring it extra on Sundays, facing this way. The preacher here has been hitting a pan.":"The church bell is gone. It weighs more than a horse, and somebody took it down without a sound. There's mud on the steps, and it's the color of @.",thief,-1);
    copy_string(money,"Pay for a new one $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"The bell is gone",ORANGE);
    if (!away) { near_tell(NEWSBELL,thief,NEARHOME); }
    pick=show_event(&e,text,options,3,ans);text[0]='\0';
    if (pick==1&&g->money<cost) { world.bell=thief;remember_home("You can't pay for a bell. The preacher hits a pan on Sundays now.",GRAY);return 1; }
    if (pick==1) { pay_town(g,cost,"A church bell");world.bell=NEARHOME;standing_add(9);remember_home("The new bell has your name on the inside, where only the bats can read it.",GREEN); }
    else if (pick==2&&rand_range(1,100)<=38+smaller(friends,6)*6) {
        world.bell=NEARHOME;standing_add(14);near_feel(thief,NEARHOME,-20);near_tell(NEWSBELLBACK,thief,NEARHOME);
        near_story(text,"You drove to @ with six men and no lamp and came home with the bell. And a door. Nobody knows why there's a door.",thief,-1);remember_home(text,GOLD);
    } else if (pick==2) { world.bell=thief;labor.bonus-=3;near_feel(thief,NEARHOME,-10);near_story(text,"You got as far as the steeple in @. Then the bell rang. You walked home without the wagon. -3% harvest.",thief,-1);remember_home(text,RED); }
    else { world.bell=thief;standing_add(-2);near_story(text,"On a quiet Sunday you can hear your bell, all the way from @.",thief,-1);remember_home(text,GRAY); }
    return 1;
}

int county_seat(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "","Tell the county why it should be here (-4% harvest)","Stay out of it" };
    char text[300];
    int home=world.seat==NEARHOME,other=home?pick_near(-1):world.seat,pick,odds=30+town.standing/4;
    if (other<0||g->year<1805) { return 0; }
    text[0]='\0';
    near_story(text,home?"@ wants the county seat. That's the courthouse, the judge, the jail and everybody who has to buy lunch near them. They say they'll come and get it.":"The county seat is in @. The judge, the land office and all the lunches. Land would be worth more here if it was here. There's one night watchman and he's deaf.",other,-1);
    options[0]=home?"Sleep in the courthouse with a frying pan":"Go at night and bring the desks home";
    town_event(&e,"The county seat",GOLD);
    pick=show_event(&e,text,options,3,ans);text[0]='\0';
    if (pick==2) { labor.bonus-=4;odds+=gene_sum(&life.self,GENEWITS)*6; }
    if (pick==3) { odds=home?55:4; }
    if (rand_range(1,100)<=odds) {
        if (!home) { near_tell(NEWSSEAT,NEARHOME,other);world.seat=NEARHOME; }
        near_feel(other,NEARHOME,-35);standing_add(pick==3?0:11);
        near_story(text,home?"Nobody got the desks. @ says it never wanted them.":"The county seat is here now. So are 14 desks, a flag and one judge who was asleep in a chair. Land is worth more.",other,-1);remember_home(text,GREEN);
    } else {
        if (home) { near_tell(NEWSSEAT,other,NEARHOME);world.seat=other; } else { near_feel(other,NEARHOME,-15); }
        near_story(text,home?"@ got it. They waved from the wagons. Land here is worth a little less.":"The desks are still in @. The watchman isn't deaf.",other,-1);remember_home(text,ORANGE);
    }
    return 1;
}

int ball_game(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "Swing at everything","Wait for a good one","Bunt and run like a chicken" };
    const char* pitch[4]={ "Their pitcher has one eye and it's looking at you.","Their pitcher spit on the ball, and then the umpire did.","Their pitcher is somebody's grandmother. She's struck out nine.","Their pitcher keeps the ball behind his back and won't say which hand." };
    char text[400];
    int other=pick_near(-1),round,ours=rand_range(8,16),theirs=rand_range(9,18),pick,good=gene_sum(&life.self,GENEMUSCLE)*4;
    if (other<0||g->year<1867||farmer_age(g->year)>50) { return 0; }
    for (round=1;round<=3;round++) {
        text[0]='\0';near_story(text,"You're playing @. The score is ",other,-1);text_add_int(text,ours);text_add(text," to ");text_add_int(text,theirs);
        text_add(text,round==1?" and it's your turn to hit. ":round==2?". You're up again. ":". Last inning. The whole town is standing on the fence. ");text_add(text,pitch[rand_range(0,3)]);
        town_event(&e,"The ball game",GREEN);if (round>1) { outcome_more(); } /* one outcome at the end, not one for every pitch */
        pick=show_event(&e,text,options,3,ans);
        if (pick==1) { ours+=rand_range(1,100)<=30+good?rand_range(3,6):0; }
        else if (pick==2) { ours+=rand_range(1,100)<=58?rand_range(1,3):0; }
        else { ours+=rand_range(1,100)<=48+hidden_sum(&life.self,HIDROAM)*3?rand_range(1,4):0; }
        theirs+=rand_range(0,3);
    }
    text[0]='\0';
    if (ours>theirs) { standing_add(9);life.self.mood=smaller(100,life.self.mood+15);near_story(text,"You beat @! ",other,-1); }
    else if (ours==theirs) { standing_add(2);near_story(text,"It was a tie with @, because the cow ate the ball. ",other,-1); }
    else { standing_add(1);near_story(text,"@ won. ",other,-1); }
    text_add_int(text,ours);text_add(text," to ");text_add_int(text,theirs);text_add(text,". People will tell you about it for the rest of your life.");
    near_feel(other,NEARHOME,ours>theirs?-8:5);remember_home(text,ours>theirs?GOLD:WHITE);
    return 1;
}

int town_dying(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "","Bring the wagons home full of lumber","Say goodbye" };
    char text[300],money[60];
    int n,at=-1,pick,cost=bigger(2,town_dollars(6)),pay;
    for (n=1;n<NEARS;n++) { if (near_here(n)&&world.near[n].people<70&&g->year-world.near[n].since>25) { at=n; } }
    if (at<0) { return 0; }
    text[0]='\0';near_story(text,"There are ",at,-1);text_add_int(text,world.near[at].people);near_story(text," people left in @. The store's closed and somebody's goat is running the post office. They want to know if your town has room.",at,-1);
    copy_string(money,"Help two families move here $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"A town is dying",GRAY);
    pick=show_event(&e,text,options,3,ans);text[0]='\0';
    if (pick==1&&cant_pay(g,cost)) { return 1; }
    if (pick==1&&g->money>=cost) {
        pay_town(g,cost,"Helped families move");standing_add(10);new_couple(g->year,1);new_couple(g->year,0);
        near_story(text,"Two families came with everything they had, and one door. @ is mostly quiet now.",at,-1);remember_home(text,GREEN);
        world.near[at].people=bigger(world.near[at].people-20,1);
    } else if (pick==2) {
        pay=bigger(1,town_dollars(3));g->money+=pay;town_pay(JOBLUMBERJACKS,-pay);book_add("Lumber from an empty town",pay);standing_add(-2);world.near[at].people=world.near[at].people*3/4;
        near_story(text,"Some of the houses in @ weren't as empty as they looked. You put those back.",at,-1);remember_home(text,ORANGE);
    } else { near_story(text,"You shook everybody's hand in @. It didn't take long.",at,-1);remember_home(text,GRAY); }
    return 1;
}

int road_between(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "","Send your crew with shovels (-4% harvest)","The mud is fine" };
    char text[300],money[60];
    int n,at=-1,pick,cost=bigger(4,town_dollars(14));
    for (n=1;n<NEARS;n++) { if (near_here(n)&&!world.near[n].road&&world.near[n].feel[NEARHOME]>=0&&(at<0||world.near[n].people>world.near[at].people)) { at=n; } }
    if (at<0) { return 0; }
    text[0]='\0';near_story(text,"The road to @ is a line of holes that know each other. ",at,-1);text_add(text,town_men[world.near[at].first]);text_add(text," ");text_add(text,surnames[world.near[at].family]);text_add(text," runs the place, and says they'll do their half if you do yours. Land is worth more on a real road.");
    copy_string(money,"Pay for your half $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"A road to the next town",YELLOW);
    pick=show_event(&e,text,options,3,ans);text[0]='\0';
    if (pick==1&&cant_pay(g,cost)) { return 1; }
    if ((pick==1&&g->money>=cost)||pick==2) {
        if (pick==1) { pay_town(g,cost,"Half a road"); } else { labor.bonus-=4; }
        world.near[at].road=1;near_feel(at,NEARHOME,30);near_tell(NEWSROAD,NEARHOME,at);standing_add(7);
        near_story(text,"The halves met in the middle, almost. There's a small jump. Land here is worth 2% more.",at,-1);remember_home(text,GREEN);
    } else { near_feel(at,NEARHOME,-10);near_story(text,"@ did their half anyway. It stops in the grass and points at you.",at,-1);remember_home(text,GRAY); }
    return 1;
}

int fire_night(int* ans) {
    struct event_info e;
    const char* options[3]={ "Start a line of buckets (-2% harvest)","Pull down the house next to it","Watch from the hill" };
    char text[300];
    int n,pick,count,owner;
    n=any_building();if (n<0) { return 0; }
    owner=world.plot[n].owner;text[0]='\0';
    if (plot_kind(n)==PLOTHOUSE) { world_story(text,owner?"@'s house is on fire. ":"The empty house is on fire. ",owner,0,XNOTHING,0); }
    else { plot_name(text,n);text_add(text," is on fire. "); }
    text_add(text,weather.rain[home_area()]<85?"It hasn't rained in weeks and everything else is made of wood.":"The wind can't make up its mind.");text_add(text," Everybody's in the street in their underwear, looking at you.");
    town_event(&e,"Fire in town",RED);
    pick=show_event(&e,text,options,3,ans);
    if (pick==1) { labor.bonus-=2;standing_add(8); }
    if (pick==2) { standing_add(rand_range(0,1)?5:-6); }
    if (pick==3) { standing_add(-7); }
    count=plots_burn(n,pick==1?70:pick==2?50:0);if (count>0&&count<5) { deed_add(count==1?DEEDBURNED:DEEDBURNEDFEW,owner,0,-1); }
    if (pick<3&&spot_of(owner)!=NOBODY) { bond_add(spot_of(owner),2); }
    text[0]='\0';text_add_int(text,count);text_add(text,count==1?" building burned. ":" buildings burned. ");
    text_add(text,pick==1?"Your arms don't work, and the pump is a hero.":pick==2?"The house you pulled down turned out to be fine. It was the wrong side. You bought the pie.":"You could see everything from up there. They could see you too.");
    remember_home(text,count==1?GREEN:ORANGE);
    return 1;
}

int shop_broke(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "","Buy them supper and listen","Take the shelves off their hands","Wish them luck" };
    char text[400],money[60];
    int n,k,i,pick,cost;
    struct building *p=NULL;
    for (k=0,n=rand_range(0,PLOTS-1);k<PLOTS;k++) { n=(n+1)%PLOTS;if (world.plot[n].used&&world.plot[n].closed&&plot_table[plot_kind(n)].shop&&spot_of(world.plot[n].ran)!=NOBODY) { p=&world.plot[n];break; } }
    if (p==NULL) { return 0; }
    i=spot_of(p->ran);cost=shop_price(p);
    text[0]='\0';world_story(text,"@ is sitting on the step of ",p->ran,0,XNOTHING,0);add_plot(text,pack_plot(n));text_add(text," under the FOR SALE sign. ");
    if (g->year-p->closed>=2) { text_add(text,"It's been up since ");text_add_int(text,p->closed);text_add(text," and a bird lives in the O. "); }
    text_add(text,"\"I painted that sign myself,\" they say. \"It's the best work I ever did in there.\"");
    copy_string(money,"Buy it and keep them on $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"A shop went broke",YELLOW);
    pick=show_event(&e,text,options,4,ans);
    if (pick==1&&cant_pay(g,cost)) { return 1; }
    if (pick==1) {
        pay_town(g,cost,"A shop");sell_shop(n,i,g->year);p->yours=1;bond_add(i,2);standing_add(4);
        remember_home("The sign's down and the door's open. In a good year it pays you a little, and in a bad year you get a free hat.",GREEN);
    } else if (pick==2) { bond_add(i,2);world.soul[i].stress=bigger(world.soul[i].stress-25,0);remember_home("They talked about shelves until midnight. Then they slept, for the first time since the sign.",GREEN); }
    else if (pick==3) { labor.bonus+=1;bond_add(i,-1);remember_home("Good shelves. The tools fit on them. +1% harvest.",ORANGE); }
    else { remember_home("They waved. The bird waved.",GRAY); }
    return 1;
}
/* what your part of the shops makes */
void shop_pay(struct game* g) {
    int n,pay,sum=0;
    for (n=0;n<PLOTS;n++) { if (world.plot[n].used&&world.plot[n].yours&&!world.plot[n].closed&&world.plot[n].cash>=15) { pay=bigger(1,town_dollars(rand_range(1,2)));world.plot[n].cash-=2;sum+=pay; } }
    if (sum) { g->money+=sum;town_pay(JOBSHOPKEEPERS,-sum);book_add("Your part of a shop",sum); }
}

int near_visits(struct game* g,int* ans) {
    int first=rand_range(0,6),n,got=0;
    for (n=0;n<3&&!got;n++) {
        switch ((first+n)%7) {
            case 0: { got=bell_gone(g,ans);break; }
            case 1: { got=county_seat(g,ans);break; }
            case 2: { got=ball_game(g,ans);break; }
            case 3: { got=town_dying(g,ans);break; }
            case 4: { got=road_between(g,ans);break; }
            case 5: { got=fire_night(ans);break; }
            default: { got=shop_broke(g,ans); }
        }
    }
    return got;
}

/* ═══ visits about church and where you're from ═════════════════════════ */

/* Churches, songs, holidays and somebody who wants to hit you */

int church_asks(int* ans) {
    struct event_info e;
    const char* options[3]={ "Join them","Stay where you are","Tell them which rule is wrong" };
    char text[EVENTTEXTLEN],line[300];
    int n,k,at=-1,lead,pick;
    for (n=0;n<SECTS;n++) { if (sect_here(n)&&world.your_sect!=n+1&&spot_of(world.sect[n].preacher)!=NOBODY&&(at<0||rand_range(0,1))) { at=n; } }
    if (at<0) { return 0; }
    lead=spot_of(world.sect[at].preacher);
    text[0]='\0';world_story(text,"@ stopped by about ",rec_of(lead),0,XNOTHING,0);add_the_sect(text,at);text_add(text,". There are ");text_add_int(text,sect_members(at));text_add(text," of them and they have three rules. ");
    for (k=0;k<TENETS;k++) { text_add(text,tenet_table[world.sect[at].tenet[k]].text);text_add(text,". "); }
    if (world.your_sect) { text_add(text,"You're with ");add_the_sect(text,world.your_sect-1);text_add(text,"."); }
    town_event(&e,"Somebody from church",GOLD);
    pick=show_event(&e,text,options,3,ans);line[0]='\0';
    if (pick==1) {
        for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&world.soul[n].faith) { bond_add(n,world.soul[n].faith==at+1?1:world.your_sect&&world.soul[n].faith==world.your_sect?-1:0); } }
        world.your_sect=at+1;life.self.mood=smaller(100,life.self.mood+8);
        text_add(line,"You're in. Everybody in ");add_the_sect(line,at);text_add(line," likes you a little more, and you know where to sit.");deed_add(DEEDCONVERT,RECYOU,0,pack_sect(at));
        remember_home(line,GREEN);
    } else if (pick==3) {
        if (rand_range(1,100)<=30+gene_sum(&life.self,GENEWITS)*8) {
            k=rand_range(0,TENETS-1);n=world.sect[at].tenet[k];world.sect[at].tenet[k]=rand_range(k*7,smaller(k*7+6,TENETKINDS-1));bond_add(lead,1);
            text_add(line,"You talked until dark, and they crossed out \"");text_add(line,tenet_table[n].text);text_add(line,"\". Now it's \"");text_add(line,tenet_table[world.sect[at].tenet[k]].text);text_add(line,"\".");
            remember_home(line,GOLD);
        } else { bond_add(lead,-2);remember_home("They're going to pray for you, by name, on Sunday, slowly.",ORANGE); }
    } else { bond_add(lead,-1);remember_home("They left you a small book. The dog has it.",GRAY); }
    return 1;
}

int song_about(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "Sing it with them","","Write one back" };
    char text[EVENTTEXTLEN],money[60];
    int n,at=-1,i,pick,cost=bigger(1,town_dollars(2));
    struct song *s;
    for (n=0;n<SONGS;n++) { if (world.song[n].used&&world.song[n].known>=20&&(at<0||world.song[n].a==RECYOU||rand_range(0,3)==0)) { at=n; } }
    if (at<0) { return 0; }
    s=&world.song[at];i=spot_of(s->writer);
    text[0]='\0';text_add(text,"They're singing at the store. It's \"");song_title(text,s);text_add(text,"\". ");text_add(text,song_starts[s->tune]);text_add(text," It's about ");text_add_int(text,s->about);text_add(text,": ");copied_deed(text,s->kind,s->a,s->b,s->x);
    copy_string(money,"Buy the singer a drink $");text_add_int(money,cost);options[1]=money;
    town_event(&e,"A song at the store",CYAN);
    pick=show_event(&e,text,options,3,ans);
    if (pick==2&&cant_pay(g,cost)) { return 1; }
    if (pick==1) { standing_add(4);s->known=smaller(s->known+10,100);life.self.mood=smaller(100,life.self.mood+8);remember_home("You knew more of the words than you thought. People moved over on the bench.",GREEN); }
    else if (pick==2&&g->money>=cost) { pay_town(g,cost,"A drink for the singer");standing_add(3);if (i!=NOBODY) { bond_add(i,2); } remember_home("They did all eleven verses at you, with eye contact.",GREEN); }
    else if (rand_range(1,100)<=35+gene_sum(&life.self,GENEWITS)*7) { standing_add(8);s->known=bigger(s->known-25,1);remember_home("Yours has a dance. Nobody's singing the other one anymore.",GOLD); }
    else { standing_add(-3);remember_home("You rhymed 'orange' with 'porridge' and somebody left.",ORANGE); }
    return 1;
}

int feast_day(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "Go, and stay late (-3% harvest)","","Plow. It's a dry day" };
    char text[EVENTTEXTLEN],money[60],name[60];
    int n,at=-1,pick,cost=bigger(1,town_dollars(3));
    struct feast *f;
    for (n=0;n<FEASTS;n++) { if (world.feast[n].used&&!world.feast[n].gone&&(at<0||rand_range(0,1))) { at=n; } }
    if (at<0) { return 0; }
    f=&world.feast[at];name[0]='\0';add_feast_name(name,f->name);
    text[0]='\0';text_add(text,"It's ");text_add(text,name);text_add(text,". The town does it every ");text_add(text,month_names[f->month]);text_add(text,", because of ");text_add_int(text,f->about);text_add(text,": ");copied_deed(text,f->kind,f->a,f->b,f->x);
    text_add(text,f->size>=60?" Everybody goes, in costumes. ":f->size>=30?" Most people go. ":" There are nine people and a drum. ");text_add(text,"Everybody eats ");text_add_char(text,(char)(thing_name(f->food)[0]+32));text_add(text,thing_name(f->food)+1);text_add(text," until you can't.");
    copy_string(money,"Bring enough for everybody $");text_add_int(money,cost);options[1]=money;
    town_event(&e,"A town holiday",MAGENTA);
    pick=show_event(&e,text,options,3,ans);
    if (pick==2&&cant_pay(g,cost)) { return 1; }
    if (pick==1) { labor.bonus-=3;standing_add(5);life.self.mood=smaller(100,life.self.mood+14);bond_add(pick_resident(g->year,0,NOBODY),1);f->size=smaller(f->size+5,100);remember_home("You were somebody's horse in the play. The back half. It was a good back half.",GREEN); }
    else if (pick==2&&g->money>=cost) { pay_town(g,cost,"Food for a holiday");standing_add(8);f->size=smaller(f->size+15,100);remember_home("You're in the story now. Next year somebody plays you.",GOLD); }
    else { standing_add(-3);f->size=bigger(f->size-6,8);labor.bonus+=1;remember_home("You got a lot done, and you could hear the drum the whole time. +1% harvest.",GRAY); }
    return 1;
}

/* round by round, and you pick */
int fist_fight(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "Swing for the head","Go low","Throw whatever's closest","Say you're sorry and mean it" };
    char text[EVENTTEXTLEN],line[300];
    int i=pick_resident(g->year,1,NOBODY),n,round,pick,move,you,them,first,before;
    struct fight *f;
    for (n=0;n<16&&i!=NOBODY&&(town.who[i].bond>0||world.soul[i].nature[NATURETEMPER]<50||world.soul[i].jail||resident_age(i,g->year)>60);n++) { i=pick_resident(g->year,1,NOBODY); }
    if (i==NOBODY||n==16||farmer_age(g->year)>65||farmer_age(g->year)<18) { return 0; }
    f=new_fight(TOWNYOU,i);you=first=fight_strength(TOWNYOU);them=before=fight_strength(i);
    text[0]='\0';world_story(text,"@ is behind the tavern with both sleeves up. It's about something you said in the spring. Four men are already holding hats.",rec_of(i),0,XNOTHING,0);
    for (round=0;round<5&&you>0&&them>0;round++) {
        town_event(&e,"Behind the tavern",RED);if (round) { outcome_more(); }
        text_add(text," You: ");text_add_int(text,bigger(you,0)*100/first);text_add(text,"%. Them: ");text_add_int(text,bigger(them,0)*100/before);text_add(text,"%.");
        pick=show_event(&e,text,options,round?3:4,ans);
        if (pick==4) { world.fights--;mem_set(f,0,sizeof(*f));bond_add(i,1);standing_add(-2);remember_home("You said sorry. They'd practiced a whole speech, so you listened to that too. +1 bond.",GRAY);return 1; }
        move=pick==1?(rand_range(0,2)==0?2:0):pick==2?(rand_range(0,1)?1:8):(rand_range(0,1)?4:5);
        text[0]='\0';them-=one_blow(f,0,TOWNYOU,i,move);blow_text(text,f,f->blow[f->count-1]);text_add(text," ");
        if (them>0) { you-=one_blow(f,1,i,TOWNYOU,rand_range(0,MOVES-1));blow_text(text,f,f->blow[f->count-1]); }
    }
    n=them*before/bigger(before,1)<=you?1:2;if (them<=0) { n=1; } if (you<=0) { n=2; }
    fight_over(f,TOWNYOU,i,n);line[0]='\0';
    if (n==1) { standing_add(4);bond_add(i,1);world_story(line,"You won. @ bought you a drink after, and that's how it works.",rec_of(i),0,XNOTHING,0);remember_home(line,GOLD); }
    else { labor.bonus-=3;standing_add(1);world_story(line,"You lost. @ carried you home and wiped their feet first. -3% harvest.",rec_of(i),0,XNOTHING,0);remember_home(line,ORANGE); }
    return 1;
}

int paper_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "","Tell them everything","Write it yourself","No comment" };
    char text[EVENTTEXTLEN],money[60];
    int i=paper_editor(),pick,cost=bigger(1,town_dollars(4)),mad;
    if (i==NOBODY) { return 0; }
    mad=paper_slant(i,RECYOU);text[0]='\0';
    world_story(text,"@ from the newspaper is in your kitchen with a pencil. ",rec_of(i),0,XNOTHING,0);
    text_add(text,mad<0?"The story's already written. It's called WHAT IS WRONG WITH THAT FARM.":mad>0?"It's for a page called PEOPLE WE LIKE. You'd be the only one on it.":"There's a hole on page one the size of a farm.");
    copy_string(money,"Buy a very big ad $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"The newspaper came by",WHITE);
    pick=show_event(&e,text,options,4,ans);
    if (pick==1&&cant_pay(g,cost)) { return 1; }
    if (pick==1&&g->money>=cost) { pay_town(g,cost,"An ad in the paper");standing_add(6);bond_add(i,1);remember_home("It says FARM, and under that it says GOOD. People nodded at you.",GREEN); }
    else if (pick==2) { if (rand_range(1,100)<=50+mad*30) { standing_add(7);remember_home("They printed all of it, even the part about the goose. People like you better with the goose.",GREEN); } else { standing_add(-6);remember_home("They printed the worst part three times, once upside down.",ORANGE); } mind_calm(6); }
    else if (pick==3) { if (rand_range(1,100)<=30+world.mind.skill[SKILLTALK]*5) { standing_add(10);mind_learn(SKILLTALK,100);remember_home("It was so good that people think somebody else wrote it.",GOLD); } else { mind_learn(SKILLTALK,100);remember_home("Forty lines about dirt. You left out the ending.",GRAY); } }
    else { bond_add(i,-1);remember_home("NO COMMENT, SAYS FARMER WHO CLEARLY HAS ONE.",ORANGE); }
    return 1;
}

int culture_visits(struct game* g,int* ans) {
    int first=rand_range(0,4),n,got=0;
    for (n=0;n<5&&!got;n++) {
        switch ((first+n)%5) {
            case 0: { got=church_asks(ans);break; }
            case 1: { got=song_about(g,ans);break; }
            case 2: { got=feast_day(g,ans);break; }
            case 3: { got=paper_visit(g,ans);break; }
            default: { got=fist_fight(g,ans); }
        }
    }
    return got;
}

/* ═══ visits about ghosts and secrets ═══════════════════════════════════ */

/* Ghosts, plans that got as far as your porch, and a wagon full of things */

int ghost_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "Ask what's wrong","","Sing to it","Leave a pie and go home" };
    char text[EVENTTEXTLEN],line[400],money[60];
    int n,at=-1,i,pick,cost=bigger(1,town_dollars(3)),odds,about;
    struct ghost *gh;
    for (n=0;n<GHOSTS;n++) { if (world.ghost[n].used&&(at<0||rand_range(0,1))) { at=n; } }
    if (at<0) { return 0; }
    gh=&world.ghost[at];i=ghost_house(at);about=spot_of(gh->about);
    text[0]='\0';
    if (i!=NOBODY) { world_story(text,"# asked you to come over after dark. It's @, who's been dead since ",gh->rec,rec_of(i),XNOTHING,0); } else { world_story(text,"There's a light in the old house. It's @, who's been dead since ",gh->rec,0,XNOTHING,0); }
    text_add_int(text,gh->since);text_add(text,". ");text_add(text,ghost_signs[(gh->rec+g->year)%6]);
    copy_string(money,"Bring the preacher $");text_add_int(money,cost);options[1]=money;
    town_event(&e,"Somebody's still here",CYAN);
    pick=show_event(&e,text,options,4,ans);line[0]='\0';
    if (pick==2&&cant_pay(g,cost)) { return 1; }
    odds=pick==1?40+world.mind.skill[SKILLTALK]*3:pick==2?55:pick==3?25+world.mind.skill[SKILLMUSIC]*5:0;
    if (pick==2) { if (g->money<cost) { odds=0; } else { pay_town(g,cost,"A preacher after dark"); } }
    if (pick==1) { mind_learn(SKILLTALK,60); }
    if (pick==3) { mind_learn(SKILLMUSIC,60); }
    if (rand_range(1,100)<=odds) {
        text_add(line,"It turns out @ ");text_add(line,ghost_whys[gh->why]);text_add(line,". ");
        text_add(line,gh->why==GHOSTWISH?"You told them about yours. You both sat there a while, and then it was just you.":gh->why==GHOSTFEUD?"You went and got #, in a nightshirt. They yelled until it got light, and that was all it needed.":gh->why==GHOSTLOVE?"You went and told #. # said, \"I knew.\" Every candle in the house went out at once.":gh->why==GHOSTTHING?"You read the whole list out loud, who has what. It only got mad once, about the ladder.":"You paid for the ham.");
        copy_string(text,line);line[0]='\0';world_story(line,text,gh->rec,gh->about,XNOTHING,0);
        if (about!=NOBODY) { world.soul[about].stress=bigger(world.soul[about].stress-20,0);bond_add(about,1); } if (i!=NOBODY) { bond_add(i,2); }
        standing_add(6);mind_calm(12);ghost_goes(at,1);remember_home(line,GOLD);
    } else if (pick==4) { if (i!=NOBODY) { bond_add(i,1); } remember_home("The pie was gone in the morning. The plate was clean and it was on the roof.",CYAN); }
    else { world.mind.stress=smaller(world.mind.stress+10,100);remember_home(pick==2&&odds?"The preacher got as far as \"Dear\" and remembered he left the stove on.":pick==3?"It sang the next verse. You didn't know there was one.":"It said something, but it was all backwards and about soup.",ORANGE); }
    return 1;
}

int scheme_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "Tell the sheriff","Tell the one it's about","Ask for a part of it","You didn't hear anything" };
    char text[EVENTTEXTLEN],line[300];
    int n,at=-1,pick,teller,target,boss,pay;
    struct scheme *s;
    for (n=0;n<SCHEMES;n++) { if (world.scheme[n].used&&world.scheme[n].known>=20&&(at<0||rand_range(0,1))) { at=n; } }
    if (at<0) { return 0; }
    s=&world.scheme[at];boss=spot_of(s->boss);target=spot_of(s->target);if (boss==NOBODY||target==NOBODY) { return 0; }
    teller=s->helper&&rand_range(0,1)?spot_of(s->helper):NOBODY;for (n=0;n<12&&(teller==NOBODY||teller==boss||teller==target);n++) { teller=pick_resident(g->year,0,boss); }
    if (teller==NOBODY||teller==target) { return 0; }
    text[0]='\0';world_story(text,s->helper==rec_of(teller)?"@ can't sleep, and it's because they've been helping with something. ":"@ looked behind your door first, and then said it. ",rec_of(teller),0,XNOTHING,0);
    world_story(text,scheme_table[s->kind].plan,s->boss,s->target,XNOTHING,0);text_add(text,s->known>=65?" Half the town's heard some of it.":" Nobody else knows, or nobody else is saying.");
    town_event(&e,"Somebody has a plan",MAGENTA);
    pick=show_event(&e,text,options,4,ans);line[0]='\0';
    if (pick==1) {
        if (rand_range(1,100)<=35+s->known/2+town.standing/5) { bond_add(target,2);bond_add(boss,-3);standing_add(8);world_story(line,scheme_table[s->kind].caught,s->boss,s->target,XNOTHING,0);text_add(line," The sheriff shook your hand twice.");scheme_caught(at);remember_home(line,GOLD); }
        else { s->known=smaller(s->known+10,99);bond_add(boss,-2);standing_add(-3);world_story(line,"The sheriff asked @, and @ said no, and that was the whole investigation. @ knows it was you.",s->boss,0,XNOTHING,0);remember_home(line,ORANGE); }
    } else if (pick==2) { bond_add(target,2);s->step=bigger(s->step-2,0);s->known=smaller(s->known+20,99);world_story(line,"@ went white, and then red, and then bought a lock.",s->target,0,XNOTHING,0);remember_home(line,GREEN); }
    else if (pick==3) {
        if (rand_range(1,100)<=60) { pay=bigger(1,town_dollars(5));g->money+=pay;town_pay(JOBSHOPKEEPERS,-pay);book_add("For not saying anything",pay);bond_add(boss,1);s->step++;remember_home("There was an envelope under the milk. You don't feel as good as you thought.",ORANGE);world.mind.stress=smaller(world.mind.stress+12,100); }
        else { standing_add(-10);s->known=smaller(s->known+25,99);remember_home("Somebody heard you ask. Now you're in the story, and not in the good part.",RED); }
    } else { world.mind.stress=smaller(world.mind.stress+4,100);remember_home("You went on pouring the coffee, and it went on the table.",GRAY); }
    return 1;
}

int wagon_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "","Talk the price down","Trade them a story","Wave" };
    char text[EVENTTEXTLEN],line[300],money[80];
    int from=pick_near(-1),kind=rand_range(0,THINGKINDS-1),quality=rand_range(6,20),cost,pick,n,got=0,pay;
    if (from<0) { return 0; }
    cost=bigger(3,town_dollars(quality*(world.near[from].feel[NEARHOME]>=20?3:world.near[from].feel[NEARHOME]<=-20?7:5)/5));
    text[0]='\0';near_story(text,"A wagon from @ stopped at your gate. It has pans, a parrot and a rack of hats, and under a blanket there's a ",from,-1);
    n=(int)my_strlen(text);text_add(text,thing_nouns[kind]);if (text[n]>='A'&&text[n]<='Z') { text[n]=(char)(text[n]+32); }
    text_add(text,quality>=15?". It's the best one you've ever seen.":quality>=10?". Somebody took their time with it.":". It's all right.");
    text_add(text,world.near[from].feel[NEARHOME]>=20?" They like your town, so there's a price for you.":world.near[from].feel[NEARHOME]<=-20?" They don't like your town, and there's a price for that too.":"");
    copy_string(money,"Buy it $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"A wagon full of things",YELLOW);
    pick=show_event(&e,text,options,4,ans);line[0]='\0';pay=cost;
    if (pick==1) { got=1; }
    else if (pick==2) { got=rand_range(1,100)<=35+world.mind.skill[SKILLTALK]*4;pay=cost*3/5;mind_learn(SKILLTALK,60);if (!got) { near_feel(from,NEARHOME,-5);remember_home("They put the blanket back on it, slowly, looking at you.",ORANGE);return 1; } }
    else if (pick==3) { got=rand_range(1,100)<=8+wish_now(3)*15+wish_now(2)*10+world.mind.trips*2;pay=0;if (!got) { near_feel(from,NEARHOME,8);remember_home("They'd heard it, but they liked how you did the voices. They'll tell people your town's all right.",GREEN);return 1; } }
    if (!got) { remember_home("The parrot waved back.",GRAY);return 1; }
    if (g->money<pay) { remember_home("You turned out your pockets, and the parrot laughed.",GRAY);return 1; }
    if (pay) { pay_town(g,pay,"Something off a wagon"); }
    n=new_thing(kind,0,RECYOU,quality);near_feel(from,NEARHOME,6);
    world_story(line,pay?"You have % now. The parrot said goodbye to it.":"It was a good story. You have % now, and they have the story.",0,0,XTHING,pack_thing(n));remember_home(line,GOLD);
    return 1;
}

int dark_visits(struct game* g,int* ans) {
    int first=rand_range(0,2),n,got=0;
    for (n=0;n<3&&!got;n++) { switch ((first+n)%3) { case 0: { got=ghost_visit(g,ans);break; } case 1: { got=scheme_visit(g,ans);break; } default: { got=wagon_visit(g,ans); } } }
    return got;
}

/* ═══ visits about the river and the water ══════════════════════════════ */

/* Bridges, floods, swamps and wells, when they turn up at your door */

/* each of these only ever comes up once every so often */
#define ASKEDPIPES 1
#define ASKEDSWAMP 2

int bridge_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "","Haul stone all week (-3% harvest)","Run a raft across, for a fee","Walk around" };
    char text[EVENTTEXTLEN],line[300],money[60],name[40];
    int at=bridge_down(),pick,cost=bigger(2,town_dollars(9)),pay;
    if (at<0) { return 0; }
    text[0]='\0';text_add(text,"The ");text_add(text,bridge_name(name,at));text_add(text," is in ");text_add(text,river_name());text_add(text,". It went in ");text_add_int(text,world.land.bridge[at].down);
    text_add(text,". The store's on one side and half the town is on the other, and people are throwing bread across. Shipping costs more until somebody builds a new one.");
    copy_string(money,"Pay for the new one $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"The bridge is out",ORANGE);
    pick=show_event(&e,text,options,4,ans);line[0]='\0';
    if (pick==1&&cant_pay(g,cost)) { return 1; }
    if (pick==1||pick==2) {
        if (pick==1) { pay_town(g,cost,"A bridge"); } else { labor.bonus-=3; }
        if (pick==2&&rand_range(1,100)>70+world.mind.skill[SKILLWOOD]*2) { standing_add(5);remember_home("It reached most of the way across. Everybody said thanks, from the near side.",ORANGE);return 1; }
        build_bridge(at,g->year,TOWNYOU);standing_add(pick==1?12:10);
        text_add(line,"There's a new ");text_add(line,span_table[world.land.bridge[at].kind].name);line[14]=(char)(line[14]>='A'&&line[14]<='Z'?line[14]+32:line[14]);text_add(line,". Your name is on it, on the side only the fish can read.");remember_home(line,GREEN);
    } else if (pick==3) {
        if (rand_range(1,100)<=75) { pay=bigger(2,town_dollars(6));g->money+=pay;town_pay(JOBSHOPKEEPERS,-pay);book_add("A raft",pay);standing_add(-2);remember_home("They paid by the foot. People have started asking who really wants a new bridge.",GOLD); }
        else { standing_add(-5);labor.bonus-=1;remember_home("The raft went to the next town with nine people and a piano on it. They like it there. -1% harvest.",RED); }
    } else { remember_home("It's eleven miles around. You know every cow now.",GRAY); }
    return 1;
}

int flood_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "","Fill sandbags with everybody (-3% harvest)","Take in the wet ones","Sell towels" };
    char text[EVENTTEXTLEN],money[60];
    int pick,cost=bigger(2,town_dollars(12)),pay,n;
    if (!world.land.river||!world.land.flood||g->year-world.land.flood>1||world.land.levee) { return 0; }
    text[0]='\0';text_add(text,river_name());if (text[0]=='t') { text[0]='T'; }
    text_add(text," came up the street, looked in every window and went home, and it took the pickles with it. Everybody by the water is hanging their floors out to dry. There's talk of a wall.");
    copy_string(money,"Pay for a wall $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"The river came in",CYAN);
    pick=show_event(&e,text,options,4,ans);
    if (pick==1&&cant_pay(g,cost)) { return 1; }
    if (pick==1) { pay_town(g,cost,"A wall by the river");world.land.levee=g->year;deed_add(DEEDLEVEE,RECYOU,0,-1);standing_add(12);remember_home("There's a wall now. The river's been reading it.",GREEN); }
    else if (pick==2) {
        labor.bonus-=3;standing_add(8);
        if (rand_range(1,100)<=45+town.standing/3) { world.land.levee=g->year;deed_add(DEEDLEVEE,RECYOU,0,-1);remember_home("By Friday the pile was so high somebody planted grass on it. It's a wall now.",GREEN); }
        else { remember_home("It held until the goats found out there was corn in the sacks.",ORANGE); }
    } else if (pick==3) {
        for (n=0;n<TOWNSPOTS;n++) { int at=town.who[n].used?home_plot(n):-1;if (at>=0&&river_side(at)) { bond_add(n,1); } }
        standing_add(5);life.self.mood=smaller(life.self.mood+4,100);remember_home("Eleven people and a wet dog in the kitchen for a month. You miss them now, except one.",GREEN);
    } else { pay=bigger(2,town_dollars(7));g->money+=pay;town_pay(JOBSHOPKEEPERS,-pay);book_add("Towels",pay);standing_add(-7);remember_home("You sold every towel. They'll remember the price longer than the water.",ORANGE); }
    return 1;
}

int swamp_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "","Put frogs on the menu","Tell them a monster lives in it","Leave it alone" };
    char text[EVENTTEXTLEN],money[60];
    int pick,cost=bigger(3,town_dollars(14)),pay;
    if (world.land.high!=HIGHSWAMP||(world.land.asked&ASKEDSWAMP)) { return 0; }
    world.land.asked|=ASKEDSWAMP;
    text[0]='\0';text_add(text,"Half the town has chills, and everybody's mad at ");text_add(text,high_name());text_add(text,". It hums all night, and it's got somebody's cow. You could dig a ditch from it to anywhere else and it'd be four good lots.");
    copy_string(money,"Pay for a ditch $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"The swamp",GREEN);
    pick=show_event(&e,text,options,4,ans);
    if (pick==1&&cant_pay(g,cost)) { return 1; }
    if (pick==1) { pay_town(g,cost,"A ditch");world.land.high=0;deed_add(DEEDDRAINED,RECYOU,0,-1);standing_add(12);remember_home("It went down the ditch with a noise like a bishop. There's room for houses, and people are sick less.",GREEN); }
    else if (pick==2) { pay=bigger(1,town_dollars(5));g->money+=pay;town_pay(JOBSHOPKEEPERS,-pay);book_add("Frogs",pay);remember_home("They sell well if you don't say what they are.",GOLD); }
    else if (pick==3) { standing_add(rand_range(0,1)?6:-4);mind_learn(SKILLTALK,80);remember_home("Now people come from other towns to look at it. Somebody saw it, and it was you, in a sheet.",CYAN); }
    else { remember_home("It hummed at you.",GRAY); }
    return 1;
}

int pipes_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "Lead. It bends so nicely, and it's cheap","","Hollow logs, like grandpa had","No pipes. I like my bucket" };
    char text[EVENTTEXTLEN],iron[60],line[300];
    int pick,cost=bigger(2,town_dollars(8)),get;
    if (g->year<1872||world.land.pipes||(world.land.asked&ASKEDPIPES)) { return 0; }
    world.land.asked|=ASKEDPIPES;
    copy_string(text,"A man with a wrench wants to put a water tower on the hill and a faucet in every kitchen. The whole town's in the church, arguing about what the pipes should be made of. ");
    text_add(text,world.land.told?"Somebody remembers what was in the pan when they boiled the well.":world.land.water[WATERLIME]>=60?"He says with water this hard a pipe grows its own rock inside.":"He says water this soft will clean out anything it touches.");
    copy_string(iron,"Iron, and I'll help pay $");text_add_int(iron,cost);options[1]=iron;
    town_event(&e,"A faucet in every kitchen",CYAN);
    pick=show_event(&e,text,options,4,ans);line[0]='\0';
    if (pick==2&&cant_pay(g,cost)) { return 1; }
    if (pick==2) { pay_town(g,cost,"Iron pipes"); }
    get=pick==2||rand_range(1,100)<=35+town.standing/2?pick:world.land.told?2:rand_range(1,4);
    if (get==4) { remember_home("The town decided to keep using buckets. The man with the wrench cried.",ORANGE);return 1; }
    if (world.land.told&&get==1) { get=2; }
    pipes_laid(get==1?PIPESLEAD:get==2?PIPESIRON:PIPESLOGS,g->year);standing_add(4);
    text_add(line,"They went with ");text_add(line,get==1?"lead":get==2?"iron":"logs");text_add(line,get==1?". It's shiny, and the water's a little sweet.":get==2?". The water comes out orange on Mondays.":". There's a squirrel in the kitchen now, in the sink.");
    remember_home(line,GREEN);
    return 1;
}

/* somebody on the farm has it, and nobody knows what it is */
int lead_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "","Get the preacher","Drink more water","Drink cider for a month" };
    char text[EVENTTEXTLEN],money[60],name[80];
    int pick,cost=bigger(1,town_dollars(3)),n,worst=life.self.lead,level=home_water(WATERLEAD);
    copy_string(name,"You're");
    if (house.married&&life.town[house.partner].person.lead>worst) { worst=life.town[house.partner].person.lead;copy_string(name,local_name(house.partner));text_add(name," is"); }
    for (n=0;n<labor.kid_count;n++) { if (labor.kids[n].status==KIDHOME&&labor.kids[n].person.lead>worst) { worst=labor.kids[n].person.lead;copy_string(name,kid_names[labor.kids[n].name]);text_add(name," is"); } }
    if (worst<LEADTIRED||world.land.tested||world.land.barrel) { return 0; }
    copy_string(text,name);text_add(text," tired all day and mad about it, with a bellyache nobody can explain and a thin blue line along the gums. The cat drinks from the river. The cat's fine.");
    copy_string(money,"Have the well tested $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"Something in the coffee",ORANGE);
    pick=show_event(&e,text,options,4,ans);
    if (pick==1&&cant_pay(g,cost)) { return 1; }
    if (pick==1) {
        pay_town(g,cost,"Tested the well");world.land.tested=g->year;
        remember_home(level>=20?"It's lead. It's in your well. Town, The streets, Well water: dig somewhere else, or catch rain.":"Your well's all right now. Whatever it was, it was before.",level>=20?RED:GREEN);
    } else if (pick==2) { standing_add(2);remember_home("He prayed for a while and then had a glass of water. Now he's tired too.",ORANGE); }
    else if (pick==3) { for (n=0;n<labor.kid_count;n++) { labor.kids[n].person.lead=smaller(labor.kids[n].person.lead+level/12,100); } life.self.lead=smaller(life.self.lead+level/12,100);remember_home("Everybody had eight glasses a day. It didn't help. It really didn't help.",RED); }
    else { life.self.lead=life.self.lead*9/10;life.self.mood=smaller(life.self.mood+8,100);labor.bonus-=1;remember_home("Everybody felt better, and nobody can say why, or anything else. -1% harvest.",GOLD); }
    return 1;
}

int land_visits(struct game* g,int* ans) {
    if (bridge_down()>=0&&g->year-world.land.bridge[bridge_down()].down<=1&&rand_range(1,100)<=70) { return bridge_visit(g,ans); }
    if (rand_range(1,100)<=60&&flood_visit(g,ans)) { return 1; }
    if (rand_range(1,100)<=35&&lead_visit(g,ans)) { return 1; }
    if (rand_range(1,100)<=15&&pipes_visit(g,ans)) { return 1; }
    return rand_range(1,100)<=12&&swamp_visit(g,ans);
}

/* ═══ visits about books, hunger and winter ═════════════════════════════ */

/* Ideas, empty pantries, debts and hard winters, when they get as far as your porch */

void deep_home_year(struct game* g) {
    int n,i,kind;
    char t[300];
    if (world.purse) { g->money+=world.purse;town_pay(JOBSHOPKEEPERS,-world.purse);book_add("The town paid you",world.purse);world.purse=0; }
    for (n=0;n<3;n++) {
        kind=rand_range(0,IDEAS-1);i=pick_resident(g->year,0,NOBODY);
        if (i==NOBODY||knows(TOWNYOU,kind)||!knows(i,kind)||town.who[i].bond<2) { continue; }
        world.your_ideas|=1<<kind;t[0]='\0';world_story(t,"@ talked to you over the fence about %. You do it too now.",rec_of(i),0,XIDEA,kind);remember_home(t,CYAN);break;
    }
    n=common_word(g->year);
    if (n>=0&&rand_range(1,100)<=14) {
        t[0]='\0';text_add(t,"The whole town says \"to ");add_coined(t,n);text_add(t,"\" now. It means ");text_add(t,saying_of(world.word[n].kind));text_add(t,". It's from somebody who did it once.");remember_home(t,CYAN);
    }
    for (n=0;n<IDEAS;n++) { if (!world.idea[n].works&&world.idea[n].tested) { world.your_ideas&=~(1<<n); } }
    for (n=0,kind=0;n<BOOKS;n++) { if (world.book[n].used&&world.book[n].writer==RECYOU) { kind+=world.book[n].copies; } }
    if (kind) { kind=bigger(1,town_dollars(kind)/12);g->money+=kind;town_pay(JOBSHOPKEEPERS,-kind);book_add("Your book",kind); }
}

int hungry_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "Fill the pot (-2% harvest)","","Give them work","Say you're short too" };
    char text[EVENTTEXTLEN],line[300],money[60];
    int n,i=NOBODY,pick,cost=bigger(1,town_dollars(4));
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&pantry_of(n)==n&&world.soul[n].pantry<=1&&!world.soul[n].jail&&(i==NOBODY||rand_range(0,1))) { i=n; } }
    if (i==NOBODY) { return 0; }
    text[0]='\0';world_story(text,"@ came to ask how you are, and then asked again. ",rec_of(i),0,XNOTHING,0);
    text_add(text,mouths(i)>2?"The kids are looking past you at the stove. ":"");text_add(text,"There isn't anything in that house but the plates. It's February.");
    copy_string(money,"Lend them $");text_add_int(money,cost);options[1]=money;
    town_event(&e,"The empty pantry",ORANGE);pick=show_event(&e,text,options,4,ans);line[0]='\0';
    if (pick==2&&cant_pay(g,cost)) { return 1; }
    if (pick==1) { labor.bonus-=2;world.soul[i].pantry=8;bond_add(i,2);standing_add(4);mind_need(NEEDFAMILY,20);world_story(line,"@ brought the pot back in April, washed, with a pie in it.",rec_of(i),0,XNOTHING,0);remember_home(line,GREEN); }
    else if (pick==2) { g->money-=cost;town_pay(JOBSHOPKEEPERS,cost);book_add("Lent for food",-cost);new_debt(rec_of(i),RECYOU,cost+bigger(1,cost/5),OWEFOOD);world.soul[i].pantry=7;bond_add(i,1);remember_home("They wrote it down themselves, twice, and asked you to hold the paper.",WHITE); }
    else if (pick==3) { world.soul[i].pantry=5;town.who[i].money+=2;if (rand_range(1,100)<=30+world.soul[i].skill[SKILLFARM]*4) { labor.bonus+=2;bond_add(i,1);world_story(line,"@ worked like the barn was on fire. +2% harvest.",rec_of(i),0,XNOTHING,0);remember_home(line,GREEN); } else { world_story(line,"@ tried. The gate opens the other way now.",rec_of(i),0,XNOTHING,0);remember_home(line,WHITE); } }
    else { bond_add(i,-2);standing_add(-4);world.mind.stress=smaller(world.mind.stress+6,100);world_story(line,"@ said of course, and thanked you, and you ate supper with the lamp off.",rec_of(i),0,XNOTHING,0);remember_home(line,GRAY); }
    return 1;
}

int idea_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "Do it their way","Try it on one row first","Show the whole town","Say it's nonsense" };
    char text[EVENTTEXTLEN],line[400];
    int n,i=NOBODY,kind=0,pick,k,told=0;
    for (n=0;n<30&&i==NOBODY;n++) { i=pick_resident(g->year,0,NOBODY);kind=rand_range(0,IDEAS-1);if (i!=NOBODY&&(!knows(i,kind)||knows(TOWNYOU,kind)||world.idea[kind].tested)) { i=NOBODY; } }
    if (i==NOBODY) { return 0; }
    text[0]='\0';world_story(text,"@ has been doing something and wants you to do it too: %. \"",rec_of(i),0,XIDEA,kind);text_add(text,idea_table[kind].about);text_add(text,"\" ");
    text_add_int(text,idea_share(kind));text_add(text,"% of the town already does. That doesn't tell you anything. The town also threw a pie at the moon.");
    town_event(&e,"Somebody's got an idea",CYAN);pick=show_event(&e,text,options,4,ans);line[0]='\0';
    if (pick==1) { world.your_ideas|=1<<kind;bond_add(i,1);world_story(line,"You do it now. @ comes by to watch.",rec_of(i),0,XNOTHING,0);remember_home(line,CYAN); }
    else if (pick==2) {
        world.idea[kind].tested=g->year;mind_learn(idea_table[kind].skill,100);labor.bonus-=1;
        if (world.idea[kind].works) { world.your_ideas|=1<<kind;bond_add(i,1);text_add(line,"It works! ");text_add(line,idea_table[kind].truth); } else { text_add(line,"It doesn't do a thing, and you wrote down that it doesn't. ");text_add(line,idea_table[kind].truth); }
        text_add(line," -1% harvest.");remember_home(line,world.idea[kind].works?GREEN:ORANGE);
    } else if (pick==3) {
        world.your_ideas|=1<<kind;for (k=0;k<TOWNSPOTS;k++) { if (town.who[k].used&&!knows(k,kind)&&listens(k,i,kind)) { world.soul[k].ideas|=1<<kind;told++; } }
        bond_add(i,2);standing_add(world.idea[kind].works?5:-3);text_add_int(line,told);text_add(line," people went home and tried it. ");text_add(line,world.idea[kind].works?"Nobody's thanked you yet, which is how you can tell it worked.":"It's quiet out there. You don't love how quiet.");remember_home(line,world.idea[kind].works?GREEN:ORANGE);
    } else { bond_add(i,-1);world_story(line,world.idea[kind].works?"@ shrugged. Some people have to walk into it twice.":"@ went off to tell somebody who listens. You were right, and nobody will ever know.",rec_of(i),0,XNOTHING,0);remember_home(line,GRAY); }
    return 1;
}

int debt_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "","","Tell # to wait a year","It's not your money" };
    char text[EVENTTEXTLEN],line[300],pay[60],buy[60],wait[60];
    int n,at=-1,i,to,pick,half;
    struct debt *d;
    for (n=0;n<DEBTS;n++) { if (world.debt[n].used&&world.debt[n].missed&&world.debt[n].who>RECYOU&&world.debt[n].to>RECYOU&&(at<0||world.debt[n].missed>world.debt[at].missed)) { at=n; } }
    if (at<0) { return 0; }
    d=&world.debt[at];i=spot_of(d->who);to=spot_of(d->to);if (i==NOBODY||to==NOBODY) { return 0; }
    half=bigger(1,d->amount*3/5);text[0]='\0';world_story(text,"@ is at your table with a hat full of buttons. It's $% owed to #, for ",d->who,d->to,XNUMBER,d->amount);text_add(text,owe_whys[d->why]);
    text_add(text,". They've missed ");text_add_int(text,d->missed);text_add(text,d->missed==1?" payment. ":" payments. ");
    text_add(text,house_owned(d->who)>=0&&d->amount>=10?"One more and it's the house.":"One more and it's the sheriff.");
    copy_string(pay,"Pay it for them $");text_add_int(pay,d->amount);copy_string(buy,"Buy the paper, cheap $");text_add_int(buy,half);wait[0]='\0';world_story(wait,"Ask # to wait",0,d->to,XNOTHING,0);
    options[0]=pay;options[1]=buy;options[2]=wait;
    town_event(&e,"A hat full of buttons",ORANGE);pick=show_event(&e,text,options,4,ans);line[0]='\0';
    if ((pick==1&&cant_pay(g,d->amount))||(pick==2&&cant_pay(g,half))) { return 1; }
    if (pick==1) { g->money-=d->amount;book_add("Somebody else's debt",-d->amount);town.who[to].money+=d->amount;bond_add(i,4);bond_add(to,1);standing_add(9);mem_set(d,0,sizeof(*d));world_story(line,"@ tried to say something and it came out as a hat. You have it now. It's a good hat.",rec_of(i),0,XNOTHING,0);remember_home(line,GREEN); }
    else if (pick==2) { g->money-=half;book_add("Bought a debt",-half);town.who[to].money+=half;d->to=RECYOU;d->missed=0;d->due=g->year+4;bond_add(to,1);world_story(line,"# was happy to see it go. @ owes you now, all of it, and waves from farther away.",rec_of(i),rec_of(to),XNOTHING,0);remember_home(line,GOLD); }
    else if (pick==3) {
        if (rand_range(1,100)<=30+world.mind.skill[SKILLTALK]*3+town.who[to].bond*8) { d->missed=0;d->due=g->year+3;bond_add(i,2);mind_learn(SKILLTALK,80);world_story(line,"# looked at the ceiling, and then said fine, and then said it louder.",0,rec_of(to),XNOTHING,0);remember_home(line,GREEN); }
        else { bond_add(to,-1);world_story(line,"# asked if you'd like to owe it instead.",0,rec_of(to),XNOTHING,0);remember_home(line,ORANGE); }
    } else { bond_add(i,-1);d->missed++;remember_home("They picked up the buttons one at a time. It took a while.",GRAY); }
    return 1;
}

int winter_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "Everybody sleeps in your barn","","Burn the fence","Dig a tunnel to the store" };
    char text[EVENTTEXTLEN],money[60],line[300];
    int pick,cost,n,k,pay;
    if (world.yard.winter<70) { return 0; }
    cost=bigger(1,stuff_dollars(STUFFFIREWOOD,20)+town_dollars(2));
    copy_string(text,"It snowed until the windows went dark, and then it kept going. The cow is in the kitchen. ");
    if (world.yard.cold) { text_add_int(text,world.yard.cold);text_add(text," people in town ran out of wood, and you can see which chimneys. "); }
    text_add(text,"Somebody's knocking, from above.");
    copy_string(money,"Buy a wagon of wood for the street $");text_add_int(money,cost);options[1]=money;
    town_event(&e,"The snow's over the door",CYAN);pick=show_event(&e,text,options,4,ans);line[0]='\0';
    if (pick==2&&cant_pay(g,cost)) { return 1; }
    if (pick==1) { for (n=0,k=0;n<TOWNSPOTS&&k<9;n++) { if (town.who[n].used&&rand_range(1,4)==1) { bond_add(n,1);k++;world.soul[n].stress=bigger(world.soul[n].stress-10,0); } } labor.bonus-=2;standing_add(7);mind_need(NEEDCOMPANY,50);text_add_int(line,k);text_add(line," people, a goat and one fiddle, for eleven days. Nobody talks about day nine. -2% harvest.");remember_home(line,GREEN); }
    else if (pick==2) { pay_town(g,cost,"Wood for everybody");world.yard.have[STUFFFIREWOOD]+=20;standing_add(9);for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used) { world.soul[n].stress=bigger(world.soul[n].stress-8,0); } } remember_home("By supper every chimney on the street was going. You counted twice.",GREEN); }
    else if (pick==3) { labor.bonus-=3;life.self.mood=smaller(life.self.mood+4,100);remember_home("It was a good fence, and it was a better fire. The cows have since been to three other counties. -3% harvest.",ORANGE); }
    else if (rand_range(1,100)<=50+world.mind.skill[SKILLWOOD]*3) { pay=bigger(1,town_dollars(5));g->money+=pay;town_pay(JOBSHOPKEEPERS,-pay);book_add("The snow tunnel",pay);standing_add(4);remember_home("It came up behind the counter. People paid to walk through it until March.",GOLD); }
    else { world.mind.hurt=smaller(world.mind.hurt+20,100);remember_home("It came up in the church, in the middle of a hymn, on a cold day for your ears.",ORANGE); }
    return 1;
}

int book_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "","Write your own (-4% harvest)","Ask to be left out of it","Read it standing up and give it back" };
    char text[EVENTTEXTLEN],money[60];
    int n,at=-1,pick,cost=bigger(1,town_dollars(1));
    struct book *b;
    for (n=0;n<BOOKS;n++) { if (world.book[n].used&&world.book[n].writer!=RECYOU&&(at<0||rand_range(0,1))) { at=n; } }
    if (at<0) { return 0; }
    b=&world.book[at];text[0]='\0';world_story(text,"There's a wagon full of books in front of the store. The one on top is \"%\" by @. ",b->writer,0,XBOOK,at);
    if (b->idea) { text_add(text,"It's about how to do it, with drawings. Everybody in the drawings looks worried."); } else { text_add(text,"It opens like this: \"");world_story(text,deed_words(b->deed_kind,b->x),b->a,b->b,deed_table[b->deed_kind].what,b->x);text_add(text,"\" Then it goes on for 400 pages."); }
    copy_string(money,"Buy it $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"A wagon full of books",CYAN);pick=show_event(&e,text,options,4,ans);
    if (pick==1&&cant_pay(g,cost)) { return 1; }
    if (pick==1) { pay_town(g,cost,"A book");b->copies=smaller(b->copies+2,99);mind_learn(b->idea?idea_table[b->idea-1].skill:SKILLTALK,100);if (b->idea) { world.your_ideas|=1<<(b->idea-1);remember_home("You read it by the stove and tried it in the morning.",CYAN); } else { mind_calm(10);remember_home("You were there for that. It wasn't like that at all. You read it twice.",GREEN); } }
    else if (pick==2) { labor.bonus-=4;n=world.your_ideas;for (at=-1,cost=0;cost<IDEAS;cost++) { if ((n>>cost&1)&&!in_a_book(cost)&&rand_range(0,1)) { at=cost; } } write_book(TOWNYOU,at);mind_learn(SKILLTALK,100);mind_need(NEEDWORK,50);standing_add(3);remember_home("It took all winter and most of the candles. Somebody bought one, and it wasn't your mother. -4% harvest.",GOLD); }
    else if (pick==3) { remember_home("You weren't in it until you said that.",ORANGE); }
    else { mind_learn(SKILLTALK,40);if (b->idea&&rand_range(0,1)) { world.your_ideas|=1<<(b->idea-1); } remember_home("The book man read it out loud at you, to be mean, and it was very good.",WHITE); }
    return 1;
}

int deep_visits(struct game* g,int* ans) {
    if (world.yard.winter>=70&&rand_range(1,100)<=35&&winter_visit(g,ans)) { return 1; }
    switch (rand_range(0,7)) {
        case 0: case 1: { return hungry_visit(g,ans); }
        case 2: case 3: { return idea_visit(g,ans); }
        case 4: case 5: { return debt_visit(g,ans); }
        case 6: { return book_visit(g,ans); }
    }
    return winter_visit(g,ans);
}

/* ═══ visits about outlaws, the mine and the sick ═══════════════════════ */

/* The gang, the mine, the animals, whoever doesn't get older and whatever the town's building, when they come to your door */

int gang_visit(struct game* g,int* ans) {
    struct event_info e;
    struct gang *b=&world.gang;
    const char* options[4]={ "","Shoot at the hats","Ask to come along","" };
    char text[EVENTTEXTLEN],line[300],pay[60],name[80];
    int pick,cost,i=spot_of(b->boss),n,sheriff=sheriff_spot(),lost;
    if (!b->used||i==NOBODY) { return 0; }
    cost=bigger(2,keep_between(g->money/8,town_dollars(3),town_dollars(12)));
    text[0]='\0';text_add(text,"Riders in the yard, at supper. They've got sacks on, with holes, and one of the holes is in the wrong place. \"We're ");text_add(text,gang_names[b->name]);
    text_add(text,",\" says the tall one. \"Good evening. It's a toll. It's for the road.\" You know that voice from somewhere. You heard it at church.");
    copy_string(pay,"Pay the toll $");text_add_int(pay,cost);options[0]=pay;copy_string(name,"\"Good evening, ");add_record(name,b->boss);text_add(name,"\"");options[3]=b->known&1?name:"Look at their boots";
    if (b->you) { options[2]="Remind them you're one of them"; }
    town_event(&e,"Sacks with holes in them",RED);pick=show_event(&e,text,options,4,ans);line[0]='\0';
    if (pick==1&&cant_pay(g,cost)) { return 1; }
    if (pick==1) { g->money-=cost;book_add("A toll, for the road",-cost);b->loot+=cost;remember_home("They gave you a receipt. It says ROAD.",ORANGE); }
    else if (pick==2) {
        if (rand_range(1,100)<=38+world.mind.skill[SKILLSHOOT]*4) { mind_learn(SKILLSHOOT,100);standing_add(5);b->heat=smaller(b->heat+30,100);world_story(line,"One of them dropped a hat. It's got a name sewn in it, and the name is @.",b->boss,0,XNOTHING,0);b->known|=1;remember_home(line,GOLD); }
        else { world.mind.hurt=smaller(world.mind.hurt+35,100);labor.bonus-=4;lost=smaller(bigger(g->money,0),cost);g->money-=lost;if (lost) { book_add("Robbed at supper",-lost); } b->loot+=lost;remember_home("You hit the weather vane. They hit you, a little, and took the soup. -4% harvest.",RED); }
    } else if (pick==3) {
        if (b->you) { remember_home("\"Oh,\" said the sack. \"Sorry. It's dark.\" They left you a ham.",GREEN);mind_calm(6); }
        else if (town.standing>=70&&rand_range(0,2)) { remember_home("They laughed for a while. You're the one who brings pie, they said.",ORANGE); }
        else { b->you=g->year;b->known|=1;standing_add(-6);world_story(line,"They gave you a sack. The holes are in the right place on yours. The tall one's @. You get a share every year.",b->boss,0,XNOTHING,0);remember_home(line,ORANGE); }
    } else if (b->known&1) {
        if (rand_range(1,100)<=60) { b->heat=smaller(b->heat+15,100);world_story(line,"Nobody said anything. Then @ said \"Evening\" and they all rode off, and nobody asked for the toll again.",b->boss,0,XNOTHING,0);bond_add(i,-2);remember_home(line,GREEN); }
        else { labor.bonus-=5;remember_home("That was the wrong thing to say with a barn standing right there. It's shorter now. -5% harvest.",RED); }
    } else {
        for (n=0;n<GANGMOST&&(!b->member[n]||b->known&2<<n);n++) { }
        if (n<GANGMOST&&rand_range(0,1)) { b->known|=2<<n;world_story(line,"You know those boots. You sold them to @.",b->member[n],0,XNOTHING,0); } else { b->known|=1;world_story(line,"The tall one's boots have a patch shaped like a duck. So do @'s.",b->boss,0,XNOTHING,0); }
        if (sheriff!=NOBODY&&!in_gang(rec_of(sheriff))) { b->heat=smaller(b->heat+8,100); } lost=smaller(bigger(g->money,0),cost);g->money-=lost;if (lost) { book_add("A toll, for the road",-lost); } b->loot+=lost;text_add(line," You paid the toll.");remember_home(line,GOLD);
    }
    return 1;
}

int mine_visit(struct game* g,int* ans) {
    struct event_info e;
    struct shaft *m=&world.mine;
    const char* fell[4]={ "Dig all night (-4% harvest)","","Send somebody else","Tell the paper about the roof" };
    const char* strikes[4]={ "Bring soup to the hill (-2% harvest)","Go talk to the owner","Take a shovel and go down","Watch" };
    char text[EVENTTEXTLEN],line[300],money[60];
    int pick,cost,n,k,i=spot_of(m->owner);
    if (!m->used||i==NOBODY) { return 0; }
    text[0]='\0';line[0]='\0';cost=bigger(1,town_dollars(6));
    if (m->strike) {
        text_add(text,"Everybody from the mine is sitting on the hill with their hats on. They want ");text_add(text,m->timber<45?"boards. ":"another nickel. ");
        world_story(text,"@ is sitting in the office with the door open, so everybody can see how much it doesn't matter.",m->owner,0,XNOTHING,0);
        town_event(&e,"Sitting on the hill",ORANGE);pick=show_event(&e,text,strikes,4,ans);
        if (pick==1) { labor.bonus-=2;standing_add(6);for (k=0;k<4;k++) { n=pick_miner(g->year);if (n!=NOBODY) { bond_add(n,1); } } bond_add(i,-2);remember_home("They sang for you. It was about soup, and one part was about the owner. -2% harvest.",GREEN); }
        else if (pick==2) { if (rand_range(1,100)<=30+world.mind.skill[SKILLTALK]*4+town.who[i].bond*6) { m->strike=0;m->timber=smaller(m->timber+40,100);m->hurt=0;standing_add(8);mind_learn(SKILLTALK,100);world_story(line,"You told @ what a board costs, and then what a funeral costs. The boards came Friday.",m->owner,0,XNOTHING,0);deed_add(DEEDSTRIKEWON,m->owner,0,m->ore);remember_home(line,GREEN); } else { remember_home("The owner gave you a small piece of the mine, in a box, and showed you the door. It was already open.",ORANGE); } }
        else if (pick==3) { k=bigger(1,town_dollars(7));g->money+=k;town_pay(JOBSHOPKEEPERS,-k);book_add("The mine paid you",k);standing_add(-10);bond_add(i,2);m->strike=0;remember_home("It paid double. Nobody on the hill said a word to you until June.",RED); }
        else { remember_home("It's a good hill. You could see your own house from there, and somebody waving at it.",GRAY); }
        return 1;
    }
    if (m->timber>=60&&m->wet<50) { return 0; }
    text_add(text,"The bell at the mine won't stop. The roof came down in the second row, and somebody's still talking under there. ");
    world_story(text,"@ says it's fine. @ is saying it from pretty far away.",m->owner,0,XNOTHING,0);
    copy_string(money,"Buy boards to hold it up $");text_add_int(money,cost);fell[1]=money;
    town_event(&e,"The bell at the mine",RED);pick=show_event(&e,text,fell,4,ans);
    if (pick==2&&cant_pay(g,cost)) { return 1; }
    n=pick_miner(g->year);
    if (pick==1) { labor.bonus-=4;standing_add(8);if (n!=NOBODY) { bond_add(n,4);soul_memory(n,MEMSAVED,RECYOU,80);world_story(line,"You got to them at sunup. It was @, and @ was telling a joke, and wanted to finish it. -4% harvest.",rec_of(n),0,XNOTHING,0); } else { copy_string(line,"Everybody was out already. They'd been digging toward you. -4% harvest."); } m->timber=smaller(m->timber+10,100);remember_home(line,GREEN); }
    else if (pick==2) { pay_town(g,cost,"Boards for the mine");m->timber=smaller(m->timber+45,100);standing_add(6);bond_add(i,2);remember_home("They held. You could hear them holding.",GREEN); }
    else if (pick==3) { if (n!=NOBODY) { bond_add(n,-3);hurt_person(n,3,45);soul_memory(n,MEMHURT,RECYOU,-40); } standing_add(-5);remember_home("They sent up everybody but the one who wanted to know who'd sent them.",RED); }
    else { standing_add(4);bond_add(i,-4);m->timber=smaller(m->timber+25,100);remember_home("It was on the front page, with a drawing. The owner bought every copy, and then some boards.",GOLD); }
    return 1;
}

int pet_visit(struct game* g,int* ans) {
    struct event_info e;
    const char* options[4]={ "Keep one","Keep all of them (-2% harvest)","Leave them on somebody's porch","Put the box in the barn" };
    char text[EVENTTEXTLEN],line[300];
    int pick,n,k,count=rand_range(3,6),dog=rand_range(0,2)==0;
    text[0]='\0';text_add(text,"There's a box by the gate with holes in it, and the holes have noses in them. It's ");text_add_int(text,count);text_add(text,dog?" dogs":" cats");
    text_add(text,". There's a note. It says THEY ARE VERY GOOD, and then, smaller, NO THEY ARE NOT.");
    town_event(&e,"A box with noses",GREEN);pick=show_event(&e,text,options,4,ans);line[0]='\0';
    if (pick==1) { n=new_pet(dog,RECYOU,g->year);mind_calm(10);if (n>=0) { world_story(line,"Its name's %. You didn't pick it, it just was.",0,0,XPET,pack_pet(n)); } else { copy_string(line,"It walked off to join the others. There are a lot of others."); } remember_home(line,GREEN); }
    else if (pick==2) { labor.bonus-=2;for (k=0;k<count;k++) { new_pet(dog,RECYOU,g->year); } mind_calm(16);mind_need(NEEDCOMPANY,40);remember_home(dog?"You don't own the bed now. -2% harvest.":"They own the barn, the porch and the chair. -2% harvest.",GREEN); }
    else if (pick==3) { n=pick_resident(g->year,0,NOBODY);if (n!=NOBODY) { for (k=0;k<count;k++) { new_pet(dog,rec_of(n),g->year); } bond_add(n,rand_range(0,1)?1:-2);world_story(line,"@ knew it was you right away. You signed the box.",rec_of(n),0,XNOTHING,0); } else { copy_string(line,"There wasn't a porch."); } remember_home(line,ORANGE); }
    else { for (k=0;k<2;k++) { new_pet(dog,0,g->year); } world.wild.now[WILDMICE]=bigger(world.wild.now[WILDMICE]-(dog?10:40),20);remember_home(dog?"They dug under the barn. The barn's thinking about it.":"By fall there wasn't a mouse in the barn, or a string.",WHITE); }
    return 1;
}

int pale_visit(int* ans) {
    struct event_info e;
    struct stranger *s=&world.night;
    const char* options[4]={ "Hang garlic on everything","Stay up and watch","Open the window and say come in","It's mosquitoes" };
    char text[EVENTTEXTLEN],line[400];
    int pick,i=spot_of(s->rec),k,n;
    if (!s->rec||i==NOBODY||s->fed<2) { return 0; }
    text_add_int((text[0]='\0',text),s->fed);text_add(text," people have woken up pale now, with two little holes and a very good dream. This morning it's you. The window was shut. There's a card on the sill that says THANK YOU, in handwriting nobody's used for a hundred years.");
    town_event(&e,"Two little holes",MAGENTA);pick=show_event(&e,text,options,4,ans);line[0]='\0';
    if (pick==1) { mind_calm(4);bond_add(i,-1);standing_add(-1);remember_home("Nobody comes to the window now. Nobody comes to the door either.",WHITE); }
    else if (pick==2) {
        if (rand_range(1,100)<=45+world.mind.skill[SKILLSHOOT]*3) {
            /* you only get part of it, and the part's always true */
            n=rand_range(0,3);
            if (n==0) { text_add(line,"You saw a back going over the wall, and it was ");text_add(line,town.who[i].person.female?"a lady's. She was wearing her good shoes.":"a man's. He tipped his hat at the moon."); }
            else if (n==1) { text_add(line,"It dropped a ring. There's a letter in it, and the letter is ");k=(int)my_strlen(line);line[k]=surnames[world.rec[s->rec].family][0];line[k+1]='\0';text_add(line,"."); }
            else if (n==2) { text_add(line,"It went home. You lost it by ");text_add(line,home_plot(i)<0?"the hotel":home_plot(i)/PLOTSWIDE<2?"the top of town":"the bottom of town");text_add(line,"."); }
            else { text_add(line,"You heard it humming. Your grandmother hummed that. It's been here since ");text_add_int(line,s->since/10*10);text_add(line," or so."); }
            remember_home(line,GOLD);
        } else { world.mind.stress=smaller(world.mind.stress+6,100);remember_home("You fell asleep at four. There was a blanket on you when you woke up, and it wasn't your blanket.",ORANGE); }
    } else if (pick==3) { bond_add(i,3);world.mind.hurt=smaller(world.mind.hurt+10,100);mind_need(NEEDCOMPANY,50);labor.bonus-=2;for (k=0,n=0;n<IDEAS;n++) { if (knows(i,n)&&!knows(TOWNYOU,n)&&!k) { world.your_ideas|=1<<n;k=1; } } mind_learn(rand_range(0,SKILLS-1),100);remember_home("They sat on the edge of the chair and told you about Vienna. You learned a lot and got a little cold. -2% harvest.",MAGENTA); }
    else { remember_home("The mosquitoes left you a card.",GRAY); }
    return 1;
}

int site_visit(struct game* g,int* ans) {
    struct event_info e;
    int n=site_going(),pick,cost,i,k;
    const char* options[4]={ "","Go up there and help (-4% harvest)","Tell them it's crooked","Ask what it's for" };
    char text[EVENTTEXTLEN],line[300],money[60];
    struct worksite *s;
    if (n<0) { return 0; }
    s=&world.site[n];i=spot_of(s->boss);if (i==NOBODY) { return 0; }
    cost=bigger(1,town_dollars(site_table[s->used-1].cost/7));text[0]='\0';
    world_story(text,"@ has been building % since ",s->boss,0,XSITE,s->used-1);text_add_int(text,s->start);text_add(text,". It's ");text_add_int(text,s->share);text_add(text,"% done, and the ");text_add(text,s->money<5?"money's all done. ":"other part is just sky. ");
    if (s->used==SITESTATUE+1&&s->who) { world_story(text,"It's going to be @, and there's a fight about the nose. ",s->who,0,XNOTHING,0); }
    text_add(text,"They've got a jar with them and they're shaking it.");
    copy_string(money,"Put in $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"Somebody's building something",CYAN);pick=show_event(&e,text,options,4,ans);line[0]='\0';
    if (pick==1&&cant_pay(g,cost)) { return 1; }
    if (pick==1) { g->money-=cost;book_add("For the town's building",-cost);s->money+=site_table[s->used-1].cost/6;s->stuck=0;bond_add(i,2);standing_add(6);remember_home("They're putting your name on a brick. It's an inside brick.",GREEN); }
    else if (pick==2) { labor.bonus-=4;s->share=smaller(s->share+8+world.mind.skill[SKILLWOOD],99);mind_learn(SKILLWOOD,100);mind_need(NEEDWORK,45);bond_add(i,3);standing_add(4);if (rand_range(1,100)<=12) { world.mind.hurt=smaller(world.mind.hurt+25,100);remember_home("You fell off of it, onto the jar. -4% harvest.",ORANGE); } else { remember_home("You can see your place from up there. Somebody left the gate open. -4% harvest.",GREEN); } }
    else if (pick==3) { bond_add(i,-3);k=rand_range(0,1);s->share=bigger(s->share-(k?10:0),1);if (k) { world.plot[s->plot].shape=100; } remember_home(k?"It was. They took down the top part and didn't look at you.":"It wasn't. You were standing on a hill.",k?WHITE:ORANGE); }
    else { text_add(line,"\"");text_add(line,site_table[s->used-1].does);text_add(line,"\" That's what they said, anyway, and they'd clearly practiced it.");remember_home(line,CYAN); }
    return 1;
}

int order_visit(struct game* g,int* ans) {
    struct event_info e;
    struct decree *d=&world.decree;
    const char* yours[4]={ "","","","No signs" };
    const char* options[4]={ "","Say you'll do it, and do it (-2% harvest)","Do it so much that it's a problem","Paint over the sign" };
    char text[EVENTTEXTLEN],line[300],fine[60],name[3][90];
    int pick,k,kind[3],cost=bigger(1,town_dollars(3)),mayor=town.mayor;
    text[0]='\0';line[0]='\0';
    if (!d->used) {
        if (mayor!=TOWNYOU) { return 0; }
        for (k=0;k<3;k++) { kind[k]=(rand_range(0,ORDERS/3-1)*3+k)%ORDERS;name[k][0]='\0';text_add(name[k],"From now on, ");add_order(name[k],kind[k]);yours[k]=name[k]; }
        copy_string(text,"You're the mayor, and there's a board, a brush and a wall. You've had some ideas in the bath. Nobody can stop you from putting up a sign, and the clerk has already tried.");
        town_event(&e,"Something for the wall",CYAN);pick=show_event(&e,text,yours,4,ans);
        if (pick<4) { order_given(kind[pick-1],RECYOU,g->year);standing_add(order_table[kind[pick-1]].stress>0?-4:6);mind_need(NEEDWORK,30);remember_home(order_table[kind[pick-1]].stress>0?"They're doing it. They're looking at you while they do it.":"They like it. Somebody added a heart.",order_table[kind[pick-1]].stress>0?ORANGE:GREEN); }
        else { mind_calm(3);remember_home("You painted the wall instead. It's a good wall.",WHITE); }
        return 1;
    }
    if (mayor<0) { return 0; }
    text_add(text,"There's a man at your gate with a badge he made. The sign says ");add_order(text,d->used-1);text_add(text,". \"");text_add(text,order_table[d->used-1].why);
    text_add(text,"\" He's got you down in the book for forgetting. ");world_story(text,"It's @'s sign, so it's @'s book, too.",rec_of(mayor),0,XNOTHING,0);
    copy_string(fine,"Pay the fine $");text_add_int(fine,cost);options[0]=fine;
    town_event(&e,"A man with a homemade badge",ORANGE);pick=show_event(&e,text,options,4,ans);
    if (pick==1&&cant_pay(g,cost)) { return 1; }
    if (pick==1) { g->money-=cost;book_add("Not listening to a sign",-cost);town.who[mayor].money+=cost;remember_home("He gave you change in buttons, and a small salute.",WHITE); }
    else if (pick==2) { labor.bonus-=2;bond_add(mayor,1);remember_home("It isn't that bad. You've started telling other people. -2% harvest.",WHITE); }
    else if (pick==3) {
        if (rand_range(1,100)<=50+town.standing/4) { d->until=g->year;standing_add(8);mind_calm(8);bond_add(mayor,-2);world_story(line,"So did everybody else. It went on for nine days, in front of @'s window. The sign comes down this year.",rec_of(mayor),0,XNOTHING,0);remember_home(line,GOLD); }
        else { bond_add(mayor,2);world_story(line,"@ loved it. It's going to be two signs.",rec_of(mayor),0,XNOTHING,0);d->until+=3;remember_home(line,ORANGE); }
    } else if (rand_range(1,100)<=55) { d->until=g->year;standing_add(5);remember_home("It says NEVER MIND now. Nobody's asked who did it, and four people said thank you.",GREEN); }
    else { world.mind.stress=smaller(world.mind.stress+8,100);standing_add(-3);labor.bonus-=3;bond_add(mayor,-2);remember_home("You spent two nights in the jail, and it's a blue door now, and so are you. -3% harvest.",RED); }
    return 1;
}

int town_deep_visits(struct game* g,int* ans) {
    if (world.mine.used&&(world.mine.strike||world.mine.timber<35)&&rand_range(0,1)&&mine_visit(g,ans)) { return 1; }
    switch (rand_range(0,town.mayor==TOWNYOU?13:11)) {
        case 0: case 1: { return gang_visit(g,ans); }
        case 2: case 3: { return mine_visit(g,ans); }
        case 4: { return pet_visit(g,ans); }
        case 5: case 6: { return pale_visit(ans); }
        case 10: case 11: case 12: case 13: { return order_visit(g,ans); }
    }
    return site_visit(g,ans);
}

/* ═══ visits about beasts, things and talk ══════════════════════════════ */

/* What goes on in town.c ends up on your porch. Every one of these is about somebody or something that's really in there */

/* "Two people saw somebody run." */
const char* seen_text[4]={ "Nobody saw anything. ","One person saw a hat. ","Two people saw somebody run. ","Three people saw it, and they agree on the boots. " };

int jury_duty(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "Guilty","Not guilty","Look around first (-4% harvest)" };
    char text[EVENTTEXTLEN],line[400];
    struct crime *c=NULL;
    int n,i,v,pick,guilty,right;
    for (n=0;n<CRIMES;n++) { if (world.crime[n].used&&world.crime[n].state==CRIMETRIAL&&spot_of(world.crime[n].suspect)!=NOBODY) { c=&world.crime[n]; } }
    if (c==NULL||rand_range(1,100)>70) { return 0; }
    i=spot_of(c->suspect);v=spot_of(c->victim);right=c->suspect==c->who;
    text[0]='\0';world_story(text,"You're on the jury. The sheriff says @ did it, to #. ",c->suspect,c->victim,XNOTHING,0);
    text_add(text,"It's about: ");text_add(text,crime_names[c->kind]);text_add(text,". ");text_add(text,seen_text[c->seen]);
    if (v!=NOBODY) { text_add(text,world.feel[i][v]<=-40?"Everybody knows they can't stand each other. ":world.feel[i][v]>=30?"The two of them always got along. ":"They hardly know each other. "); }
    text_add(text,town.who[i].money<8?"There's no money in that house. ":"");
    text_add(text,world.soul[i].nature[NATUREHONEST]>=65?"You never heard of them telling a lie. ":world.soul[i].nature[NATUREHONEST]<=35?"They've lied about smaller things. ":"");
    text_add(text,town_opinion(i)<=-5?"The town made up its mind already.":"The room is quiet.");
    town_event(&e,"Jury duty",WHITE);
    pick=show_event(&e,text,options,3,ans);
    if (pick==3) {
        labor.bonus-=4;
        if (rand_range(1,100)<=80) { copy_string(text,right?"You found the ladder in their shed, and it's wet. It looks like they did it.":"You tried the boots on them. They don't fit, not even close. It looks like it was somebody else."); }
        else { copy_string(text,"You looked around for two days. You found a nice stick."); }
        options[2]="Leave it to the others";
        pick=show_event(&e,text,options,3,ans);
    }
    guilty=pick==1?rand_range(1,100)<=85:pick==2?rand_range(1,100)<=20:rand_range(0,1);
    line[0]='\0';
    world_story(line,guilty?"The jury said guilty. ":"The jury said not guilty. ",c->suspect,c->victim,XNOTHING,0);
    if (pick==2) { bond_add(i,2);if (!guilty) { soul_memory(i,MEMGIFT,RECYOU,50); } }
    if (pick==1) { bond_add(i,-2); }
    if (v!=NOBODY) { bond_add(v,guilty==(pick==1)?1:-1); }
    trial_ends(c,guilty);
    text_add(line,guilty==(pick==1)?"You go home and sleep fine, mostly.":"You voted the other way and everybody saw.");
    standing_add(guilty==(pick==1)?3:-1);
    remember_home(line,guilty?ORANGE:GREEN);
    return g->year>0;
}

int barn_locked(struct game* g,int* ans) {
    static const char* wants[6]={ "wants bones, copper wire and quiet","drew a picture of a goose and keeps pointing at it","wants the good wood and nobody else's opinion","asked for silver, string and a second candle","keeps saying it isn't done yet, and nobody asked","wants red paint. All of it" };
    struct event_info e;
    const char* options[3]={ "","Hold the lamp all week (-3% harvest)","Leave them to it" };
    char text[EVENTTEXTLEN],money[60],line[300];
    int i=pick_resident(g->year,0,NOBODY),n,pick,cost=bigger(2,town_dollars(5)),odds=45;
    if (i==NOBODY||world.soul[i].jail) { return 0; }
    odds+=world.soul[i].nature[NATUREWONDER]/4;
    text[0]='\0';world_story(text,"@ locked the barn from the inside three days ago. There's hammering at night. Somebody looked through a crack. @ ",rec_of(i),0,XNOTHING,0);
    text_add(text,wants[rand_range(0,5)]);text_add(text,".");
    copy_string(money,"Bring what they need $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"The locked barn",MAGENTA);
    pick=show_event(&e,text,options,3,ans);
    if (pick==1&&g->money>=cost) { pay_town(g,cost,"Things for a barn");odds+=40;bond_add(i,1); }
    else if (pick==2) { labor.bonus-=3;odds+=30;bond_add(i,2); }
    line[0]='\0';
    if (rand_range(1,100)<=odds) {
        n=make_thing(i);
        world_story(line,"@ came out on the ninth day with %. ",rec_of(i),0,XTHING,pack_thing(n));
        if (pick<3&&rand_range(1,100)<=45) {
            deed_add(DEEDGAVE,rec_of(i),RECYOU,pack_thing(n));world.thing[n].owner=RECYOU;
            text_add(line,world.thing[n].kind==THINGTOOL?"Then they gave it to you. +1% harvest, every year.":"Then they gave it to you. It's at your house now.");
        } else { text_add(line,"They won't let anybody touch it."); }
        remember_home(line,GOLD);
    } else { world_story(line,"@ came out with nothing and hasn't said a word about it.",rec_of(i),0,XNOTHING,0);world.soul[i].stress=smaller(100,world.soul[i].stress+30);deed_add(DEEDNOTHING,rec_of(i),0,-1);remember_home(line,GRAY); }
    return 1;
}

int beast_on_farm(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "Go after it alone","Get the neighbors together","Leave a ham out and hope" };
    char text[EVENTTEXTLEN],line[300];
    int n=beast_here(),k,pick,odds,friends=town_friends(g->year),shooter=best_at(SKILLSHOOT);
    struct beast *b;
    if (n<0) { return 0; }
    b=&world.beast[n];b->raids++;labor.bonus-=2;
    text[0]='\0';world_story(text,"% was in your corn last night. -2% of the harvest. It lives at ",0,0,XBEAST,pack_beast(n));text_add(text,lair_names[b->lair]);text_add(text,", and people have been telling stories about it since ");text_add_int(text,b->came);text_add(text,". ");
    if (b->kills) { text_add(text,"It's killed ");text_add_int(text,b->kills);text_add(text,b->kills==1?" person. ":" people. "); }
    text_add(text,"It looked right at you.");
    town_event(&e,"Something in the corn",RED);
    pick=show_event(&e,text,options,3,ans);line[0]='\0';
    if (pick==3) {
        if (rand_range(1,2)==1) { remember_home("It took the ham and left. You'd call that a deal.",GREEN); }
        else { labor.bonus-=2;remember_home("It took the ham and then the corn. -2% harvest.",ORANGE); }
        return 1;
    }
    odds=(pick==1?22:26+smaller(friends,6)*7+(shooter==NOBODY?0:world.soul[shooter].skill[SKILLSHOOT]))+gene_sum(&life.self,GENEMUSCLE)*5+your_things(THINGGUN)*20-beast_bite[b->kind];
    if (rand_range(1,100)<=odds) {
        beast_dies(n,RECYOU,NOBODY);k=new_thing(THINGRUG,RECYOU,RECYOU,8+b->kills*3);
        standing_add(pick==1?14:9);life.self.mood=smaller(100,life.self.mood+20);
        world_story(line,"You got %! It's a rug now, and it has a name too. People buy you pie.",0,0,XBEAST,pack_beast(n));
        kin_log(g->year,GOLD,line,kin.self,0,0);remember_home(line,GOLD);
        return k>=0;
    }
    if (rand_range(1,100)<=beast_bite[b->kind]*5) { life.self.scar=1;labor.bonus-=5;world_story(line,"% got you first. You have a scar and a story. -5% harvest.",0,0,XBEAST,pack_beast(n)); }
    else { labor.bonus-=1;world_story(line,"You followed % for two days, and then noticed it was following you. -1% harvest.",0,0,XBEAST,pack_beast(n)); }
    remember_home(line,RED);
    return 1;
}

int thing_for_sale(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "","Offer half","No thanks" };
    char text[EVENTTEXTLEN],money[60],line[300];
    int n,i=NOBODY,tries,cost,pick;
    for (tries=0;tries<30;tries++) {
        n=rand_range(0,RELICS-1);
        if (world.thing[n].used&&world.thing[n].owner>RECYOU) { i=spot_of(world.thing[n].owner);if (i!=NOBODY) { break; } }
    }
    if (tries==30) { return 0; }
    cost=bigger(2,town_dollars(world.thing[n].worth/3));
    text[0]='\0';world_story(text,"@ is selling %. ",rec_of(i),0,XTHING,pack_thing(n));
    text_add(text,world.thing[n].maker?"It was made by ":"Nobody knows who made it, in ");if (world.thing[n].maker) { add_record(text,world.thing[n].maker);text_add(text," in "); } text_add_int(text,world.thing[n].year);text_add(text,". ");
    if (deed_at(world.thing[n].shows)!=NULL) { text_add(text,"There's a picture on it. ");deed_text(text,deed_at(world.thing[n].shows)); }
    copy_string(money,"Buy it $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"A thing with a name",GOLD);
    pick=show_event(&e,text,options,3,ans);
    if (pick==2) { if (rand_range(1,100)<=20+town.who[i].bond*12) { cost=bigger(1,cost/2); } else { bond_add(i,-1);remember_home("They put it back in the blanket without a word.",ORANGE);return 1; } }
    if (pick==3||g->money<cost) { remember_home(pick==3?"You let it go. Somebody else will have it by Sunday.":"You couldn't pay for it. You held it for a while.",GRAY);return 1; }
    pay_town(g,cost,"A thing with a name");town.who[i].money+=world.thing[n].worth/3;world.thing[n].owner=RECYOU;deed_add(DEEDSOLD,rec_of(i),RECYOU,pack_thing(n));
    line[0]='\0';world_story(line,"You own % now.",0,0,XTHING,pack_thing(n));if (world.thing[n].kind==THINGTOOL) { text_add(line," +1% harvest, every year."); }
    remember_home(line,GOLD);
    return 1;
}

int talk_about_you(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "Laugh and say it's all true","Find out who started it","Say something worse about them" };
    char text[EVENTTEXTLEN],line[300];
    int kind=rand_range(0,RUMORKINDS-1),i=pick_resident(g->year,0,NOBODY),n,pick;
    for (n=0;n<8&&i!=NOBODY&&town.who[i].bond>=2;n++) { i=pick_resident(g->year,0,NOBODY); }
    if (i==NOBODY) { return 0; }
    copy_string(text,"The store went quiet when you walked in. It turns out the whole town says that your family ");
    text_add(text,kind==0?"waters the milk":kind==1?"buried money in the orchard":kind==2?"can't read":kind==3?"talks to a scarecrow":kind==4?"has another family in Ohio":kind==5?"is related to a king":kind==6?"never paid for that hat":"saw a ghost and owes it money");text_add(text,".");
    town_event(&e,"What people say",YELLOW);
    pick=show_event(&e,text,options,3,ans);line[0]='\0';
    if (pick==1) { if (rumor_bite[kind]<-8) { standing_add(-5);remember_home("Nobody laughed with you. That was the wrong one to laugh about.",ORANGE); } else { standing_add(5);remember_home("Everybody laughed. It's hard to gossip about somebody who's enjoying it.",GREEN); } }
    else if (pick==2) {
        if (rand_range(1,100)<=45+gene_sum(&life.self,GENEWITS)*8) { bond_add(i,-1);standing_add(4);world_story(line,"It was @. You asked about it in front of everybody and they looked at their boots.",rec_of(i),0,XNOTHING,0);feel_add(pick_resident(g->year,0,i),i,-20); }
        else { standing_add(-3);world_story(line,"You decided it was @. It wasn't @.",rec_of(i),0,XNOTHING,0);bond_add(i,-2); }
        remember_home(line,GOLD);
    } else { standing_add(rand_range(0,1)?-6:2);world.soul[i].stress=smaller(100,world.soul[i].stress+20);world_story(line,"You said @ kisses the pig. Now people talk about that. The pig's fine.",rec_of(i),0,XNOTHING,0);remember_home(line,ORANGE); }
    return 1;
}

int what_they_want(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "","Tell them they can do it","Say it's a dumb idea" };
    char text[EVENTTEXTLEN],money[60],line[300];
    int i=pick_resident(g->year,0,NOBODY),n,cost=bigger(3,town_dollars(9)),pick;
    for (n=0;n<12&&i!=NOBODY&&(world.soul[i].wish_year||world.soul[i].wish>7||world.soul[i].jail);n++) { i=pick_resident(g->year,0,NOBODY); }
    if (i==NOBODY||n==12) { return 0; }
    text[0]='\0';world_story(text,"@ sat on your fence and talked until dark. All they ever wanted is to %. They never told anybody, and now they've told you.",rec_of(i),0,XWISH,world.soul[i].wish);
    copy_string(money,"Help them out $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"On the fence",CYAN);
    pick=show_event(&e,text,options,3,ans);line[0]='\0';
    if (pick==1&&g->money>=cost) {
        pay_town(g,cost,"Somebody's wish");bond_add(i,3);standing_add(4);soul_memory(i,MEMGIFT,RECYOU,80);world.soul[i].stress=bigger(0,world.soul[i].stress-30);
        n=world.soul[i].wish;
        if (n==2) { world.soul[i].skill[best_skill(i)]=SKILLMOST; }
        if (n==3) { make_thing(i); }
        if (n==4) { town.who[i].money+=40; }
        if (n==0) { for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&n!=i) { feel_add(n,i,25); } } }
        world_story(line,"You helped. @ cried into your good towel. +3 bond.",rec_of(i),0,XNOTHING,0);remember_home(line,GREEN);
    } else if (pick==3) { bond_add(i,-3);world.soul[i].stress=smaller(100,world.soul[i].stress+25);remember_home("They laughed too, a second late. Then they went home.",ORANGE); }
    else { bond_add(i,1);world.soul[i].stress=bigger(0,world.soul[i].stress-10);remember_home("They walked home a little taller. +1 bond.",GREEN); }
    return 1;
}

int club_asks(struct game* g,int* ans) {
    struct event_info e;
    const char* options[2]={ "","No thanks" };
    char text[EVENTTEXTLEN],money[60],line[300];
    int n,i,cost=bigger(1,town_dollars(2)),pick;
    for (n=0;n<CLUBS;n++) { if (world.club[n].used&&!world.club[n].gone&&spot_of(world.club[n].leader)!=NOBODY&&rand_range(0,1)) { break; } }
    if (n==CLUBS||world.your_club) { return 0; }
    text[0]='\0';world_story(text,"@ runs the %. They need one more for the picture, and they thought of you. There are ",world.club[n].leader,0,XCLUB,world.club[n].name);
    text_add_int(text,club_members(n));text_add(text," members and one chair everybody fights over.");
    copy_string(money,"Join $");text_add_int(money,cost);options[0]=money;
    town_event(&e,"A club",CYAN);
    pick=show_event(&e,text,options,2,ans);
    if (pick==2||g->money<cost) { bond_add(spot_of(world.club[n].leader),-1);remember_home("They took the picture without you. It has a gap in it.",GRAY);return 1; }
    pay_town(g,cost,"Club dues");world.your_club=n+1;
    for (i=0;i<TOWNSPOTS;i++) { if (town.who[i].used&&world.soul[i].club==n+1) { bond_add(i,1); } }
    line[0]='\0';world_story(line,"You're in the % now. Every member likes you a little more, and there's a handshake.",0,0,XCLUB,world.club[n].name);deed_add(DEEDJOINED,RECYOU,0,world.club[n].name);
    remember_home(line,GREEN);
    return 1;
}

int secret_love(struct game* g,int* ans) {
    struct event_info e;
    const char* options[3]={ "Write the letter for them","Tell them to say it out loud","Tell them to forget it" };
    char text[EVENTTEXTLEN],line[300];
    int n,i=NOBODY,b=NOBODY,pick;
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&world.soul[n].love&&resident_age(n,g->year)>=18&&spot_of(world.soul[n].love)!=NOBODY&&(i==NOBODY||rand_range(0,2)==0)) { i=n;b=spot_of(world.soul[n].love); } }
    if (i==NOBODY||town.who[b].spouse!=NOBODY||town.who[i].spouse!=NOBODY||resident_age(b,g->year)<18) { return 0; }
    text[0]='\0';world_story(text,freight.horses?"@ has something to say and has been saying it to your horse. It's about #.":"@ has something to say and has been saying it to your dog. It's about #.",rec_of(i),rec_of(b),XNOTHING,0);
    town_event(&e,"Somebody's secret",MAGENTA);
    pick=show_event(&e,text,options,3,ans);line[0]='\0';
    n=20+world.feel[b][i]/2+(pick==1?gene_sum(&life.self,GENEWITS)*10:world.soul[i].skill[SKILLTALK]*3);
    if (pick==3) { world.soul[i].love=0;bond_add(i,-1);soul_memory(i,MEMLOVE,rec_of(b),-40);remember_home(freight.horses?"They nodded for a long time. The horse looked at you.":"They nodded for a long time. The dog looked at you.",GRAY); }
    else if (rand_range(1,100)<=n) {
        feel_add(i,b,60);feel_add(b,i,80);bond_add(i,2);bond_add(b,1);standing_add(3);
        if (!close_kin(i,b)) { marry_residents(i,b); }
        world_story(line,"It worked! @ and # were married before the ink was dry.",rec_of(i),rec_of(b),XNOTHING,0);town_log(g->year,GOLD,line);remember_home(line,GOLD);
    } else { feel_add(b,i,-10);world.soul[i].love=0;soul_memory(i,MEMLOVE,rec_of(b),-50);world_story(line,"# said that was very nice, and shut the door.",rec_of(i),rec_of(b),XNOTHING,0);remember_home(line,ORANGE); }
    return 1;
}

/* 1 when something happened */
int soul_visits(struct game* g,int* ans) {
    int pick;
    if (world.contest==g->year) { world.contest=0;remember_home("You won the county mustache contest! They used a ruler.",GOLD); }
    if (jury_duty(g,ans)) { return 1; }
    if (rand_range(1,100)>74) { return 0; }
    pick=rand_range(1,200);
    if (pick>150) { if (town_deep_visits(g,ans)) { return 1; } pick-=50; }
    if (pick>100) { if (deep_visits(g,ans)) { return 1; } pick-=50; }
    if (pick<=30&&near_visits(g,ans)) { return 1; }
    if (pick>30&&pick<=52&&culture_visits(g,ans)) { return 1; }
    if (pick>52&&pick<=74&&dark_visits(g,ans)) { return 1; }
    switch (rand_range(0,9)) {
        case 0: case 1: { return barn_locked(g,ans); }
        case 2: case 3: { return beast_on_farm(g,ans); }
        case 4: { return thing_for_sale(g,ans); }
        case 5: { return talk_about_you(g,ans); }
        case 6: case 7: { return what_they_want(g,ans); }
        case 8: { return club_asks(g,ans); }
    }
    return secret_love(g,ans);
}

/* ═══ sickness ══════════════════════════════════════════════════════════ */

/*
Sickness that goes from person to person. It comes to town on a boat, a wagon or a train, and then every week everybody
who has it can give it to somebody: people in the same house first, then the houses next to theirs, kids at school, and
anybody at church. Bad water runs down the river lots. Some people can't get some of them twice, so the town gets safer
after a bad year, and less safe as kids are born who never had it.
*/

#define SICKS 8
#define SICKWEEKS 30
#define SICKLOG 60
#define SICKHOME 24      /* the most people at your place we keep track of */
#define SICKPEOPLE (TOWNSPOTS+SICKHOME)
#define WAYWATER 0
#define WAYAIR 1
#define WAYSCHOOL 2
#define SICKCHOLERA 0
#define SICKFLU 1
#define SICKPOX 2
#define LOTSWIDE 11      /* houses in a row. The first row is on the river */

struct sick_info {
    const char* name;
    const char* died;    /* "died of @" */
    int way;
    int river,road;      /* how it likes to travel */
    int gives;           /* how many people one sick person gives it to when nobody's had it, in tenths */
    int weeks;
    int death;           /* out of 1000 who get it */
    int once;            /* 1: nobody gets it twice */
    int odds;            /* out of 1000 years */
    int first,last;
    int illness,cause;   /* spots in illness_table and cause_words */
    unsigned int color;
};
/* Begin comma spacing override so lots of rows fit on a line */
const struct sick_info sick_table[SICKS]={
    { "Cholera","cholera",WAYWATER,9,2,21,2,210,0,8,1832,1875,ILLCHOLERA,CAUSECHOLERA,GREEN },
    { "The flu","the flu",WAYAIR,3,6,20,2,9,0,60,1750,1922,ILLFLU,CAUSEFLU,CYAN },
    { "Smallpox","smallpox",WAYAIR,4,6,38,3,170,1,38,1750,1899,10,CAUSEFEVER,RED },
    { "Measles","the measles",WAYSCHOOL,3,6,70,2,18,1,70,1750,1922,11,CAUSEFEVER,MAGENTA },
    { "Scarlet fever","scarlet fever",WAYSCHOOL,2,5,29,3,60,1,34,1790,1915,12,CAUSEFEVER,ORANGE },
    { "Typhoid","typhoid",WAYWATER,8,2,17,3,95,1,36,1780,1916,13,CAUSEFEVER,OLIVE },
    { "The strangles","the strangles",WAYSCHOOL,2,5,25,3,120,1,28,1760,1912,14,CAUSEFEVER,GOLD },
    { "The hiccups","the hiccups",WAYAIR,1,6,45,1,0,0,12,1800,1922,15,CAUSEFEVER,WHITE }
};
/* End comma spacing override */

struct outbreak { int year,kind,by,cases,dead,home; };
struct sick_town {
    int kind,year;             /* the last one that came, and when. year 0 is never */
    int weeks[SICKWEEKS];      /* how many had it every week */
    int house[TOWNSPOTS];      /* 0 empty, 1 fine, 2 sick, 3 somebody died */
    int home;                  /* the same for yours */
    int open;                  /* percent of the town that could catch it when it came */
    int spread;                /* how many the first ones gave it to, in tenths */
    int lost;                  /* percent of this harvest staying away from everybody costs */
    int count;
    struct outbreak log[SICKLOG];
};
struct sick_town sick;
int sick_work() { return sick.lost; } /* percent of the harvest */

void sick_start(void) { mem_set(&sick,0,sizeof(sick)); }

const char* sick_by(int by) { return by==0?"on a flatboat":by==1?"in a wagon":"on the train"; }

/* whose house somebody sleeps in: their husband's, their father's, or their own */
int sick_lot(int i,int year) {
    const struct resident *r=&town.who[i];
    if (r->spouse!=NOBODY&&r->person.female) { return r->spouse; }
    if (resident_age(i,year)<20&&r->father!=NOBODY&&town.who[r->father].used) { return r->father; }
    if (resident_age(i,year)<20&&r->mother!=NOBODY&&town.who[r->mother].used) { return r->mother; }
    return i;
}

struct patient {
    struct person *who;
    int lot;       /* TOWNSPOTS is your farm */
    int spot;      /* in the town, or in labor.kids, or in roster.people */
    int sort;      /* 0 town, 1 you, 2 your wife, 3 a kid, 4 a worker */
    int state;     /* 0 never had it, 1 and up weeks left, -1 over it, -2 died */
    int young;
    int gave;
    int danger;    /* percent of how likely somebody else would be to catch it */
};
struct patient patients[SICKPEOPLE];
int patient_count=0;

void patient_add(struct person* who,int lot,int spot,int sort,int year) {
    struct patient *p;
    if (patient_count>=SICKPEOPLE) { return; }
    p=&patients[patient_count++];
    p->who=who;p->lot=lot;p->spot=spot;p->sort=sort;p->state=0;p->gave=0;p->danger=100;
    p->young=year-who->born<15;
}
void find_patients(int year,int yours) {
    int n;
    patient_count=0;
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used) { patient_add(&town.who[n].person,sick_lot(n,year),n,0,year); } }
    if (!yours) { return; }
    patient_add(&life.self,TOWNSPOTS,0,1,year);
    if (house.married) { patient_add(&life.town[house.partner].person,TOWNSPOTS,house.partner,2,year); }
    for (n=0;n<labor.kid_count;n++) { if (labor.kids[n].status==KIDHOME) { patient_add(&labor.kids[n].person,TOWNSPOTS,n,3,year); } }
    for (n=0;n<roster.count;n++) { if (!roster.people[n].away) { patient_add(&roster.people[n].person,TOWNSPOTS,n,4,year); } }
}

int sick_gene(int kind) { return kind==SICKFLU?HIDFLU:sick_table[kind].way==WAYWATER?HIDCHOLERA:kind==SICKPOX||kind==6?HIDLUNGS:NOGENE; }
int is_safe(const struct person* p,int kind) { return sick_table[kind].once&&((p->immune>>kind)&1); }

/* how close two people are, for a sickness that goes this way. The farm is a ride away from everybody */
int sick_near(const struct patient* a,const struct patient* b,int way) {
    int far,near=1;
    if (a->lot==b->lot) { return 34; }
    if (a->lot==TOWNSPOTS||b->lot==TOWNSPOTS) { return way==WAYSCHOOL&&a->young&&b->young?5:1; }
    far=abs_val(a->lot%LOTSWIDE-b->lot%LOTSWIDE)+abs_val(a->lot/LOTSWIDE-b->lot/LOTSWIDE);
    near+=far==1?6:far==2?2:0;
    if (a->young&&b->young) { near+=way==WAYSCHOOL?9:3; }
    /* it goes to church too, and it stays away from people who can't stand each other */
    if (a->sort==0&&b->sort==0&&way!=WAYWATER) {
        const struct soul *s=&world.soul[a->spot],*q=&world.soul[b->spot];
        near+=(s->faith&&s->faith==q->faith?1:0)+(s->club&&s->club==q->club?2:0)+(town.who[a->spot].pal==b->spot?4:0)-(town.who[a->spot].foe==b->spot?near-1:0);
    }
    if (way==WAYWATER&&world.land.river&&a->lot/LOTSWIDE==0&&b->lot/LOTSWIDE==0) { near+=6; }
    return near;
}

/* percent of the town that can't get it */
int safe_share(int kind) {
    int n,all=0,safe=0;
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used) { all++;safe+=is_safe(&town.who[n].person,kind); } }
    return safe*100/bigger(all,1);
}
/* percent that has to be safe before it dies out on its own */
int safe_enough(int kind) { return 100-1000/bigger(sick_table[kind].gives,10); }

/* which one comes to town this year, or -1 */
int sick_comes(int year) {
    int n,kind,odds,going=epidemic(year);
    if (going) { return going==ILLCHOLERA?SICKCHOLERA:SICKFLU; }
    for (n=0;n<SICKS;n++) {
        kind=(year+n*3)%SICKS;
        if (year<sick_table[kind].first||year>sick_table[kind].last) { continue; }
        odds=sick_table[kind].odds*(year>=1890?6:year>=1850?12:10)/10; /* trains bring more of everything, and then somebody invents soap */
        if (rand_range(1,1000)<=odds) { return kind; }
    }
    return -1;
}

/* what you do about it. The answer changes how likely your house is to catch it, and maybe the town */
void sick_choice(struct game* g,int kind,int by,int* farm,int* road,int* shut,int* ans) {
    struct event_info e;
    char text[EVENTTEXTLEN],a[60],b[60],shot[60];
    const char* options[4];
    int count=3,cost=bigger(1,town_dollars(kind==SICKPOX?5:2)),pick,n;
    const struct sick_info *info=&sick_table[kind];
    labor_event(&e,info->name,info->color);
    copy_string(text,info->name);text_add(text," came to town ");text_add(text,sick_by(by));text_add(text,". ");
    text_add_int(text,sick.open);text_add(text,"% of the town could get it. One sick person usually gives it to ");
    text_add_int(text,(info->gives+5)/10);text_add(text," more. ");
    if (info->death>=5) { text_add(text,"About ");text_add_int(text,bigger(info->death/10,1));text_add(text," out of 100 who get it die."); }
    else { text_add(text,"Nobody ever died of it. Some of them wanted to."); }
    copy_string(a,"Stay on the farm, -5% harvest");
    copy_string(b,info->way==WAYWATER?"Boil all the water, -2% harvest":"Go to town like always");
    copy_string(shot,kind==SICKPOX&&g->year>=1802?"Scratch everybody with cowpox $":"Soap, vinegar and open windows $");text_add_int(shot,cost);
    options[0]=a;options[1]=b;options[2]=shot;
    if (town.mayor==TOWNYOU||town.standing>=55) { options[count++]="Get the town to shut its doors"; }
    pick=show_event(&e,text,options,count,ans);
    if (pick==1) { *road=15;sick.lost=5; }
    else if (pick==2&&info->way==WAYWATER) { *farm=35;sick.lost=2; }
    else if (pick==3&&g->money>=cost) {
        g->money-=cost;year_cost_add("Medicine",cost);town_pay(JOBSHOPKEEPERS,cost);
        if (kind==SICKPOX&&g->year>=1802) {
            for (n=0;n<patient_count;n++) { if (patients[n].sort) { patients[n].who->immune|=1<<SICKPOX; } }
            remember_home("Everybody on the farm has a sore arm and can't get smallpox anymore.",GREEN);
        } else { *farm=60; }
    } else if (pick==4) { *shut=50;*road=60;standing_add(-4);remember_home("The town shut its doors for a month. The storekeeper isn't speaking to you.",GRAY); }
}

/* the ones who didn't make it at your place. From the back, so nobody's spot moves before we get to them */
void sick_home_deaths(struct game* g,int kind,int* ans) {
    int n,i;
    char text[200];
    const struct sick_info *info=&sick_table[kind];
    for (n=patient_count-1;n>=0;n--) {
        struct patient *p=&patients[n];
        if (p->state!=-2||!p->sort) { continue; }
        i=p->spot;text[0]='\0';
        if (p->sort==2) { lose_wife(g,info->cause,ans);continue; }
        if (p->sort==3) {
            add_kid_name(text,&labor.kids[i]);text_add(text,"died of ");text_add(text,info->died);text_add(text,". Age ");text_add_int(text,kid_age(&labor.kids[i],g->year));text_add(text,".");
            kin_dies(labor.kids[i].book,g->year,info->cause);remove_child(i);
            life.self.mood=bigger(life.self.mood-20,0);history_add(ORANGE,text);
        } else {
            int c;
            add_hand_name(text,roster.people[i].id);text_add(text," died of ");text_add(text,info->died);text_add(text,". You buried them on the hill.");
            c=cousin_with_id(roster.people[i].id);
            if (life.dad_hand&&roster.people[i].id+1==life.dad_hand) { kin_dies(kin.who[kin.self].father,g->year,info->cause); }
            release_hand(i);if (c>=0) { kin_dies(life.cousins[c].book,g->year,info->cause);new_cousin(c,g->year); }
        }
        remember_home(text,ORANGE);
    }
}

/* one year of it. Without a game it's only the town */
void sickness_year(struct game* g,int year,int* ans) {
    int n,m,week,kind,by,farm=100,road=100,shut=100,now,cases=0,dead=0,first=0,firsts=0,total,home=0,home_dead=0,said=0,open,force,odds;
    int push[SICKPEOPLE];
    const struct sick_info *info;
    char text[400],who[200];
    sick.lost=0;
    /* the doctor scratches a few people with cowpox every year */
    if (year>=1804) {
        for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&rand_range(1,100)<=(law_on(LAWDOCTOR)?7:year>=1870?5:2)) { town.who[n].person.immune|=1<<SICKPOX; } }
    }
    kind=sick_comes(year);if (kind<0) { return; }
    info=&sick_table[kind];force=epidemic(year)!=0;
    by=year>=1855&&rand_range(1,10)<=6?2:rand_range(1,info->river+info->road)<=info->river&&world.land.river?0:1;
    find_patients(year,g!=NULL);
    for (n=0,open=0,total=0;n<patient_count;n++) { if (!patients[n].sort) { total++;open+=!is_safe(patients[n].who,kind); } }
    open=open*100/bigger(total,1);if (open<12&&!force) { return; } /* it came and went and nobody noticed */
    mem_set(sick.weeks,0,sizeof(sick.weeks));mem_set(sick.house,0,sizeof(sick.house));
    sick.kind=kind;sick.year=year;sick.open=open;sick.home=g!=NULL;sick.spread=0;
    if (g!=NULL) { sick_choice(g,kind,by,&farm,&road,&shut,ans); }
    for (n=0;n<patient_count;n++) {
        struct patient *p=&patients[n];
        if (!p->sort) { sick.house[p->lot]=1; }
        if (is_safe(p->who,kind)) { p->state=-1; }
        p->danger=catches(p->who,sick_gene(kind))*(p->sort?farm:law_on(LAWDOCTOR)?85:100)/100;
        /* it doesn't get down into a deep well, and it doesn't come out of a faucet much */
        if (info->way==WAYWATER&&(p->sort?world.land.well_deep>8:world.land.pipes)) { p->danger/=2; }
        if (info->way==WAYWATER) { p->danger=p->danger*(200-idea_help(1))/200; }
        /* you and yours do whatever you believe */
        if (p->sort) { p->danger=p->danger*(info->way==WAYWATER&&(world.your_ideas>>1&1)?50:100)/100*(kind==SICKPOX&&(world.your_ideas>>5&1)?25:100)/100*(100+(world.your_ideas>>15&1)*20+(world.your_ideas>>16&1)*12)/100; }
        if (kind==SICKPOX) { p->danger=p->danger*(200-idea_help(5))/200; }
        if (!p->sort) { p->danger=p->danger*(100+(world.soul[p->spot].ideas>>15&1)*20+(world.soul[p->spot].ideas>>16&1)*12)/100; }
        if (info->way==WAYSCHOOL&&!p->young) { p->danger=p->danger*6/10; }
    }
    /* two people get off the boat with it, or shake hands with whoever did. After that it's on its own */
    for (n=0;n<200&&first<(force?3:2);n++) {
        m=rand_range(0,patient_count-1);
        if (patients[m].sort||patients[m].state||(by==0&&patients[m].lot/LOTSWIDE>1)) { continue; }
        patients[m].state=info->weeks;first++;
    }
    for (week=0;week<SICKWEEKS;week++) {
        for (n=0;n<patient_count;n++) { push[n]=0; }
        for (m=0,now=0;m<patient_count;m++) {
            if (patients[m].state<=0) { continue; }
            now++;total=0;
            for (n=0;n<patient_count;n++) { if (n!=m) { total+=sick_near(&patients[n],&patients[m],info->way); } }
            for (n=0;n<patient_count;n++) {
                if (n==m||patients[n].state) { continue; }
                odds=sick_near(&patients[n],&patients[m],info->way)*info->gives*(force?13:10)*100/(bigger(total,1)*info->weeks);
                if (patients[n].lot!=patients[m].lot) { odds=odds*(patients[n].sort||patients[m].sort?road:shut)/100; }
                push[n]+=odds;
                if (week<4&&rand_range(1,10000)<=odds) { patients[m].gave++; }
            }
        }
        sick.weeks[week]=now;
        if (!now) { break; }
        for (n=0;n<patient_count;n++) {
            struct patient *p=&patients[n];
            if (p->state>0&&--p->state==0) {
                p->state=-1;cases++;p->who->immune|=1<<kind;
                /* small kids and old people have it worst. At your place somebody sits up with them */
                odds=info->death*(year-p->who->born<4||year-p->who->born>60?15:10)/10*(force&&kind==SICKFLU?9:1);
                if (p->sort) { home++;odds/=p->sort==4?2:4;if (p->sort==1) { odds=0; } if (p->sort==3&&!p->young) { odds/=2; } }
                if (rand_range(1,1000)<=odds) { p->state=-2;dead++;home_dead+=p->sort!=0; }
                if (!p->sort) { sick.house[p->lot]=bigger(sick.house[p->lot],p->state==-2?3:2); }
                if (p->sort&&p->state!=-2) { p->who->illness=info->illness;p->who->sick_until=year; }
            } else if (!p->state&&rand_range(1,10000)<=push[n]*p->danger/100) { p->state=info->weeks+1; }
        }
    }
    for (n=0;n<patient_count;n++) { if (patients[n].gave) { sick.spread+=patients[n].gave;firsts++; } }
    sick.spread=sick.spread*10/bigger(firsts,1);
    if (home) { sick.home=home_dead?3:2; }
    /* the book of it */
    if (sick.count==SICKLOG) { for (n=1;n<SICKLOG;n++) { sick.log[n-1]=sick.log[n]; } sick.count--; }
    sick.log[sick.count].year=year;sick.log[sick.count].kind=kind;sick.log[sick.count].by=by;sick.log[sick.count].cases=cases;sick.log[sick.count].dead=dead;sick.log[sick.count++].home=home;
    copy_string(text,info->name);text_add(text," came ");text_add(text,sick_by(by));text_add(text,". ");text_add_int(text,cases);text_add(text,cases==1?" person had it":" people had it");
    if (dead) { text_add(text," and ");text_add_int(text,dead);text_add(text," died."); } else { text_add(text," and everybody lived."); }
    town_log(year,info->color,text);
    if (g!=NULL) {
        who[0]='\0';
        for (n=0;n<patient_count;n++) {
            struct patient *p=&patients[n];
            if (!p->sort||p->who->illness!=info->illness||p->who->sick_until!=year||p->state==-2||said>=4) { continue; }
            if (said++) { text_add(who,", "); }
            if (p->sort==1) { text_add(who,"you"); } else if (p->sort==2) { text_add(who,local_name(p->spot)); }
            else if (p->sort==3) { text_add(who,kid_names[labor.kids[p->spot].name]); } else { add_hand_name(who,roster.people[p->spot].id); }
        }
        if (said) { text_add(text," At your place it got ");text_add(text,who);text_add(text,home>said?" and more.":"."); }
        else { text_add(text,home?"":" It never got to your farm."); }
        remember_home(text,dead?ORANGE:info->color);
    }
    for (n=0;n<patient_count;n++) {
        if (patients[n].state==-2&&!patients[n].sort&&town.who[patients[n].spot].used) {
            copy_string(who," died of ");text_add(who,info->died);text_add(who,".");resident_dies(patients[n].spot,year,who);
        }
    }
    if (g!=NULL) { sick_home_deaths(g,kind,ans); }
}

/* everybody at your place drinks it too */
void home_wells_year(struct game* g) {
    int n,level=home_water(WATERLEAD);
    find_patients(g->year,1);
    for (n=0;n<patient_count;n++) {
        struct patient *p=&patients[n];
        if (!p->sort) { continue; }
        lead_year(p->who,level,g->year);
        if (p->who->lead>=LEADSHAKES&&!is_sick(p->who,g->year+1)&&rand_range(1,100)<=20) { p->who->illness=ILLLEAD;p->who->sick_until=g->year+illness_table[ILLLEAD].years; }
    }
}

/* ═══ the mayor ═════════════════════════════════════════════════════════ */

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
    copy_string(t,law_on(n)?"New law: ":"No more law: ");text_add(t,law_table[n].name);text_add(t,".");town_result(t);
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

/* ═══ the barn's year ═══════════════════════════════════════════════════ */

/* what a year does to the barn, the land, the mortgage, the insurance and the seeds */

#define LANDYEARLOW 45
#define LANDYEARHIGH 260

/* what a farm should go for: what crops bring in next to usual, over what it costs to borrow. Like a share of anything */
int fair_land(struct market* market) {
    struct county *county=&market->county;
    int good,sum=0,count=0;
    for (good=0;good<GOODCOUNT;good++) {
        if (!good_table[good].is_crop||!county->have[good]) { continue; }
        sum+=county->price[good]*100/bigger(normal_price(good),1);count++;
    }
    return keep_between(100+law_land()+near_land()+(count?(sum/count-100)/2:0)+(60-county->bank.rate)*2/3+keep_between(market->growth/8,-6,8),50,190);
}

/* When it breaks, people who borrowed to buy can't pay. The bank writes that off out of its own money */
int land_loans_lost(struct bank* bank,int crowd) {
    int n,lost=0,part;
    for (n=0;n<JOBCOUNT;n++) {
        part=part_of(bank->debt[n],crowd,260);
        part=keep_between(part,0,bigger(bank->capital*6/10-lost,0));
        bank->debt[n]-=part;lost+=part;
    }
    bank->capital-=lost;
    return lost;
}

/* land goes toward what it's worth, and it goes on in the direction it was going, and that brings in people who only want
to sell it again. The more of them there are the further it gets from what it's worth, and then one year it doesn't */
void land_year(struct market* market,int year) {
    int index=year-LANDSTART,push,lost,over;
    char text[200];
    barn.worth=(barn.worth*2+fair_land(market))/3;
    push=(barn.worth-barn.land)/6+keep_between(barn.land_push,-14,16)*6/10+barn.crowd/9+rand_range(-5,5);
    over=barn.land*100/bigger(barn.worth,1);
    if (barn.crowd>=25&&over>=122&&rand_range(1,100)<=(over-110)/2+(panic_year==year?40:0)) {
        push=-(barn.land-barn.worth)-barn.crowd/5;
        lost=land_loans_lost(&market->county.bank,barn.crowd);
        market->county.bank.confidence=bigger(market->county.bank.confidence-barn.crowd/5,40);
        if (!watching&&year>=1800) {
            copy_string(text,"Land prices broke. Everybody who bought last year is very quiet.");
            if (lost>0) { text_add(text," The bank won't get a lot of its loans back."); }
            add_early_news(text);history_add(RED,"Land prices broke.");
            if (barn.lots&&rand_range(1,3)==1) { barn.lots=0;add_early_news("The town your lots are in turns out to be a pond. They're gone."); }
        }
        barn.crowd=0;barn.boom=year;push=keep_between(push,-90,-12);
    } else {
        barn.crowd=keep_between(barn.crowd+(push>4?push*3/2:-9)+(market->county.bank.rate<=45?3:0),0,100);
        if (year<1800) { barn.crowd=smaller(barn.crowd,30); }
    }
    barn.land_push=keep_between(push,-90,16);
    barn.land=keep_between(barn.land+barn.land_push,LANDYEARLOW,LANDYEARHIGH);
    if (index>=0&&index<LANDYEARS) { barn.past_land[index]=barn.land;barn.past_worth[index]=barn.worth; }
    if (barn.coins&&rand_range(1,100)<=3&&!watching) { barn.coins-=barn.coins/2+1;barn.coins=bigger(barn.coins,0);add_early_news("Something dug under the floor and some of your gold coins are gone. The dog looks sorry."); }
}

#define LOTMAX 10
/* nobody buys or sells a street that isn't there until enough people are only buying to sell */
int lots_wanted(void) { return barn.crowd>=12; }
int lot_price(void) { return bigger(town_dollars(6)*barn.land/100*(100+barn.crowd)/100,1); }

/* a man with a map. Once every time it gets going */
void land_fever(struct game* g,int* ans) {
    struct event_info e;
    char text[EVENTTEXTLEN],a[60];
    const char* options[3];
    const char* towns[6]={ "New Paris","Eden City","Port Prosper","Cairo Heights","Railroad Junction","Future Capital" };
    int cost=lot_price()*2,pick;
    if (barn.crowd<42||g->year-barn.boom<7) { return; }
    barn.boom=g->year;
    labor_event(&e,"Land fever",ORANGE);
    copy_string(text,"A man in a good coat has a map of ");text_add(text,towns[g->year%6]);text_add(text,". There's an opera house on the map. Land goes for ");
    text_add_int(text,barn.land*100/bigger(barn.worth,1));text_add(text,"% of what the crops on it are worth, and everybody's cousin is buying. Two lots cost $");text_add_int(text,cost);text_add(text,". You can sell them any year under Land & loans, as long as somebody wants them.");
    copy_string(a,"Buy two lots $");text_add_int(a,cost);
    options[0]="No thanks";options[1]=a;options[2]="Tell everybody it's a swamp";
    pick=show_event(&e,text,options,3,ans);
    if (pick==2&&barn.lots+2>LOTMAX) { remember_home("The clerk ran out of paper with your name on it.",GRAY); }
    else if (pick==2&&g->money>=cost) {
        g->money-=cost;year_cost_add("Town lots",cost);town_pay(JOBRICHFOLKS,cost);barn.lots+=2;barn.lot_paid+=cost;
        remember_home("You own two lots. One of them has a tree on the map.",GOLD);
    } else if (pick==3) { barn.crowd-=18;standing_add(rand_range(0,1)?-4:4);remember_home("Some people listened. The man in the good coat moved his table across the street.",GRAY); }
    else { remember_home("The man rolled up his map and went next door.",GRAY); }
}

int insurance_cost(int farms) { return bigger(1,town_dollars(3*farms)); }

/* after the harvest. They pay for most of what the year took from every farm, if they're still in town */
void insurance_pays(struct game* g) {
    struct farm *f;
    struct crop *c;
    int sum=0,lost;
    char text[200];
    if (!barn.insured) { return; }
    barn.insured=0;
    for (f=g->farms;f!=NULL;f=f->next_farm) {
        if (f->current_crop==FARMRESTING) { continue; }
        c=crop_at(g->crops,f->current_crop);
        if (c==NULL) { continue; }
        lost=bigger(90-growing_percent,0);
        if (effect_active(g->effects,EFFECTDROUGHT,f->name)||effect_active(g->effects,EFFECTNOWATER,f->name)||effect_active(g->effects,EFFECTBLIGHT,f->current_crop)) { lost=90; }
        sum+=c->price*lost*70/10000;
    }
    copy_string(text,insurer_names[barn.insurer]);
    if (sum>0&&rand_range(1,100)<=12) { text_add(text," left town the night before the harvest. The sign is still up.");remember_home(text,RED);barn.insurer=(barn.insurer+1)%INSURERS;return; }
    if (sum<=0) { text_add(text," says it was a fine year and thank you.");remember_home(text,GRAY);return; }
    g->money+=sum;town_pay(JOBRICHFOLKS,-sum);book_add("Crop insurance paid",sum);
    text_add(text," paid you $");text_add_int(text,sum);text_add(text," for the bad year.");remember_home(text,GREEN);
}

int mortgage_due() { return barn.debt<=0?0:barn.debt/bigger(barn.years,1)+part_of(barn.debt,barn.rate,1000)+1; }

void mortgage_year(struct game* g) {
    int due=mortgage_due(),interest;
    struct farm *gone;
    char text[200];
    if (!due) { return; }
    if (g->money>=due) {
        interest=part_of(barn.debt,barn.rate,1000)+1;
        g->money-=due;town_pay(JOBRICHFOLKS,due);book_add("Mortgage",-due);
        barn.debt=bigger(barn.debt-(due-interest),0);barn.years=bigger(barn.years-1,barn.debt?1:0);barn.missed=0;
        if (!barn.debt) { remember_home("You paid off the mortgage. You burned the paper in the stove and cooked an egg on it.",GREEN); }
        return;
    }
    barn.missed++;
    barn.debt+=part_of(barn.debt,barn.rate,1000)+1;
    if (barn.missed<2) { remember_home("You couldn't pay the mortgage. Miss another one and they take a farm.",RED);return; }
    barn.missed=0;
    if (g->farms->next_farm!=NULL) {
        gone=g->farms;
        copy_string(text,"You missed two payments. Farm ");text_add_char(text,gone->name);text_add(text," belongs to somebody with a gold watch now. The mortgage is gone.");
        g->farms=gone->next_farm;g->effects=forget_farm(g->effects,gone->name);mem_free(gone);
        barn.debt=0;barn.years=0;
        remember_home(text,RED);history_add(RED,text);
    } else {
        /* the last farm stays. They take what's in the barn and the good chairs, and wait */
        mem_set(barn.loads,0,sizeof(barn.loads));barn.years=smaller(barn.years+4,14);
        remember_home("You missed two payments. They took everything in the barn and gave you four more years.",RED);
    }
}

void barn_year() {
    int n,lost;
    for (n=0;n<GOODCOUNT;n++) {
        if (!law_on(LAWGRANARY)) { lost=(barn.loads[n]*barn_rot()+99)/100;barn.loads[n]-=lost; }
        /* saving seeds from the same field uses up what makes them different */
        if (rand_range(1,100)<=9) { barn.seeds[n]=cross_seeds(&barn.seeds[n],&barn.seeds[n]); }
    }
}

int town_tax(int farms) { return law_tax()?bigger(1,town_dollars(law_tax()*farms)):0; }
void pay_town_tax(struct game* g) {
    int tax=town_tax(count_farms(g->farms));
    if (!tax) { return; }
    g->money-=tax;town_pay(JOBSHOPKEEPERS,tax);year_cost_add("Town taxes",tax);
}

/* ═══ people passing through ════════════════════════════════════════════ */

/*
People from the Indian nations around the farm, while it's still their land. They speak their own language, so you see
what they say and need a translator to know what it means. Every one of these is a real language, written the way its
own speakers write it, and who comes by goes by where your farm is. Numbers like \202 are letters English doesn't have.
They're at the end of the font in window.c.
*/

#define TRANSLATORCOST 2

#define NATIONS 9
#define SPEAKOJIBWE 0
#define SPEAKPOTAWATOMI 1
#define SPEAKMIAMI 2
#define SPEAKONEIDA 3
#define SPEAKCREE 4
#define SPEAKLAKOTA 5
#define SPEAKDAKOTA 6
#define SPEAKOMAHA 7
#define SPEAKOSAGE 8
struct nation_talk { const char* name;int origin;const char *says,*means; };
/* Begin comma spacing override so lots of rows fit on a line */
const struct nation_talk nation_talks[NATIONS]={
    { "Ojibwe",OJIBWE,"Boozhoo! Niwii-anokii.","Hello! I want to work." },
    { "Potawatomi",OJIBWE,"Bozho! Ni je na?","Hello! How are you?" },
    { "Miami",OJIBWE,"Aya! Neehahki-nko kiiyaawi?","Hello! Are you well?" },
    { "Oneida",OJIBWE,"Shek\203li! Ohsk\210n\210\212k\203\214 k\211?","Hello! How are you?" },
    { "Plains Cree",OJIBWE,"T\207nisi!","Hello! How are you?" },
    { "Lakota",LAKOTA,"H\202u! Ton\205ktuka hwo?","Hello! How are you?" },
    { "Dakota",LAKOTA,"H\202u! T\203khed ya\206\213 he?","Hello! How are you?" },
    { "Omaha",LAKOTA,"Aho! Thathithe udon!","It is good that you are here!" },
    { "Osage",LAKOTA,"Haw\204!","Hello!" }
};
/* the two nations closest to every home in economy.c, in the same order */
const int home_talks[HOMES][2]={
    { SPEAKMIAMI,SPEAKMIAMI }, { SPEAKMIAMI,SPEAKPOTAWATOMI }, { SPEAKPOTAWATOMI,SPEAKMIAMI }, { SPEAKOJIBWE,SPEAKPOTAWATOMI }, { SPEAKOJIBWE,SPEAKONEIDA }, { SPEAKDAKOTA,SPEAKOJIBWE }, { SPEAKDAKOTA,SPEAKDAKOTA },
    { SPEAKOSAGE,SPEAKPOTAWATOMI }, { SPEAKOMAHA,SPEAKLAKOTA }, { SPEAKLAKOTA,SPEAKDAKOTA }, { SPEAKLAKOTA,SPEAKDAKOTA }, { SPEAKOJIBWE,SPEAKOJIBWE }, { SPEAKCREE,SPEAKOJIBWE }, { SPEAKCREE,SPEAKCREE }
};
/* End comma spacing override */
/* the Oneida came to Wisconsin from New York in the 1820s, and the Potawatomi were pushed out to Kansas in the 1830s */
int native_talk(int year) {
    int n=home_talks[home_pick][rand_range(0,1)];
    if ((n==SPEAKONEIDA&&year<1822)||(home_talks[home_pick][0]==SPEAKOSAGE&&n==SPEAKPOTAWATOMI&&year<1837)) { n=home_talks[home_pick][0]; }
    return n;
}
int native_origin() { return nation_talks[home_talks[home_pick][0]].origin; }

void native_visit(struct game* game,int* ans) {
    struct event_info shown;
    const char* options[3];
    char text[EVENTTEXTLEN],hire[60];
    int cost=bigger(1,town_dollars(TRANSLATORCOST)),pick,which,understood=0;
    if (!home_wild(game->year)||life.ad||!crew_space()||rand_range(1,100)>14) { return; }
    new_applicant(roster.next,game->year);
    which=native_talk(game->year);
    life.applicant.origin=nation_talks[which].origin;
    life.applicant.style|=1;
    copy_string(hire,"Hire a translator  (-$");text_add_int(hire,cost);text_add(hire,")");
    options[0]=hire;options[1]="Try hand signs  (-2% harvest)";options[2]="Wave and go back to work";
    labor_event(&shown,"Visitors at the crossing",GOLD);
    text[0]='\0';text_add(text,"A trading party of ");text_add(text,nation_talks[which].name);
    text_add(text," people stopped by the river. This is their country, and they know it a lot better than you do. One of them walks over and talks to you. You don't know a word of it.");
    event_speaker=&life.applicant;event_speech=nation_talks[which].says;
    pick=show_event(&shown,text,options,3,ans);
    event_speaker=NULL;
    if (pick==1) {
        if (game->money>=cost) {
            game->money-=cost;year_cost_add("Translator",cost);town_pay(JOBSHOPKEEPERS,cost);understood=1;
            copy_string(text,"The fur trader from down the road came along to translate. That was ");text_add(text,nation_talks[which].name);
            text_add(text,": \"");text_add(text,nation_talks[which].means);text_add(text,"\" You talked for a while, and one of them is looking for work.");outcome_say(text);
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
    text[0]='\0';add_hand_name(text,roster.next);
    text_add(text," is waiting to meet you. Open Workers at the Farmhouse to hire them.");
    history_add(GOLD,text);
}

/* ═══ your sons and the war ═════════════════════════════════════════════ */

/*
A big war gets to the farm in two ways: your grown sons get called up, and people with guns come by for supplies.
Most sons come home. Whatever the war did to them comes home too.
*/

const char* letter_lines[8]={
    "\"The food is beans. The pillows are also beans.\"",
    "\"I'm fine. I learned to sew. I sew everybody's buttons.\"",
    "\"It rained for nine days and then we marched back to where we started.\"",
    "\"Tell the dog I said hello. Read it to him slowly.\"",
    "\"The sergeant fell in the river and we got a day off.\"",
    "\"We heard cannons all night. I'm all right. Send socks.\"",
    "\"I met a fellow from two farms over. We talked about your fence.\"",
    "\"I got promoted because I'm the only one who can read the map.\""
};

#define TAKERS 6
struct taker { const char* title;const char* text; };
/* Begin comma spacing override so lots of rows fit on a line */
const struct taker taker_table[TAKERS]={
    { "Men with guns","Eleven men in half a uniform each ride up with rifles. The Army needs corn, they say, and you have corn." },
    { "The quartermaster","A captain with a very clean hat reads you a list. It's everything in your barn, in alphabetical order." },
    { "Riders at night","Lanterns in the yard. Six riders who won't say which side they're on want food, blankets and whatever's in your barn." },
    { "Deserters","Three hungry boys with muskets are standing in your corn. They don't want to fight. They want supper. They still have the muskets." },
    { "The militia","The county militia is camped on your best field. They'd like to be paid for protecting it." },
    { "A wagon and a flag","Soldiers with an empty wagon and a big flag want it to stop being empty." }
};
/* End comma spacing override */

void kid_line(char* text,const struct kid* k,const char* rest) { text[0]='\0';text_add(text,kid_names[k->name]);text_add(text,rest); }

void call_up(struct game* g,struct kid* k,int* ans) {
    struct event_info e;
    const char* options[3]={ "Let him go","","Hide him in the root cellar" };
    char text[EVENTTEXTLEN],money[60];
    int cost=bigger(2,town_dollars(14)),pick;
    labor_event(&e,"Called up",RED);
    kid_line(text,k," got a letter from the Army. He's ");text_add_int(text,kid_age(k,g->year));
    text_add(text," and they want him by Monday. Most of them come home. You can pay another man to go in his place.");
    money[0]='\0';text_add(money,"Pay for a substitute $");text_add_int(money,cost);options[1]=money;
    kid_in_event=k;pick=show_event(&e,text,options,3,ans);kid_in_event=NULL;
    if (pick==2&&g->money>=cost) {
        g->money-=cost;town_pay(JOBDRIFTERS,cost);book_add("A substitute soldier",-cost);standing_add(-3);
        kid_line(text,k," stays home. A man named Dale went instead. He seemed happy about it.");remember_home(text,GOLD);return;
    }
    if (pick==3&&rand_range(1,100)<=60) {
        k->friend.bond=smaller(k->friend.bond+1,5);standing_add(-4);
        kid_line(text,k," sat with the potatoes for two weeks. They stopped looking.");remember_home(text,GOLD);return;
    }
    if (pick==3) { standing_add(-10);kid_line(text,k," sneezed. They took him, and the whole town heard about the cellar."); }
    else if (pick==2) { kid_line(text,k," counted your money with you. It wasn't enough. He went."); }
    else { standing_add(5);kid_line(text,k," went off to war. He looked back twice."); }
    k->status=KIDWAR;k->left=g->year;
    remember_home(text,ORANGE);history_add(ORANGE,text);
}

/* the war's over, or he got sent home early */
void back_from_war(struct game* g,struct kid* k,int early,int* ans) {
    char text[EVENTTEXTLEN];
    int roll=rand_range(1,100);
    k->status=KIDHOME;k->left=g->year;
    if (early||roll<=22) {
        k->person.illness=ILLSHOT;k->person.sick_until=g->year+1;k->person.scar=1;
        kid_line(text,k," came home on a wagon with a bad leg and a good story. He can't do much for two harvests.");
    } else if (roll<=40) { k->person.mood=20;kid_line(text,k," is home. He sits on the porch at night and doesn't say why. Spend some time with him."); }
    else if (roll<=60) { g->money+=town_dollars(6);town_pay(JOBRICHFOLKS,-town_dollars(6));book_add("Army pay",town_dollars(6));kid_line(text,k," is home, with his Army pay and somebody else's boots."); }
    else { k->person.mood=85;kid_line(text,k," walked up the road and dropped his bag. He's home and he's hungry."); }
    remember_home(text,GREEN);kid_news("Home from the war",GREEN,text,ans);
}

void war_supplies(struct game* g,int* ans) {
    struct event_info e;
    const struct taker *t=&taker_table[rand_range(0,TAKERS-1)];
    const char* options[4]={ "Give them corn (-6% harvest)","","Say you have nothing","Stand in the door with your rifle" };
    char money[60];
    int cost=bigger(2,town_dollars(7)),pick;
    labor_event(&e,t->title,RED);
    money[0]='\0';text_add(money,"Give them $");text_add_int(money,cost);options[1]=money;
    pick=show_event(&e,t->text,options,4,ans);
    if (pick==1) { labor.bonus-=6;standing_add(3);remember_home("They loaded up and one of them said thank you. -6% harvest.",ORANGE); }
    else if (pick==2&&g->money>=cost) { g->money-=cost;town_pay(JOBDRIFTERS,cost);book_add("War supplies",-cost);remember_home("They counted it twice and rode on.",GOLD); }
    else if (pick==4) {
        if (rand_range(1,100)<=38+gene_sum(&life.self,GENEMUSCLE)*4+hired_hands()*5) { standing_add(8);remember_home("Your workers came out and stood behind you. The men with guns remembered somewhere else to be.",GREEN); }
        else {
            life.self.illness=ILLSHOT;life.self.sick_until=g->year+1;life.self.scar=1;labor.bonus-=6;
            remember_home("They shot you in the arm and took the corn anyway. -6% harvest, and you can't work much for two years.",RED);
        }
    } else if (rand_range(1,100)<=40+gene_sum(&life.self,GENEWITS)*6) { remember_home("They looked at the empty shed you showed them. They didn't look at the other shed.",GREEN); }
    else { labor.bonus-=9;g->items.in_stock[ITEMMULE]=1;remember_home("They found it all, and then they took the good bucket too. -9% harvest.",RED); }
}

void war_year(struct game* g,int* ans) {
    int n,war=draft_war_going();
    char text[EVENTTEXTLEN];
    for (n=labor.kid_count-1;n>=0;n--) {
        struct kid *k=&labor.kids[n];
        if (k->status!=KIDWAR) { continue; }
        if (!war) { back_from_war(g,k,0,ans);outcome_show(ans);continue; }
        if (k->left==g->year) { continue; }
        if (rand_range(1,100)<=5) {
            kid_line(text,k," isn't coming home. An officer brought his hat and stood in the yard a long time.");
            remember_home(text,RED);kid_news("A knock at the door",RED,text,ans);
            kin_dies(k->book,g->year,CAUSEWAR);
            remove_child(n);life.self.mood=bigger(life.self.mood-40,0);house.bond=smaller(house.bond+1,house.bond?5:0);
        } else if (rand_range(1,100)<=9) { back_from_war(g,k,1,ans); }
        else {
            kid_line(text,k," wrote from the war. ");text_add(text,letter_lines[rand_range(0,7)]);
            kid_news("A letter from the war",CYAN,text,ans);
        }
        outcome_show(ans);
    }
    if (!war||farmer_age(g->year)<18) { return; }
    for (n=0;n<labor.kid_count;n++) {
        struct kid *k=&labor.kids[n];
        if (k->status!=KIDHOME||k->person.female||kid_age(k,g->year)<18||kid_age(k,g->year)>38) { continue; }
        /* they don't take somebody who can't see the other army */
        if (born_with(&k->person,BORNEYES)||born_with(&k->person,BORNFOOT)||born_with(&k->person,BORNCHEST)||born_with(&k->person,BORNDEAF)||born_with(&k->person,BORNBLOOD)) { continue; }
        if (rand_range(1,100)<=40) { call_up(g,k,ans);outcome_show(ans); }
    }
    if (!turn_events&&rand_range(1,100)<=45) { war_supplies(g,ans); }
}

#endif
