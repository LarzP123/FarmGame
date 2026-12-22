#ifndef TRIPS
#define TRIPS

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

void trip_name(char* text,int who) { if (who==TOWNYOU) { text_add(text,"You"); } else { add_resident(text,who); } }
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
        case TRIPSKILL: { trip_learn(skill,100);trip_learn(skill,100);text_add(text," Somebody got better at ");text_add(text,skill_names[skill]);text_add(text,".");break; }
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

#endif
