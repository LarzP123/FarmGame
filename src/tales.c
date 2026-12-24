#ifndef TALEYEARS
#define TALEYEARS

#include "visits.c"

/* Stories that go on for years */

/* ═══ stories that go on for years ══════════════════════════════════════ */

/*
Stories that go on for years. Every step is a row in one of the talebook files: who has to be around for it to start, what
they say, up to 3 things you can do, and what each one does. What it does is a short list of words, like "pay town+4 a+2
did:PIE >PIE2:3", which pays, makes the town like you, goes in the town's history and comes back as PIE2 in 3 years. The
people in it are real people from people.c, and if one of them dies their kids are in it now.
A story starts because of how things are, or because of something that happened (tale_hook gets told about every deed). When
it's about people in town it doesn't need you: they do whatever they were going to do, and that's in the books too.

In the text: @ and # are the two people, % is the shop or the house, and
~t a thing, ~n an animal, ~l a place, ~o another town, ~f food, ~p something baked, ~k a drink, ~g hello, ~b goodbye, ~u a swear word,
~h your state, ~c a church, ~r the preacher, ~m the mayor, ~s the sheriff, ~i your wife, ~j one of your kids, ~y how many
years it's been, and ~d what happened back then, ~e the river and ~w the hill or whatever it is. {one/two/three} picks one, and it's the same one all through the story.
*/

#define TALEPICKS 3
#define TALETEXT 900

/* what has to be true. Up to 39 it's about the town, and after that it's about you */
#define WHENNEVER 0         /* only another step gets here */
#define WHENANY 1
#define WHENFOES 2
#define WHENPALS 3
#define WHENCOUPLE 4        /* @ and # are married */
#define WHENSINGLES 5       /* they aren't, and they could be */
#define WHENPARENT 6        /* # is the kid */
#define WHENSHOP 7          /* @ runs % */
#define WHENSALE 8          /* @ went broke in % and nobody bought it */
#define WHENPREACHER 9
#define WHENCHURCHES 10     /* two churches. @ preaches in one and # in the other */
#define WHENMAYOR 11
#define WHENSHERIFF 12
#define WHENDOCTOR 13
#define WHENEDITOR 14
#define WHENTEACHER 15
#define WHENOLD 16
#define WHENRICH 17
#define WHENPOOR 18
#define WHENHOUSE 19        /* % is @'s house, and it's about to fall down */
#define WHENEMPTY 20        /* nobody lives in % */
#define WHENTOWN 21         /* another town */
#define WHENHISTORY 22      /* something loud from at least 15 years back */
#define WHENGERMAN 23
#define WHENFRENCH 24
#define WHENIRISH 25
#define WHENPOLISH 26
#define WHENNORDIC 27
#define WHENENGLISH 28
#define WHENNATIVE 29
#define WHENBARKEEP 30
#define WHENSMITH 31
#define WHENSTORE 32
#define WHENUNDERTAKER 33
#define WHENMILLER 34
#define WHENJUDGE 35
#define WHENTEMPER 36
#define WHENRIVER 37        /* there's a river through town */
#define WHENHIGH 38         /* there's a hill or a swamp or something */
#define WHENLEAD 39         /* @ has lead in them */
#define WHENFARM 40         /* you, and whoever's around */
#define WHENWIFE 41
#define WHENMADWIFE 42
#define WHENKIDS 43
#define WHENCREW 44
#define WHENYOURICH 45
#define WHENYOUPOOR 46
#define WHENDRY 47
#define WHENWET 48
#define WHENWAR 49
#define WHENSTRESS 50
#define WHENLIKED 51
#define WHENHATED 52
#define WHENYOUROLD 53
#define WHENYOURSHOP 54     /* you own part of % */
#define WHENDEED 100        /* plus a deed */

struct tale_step { const char *name,*title,*scene;int when,first,last;const char* text;const char* pick[TALEPICKS]; };

/* ═══ the stories, part 1 ═══════════════════════════════════════════════ */

/* stories, see tales.c for how to read one */
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_step tale_book1[]={
    { "PIE1","The pie that did it","Bake Sale",WHENSHOP,0,0,
        "@ sells ~p at %. # says the recipe was stolen from #'s dead grandmother, and is furious. Now they both want you to taste both and say whose is better.", {
        "Taste both and say @'s is better|# watched you chew the whole time, and won't talk to you.|a+3 b-2 did:PIEWAR >PIE2:1",
        "Taste both and say #'s is better|@ took the sign down and went in the back.|b+3 a-2 did:PIEWAR >PIE2:1",
        "Say you're full|Nobody believed you, but nobody could prove it.|ab-10 >PIE2:2" } },
    { "PIE2","The second pie","The poison pen",WHENNEVER,0,0,
        "# opened a table right across from % and is giving ~p away for free, just to hurt @'s business. @ is losing money. Then a ~n got loose and ate both kinds.", {
        "Tell them to have a contest|You're the judge now. Nobody else would do it.|>PIE3:1",
        "Lend @ $6 to buy better flour|The flour is very good. So is @'s mood.|pay a+4 shop+5 >PIE3:1",
        "Go after the ~n|It's asleep behind the church with a crust on its nose. Best day of its life.|calm+4 >PIE4:1" } },
    { "PIE3","The Great Pie Judging","County Fair",WHENNEVER,0,0,
        "Everybody came. @'s pie is {leaning/smoking a little/enormous}. #'s pie has a face on it. The whole town's looking at your fork.", {
        "It's @'s pie|The cheer broke a window at %.|a+5 b-4 town+2 shop+6 did:PIEWON >PIE5:2",
        "It's #'s pie|# cried. @ ate the losing pie alone, all of it.|b+5 a-4 cashb+4 did:PIELOST >PIE5:2",
        "Call it a tie and run|50f|You got to the fence first.|town+1 ab+15 did:PIETIE|You did not get to the fence first. It was mostly crust.|mood-5 ab+25 did:PIETIE" } },
    { "PIE4","The ~n and the pie","What people say",WHENNEVER,0,0,
        "The ~n that ate all the pies got so fat that people come from ~o to look at it. @ says it's @'s ~n. # says it was #'s pie that made it so fat, so it's half #'s.", {
        "Charge people a penny to look|Turns out everybody wants to see it twice.|money+6 town+1 >PIE5:2",
        "Let them share it|@ gets it on weekdays, and # gets it on weekends. They're friends now, because of a fat ~n.|ab+25 did:PIEBEAST",NULL } },
    { "PIE5","Pie, years later","The recipe",WHENNEVER,0,0,
        "It's been ~y years since the pie business. @ found the old recipe card. On the back, in #'s grandmother's writing, it says \"{got this one from @'s family/from the side of a box/this is terrible, add lard}.\"", {
        "Give the card to #|# read it, sat down, and laughed until people came to check.|ab+30 peace a+2 b+2 did:PIECARD",
        "Burn it|Some things are better left warm.|a+2",NULL } },
    { "RENT1","The rent on %","Loan Offer",WHENSHOP,0,0,
        "@ can't pay the rent on %. The {bank/landlord from ~o} wants the money by Friday, or @ loses the shop. @ is already selling the shelves.", {
        "Pay it, $12|@ cried, and wrote your name on the wall where everybody can see it.|pay a+7 shop+12 town+1 >RENT2:3",
        "Buy a shelf, $2|@ thanked you, and now there's nowhere to put the soup.|pay a+3 shop+2 >RENT3:1",
        "Tell @ it'll work out|@ said that was the plan already.|>RENT3:1" } },
    { "RENT2","@ remembers","The money comes back",WHENNEVER,0,0,
        "It's been ~y years since you paid the rent on %. @ came all the way out here with {an envelope/a ham/both a ham and an envelope}.", {
        "Take it|There was extra. @ said it's called interest, and it felt nice to say.|money+16 a+3 did:RENTPAID",
        "Tell @ to keep it|@ went home and put up a sign that says NO CHARGE with your name under it.|a+8 share did:RENTKEPT",NULL } },
    { "RENT3","The man with the paper","The poison pen",WHENNEVER,0,0,
        "A man from the bank is nailing a paper to the door of %. It says @ has to be out in ten days. @ is standing in front of the door so he can't finish.", {
        "Talk him down|55t|You talked for an hour. He took the paper down and gave @ until next year.|a+6 shop+6 did:RENTSAVED|He listened, and then he nailed up a second paper.|close a+2",
        "Pay it all, $18|He looked disappointed. He likes the nailing.|pay a+9 shop+15 did:RENTSAVED >RENT2:4",
        "Go home|You could hear the hammer from the road. % is closed now.|close" } },
    { "SALE1","The sign's still there","A shop went broke",WHENSALE,0,0,
        "% went broke a while ago, and nobody's bought it. There's a FOR SALE sign on it, and it's falling down. @, who used to own it, walks by every morning and looks sad.", {
        "Tell @ it'll come back|@ nodded for a long time, and stood up a bit straighter.|a+3 sa-10 >SALE2:1",
        "Straighten the sign|It looks worse straight.|town+1 >SALE2,SALE3:1",
        "Stop walking past it|You're not the only one. Everybody goes around now, so as not to look.|>SALE3:1" } },
    { "SALE2","@ wants another go","Hat in hand",WHENNEVER,0,0,
        "@ wants to open % again. The plan's written on the back of the FOR SALE sign. It needs $15, and the math on it is wrong.", {
        "Put in $15|It's open again! You own part of it now, and @ will pay you back.|pay a+8 reopen share did:SALEBACK >SALE4:3",
        "Help @ fix the math|50t|You found the mistake, and it turns out @ doesn't need your $15 at all. % is open again.|reopen a+5 did:SALEBACK >SALE4:3|You found the mistake. Then you found two more. It needs $40.|a-1 sa+10",
        "Say it's a nice plan|@ folded it very small.|a-1" } },
    { "SALE3","A light in %","Haunted Barn",WHENNEVER,0,0,
        "% went broke and it's locked up, but there's a light in the window at night, and somebody's {humming/hammering/cooking}. Somebody's living in there.", {
        "Knock|It's #. \"I had nowhere to go,\" said #. You didn't tell anybody.|b+2 >SALE5:1",
        "Bring $1 of bread and leave it on the step|It was gone in the morning, and the step was swept.|pay calm+5 >SALE5:1",
        "Leave it be|You sleep in your own bed and wonder.|" } },
    { "SALE4","How it's going at %","General Store",WHENNEVER,0,0,
        "~y years on, and % is {packed/packed on Saturdays/open, anyway}. @ hung the old FOR SALE sign over the counter, for luck.", {
        "Ask about your share|@ counted it out in front of everybody, slowly, twice.|money+14 a+2",
        "Buy a round of ~k for the place, $3|You're the best owner of a small leaky part they've ever had.|pay town+4 a+3 shop+4",
        "Just look around|You bought something. You're not sure what it is.|calm+3" } },
    { "SALE5","# isn't leaving","Hat in hand",WHENNEVER,0,0,
        "# has been secretly living in % since it closed. People saw the light and started coming in to buy things, so # sold them the shutters. Now # wants to buy the place for real.", {
        "Help # buy it, $8|# signed the paper with a very big signature.|pay b+7 sell did:SQUAT",
        "Tell the owner # is living there|# had to leave. It was the right thing to do, and nobody's happy about it.|b-5 town-1",
        "Buy a hat|It fits. It has somebody else's name in it.|calm+4 >SALE6:2" } },
    { "SALE6","The hat was somebody's","The heirloom",WHENNEVER,0,0,
        "You bought an old hat from #'s shop. A stranger from ~o stopped you on the road and said it belonged to {an uncle/a dead husband}, and that there's a deed sewn inside it. You looked, and it's true. It says who owns %.", {
        "Give the stranger the deed|The stranger tore it in half, gave # one half, and they're running the place together.|b+4 town+2 sell did:HATDEED",
        "Give the deed to #|# owns the place now, fair and square, and framed the deed. The stranger got the hat.|b+7 sell did:HATDEED",
        "Say it's a different hat|It has the name in it.|town-1" } },
    { "PART1","Partners","Somebody has a plan",WHENPALS,0,0,
        "@ and # are good friends and want to open a business together. They haven't decided what it'll sell. They want to know what you think.", {
        "Tell them to sell ~f|They'd never thought of it. They eat it every day.|a+2 b+2 cash+3 cashb+3 did:PARTNERS >PART2:2",
        "Tell them friends shouldn't do business|They shook your hand and did it anyway.|did:PARTNERS >PART2:2",
        "Put $8 in|You own a third of it now. Nobody can say what it is.|pay a+4 b+4 cash+5 cashb+5 did:PARTNERS >PART3:3" } },
    { "PART2","One of them's been counting","Card Game",WHENNEVER,0,0,
        "@ and # went into business together. Now money's missing from the box. @ says # took it. # says @ can't count. They've stopped talking.", {
        "Count it yourself|60k|It's all there. There was a ~t on top of some of it. They both said sorry.|ab+20 a+2 b+2|You counted it and got a third number. Now they're both mad.|ab-20 >PART4:1",
        "Ask # straight out|# went red. It was for a birthday present for @. It's a ~t.|ab+30 b+1 >PART3:2",
        "Stay out of it|They took one side of the room each.|ab-15 >PART4:1" } },
    { "PART3","The business grew legs","General Store",WHENNEVER,0,0,
        "It's ~y years on, and @ and # sell to three towns. They ship to ~o in barrels. Nobody's ever told you what's in the barrels.", {
        "Ask|\"Barrels,\" said @. \"Smaller ones,\" said #.|money+10 calm+3 did:BARRELS",
        "Ask for your money|They gave it to you in a barrel.|money+20 a-1 b-1",
        "Don't ask, and thank them|This is why they like you.|a+2 b+2 money+6" } },
    { "PART4","They split the shop down the middle","The bell is gone",WHENNEVER,0,0,
        "@ and # fell out so badly that they sawed the store counter in half. @ sells the bread on one side, and # sells the butter on the other. You have to pay twice to get lunch.", {
        "Buy one of each, $2|It took an hour. They both said thank you and neither heard the other.|pay a+2 b+2 >PART5:3",
        "Bring a saw and offer to cut the roof|They laughed at the same time and then got angry about it.|ab+15 >PART5:2",
        "Shop in ~o|A lot of people do now.|cash-3 cashb-3 feud" } },
    { "PART5","The line on the floor","Christmas",WHENNEVER,0,0,
        "There's been a painted line down the middle of @ and #'s store since they fell out. Last night you painted over it. @ thinks # did it. # thinks @ did it. They've both been nice all day.", {
        "Don't tell them it was you|They think the other one wanted to make up. They're friends again, and you're never going to tell.|ab+35 pals calm+6 did:LINEGONE",
        "Say the ~n did it|They decided to believe you, and laughed, and that was the end of the line.|ab+35 pals did:LINEGONE",NULL } },
    { "NEWSHOP1","The machine in the window","Traveling Salesman",WHENSHOP,1850,0,
        "@ spent everything on a new machine for %. It {peels an apple in one second/sews a button to anything/counts money, but wrong}. People crowd around to watch it, but nobody's buying one.", {
        "Try it|It did something to your hat.|a+2 shop+3 >NEWSHOP2:1",
        "Buy one, $9|It's in the barn now. It's still going.|pay a+4 shop+8 harvest+3 >NEWSHOP2:1",
        "Ask what it's for|@ got quiet. @ doesn't really know.|a-1 >NEWSHOP3:1" } },
    { "NEWSHOP2","The machine's loose","Tractor Trouble",WHENNEVER,0,0,
        "@'s machine got loose. It's rolling down the road, dragging {a curtain/a piece of fence/#'s hat}, and @ is running after it, yelling.", {
        "Throw a ~t in the wheels|60s|It stopped, just before the church. Everybody clapped.|a+3 town+3 did:MACHINE >NEWSHOP3:2|It ate the ~t and kept going. It ran into #'s fence.|a-1 hurtb+30 did:MACHINE >NEWSHOP3:2",
        "Open the gate and let it go|It rolled out of town, and it's ~o's problem now.|near-5 did:MACHINE",
        "Climb on a wagon and watch|It was the best thing you've seen all year. It hit #'s house.|calm+6 hurtb+25 did:MACHINE >NEWSHOP3:2" } },
    { "NEWSHOP3","What it was for","Patent Office Fire",WHENNEVER,0,0,
        "A man from the city wants to buy the idea for @'s machine. He says it's really for {canning/making hats/mining salt}. @ never knew what it was for. It's a lot of money.", {
        "Tell @ to hold out for more|50t|He doubled it. @ bought you lunch for a year.|cash+20 a+6 money+10 did:PATENT|He got on the train and never came back.|a-5",
        "Tell @ to take it|@ took it and slept two days.|cash+14 a+3 did:PATENT",
        "Warn him it runs away|He wrote that down, very happily, and paid a bit less.|cash+8 a+1" } },
    { "FIREINS1","A paper that pays if it burns","The Oil Man Is Back",WHENSHOP,1825,0,
        "@ bought insurance on %. If it burns down, @ gets paid. Now @ keeps saying how {dry it's been/old the stove is/sad a fire would be}, and smiling about it. You think @ is going to burn it down.", {
        "Tell ~s what you think|~s put a man with a bucket by the door. @ isn't talking to you.|a-4 town+2 did:BUCKET",
        "Remind @ people go to jail for that|@ went white. \"Who said anything about jail?\" said @, and sat down.|a+1 sa+10 >FIREINS3:2",
        "Say nothing|You said good night. \"It might be,\" said @.|>FIREINS2:1" } },
    { "FIREINS2","It burned","Fire in town",WHENNEVER,0,0,
        "% burned down last night. @ was standing outside at three in the morning, fully dressed, holding the good clock. The insurance man wants to know if you saw anything.", {
        "Tell him @ did it|They took @ to jail.|burn jail+4 a-8 town+1 did:INSCAUGHT",
        "Say the ~n knocked a lamp over|50t|He wrote it down and paid @ all of it. @ says you're a real friend.|burn cash+15 a+7 did:INSPAID >FIREINS4:4|He didn't believe you. They took @ to jail.|burn jail+3 did:INSCAUGHT",
        "Say you were asleep|He sighed. Nobody ever sees anything here. He paid @.|burn cash+12 did:INSPAID >FIREINS4:4" } },
    { "FIREINS3","@ couldn't do it","Hat in hand",WHENNEVER,0,0,
        "@ was going to burn down % for the insurance money. @ stood outside with a match all night, and couldn't do it. Then @ went in and cleaned the whole place instead.", {
        "Go in and buy something, $2|It smelled like soap in there.|pay a+4 shop+6 fix did:MATCH",
        "Tell @ it looks nice|@ cried on a box of nails.|a+4 fix sa-20 did:MATCH",NULL } },
    { "FIREINS4","@'s been carrying it","The new preacher",WHENNEVER,0,0,
        "Years ago % burned down and @ got the insurance money. Today @ told you the truth: \"I burned it. For the money. Does everybody know?\"", {
        "Say everybody knows|\"Well,\" said @. \"That was a lot of worrying for nothing.\"|a+5 sa-30 did:FIRETOLD",
        "Say nobody knows|@ was so relieved that @ told nine more people.|a+2 town+1 did:FIRETOLD",NULL } },
    { "DOCSHOP1","The cure for everything","Snake Oil",WHENDOCTOR,0,0,
        "@ has a new medicine. It's {green/warm/moving}. It cures {coughs, sadness and mice/everything on the list, and the list's long/whatever it is you've got}. # drank a bottle and has been awake since Tuesday.", {
        "Try some|45d|You've never felt so good. You fixed the whole roof at midnight.|calm+10 harvest+3 a+2 >DOCSHOP2:1|You could taste colors. Then you were sick for a week.|hurtyou+15 a-1 >DOCSHOP2:1",
        "Buy a crate and sell it in ~o, $8|You sold it all in one day, and left town before anybody drank it.|pay money+20 near-6 did:TONIC >DOCSHOP3:2",
        "Pour it on the weeds|They're gone. So is the fence.|harvest+2 >DOCSHOP2:1" } },
    { "DOCSHOP2","Everybody's on it","What people say",WHENNEVER,0,0,
        "Half the town drinks @'s medicine now, and nobody sleeps anymore. The fields are plowed by four in the morning. # hasn't blinked at you in a while.", {
        "Ask what's in it|\"Mostly the bottle,\" said @.|a-1 >DOCSHOP4:1",
        "Enjoy the choir|They did the whole book. Both ways.|calm+4 >DOCSHOP4:2",
        "Tell the paper|It ran on page one. Sales doubled.|cash+8 a-3 did:TONIC >DOCSHOP4:1" } },
    { "DOCSHOP3","People from ~o","Somebody's mad at you",WHENNEVER,0,0,
        "You sold @'s medicine to people in ~o. They stayed awake for a week, and now they're at your gate, angry, and they want their money back.", {
        "Give their money back, $10|They took it, and calmed down, and most of them went to sleep on your lawn.|pay near+8 town+1",
        "Pretend to be somebody else|40t|They believed you, and said sorry for the trouble.|calm+3|Your name's painted on the barn. They threw you in the pond.|mood-10 hurtyou+20 near-5",
        "Point at @'s house|They all went over there. You could hear the yelling from your house.|a-6 hurt+35 did:TONICMOB" } },
    { "DOCSHOP4","It wore off","Sick Kid",WHENNEVER,0,0,
        "The whole town ran out of @'s medicine at the same time. Nobody can {get up/remember where they put things/stand the noise of soup}.", {
        "Make coffee for all of them, $3|You went house to house with a bucket. They'd follow you into a river.|pay town+6 a+2 did:WOREOFF",
        "Tell @ never again|@ promised. There's a new bottle on the shelf, and it's blue.|a+1 did:WOREOFF >DOCSHOP5:5",
        "Go back to bed too|Fair enough.|calm+4" } },
    { "DOCSHOP5","The blue one works","The new preacher",WHENNEVER,0,0,
        "@'s blue bottle, from ~y years after the green one, actually works. People are walking around {not coughing/hearing things/with both shoes on}. @ doesn't know why, and it's killing @.", {
        "Write down what you know|70t|Between you, it filled a page. The doctor in ~o asked for a copy.|a+5 town+4 teach+5 did:BLUEBOTTLE|Your page says \"blue\".|a+2",
        "Buy the shelf, $6|You haven't been sick since. The shelf's nice too.|pay a+3 calm+8 did:BLUEBOTTLE",
        "Leave it a mystery|@ stares at it at night.|sa+10 did:BLUEBOTTLE" } },
    { "SMITH1","A sword","The duel",WHENSMITH,0,0,
        "@ the smith was supposed to be making door hinges. @ is making a sword instead, and won't say who it's for. Nobody in town can get a hinge.", {
        "Tell @ to finish it|@ worked on it all week. It's the best sword anybody's ever seen.|a+3 make >SMITH2:1",
        "Say you really need a hinge|You got one. It's very sharp.|a-1 harvest+1 >SMITH2:2",
        "Offer to help|You held things while @ hit them, and learned a lot.|learn+1 a+2 >SMITH2:1" } },
    { "SMITH2","What do you do with a sword","A thing with a name",WHENNEVER,0,0,
        "@ the smith finished the sword. But there's no war, and nobody to fight. So far @ has {cut every pumpkin in town/knighted #/cut a wagon in half}.", {
        "Hang it up in the church|It's over the door now. Everybody stands up straighter under it.|a+2 town+2 did:SWORD >SMITH3:9",
        "Buy it, $14|It's over your stove now, and nobody argues with you at supper.|pay a+5 gift did:SWORD",
        "Ask @ to knight you|You knelt down and @ made you a knight. It doesn't do anything, but it feels good.|calm+5 mood+5 did:KNIGHT" } },
    { "SMITH3","Somebody took the sword","Somebody was in",WHENNEVER,0,0,
        "Somebody stole @'s sword from over the church door. It hung there ~y years. # is walking very stiffly today, and can't bend one leg.", {
        "Ask # to sit down|# couldn't. The sword was down #'s pants. Everybody saw.|b-2 town+1 did:SWORDBACK",
        "Say the church will be open tonight|In the morning it was back, and somebody had polished it.|b+3 did:SWORDBACK",
        "Tell ~s|# is in jail. ~s has the sword.|b-5 jailb+1 did:SWORDBACK" } },
    { "MILL1","The stone's cracked","Broken Plow",WHENMILLER,0,0,
        "The big stone at @'s mill cracked, so now there's gravel in everybody's flour. A new one costs $20, and @ can't pay for it alone.", {
        "Pay for half, $10|It came by river. The bread's soft again, and @ named the stone after you.|pay a+7 town+2 did:STONE >MILL2:2",
        "Buy your flour in ~o|You weren't alone on the road.|cash-6 near+4 >MILL2:1",
        "Eat the bread and chew carefully|You found a coin in it.|money+1 >MILL2:1" } },
    { "MILL2","The old stone","Buried Treasure",WHENNEVER,0,0,
        "They rolled the old broken stone away from @'s mill, and it {kept rolling, right through #'s fence/ended up in the river}. Under where it used to be, there's a little tin box.", {
        "Open it|It was full of seeds, a hundred years old. You planted them, and every one came up.|harvest+4 a+2 did:OLDSEED",
        "Give it to @|It was @'s great-grandfather's. It had his false teeth in it, and a note that said \"ha\".|a+4 did:OLDTEETH",
        "Go and stop the stone first|50f|You stopped it with a tree, just before it hit the church.|town+3 b+2|It stopped when it was ready.|b-1" } },
    { "BARK1","Somebody never paid","Behind the tavern",WHENBARKEEP,0,0,
        "@ keeps a list at the bar of who owes money for drinks. # owes the most. It's {eleven years' worth/for one very big night/for a chair, a window and a piano}, and # says the list is wrong.", {
        "Pay what # owes, $7|# can go back in the tavern now, and hugged you.|pay b+7 a+2 did:TABPAID >BARK2:3",
        "Burn the list|50t|It fell in the stove. Now nobody owes @ anything, and everybody bought you a drink but @.|town+5 a-4 did:LISTGONE|There was a second list. You're on it now.|town-1 a-3",
        "Look at the drawings on it|@ drew everybody who owes money. They're really good. You said so, and @ went red.|calm+3 >BARK3:1" } },
    { "BARK2","# has something for you","The money comes back",WHENNEVER,0,0,
        "# came by. \"~y years ago you paid my list,\" said #. \"I haven't had a drink since. I've had {pie/opinions/a garden}.\" # is holding out a ~t.", {
        "Take it|You have a ~t now. It means more than a ~t.|b+5 calm+6 did:DRYYEARS",
        "Say # doesn't owe you|\"I know,\" said #. \"That's why it's a present.\"|b+5 town+2 did:DRYYEARS",NULL } },
    { "BARK3","The barkeep's a painter","The family picture",WHENNEVER,0,0,
        "A man from the city saw the little drawings on @'s bar list and paid real money for one. Now @ wants to draw everybody in town, and # won't sit still for it.", {
        "Sit for one|It's you all right. It's got your bad ear.|a+3 calm+4 cash+6 did:PAINTER",
        "Buy the one of #, $5|It hangs in the hall. # visits it.|pay a+4 b+3 cash+6 did:PAINTER",
        "Get your drink|It took a while. @ was shading.|cash+4" } },
    { "STORE1","The store has a cat","The dog",WHENSTORE,0,0,
        "There's a cat living in @'s store. It sleeps on the butter and it got rid of the mice. It also gets hair on everything, and some people won't shop there now.", {
        "Buy something with hair on it|It was cheese, probably. @ was grateful.|a+2 cash+2 >STORE2:2",
        "Buy the cat for 4 cents|It walked back to the store by lunch. You've bought it six times now.|a+3 did:STORECAT",
        "Pet it|It bit you, and then sat on you.|calm+5 >STORE2:2" } },
    { "STORE2","The cat's the boss","mayor",WHENNEVER,0,0,
        "People in town ask @'s store cat for advice now. It {walks away from bad butter/sits on the thing you should buy/stared at # until # confessed to something}. It hasn't been wrong yet.", {
        "Ask it about the harvest|It lay down on the oats. You planted more oats, and it was right.|harvest+3 calm+3 did:CATKNOWS",
        "Get it a chair at the town meetings|It sits next to ~m. When it leaves, the meeting's over. They've never been so short.|town+2 did:CATVOTE >STORE3:3",
        "Say it's a cat|Everybody looked at you, and so did the cat.|town-1" } },
    { "STORE3","What the cat left","A funeral",WHENNEVER,0,0,
        "@'s store cat died, after ~y years. @ closed the shop for the day. The whole town came to say goodbye, and there's a line down the road. They'd like you to say something.", {
        "Say a few words|60t|\"It knew us,\" you said, \"and it stayed.\" Nobody could follow that.|town+6 a+5 did:CATGONE|You said \"cat\" and couldn't go on. It was enough.|town+4 a+4 did:CATGONE",
        "Leave a fish for it|There was already a lot of fish.|a+3 did:CATGONE",NULL } },
    { "RICH1","@ has too much money","Rich Uncle",WHENRICH,0,0,
        "@ is rich and is building {a tower/a second house, just for hats/a fountain with a statue of @}. It's the tallest thing in town. # says it's a waste of money, and @ wants to know what you think.", {
        "Tell @ the town needs a school more|50t|@ thought about it, and built a school there instead. It's a very tall school.|town+5 a+2 cash-10 did:RICHSCHOOL|\"They can look at the tower,\" said @.|a-2 >RICH2:2",
        "Say it's lovely|@ was so happy that it's getting another floor.|a+3 cash-5 >RICH2:2",
        "Charge @ to look at it from your yard|@ paid you. It must be nice to be that rich.|money+8 a+1 >RICH2:2" } },
    { "RICH2","It's leaning","Earthquake",WHENNEVER,0,0,
        "@'s new tower is leaning over, right at #'s house. @ says it's not the tower, it's the ground that's leaning.", {
        "Prop it up with a tree|55w|It worked. The tower leans on the tree now, and people come to look.|a+4 town+2 did:LEANING|The tree fell on #'s house, and then the tower fell on the tree.|b-3 hurtb+25 did:TOWERFELL >RICH3:1",
        "Sell tickets to look at it|People came from ~o to see it. They all stood on the other side.|money+9 near+6 did:LEANING",
        "Get out of the way|Good idea. It came down in the night, on #'s house.|harvest+1 did:TOWERFELL >RICH3:1" } },
    { "RICH3","@ lost it all","Hat in hand",WHENNEVER,0,0,
        "@'s tower fell down, and it took all of @'s money with it. @ is at your door in a nice suit, holding one silver spoon, and asking for work.", {
        "Give @ a job|@ is the best-dressed person who ever shoveled for you, and works hard.|a+7 harvest+4 cash+3 did:SHOVEL >RICH4:3",
        "Give @ supper|@ ate like it was the first meal in days. It was.|a+4 sa-10 did:SHOVEL",
        "Say you can't help|@ left the spoon on your step, for your trouble.|a-2" } },
    { "RICH4","@ got rich again","Railroad Survey",WHENNEVER,0,0,
        "@ lost everything when the tower fell, and you gave @ a job. That was ~y years ago. Now @ is rich again, and there's a wagon in your yard with a bow on it.", {
        "Look in the wagon|A tool for every single thing you ever yelled at @ about.|harvest+5 a+4 did:RICHAGAIN",
        "Ask for the shovel back|It was gold. @ thought that was funny. So did the bank.|money+18 a+2 did:RICHAGAIN",NULL } },
    { "YSHOP1","Your partner wants a word","A partner",WHENYOURSHOP,0,0,
        "You own part of %, and @ runs it. @ wants to {paint it/sell fish/put a second floor on, for the view}. It's $9, and it's your money too.", {
        "Do it|It looks great, and people are talking about it.|pay a+3 fix shop+4 did:YSHOPUP >YSHOP2:2",
        "Say no|@ did half of it anyway, and it shows.|a-2 >YSHOP3:2",
        "Ask what # thinks|# thinks it's fine the way it is, and also that you look tired.|b+2 >YSHOP3:2" } },
    { "YSHOP2","A good year at %","The money comes back",WHENNEVER,0,0,
        "@ came by with a box. \"It's half,\" said @. \"I counted it with #, and # counted it with {the preacher/a pencil/some suspicion}.\"", {
        "Take it|It's heavier than it looks.|money+22 a+2",
        "Put it back into the shop|There's a bell on the door now, and a person whose job is the bell.|a+6 shop+12 town+2",NULL } },
    { "YSHOP3","A bad year at %","Hat in hand",WHENNEVER,0,0,
        "@ hasn't sold anything since {Easter/the smell/#'s sister bought the big one}. \"It'll pick up,\" said @, holding the only thing on the shelf.", {
        "Buy the thing, $5|It picked up. You have a ~t.|pay a+4 shop+6 did:PICKEDUP",
        "Put $10 in|@ bought seven more things to sell. It's picking up.|pay a+5 shop+11 did:PICKEDUP",
        "Say things will pick up|You both hoped for a while. It was nice weather for it.|shop-4" } },
    { "POOR1","@ has nothing in the house","Hat in hand",WHENPOOR,0,0,
        "@ has no money, no food, and one chair. @ tells people it's the new style, so nobody will feel sorry. # half believes it.", {
        "Bring a wagon of food, $5|@ said it was too much, and then sat down and cried.|pay a+8 cash+4 town+2 sa-20 >POOR2:3",
        "Get # to bring some too|# brought a whole ham. They ate it together, on the floor.|b+1 a+3 cash+3 ab+20 >POOR2:3",
        "Say it's a nice floor|@ said thank you, and looked at your lunch.|a+1 >POOR3:1" } },
    { "POOR2","@'s doing better","Supper for two",WHENNEVER,0,0,
        "You've been asked to supper at @'s. There's a table now. There's {~f/~f, and more ~f/a chair for everybody}. @ keeps touching the table.", {
        "Eat two plates|@ watched every bite like a play.|a+5 calm+7 did:TABLE",
        "Bring a chair|It's the seventh. It goes with nothing. It's perfect.|a+6 did:TABLE",NULL } },
    { "POOR3","Something's missing from your pantry","Somebody was in",WHENNEVER,0,0,
        "You're short {a ham/two hams/exactly what a hungry person would take, and nothing else}. There's a note: \"Sorry. Good ham.\"", {
        "Leave another ham out|The next note said thank you. The one after that was a drawing of the ham.|a+7 cash+2 did:HAM >POOR2:3",
        "Go and ask @ about it|@ opened the door, still chewing. You both laughed, and you sat down and had some.|a+2 cash+2 did:HAM",
        "Tell ~s|@ got a month, and the jail's got better food.|a-8 jail+1 town-2" } },
    { "EMPTY1","The empty house","Haunted Barn",WHENEMPTY,0,0,
        "Nobody's lived in the house at the end of the road for years. The kids say it's haunted. @ needs somewhere to live.", {
        "Tell @ about it|@ moved in that week with a broom and a ~n.|movein a+4 did:MOVEDIN >EMPTY2:2",
        "Look inside first|50g|Dust, a table, and a cup of coffee that's still warm.|calm-3 >EMPTY3:1|A board hit you. It was probably just a board.|hurtyou+15 >EMPTY3:1",
        "Stay away from it|It's not hurting anybody.|" } },
    { "EMPTY2","Something in @'s wall","The heirloom",WHENNEVER,0,0,
        "@ has been in that house ~y years, and the wall {ticks/hums/says \"Gerald\"}. @ would like you to bring a saw.", {
        "Cut the wall|60w|It was a clock, still going. The back's full of somebody's savings.|money+8 cash+8 a+5 did:WALLCLOCK|That was the wall that holds up the other walls.|roof-30 a-2 did:WALLHOLE",
        "Tell @ to talk to the wall|@ does, most evenings. @ says it's a good listener.|a+2 did:WALLTALK",NULL } },
    { "EMPTY3","Whose coffee","Somebody's still here",WHENNEVER,0,0,
        "The last time you looked in the empty house there was warm coffee on the table, and nobody there. You went back with @. There's fresh coffee again, and {two cups now/a chair pulled out for you/a note that says \"sugar?\"}.", {
        "Sit down and drink it|Nobody came. It was very good coffee. @ lives there now, and gets a cup every morning.|calm+6 movein did:COFFEE",
        "Have # try it first|# drank it all. # is fine, but hums now.|sb+10 did:COFFEE",
        "Leave some sugar|@ lives there now, with whoever it is. They get along.|calm+4 movein did:COFFEE" } },
    { "HOUSE1","@'s roof","church roof",WHENHOUSE,0,0,
        "@'s house has {more sky than roof/a tree in it, and the tree's doing well/a lean that people set clocks by}. @ says it's cozy.", {
        "Bring boards, $7|It took a day, and @ made ~f for everybody.|pay fix a+7 town+2 did:ROOFUP",
        "Get the neighbors out|60t|Twenty people and one good hammer. It was done by dark.|fix a+4 town+4 ab+15 did:ROOFUP|Four people came, and three had opinions.|roof+20 a+2",
        "Say it's cozy|@ was very pleased that somebody finally said so.|a+1 >HOUSE2:1" } },
    { "HOUSE2","It came down","Earthquake",WHENNEVER,0,0,
        "@'s house fell over in the night. @ was {out/in the one good corner/under the table, which @ has always said was a good table}. Everybody's standing around it in blankets.", {
        "Take @ in for the winter|@ snores, but @ cooks.|a+9 calm-3 fix did:TOOKIN >HOUSE3:2",
        "Start picking up boards|By spring it was a house again. It's shorter.|a+5 fix town+2 did:ROOFUP",
        "Bring a blanket|It was cold, and it was a good blanket.|a+2 roof+20" } },
    { "HOUSE3","@ never really left","Supper for two",WHENNEVER,0,0,
        "The house is fixed. It's been ~y years. @ still {comes by for breakfast/has a drawer/winds your clock}. Your chickens like @ better.", {
        "Give @ a key|There isn't a lock. @ hung the key up at home anyway.|a+8 calm+5 did:DRAWER",
        "Ask for the drawer back|It was full of things for you.|a+3 mood+4",NULL } }
};
/* End comma spacing override */

/* ═══ the stories, part 2 ═══════════════════════════════════════════════ */

/* stories, see tales.c for how to read one */
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_step tale_book2[]={
    { "COURT1","@ has it bad","Supper for two",WHENSINGLES,0,0,
        "@ has walked past #'s house {nine times today/with flowers, then without flowers/backwards, once}. # has noticed. The whole street's noticed.", {
        "Push @ through the gate|@ said \"~g\" and then \"fence\" and then left.|a+2 ab+15 >COURT2:1",
        "Tell # to come out|\"I'm letting it go on a while,\" said #. \"It's nice.\"|b+2 ab+20 >COURT2:1",
        "Take @ fishing|@ caught nothing and said #'s name to a bucket.|a+3 calm+4 >COURT3:1" } },
    { "COURT2","What do you say to somebody","Letter",WHENNEVER,0,0,
        "@ wants to write # a letter and has got as far as {\"Dear\"/#'s name, nine ways/a drawing of a duck}. You can spell.", {
        "Write it for @|55t|# read it out loud to the whole store.|ab+40 a+4 >COURT4:1|You wrote \"udder\" where you meant \"other\". # kept it anyway.|ab+15 a+1 >COURT4:1",
        "Send the duck|# has it over the bed.|ab+35 a+3 did:DUCK >COURT4:1",
        "Tell @ to just talk|They talked about weather for two hours. Both say it was wonderful.|ab+25 >COURT4:1" } },
    { "COURT3","Somebody else is at the gate","The duel",WHENNEVER,0,0,
        "There's a {drummer/man who sells mirrors/very tall person} from ~o at #'s gate with better flowers. @ is behind a tree, and it's not a wide tree.", {
        "Tell @ about your own first love|@ felt a lot better after that, and went over there.|a+4 ab+20 >COURT4:1",
        "Send the stranger the wrong way home|60t|He walked into the river, and didn't come back. @ went over with flowers.|near-3 a+4 ab+20 >COURT4:1|He asked you in to hear a song.|ab-20 >COURT5:1",
        "Leave it alone|The stranger stayed for supper at #'s.|ab-10 >COURT5:1" } },
    { "COURT4","They want to get married","The wedding",WHENNEVER,0,0,
        "@ and # are getting married{, and the ~n's invited/ on the hottest day of the year/ in the barn, because of the bats in the church}. They'd like you to {hold the ring/say something/bring the ~f}.", {
        "Bring $4 of everything|There's a song about how much there was.|pay a+6 b+6 wed town+2 >COURT6:4",
        "Dance the ~a|50f|People got up on chairs to see it.|wed town+3 calm+8 >COURT6:4|You took out a table, two cousins and a bowl.|wed hurtyou+15 town+1 calm+5 >COURT6:4",
        "Cry a little|You weren't first and you weren't last.|wed a+2 b+2 calm+4 >COURT6:4" } },
    { "COURT5","# said no","Letter",WHENNEVER,0,0,
        "# said no to @. It was very kind and it took {two minutes/a whole afternoon, with cake/one word}. @ has started {building a boat/growing a mustache at it/chopping wood, and there's a lot of wood}.", {
        "Buy some wood, $3|@ sold you all of it. You'll be warm until you're old.|pay a+4 cash+4 sa-15 did:SAIDNO",
        "Sit with @|You didn't say anything for an hour. It was the right thing to say.|a+7 sa-20 did:SAIDNO >COURT7:4",
        "Tell @ there's others|\"I know,\" said @. \"I've met them.\"|sa+5 did:SAIDNO" } },
    { "COURT6","A few years in","Baby",WHENNEVER,0,0,
        "It's ~y years since the wedding. @ and # {finish each other's soup/fight about the window/still walk past each other's own gate, for fun}.", {
        "Bring them a ~t|They already have one. Now they each have one.|a+3 b+3 ab+20 did:STILL",
        "Ask how it is|\"Well,\" they said, at the same time, and then laughed so long you went home.|ab+20 calm+4 did:STILL",NULL } },
    { "COURT7","# changed #'s mind","knock at the door",WHENNEVER,0,0,
        "It's been ~y years since # said no. # came to see you. \"Is @ still {chopping/building that boat/around}?\" said #, looking at the wood.", {
        "Point|@ dropped the axe and it's still where it fell.|ab+60 wed did:CHANGEDMIND",
        "Say \"ask @\"|It took two weeks, and then one minute.|ab+50 wed did:CHANGEDMIND",NULL } },
    { "MARR1","@ and # aren't talking","Not speaking",WHENCOUPLE,0,0,
        "@ and # have been married a long time and haven't said a word since {the business with the gravy/Tuesday/#'s mother said what she said}. They pass notes. Sometimes the notes go through you.", {
        "Read the notes|They're mostly about gravy. The last one just says \"well?\"|ab+10 >MARR2:1",
        "Change one|55t|You wrote \"sorry\" on both. It worked for nearly a day before they compared.|ab+40 a+2 b+2 did:NOTES|They know each other's writing. They know yours now.|a-3 b-3 >MARR2:1",
        "Stop carrying their notes|They tied the notes to the ~n.|ab-10 >MARR2:1" } },
    { "MARR2","@ is sleeping in the barn","Haunted Barn",WHENNEVER,0,0,
        "@ has moved into the barn with {a lamp/a rug and a lamp/all the pictures}. # has started putting supper on the fence post. @ has started putting the plate back washed.", {
        "Tell # the barn's cold|It isn't. # went out there with a quilt and hasn't come back in.|ab+45 b+3 did:BARNLOVE",
        "Tell @ to go in|@ got as far as the step and sat there. # sat there too.|ab+30 a+3 did:BARNLOVE",
        "Leave it|The barn's getting nice. There's curtains.|>MARR3:1" } },
    { "MARR3","It isn't getting better","Not speaking",WHENNEVER,0,0,
        "@ has been sleeping in the barn a long time now, and it isn't getting better with #. There's a letter from {a lawyer/#'s mother}. @ asks what you'd do.", {
        "Tell @ to fight for it|50t|@ stood in the yard and said sorry, loud, with the whole road listening. # came out and took @ home.|ab+60 a+4 did:YARD|# shut the window. They've split up.|ab-20 part",
        "Tell @ it's over|They've split up. It's quieter now, and nobody likes it.|part a+2 sa+10",
        "Make @ some ~k and just listen|@ talked till dark, and went back to the barn.|a+1" } },
    { "KID1","@'s kid","Mischief",WHENPARENT,0,0,
        "# has {painted the ~n/sold @'s hat to @/been up a tree since breakfast with a list of demands}. @ says # is your problem because it's your {tree/~n/turn}.", {
        "Talk to #|\"I want to be {a pirate/a doctor/left alone},\" said #. It's hard to argue.|b+5 >KID2:4",
        "Laugh|You shouldn't have. There's three of them up there now.|b+4 a-2 calm+4 >KID2:4",
        "Get @|@ and # have the same look. You had to turn around.|a+2 >KID2:4" } },
    { "KID2","# wants to leave","Letter",WHENNEVER,0,0,
        "You remember #, from ~y years ago, with the tree. # is grown, or thinks so, and has {a bag/half a boat/a letter from ~o}. @ doesn't know yet. You're the one who's been told.", {
        "Give # $5 for the road|# looked back at the bend. They always do.|pay b+8 a-3 did:ROAD >KID3:5",
        "Tell @|There was a big noise and then a small one. # stayed.|a+4 b-6 did:STAYED",
        "Say sleep on it|# slept on it for a year.|b+3 did:STAYED" } },
    { "KID3","A letter from #","Letter",WHENNEVER,0,0,
        "\"~g,\" it says. \"I'm {a cook on a riverboat/not in jail anymore/married, twice}. Tell @ I still have the hat.\" There's money in it, for you, with a little drawing of a tree.", {
        "Read it to @|@ made you read it four times and then took it.|a+7 money+7 b+3 did:HATLETTER",
        "Write back|50t|You got one every month after that. @ comes over for them.|a+6 b+5 calm+6 did:HATLETTER|You wrote about the weather for a page. It meant the same thing.|b+2",NULL } },
    { "PREACH1","Sunday went long","The new preacher",WHENPREACHER,0,0,
        "@ has been preaching for {four hours/two days, with a break}, and nobody's allowed to leave. Half the church is asleep. You could end this.", {
        "Stay awake to the end|50t|You even asked a question at the end. Everybody hates you, but @ is thrilled.|a+6 town-1 >PREACH2:1|You fell asleep on the person next to you, and snored.|a-1 >PREACH2:1",
        "Drop a ~t on the floor|It sounded like a bell. Everybody stood up and went home.|town+4 a-3 did:LONGSUNDAY >PREACH2:2",
        "Go to sleep|You haven't slept so well in years.|calm+8" } },
    { "PREACH2","@ lost it","Hat in hand",WHENNEVER,0,0,
        "@ the preacher came to your house at night. \"I don't know if I believe {any of it/the part with the whale/that anybody's listening},\" said @, and sat down on your step.", {
        "Sit and listen|@ talked until it was light, and felt better.|a+8 sa-25 >PREACH3:2",
        "Say nobody believes the whale part|@ laughed so hard the chickens got up.|a+6 sa-15 did:WHALE",
        "Tell #|By noon it was all over town.|a-9 town-1 did:WHALETOLD >PREACH4:1" } },
    { "PREACH3","The short sermon","The new preacher",WHENNEVER,0,0,
        "@ got up on Sunday, looked at everybody, said \"{Be decent. That's it/I don't know either/Go home and fix your fences},\" and sat down. It's the best one there's ever been.", {
        "Shake @'s hand|You were ninth in line.|a+4 town+1 did:SHORTONE",
        "Go fix your fence|Everybody did. The whole county looks better.|harvest+3 town+2 did:SHORTONE",NULL } },
    { "PREACH4","The church voted","mayor",WHENNEVER,0,0,
        "@ told you a secret about not believing, and it got out. Now the church is deciding whether to keep @ as preacher. It's a tie. # decides, and is looking at you.", {
        "Nod yes|# nodded too. @ stays.|a+7 did:KEPT",
        "Shake your head no|# said no too. @ packed one bag and thanked everybody by name.|a-8 quitchurch did:VOTEDOUT",
        "Say the roof needs fixing first|They argued about the roof all day and forgot about @. @ stays.|did:KEPT" } },
    { "TWO1","Both bells","The bell is gone",WHENCHURCHES,0,0,
        "There are two churches and they both ring at {nine/nine, and then nine again/whenever the other one does}. @ has bought a bigger bell. # has bought {a bigger bell/a cannon, for holidays/earplugs, and a bigger bell}.", {
        "Tell them to take turns|50t|Nine and half past. It took a treaty.|ab+25 town+4 did:BELLS|They're taking turns yelling.|ab-15 >TWO2:1",
        "Pick the prettier one|Half the town's thrilled with you.|a+3 b-3 >TWO2:1",
        "Get up at eight|You heard birds. Nobody'd told you.|calm+5 >TWO2:2" } },
    { "TWO2","Somebody went to the wrong church","What people say",WHENNEVER,0,0,
        "~i's cousin sat down in #'s church by mistake and {liked it/knew all the songs/won the raffle}. @ says it's stealing. # says it was a very good raffle.", {
        "Have a picnic with both, $5|It turns out they both think their own potato salad's the best, and that's all it ever was.|pay ab+35 town+6 did:PICNIC >TWO3:4",
        "Suggest they debate|They picked a subject: everything. It's in the third day.|ab-10 town+2 calm-3 did:DEBATE >TWO3:3",
        "Ask about the raffle|It was a ~t.|b+2" } },
    { "TWO3","One roof for both","Barn Raising",WHENNEVER,0,0,
        "It snowed in @'s church, inside. # sent word that there's room. \"On the left,\" said the note. It's been ~y years since the bells.", {
        "Go and sit in the middle|Somebody has to. By spring there were a lot of people in the middle.|ab+40 town+5 did:ONEROOF",
        "Help fix @'s roof, $6|@ rang the bell at nine. # rang back, softer.|pay a+7 b+3 town+3 did:ONEROOF",NULL } },
    { "MIX1","A wedding with two churches","The wedding",WHENCHURCHES,0,1910,
        "{A girl from @'s church/A boy from @'s church/@'s own nephew} wants to marry somebody from #'s. Both mothers have taken to bed. Both preachers have taken to standing in the road.", {
        "Offer your barn|There were two preachers, two cakes and one ~n, which ate both cakes.|town+5 ab+10 a+2 b+2 did:MIXED >MIX2:6",
        "Tell them to run off|They left a note. It said \"~b.\"|town-2 a-3 b-3 did:RANOFF >MIX2:6",
        "Say you're busy that day|You don't know what day it is.|" } },
    { "MIX2","They've had a baby","Baby",WHENNEVER,0,0,
        "The couple from the two churches has a baby. @ wants to {pour water on it/dunk it/say a few words over it, about an hour's worth}. So does #. The baby has gone to sleep on #'s hat.", {
        "Do it twice|It'll never catch anything.|ab+30 town+3 did:TWICE",
        "Ask the baby|It sneezed. Both of them took it as a yes.|ab+20 calm+4 did:TWICE",NULL } },
    { "CONV1","The good chairs","The new preacher",WHENCHURCHES,1800,0,
        "There are two churches here. People have started leaving @'s church for #'s, because #'s has softer chairs. @ is hurt about it.", {
        "Help build better chairs, $4|People come early to sit in them.|pay a+6 town+2 did:CHAIRWAR >CONV2:3",
        "Say #'s has better singing|@ sang for you. That's the problem, all right.|a-1 >CONV2:2",
        "Go and try a chair at #'s|It really is a good chair.|a+1" } },
    { "CONV2","The Great Chair Business","The Oil Man Is Back",WHENNEVER,0,0,
        "@ and # have both been buying softer and softer chairs, so people will come to their church. Now it's so comfortable that everybody sleeps through both sermons.", {
        "Say so, out loud, in church|People laughed, and then they thought about it. Both churches went back to hard benches.|ab+20 town+2 did:HARDBENCH",
        "Enjoy it|You haven't slept this well in years.|calm+7",NULL } },
    { "OLD1","@ has a list","The old man's pipe",WHENOLD,0,0,
        "@ is {seventy-something/older than the road/not sure}, and has a list of things to do before dying. It says {see the ocean/hit #/eat a whole cake alone/find out what's in the well}. Two are crossed off already.", {
        "Help with one|60f|You won't say which. # is wearing a hat over it.|a+8 calm+5 did:LIST >OLD2:3|You got as far as the crossroads and had a very nice lunch.|a+6 did:LIST >OLD2:2",
        "Buy the cake, $1|@ shared it. \"Not the point,\" said @, \"but you looked hungry.\"|pay a+5 did:LIST >OLD2:3",
        "Ask what's crossed off|\"You,\" said @.|a+2 >OLD2:3" } },
    { "OLD2","There's one left on @'s list","The will",WHENNEVER,0,0,
        "@ has one thing left on the list, and won't do it. \"What do I do after?\" said @. It just says \"{Say it to #/Go home/Forgive my brother}.\"", {
        "Write two more on it|You got to eleven. @ is furious and looks ten years younger.|a+8 sa-30 did:LISTLONG",
        "Go along with @|You waited outside. It took a minute, and it took the whole life before it.|a+9 ab+40 did:LISTDONE >OLD3:2",
        "Leave it on there|It's good to have something.|a+3" } },
    { "OLD3","What @ left you","The will",WHENNEVER,0,0,
        "@ gave you a box and said not to open it until \"you'll know\". It's {ticking/warm/tied with a very good knot}.", {
        "Open it|It's the list. It's blank, except your name at the top.|calm+10 a+3 did:BLANKLIST",
        "Wait|You put it on the shelf. You look at it most days.|calm+6 did:BLANKLIST",NULL } },
    { "WIDOW1","# has been bringing @ soup","Her cooking",WHENSINGLES,0,0,
        "@ hasn't been the same lately. # has brought soup {every day for a month/in a bucket/and stays while it's eaten}. The soup's terrible. @ has gained ten pounds.", {
        "Tell # it's terrible|\"I know,\" said #. \"@ laughs at it.\"|b+3 ab+20 >WIDOW2:1",
        "Bring a better soup, $1|@ was polite about it and waited for the other one.|pay a+1 ab+10 >WIDOW2:1",
        "Try the soup|Oh no.|hurtyou+10 >WIDOW2:1" } },
    { "WIDOW2","The soup stopped","Snowed In",WHENNEVER,0,0,
        "No soup came this week. @ is at the window. # is at home, {in bed/writing down what went wrong with the soup/thinking @ was only being nice}.", {
        "Tell @ to make the soup|@ walked over there with it. It was worse.|ab+50 wed did:SOUP",
        "Tell # that @'s at the window|# ran. It's not easy, with soup.|ab+45 b+3 wed did:SOUP",
        "Have some quiet|You can smell your own kitchen again.|calm+3" } },
    { "TWINS1","# looks just like @","The family picture",WHENANY,0,0,
        "A traveler asked @ and # if they were {brothers/sisters/the same person}. They aren't related. They've never liked each other. They had to go and look in the horse trough, side by side.", {
        "Say you don't see it|You saw it. Everybody sees it now.|>TWINS2:2",
        "Look in the church book|60t|Same grandfather. He got around. He sold brushes.|ab+30 did:BRUSHES >TWINS2:3|The page is torn out, and it was torn a long time ago.|did:TORNPAGE >TWINS2:2",
        "Buy them the same hat, $1|You're the only one laughing, but you're laughing a lot.|pay calm+6 a-1 b-1" } },
    { "TWINS2","There's three of them now","Mysterious Stranger",WHENNEVER,0,0,
        "A stranger got off the {boat/wagon/train} with @'s nose and #'s ears. \"I'm looking for my family,\" said the stranger. \"I was told I'd know them.\"", {
        "Take the stranger to them|Nobody spoke. They all scratched the same ear.|ab+35 town+3 did:THREE",
        "Sell the stranger a brush|There was a noise in the crowd like a sob.|money+2 ab+20 did:THREE",NULL } },
    { "WIFE1","~i found a letter","A letter you",WHENWIFE,0,0,
        "It was in your {other coat/Bible/boot}. It's from before you were married. It starts \"My dearest ~n.\" You'd forgotten you were ever called that.", {
        "Tell her all of it|60t|She laughed until she had to hold the table. She calls you that now.|trust+1 calm+5|You said \"it was a long winter.\" It's been a long evening.|trust-1",
        "Say it's about a ~n|She read it again. It got worse.|trust-1 calm-5 >WIFE2:1",
        "Burn it together|It was a good fire. She poked it.|trust+1" } },
    { "WIFE2","There's a second letter","The poison pen",WHENNEVER,0,0,
        "She went looking and found {another/nine/one from last year, but it was from the seed company}. She's put them on the table in a row. @ is here for some reason, and is reading them.", {
        "Throw @ out|@ took one along.|a-5 trust+1 did:LETTERS",
        "Read them aloud, with voices|50t|By the fourth, she was doing the voices too.|trust+1 calm+8 did:LETTERS|You shouldn't have done the voice.|trust-1 mood-6",
        "Say you're sorry|It's a short one, but it was the right one.|trust+1" } },
    { "WIFE3","~i has a business","The hat mill",WHENWIFE,0,0,
        "~i has been selling {hats/eggs/advice} to @ out the back door. She's made more than the oats did. She'd like {a sign/a second door/you to stop calling it a hobby}.", {
        "Build her a sign, $4|It's bigger than the barn. She painted it herself.|pay trust+1 money+7 a+1 did:WIFESHOP >WIFE4:2",
        "Ask for a loan|She made you fill out a form.|money+9 mood+3 >WIFE4:2",
        "Call it a hobby|You've eaten outside since Tuesday.|trust-1 calm-5" } },
    { "WIFE4","She's got people working for her","The hat mill",WHENNEVER,0,0,
        "~i has {four girls/four girls and @/a telephone's worth of noise} in the back room. She came in at supper and gave you an envelope. \"Your wages,\" she said. \"For the sign.\"", {
        "Frame it|It's the best money you ever made.|trust+1 money+10 calm+6",
        "Spend it on her|She said you shouldn't have, and she counted it.|trust+1 mood+6",NULL } },
    { "MAD1","~i is at the window","Not speaking",WHENMADWIFE,0,0,
        "She's been packing and unpacking the same bag {since Sunday/for the noise of it/and it's never the same things}. @ saw her pricing wagons.", {
        "Ask her what's wrong|50t|She told you. It took till dark, and most of it was fair.|trust+2 calm-3|\"Nothing,\" she said. You know that nothing.|calm-6 >MAD2:1",
        "Buy her the good one, $12|You bought her the good one. She knows why, and she likes it anyway.|pay trust+2",
        "Oil the hinges|The door's quieter now. You're not sure that helped.|>MAD2:1" } },
    { "MAD2","The bag's by the door","Not speaking",WHENNEVER,0,0,
        "It's packed right this time. She's got {her mother's clock/the good spoons/her hat on}. \"Well?\" she said. \"Is there anything you'd like to say?\"", {
        "\"Stay.\" |45t|She put the clock back. It's been ten minutes fast ever since, and nobody touches it.|trust+3 calm+8|She waited to see if there was any more to it.|trust-1",
        "\"Then let's end it properly.\"|She put her hat down. \"Fine,\" she said. \"Properly.\"|divorce",
        "Say you'll carry the bag|You carried it up the road and she carried it back.|trust+1 calm-4" } },
    { "JKID1","~j has a question","School",WHENKIDS,0,0,
        "~j wants to know {where the sun goes/why @ has a wooden leg/if you were ever any fun}. It's four in the morning.", {
        "Answer it|50t|It was a good answer. ~j wrote it down and took it to school, where it was wrong.|calm+4 did:SUNGOES|You both sat there not knowing. It was nice.|calm+6",
        "Ask @ together|@ told ~j a story so long you all missed breakfast.|a+4 calm+4 >JKID2:2",
        "Say \"go to sleep\"|~j is still thinking. You can hear it.|" } },
    { "JKID2","~j wrote @'s story down","The newspaper came",WHENNEVER,0,0,
        "~j wrote the whole thing out and sent it to the paper, and it's in there. It's {better than what happened/mostly true/very hard on #}. @ carries it around.", {
        "Buy ten copies, $1|You gave one to a man on the road. He read it standing up.|pay town+3 a+5 calm+6 did:KIDWROTE",
        "Tell ~j you're proud|~j said \"I know\" and went red.|calm+7 did:KIDWROTE",NULL } },
    { "JKID3","~j brought something home","Puppies!",WHENKIDS,0,0,
        "It's a ~n. It's {in the bed/wearing your hat/not well}. ~j says it followed ~j home. It's tied to a rope, and the rope's tied to ~j.", {
        "Keep it|It's yours now. It knows it, too.|calm+7 mood+4 >JKID4:3",
        "Find out whose it is|It's @'s. @ says keep it, and said it fast.|a+3 calm+4 >JKID4:3",
        "Say no|You said no. It's under the table. Everybody's acting like it isn't.|calm+3 >JKID4:3" } },
    { "JKID4","The ~n saved somebody","The dog",WHENNEVER,0,0,
        "~j's ~n made a racket all night until you got up. It was {smoke in the barn/@, down in the well, very wet/a man with a sack at the hen house}.", {
        "Give it a whole ham|It slept on the table. Nobody said a word.|harvest+3 calm+8 a+5 did:GOODBEAST",
        "Tell the paper|It's got its picture on page one. It ate three copies.|town+3 a+4 did:GOODBEAST",NULL } },
    { "APART1","@ and # split up","Not speaking",WHENDEED+DEEDDIVORCE,0,0,
        "It's been a while since the judge split @ and #. They've still got one {cow/pew/good pot} between them, and the judge forgot to say who gets it.", {
        "Take it yourself|Neither of them could think of anything to say. They stood there together not saying it.|ab+20 money+3 >APART2:2",
        "Give it to #|# offered @ some on the way out.|ab+15 b+2 >APART2:2",
        "Suggest they share|They hand it over at the fence on Sundays. It takes longer each week.|ab+30 >APART2:2" } },
    { "APART2","They're dancing","Harvest Dance",WHENNEVER,0,0,
        "@ and # are divorced, and it's been ~y years, and they've just danced {four times/the whole ~a/without looking at each other at all}. Everybody's pretending to look at the band.", {
        "Pay the band to keep going, $1|They played until the horses went home alone.|pay ab+50 wed did:REMARRIED",
        "Look at the band|It's a good band.|ab+20",NULL } },
    { "LINE1","The line down the middle","Not speaking",WHENDEED+DEEDAPART,0,0,
        "@ and # can't be divorced, so there's a chalk line through the house. {The stove's on the line/The cat goes where it wants/The door's on @'s side, and # uses the window}.", {
        "Give them each a lamp, $2|They sit and read at the same time now. It's almost like company.|pay ab+15 a+2 b+2 >LINE2:3",
        "Rub a bit of it out|There's a gap in it by the stove. Nobody's drawn it back.|ab+25 >LINE2:3",
        "Step over it carefully|You felt like a country.|>LINE2:3" } },
    { "LINE2","The line's faded","Christmas",WHENNEVER,0,0,
        "It's been ~y years. You can hardly see the chalk. Last night @ was cold and # {threw a blanket over the line/said \"come here, then\"/moved the stove}.", {
        "Bring over a bucket and a rag|They did it together, on their knees, arguing about the corners.|ab+60 did:CHALK",
        "Don't say a thing|It'll go by itself.|ab+30 did:CHALK",NULL } }
};
/* End comma spacing override */

/* ═══ the stories, part 3 ═══════════════════════════════════════════════ */

/* stories, see tales.c for how to read one */
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_step tale_book3[]={
    { "FENCE1","The fence moved","Fence Dispute",WHENFOES,0,0,
        "@ and # live next door and don't get along. @ says #'s fence moved four feet in the night. # says fences don't walk. There's a row of fresh post holes.", {
        "Measure it|60t|It really did move. It's four feet over, and # goes red.|a+3 b-3 >FENCE2:1|You measured it in hats, and nobody has the same size hat.|>FENCE2:1",
        "Sit up all night and watch it|50g|The ~n does it. It rubs its back on the posts, and pushes them over a bit every night.|calm+5 did:FENCEWALK >FENCE2:2|You fell asleep. You woke up on #'s side.|calm+3 >FENCE2:1",
        "Say it's a nice fence|It is. That's the trouble.|" } },
    { "FENCE2","Somebody dug a moat","Tipped Over",WHENNEVER,0,0,
        "@ and # are still fighting over the fence. So @ dug a moat along it, and # filled it with geese. The mailman won't go near either house.", {
        "Build a bridge, $4|They stand in the middle of it and yell at each other. It's the closest they've been in years.|pay ab+30 a+2 b+2 did:MOAT >FENCE3:3",
        "Get ~s to stop it|~s fell in.|town+1 ab-10 did:MOAT >FENCE3:2",
        "Stock it with fish|60f|Everybody comes on Sundays now. @ and # had to buy more chairs.|ab+35 town+4 did:MOAT|The geese ate them.|did:MOAT >FENCE3:2" } },
    { "FENCE3","The last fence post","The money comes back",WHENNEVER,0,0,
        "There's one post left of the whole fence. It's been ~y years. @ won't pull it because it's #'s. # won't pull it because {it's @'s/it might be holding something up/it's the only thing they've got left in common}.", {
        "Pull it|It came out easy. They looked at the hole together.|peace ab+20 did:LASTPOST",
        "Put a lamp on it|It's the prettiest corner on the road now.|peace town+2 did:LASTPOST",NULL } },
    { "DUEL1","It's going to be a duel","The duel",WHENFOES,0,1890,
        "@ slapped # with {a glove/a fish/a glove full of fish}. They're doing it at dawn at ~l. They want you to hold the coats.", {
        "Hold the coats|You took the bullets out of the pockets while you were at it. They both fired and both fell over anyway.|a+2 b+2 ab+20 did:DUELNONE >DUEL2:3",
        "Talk them out of it|50t|You asked which of them would feed the other's ~n. They hadn't thought about the ~n.|ab+30 peace did:DUELOFF|They thanked you and asked you to stand further back.|hurt+40 ab-10 did:DUELSHOT >DUEL2:2",
        "Sleep in|You heard it. One bang, and then a lot of apologizing.|hurtb+40 did:DUELSHOT >DUEL2:2" } },
    { "DUEL2","The loser wants a word","Behind the tavern",WHENNEVER,0,0,
        "It's been ~y years since the duel. # {still can't lift that arm/tells it better every year/has the hole framed}. @ just walked into the tavern and everybody put down their cup.", {
        "Buy them both a ~k, $1|They clinked. It rang like a very small bell.|pay peace ab+40 did:DUELOVER",
        "Stand up first|You stood up, and then everybody had to. It's hard to shoot anybody with the whole room standing.|town+3 ab+20 did:DUELOVER",
        "Get under the table|There were six of you down there. Somebody had cards.|calm+3 did:TABLECLUB" } },
    { "THIEF1","Things are going missing","Somebody was in",WHENANY,0,0,
        "So far it's {one shoe from every house/every left glove/the middle of all the pies}. @ has started locking things. # has started looking at @.", {
        "Set a trap|50g|You caught {the ~n/#, and # was sleepwalking/a very sorry boy}. There's a hoard.|town+4 did:HOARD >THIEF2:1|You caught yourself. It's a good trap.|hurtyou+15 >THIEF3:1",
        "Leave out a shoe|It took it. It left you a button.|calm+5 >THIEF2:1",
        "Lock the pie up|You sleep with it now.|calm-2 >THIEF3:1" } },
    { "THIEF2","The hoard","Buried Treasure",WHENNEVER,0,0,
        "They found where the thief hid everything. It's in a hole at ~l: {two hundred left shoes/everything anybody lost for years}. The whole town's there, picking through it. @ just found a ring that was @'s mother's.", {
        "Help people find theirs|It took a week. People cried over spoons.|town+6 a+4 did:RING",
        "Take one nice thing|Nobody saw. The ~n saw.|money+6 calm-4 >THIEF4:2",
        "Put in something nice of yours|It was a good trade, for all the people crying over old spoons.|calm+6 a+2 did:RING" } },
    { "THIEF3","They think it's @","Jury duty",WHENNEVER,0,0,
        "Nobody caught the thief, so people have decided it's @, because {@ is new here/@ has two left shoes/they don't like @'s face}. There's no proof. A crowd with lanterns is at @'s gate, and # is leading it.", {
        "Stand in front of @'s gate|55t|\"Show me one shoe,\" you said. Nobody could. They went home by different roads.|a+10 town-1 did:GATE >THIEF5:3|You both got wet. It was a bucket crowd, not a rope crowd.|a+8 mood-4 did:GATE >THIEF5:3",
        "Say the ~n did it|The ~n looked so guilty that they all went home.|a+5 did:GATE",
        "Stay in|They took @ to jail for a year. You heard it from your bed.|a-6 jail+1 did:BLAMED >THIEF5:3" } },
    { "THIEF4","Somebody saw you","The poison pen",WHENNEVER,0,0,
        "A note came under the door. \"I saw what you took from the hole,\" it says. \"{Bring a ham/Two hams/Just thought you'd like to know}.\" The writing's a lot like #'s.", {
        "Bring $4 of ham|You never got another one. # has put on weight.|pay b+2 >THIEF6:3",
        "Give the thing back|Turns out it was the ~n's owner's. You feel lighter.|money-6 calm+8 town+2",
        "Write back|50t|\"I saw you see,\" you wrote. That was the end of that.|calm+3|They corrected the spelling and sent it back.|calm-6 town-2" } },
    { "THIEF5","The real one turns up","Hat in hand",WHENNEVER,0,0,
        "It was #. It was # all along, ~y years ago, with the shoes. # told @ last night, in the rain, and @ {shut the door/said \"I know\"/asked which shoe}.", {
        "Tell @ to let it be|@ did. It took a while. # digs @'s garden now.|ab+30 a+3 did:SHOETRUTH",
        "Tell everybody|The town had to look at its own feet for a bit.|b-6 a+4 town+1 did:SHOETRUTH",NULL } },
    { "THIEF6","# would like to stop","Hat in hand",WHENNEVER,0,0,
        "\"It's the hams,\" said #. \"I can't keep taking them. I don't even {like ham/have room/know what it was you took}.\" # has brought them back. All of them.", {
        "Have everybody over|It took nine families and most of a barrel of ~k.|town+6 b+5 did:HAMPARTY",
        "Shake on it|# has a strong, greasy handshake.|b+5 calm+5",NULL } },
    { "POISON1","Nasty letters","The poison pen",WHENANY,0,0,
        "Somebody's sending nasty letters, with no name on them. Everybody in town got one. @'s says {\"I know about the goat\"/\"That hat fools nobody\"/\"Ask # where the money went\"}. Everybody thinks it's somebody else.", {
        "Compare the writing|55t|It's somebody left-handed who's been to school. That's three people, and one's the teacher.|a+2 >POISON2:1|It looks a lot like yours. You put it away.|calm-4 >POISON2:1",
        "Read yours out at the store|50t|People stood up and read theirs too. It got funny, and then it was over.|town+7 calm+6 did:LETTERSOUT|It said something true.|town-2 calm-6 >POISON2:1",
        "Burn yours|You read it first.|calm-3 >POISON2:1" } },
    { "POISON2","It was # who wrote the letters","Somebody's secret",WHENNEVER,0,0,
        "You caught # at the post box with a handful of nasty letters. \"Nobody ever writes to me,\" said #. \"I started with nice ones, and nobody wrote back.\"", {
        "Write # a letter|It's three lines. # has it in a frame.|b+9 did:WROTEBACK",
        "Tell the town|Nobody's hit #. Nobody's talked to # either.|b-9 town+1 did:POSTBOX >POISON3:4",
        "Say you'll say nothing if it stops|It stopped. There was one more, to you. It was nice.|b+5 calm+5 did:WROTEBACK" } },
    { "POISON3","# is still sitting alone","Christmas",WHENNEVER,0,0,
        "It's been ~y years since the letters. # sits in the last row with {a chair either side/the same hat/a letter in one hand, for nobody}. @ just looked round at #, and then at you.", {
        "Go and sit there|@ came too. Then there wasn't room.|b+9 a+3 ab+30 town+2 did:LASTROW",
        "Nod to #|# nodded so hard the hat came off.|b+4 did:LASTROW",NULL } },
    { "MAP1","Half a map","Buried Treasure",WHENANY,0,0,
        "@ found half a map in {a wall/a dead man's boot/the bread}. It has an X, and it has ~l on it, and the rest's on the other half. # went very quiet when @ said so.", {
        "Dig where it looks right|40f|You found a box, and in the box was a smaller map.|a+2 >MAP2:1|You found a pipe. It was in use.|town-1 >MAP2:1",
        "Ask # why so quiet|# has the other half. # has had it for thirty years, and thought it was a drawing of a duck.|b+2 ab+20 >MAP2:1",
        "Frame it|It looks good, for half a thing.|calm+3" } },
    { "MAP2","Both halves","Buried Treasure",WHENNEVER,0,0,
        "Put together it's a map of {the town, before there was a town/@'s own cellar/a place in ~o}. @ and # each want to hold it. The X is moving, or it's a fly.", {
        "Go tonight, the three of you|50g|There was a chest. It had money, a wig and an apology.|money+15 cash+8 cashb+8 ab+25 did:CHEST >MAP3:3|You dug till dawn. It was a very good hole.|a+2 b+2 ab+15 did:GOODHOLE",
        "Tell them to split it|@ dug on one side and # on the other, and they met in the middle and shook hands down there.|ab+30 did:GOODHOLE",
        "Swat the fly|It was only a fly. The X is under the church, so that's that.|calm+4" } },
    { "MAP3","Whose money it was","Mysterious Stranger",WHENNEVER,0,0,
        "There's an old man on your step in no wig. \"I buried that {before the war/for a joke/so my brother wouldn't get it},\" he said. \"I've been trying to remember where for ~y years. I drew a map.\"", {
        "Give him your share, $10|He cried, and gave you the wig.|pay calm+10 town+4 did:WIGMAN",
        "Give him the wig|He put it on. He looked thirty years younger and walked off whistling.|calm+6 did:WIGMAN",
        "Say what map|He looked at your new stove for a while.|calm-8 town-2" } },
    { "WELL1","There's something in the well","The door under",WHENANY,0,0,
        "The town well {sings, a little/tastes of ~f/said \"who's there\" to @}. # says it's the wind. # won't go near it either.", {
        "Lower @ down on a rope|50d|@ came up with a ~t, and says there's a door down there.|a+3 did:INWELL >WELL2:1|The rope was shorter than the well.|hurt+30 a-3 >WELL2:2",
        "Shout back|It's got a nice voice.|calm+3 >WELL2:1",
        "Drink ~k instead|A lot of people have come to that conclusion.|town+1" } },
    { "WELL2","There's a room down there","The door under",WHENNEVER,0,0,
        "@ climbed down the town well and found a door at the bottom. Behind it is {a kitchen, all dusted/a bed and forty books/a man who thinks it's still 1780}. Somebody lives down there.", {
        "Knock and go in|It's an old man. He doesn't like it up here, so he moved down. He made you coffee, and asked you not to tell.|calm+8 a+3 did:DOWNTHERE >WELL3:4",
        "Close the door, quietly|You put the lid back on. Now and then you send down a newspaper.|calm+5 did:DOWNTHERE >WELL3:4",
        "Send for ~s|~s is still down there. ~s likes it.|town+1 did:DOWNTHERE" } },
    { "WELL3","A note came up in the bucket","Letter",WHENNEVER,0,0,
        "The old man who lives under the well sent a note up in the bucket. It's been ~y years. \"I'd like to see a tree again,\" it says. \"Can I come up?\"", {
        "Pull him up|It took nine people. The sun was going down. He stood and looked at the big oak, and nobody said a word.|town+5 a+3 calm+8 did:CAMEUP",
        "Send him down a small tree|In a pot. You could hear him laughing for a week.|calm+9 did:CAMEUP",NULL } },
    { "CARDS1","A very big game","Card Game",WHENTEMPER,0,0,
        "@ and # have been at the same card game since {Thursday/the first frost/somebody's wedding}. There's {a farm/a fiddle and a farm/#'s good name} on the table. @'s neck is going red.", {
        "Sit in, $6|45k|You took the fiddle. You left them the farm.|pay money+16 calm+4 >CARDS2:1|You lost it so fast they said thank you.|pay a+1 b+1 >CARDS2:1",
        "Watch #'s sleeves|55k|There's an ace in there. You coughed, and # put it back.|b+4 >CARDS2:1|There's an ace in there. @ saw you see it.|fight ab-20 did:SLEEVE >CARDS3:1",
        "Open a window|It helped more than you'd think.|a+1 b+1 sa-5" } },
    { "CARDS2","@ bet the farm","The will",WHENNEVER,0,0,
        "@ just bet the whole farm on a card game against #. # doesn't want a farm, and doesn't know how to stop. There's one card left.", {
        "Knock over the lamp|It went dark, and the cards got mixed up, so nobody won. Everybody was glad, @ most of all.|ab+20 a+3 b+4 did:LAMP",
        "Let them finish|# turned it over, and it was nothing. @ still has a farm, and had to sit down.|sa+10 cashb-4 did:BETFARM",
        "Go home|# won. @ lost nearly everything.|cash-8 cashb+8 did:LOSTFARM >CARDS4:3" } },
    { "CARDS3","They broke the tavern","Behind the tavern",WHENNEVER,0,0,
        "There's {a wall missing/a piano in the road/one chair left, and @'s in it}. @ and # both say the other one started it. They're both right.", {
        "Make them fix it|They built it back, not talking, handing each other nails.|ab+25 town+4 did:WALLBACK",
        "Pay for the piano, $6|It never did sound right before.|pay town+5 a+2 b+2 did:WALLBACK",
        "Sit in the road and play it|60m|People danced around the hole in the wall.|town+5 calm+8 learn+8|It rained.|calm+3" } },
    { "CARDS4","# doesn't want it","The farm is yours",WHENNEVER,0,0,
        "# won it off @ ~y years ago and has never slept right since. \"It's {the way @ says good morning/the ~n, it still goes over there/my mother},\" said #. # wants to give it back, and @ is too proud.", {
        "Lose it back for them at cards|60k|It took you all night to help # lose. @ knows. @ is never going to say it.|cash+10 ab+40 a+4 b+5 did:LOSTBACK|You won it by accident. You gave it back before anybody sat up.|cash+8 ab+20 a+6 did:LOSTBACK",
        "Tell @ to take it|@ took it like medicine.|cash+8 ab+20 did:LOSTBACK",NULL } },
    { "SHER1","~s wants help","High noon",WHENSHERIFF,0,0,
        "@ the sheriff's after {a man who steals doors/three brothers, all named Earl/#, and it's awkward, because they're friends}. @ would like somebody to stand on the other side.", {
        "Stand on the other side|50g|He ran right into you. He was more surprised than you.|a+6 town+4 learn+4 did:POSSE >SHER2:3|He ran right over you.|a+4 hurtyou+25 did:POSSE >SHER2:2",
        "Bring rope|You held the rope. It's an important job.|a+3 >SHER2:3",
        "Say you've got a cow to look after|It was true, and it still felt bad.|" } },
    { "SHER2","He's out","High noon",WHENNEVER,0,0,
        "A man @ put in jail ~y years ago just got out. He's in town, he's very polite, and he's asking where @ lives.", {
        "Go with @ to meet him|He'd learned to make furniture in jail. He brought @ a chair, to say thank you.|a+6 did:JAILCHAIR",
        "Talk to him first|55t|\"I've got a trade now,\" he said. \"I hang doors.\"|town+4 did:JAILCHAIR|He thought you were after him, and hit you with a door.|hurtyou+25 a+3",
        "Lock your door|It was a long quiet night. In the morning there was a chair outside the jail.|calm-4 did:JAILCHAIR" } },
    { "JUDGE1","Jury duty","Jury duty",WHENJUDGE,0,0,
        "You're on the jury. # is supposed to have {stolen a bridge/married two sisters/shouted at a horse until it died}. @ the judge is asleep, or thinking.", {
        "Guilty|# got a year, and took it well.|b-7 jailb+1 did:GUILTY >JUDGE2:2",
        "Not guilty|50t|You turned the other eleven around, one at a time. # went home.|b+9 did:ELEVEN|You were the only one. They sent # to jail anyway.|b+3 jailb+1 did:GUILTY >JUDGE2:2",
        "Go along with everybody else|They all said guilty. You're still not sure who said it first.|jailb+1 did:GUILTY >JUDGE2:2" } },
    { "JUDGE2","The bridge came back","Bridge Out",WHENNEVER,0,0,
        "You were on the jury that sent # to jail. Now it turns out # didn't do it. {A man in ~o did it, and he's bragging/It never even happened}. @, the judge, won't admit a mistake.", {
        "Go and tell # you're sorry|# listened, and said \"well, the food was good,\" and shook your hand for a long time.|b+7 calm+6 did:SORRYSO",
        "Make @ say it out loud|45t|@ stood up in front of everybody and said it. It's the only time anybody's heard that word from a judge.|a-3 b+8 town+5 did:SORRYSO|@ said it was \"a different sort of right\".|a-3",NULL } },
    { "HAUNT1","The ~n's back","Haunted Barn",WHENANY,0,1922,
        "@'s ~n died a while ago, and @ buried it. Now it's back, standing at the gate at night. You can see through it a little. It still answers to its name.", {
        "Feed it|It ate, or something did.|a+4 calm-2 >HAUNT2:1",
        "Dig where @ buried it|50g|It's there. So what's that at the gate?|calm-8 >HAUNT2:1|There's a hole there already, and it was dug from underneath.|calm-12 >HAUNT2:1",
        "Say it's a different one|It looked at you. It's the same one.|calm-4 >HAUNT2:2" } },
    { "HAUNT2","What does it want","The seance",WHENNEVER,0,0,
        "@'s dead ~n still comes to the gate every night. @ got a woman from ~o who talks to ghosts. She held its head and said \"{It left the gate open/It wants to know who won/It's sorry about the hat}.\" @ burst into tears.", {
        "Shut the gate|That's all it wanted. It hasn't been back, and @ sleeps again.|a+6 did:GATESHUT",
        "Tell it everything's all right|It lay down by the gate, and faded out. @ said thank you.|calm+7 did:GATESHUT",
        "Ask what else she knows|\"You'll be fine,\" she said, a bit too fast.|calm-5 did:GATESHUT" } },
    { "SEA1","The table moved","The seance",WHENOLD,1848,0,
        "@ is holding a seance. There's {a cold draft/a draft, somebody left the door/one more person than there are chairs}. # is on your left and is squeezing.", {
        "Ask for somebody you lost|60t|It said something only they would know.|calm+12 did:TABLE2 >SEA2:2|A voice said \"WHO\", and then \"BREAD\".|calm+3 did:TABLE2",
        "Look under the table|It was @'s foot. @ winked. Then the table moved again, and @ stopped winking.|calm-6 did:TABLE2 >SEA2:1",
        "Hold #'s hand|You both felt better. Then you noticed #'s hands were both on the table.|b+4 calm-3 >SEA2:1" } },
    { "SEA2","It won't leave","Somebody's still here",WHENNEVER,0,0,
        "Whoever came to @'s table hasn't gone. It {folds the washing/corrects people/slams a door when # sings}. @ is getting used to it, but # isn't.", {
        "Ask it nicely to go|50t|There was a sigh and the fire went blue, and then it was just a house. @ misses it.|a+3 calm+5 did:ASKEDNICE|It said \"in a bit.\"|calm-3 did:STILLHERE",
        "Give it a chore|It does the dishes. It's the best thing that ever happened to @.|a+6 did:STILLHERE",
        "Hold them at #'s house from now on|# is not speaking to you.|b-5 did:STILLHERE" } },
    { "ROCK1","A rock fell on #","Meteorite",WHENANY,0,0,
        "A rock fell out of the sky, right through @'s roof, and landed in {the stove/the bed/a bowl of soup}, next to #. It's still warm, and it hums.", {
        "Pay $5 for it|It's in the barn. The hens sit on it, and they lay double.|pay a+3 harvest+3 did:SKYROCK >ROCK2:2",
        "Send a piece to the university|60t|They named it after you. They spelled it wrong, but it's you.|town+4 calm+5 did:SKYROCK|They sent back a letter that said \"this is a potato.\"|town-1",
        "Say leave it where it is|@ cooks around it now.|calm+3 >ROCK2:2" } },
    { "ROCK2","People are coming to see the rock","Circus",WHENNEVER,0,0,
        "A man touched the rock and his {leg got better/hair grew back/wife came home}. Now there's a line to ~o. @ is selling water. # is selling smaller rocks.", {
        "Charge a dime|You've never seen so many dimes.|money+18 a+1 did:ROCKLINE >ROCK3:3",
        "Say it's only a rock|50t|People went home thoughtful. The man's leg is still better.|town+2 did:ONLYROCK|They think you're testing them.|town+1 did:ROCKLINE >ROCK3:3",
        "Touch it|It's cold. It's a rock. Your knee's a lot better, though.|calm+5 hurtyou-20 did:ROCKLINE" } },
    { "ROCK3","It hatched","The hissing jug",WHENNEVER,0,0,
        "~y years on, the rock's split open. There was {nothing in it, but it's a very shiny nothing/a smaller rock/something with a lot of legs, and it's gone now}. @ says that explains the noise.", {
        "Sell the shell|A jeweler in ~o bought it with his mouth open.|money+20 did:HATCHED",
        "Follow the tracks|50g|They go to ~l and stop, like it thought of something.|beast calm-6 did:HATCHED|You lost them in the corn, and you didn't mind.|beast did:HATCHED",
        "Sweep it up|You've swept up worse.|did:HATCHED" } },
    { "CLUBX1","A meeting in the dark","A club",WHENPALS,0,0,
        "@ and # have started a secret club. You're not supposed to know about {the robes/the handshake/the robes, they're curtains}. You're also not supposed to know you've been asked in.", {
        "Join|There's an oath. It's mostly about bringing a chair.|a+5 b+5 learn+6 did:SECRET >CLUBX2:3",
        "Ask what it's for|\"We hadn't got to that,\" said #.|b+1 did:SECRET >CLUBX2:3",
        "Say you didn't get the note|They sent it again, louder.|a+1 >CLUBX2:2" } },
    { "CLUBX2","The club has done something","Riders at night",WHENNEVER,0,0,
        "It's been ~y years, and the club has finally {fixed the bridge, at night, in robes/planted a tree in the road/put a hat on the church}. ~m wants to know who.", {
        "Say it was the wind|\"The wind has a hammer?\" said ~m.|a+4 b+4 town+2 did:WINDHAMMER",
        "Tell ~m|They got a thank-you letter. They're ruined.|a-4 b-4 town+3 did:WINDHAMMER",
        "Wear your curtain to supper|It was a statement.|calm+6 mood+4" } },
    { "BELL1","Somebody rang the bell","The bell is gone",WHENANY,0,0,
        "The bell rang at three in the morning. Everybody ran out with buckets. There's no fire. @ {has rope burns/is being very calm/says it was a dream, and points at #}.", {
        "Look for smoke anyway|50f|There was a little, at #'s, in the wall. Another hour and it'd have been the street.|town+7 b+6 did:BELLSAVED|Nothing. Everybody stood around in their nightshirts and it got to be a nice night.|town+3 did:NIGHTSHIRT",
        "Yell at @|@ said \"I had a feeling.\" You all went home.|a-3 >BELL2:2",
        "Put on ~k for everybody, $1|There were ninety people in your yard in blankets. Somebody sang.|pay town+6 calm+7 did:NIGHTSHIRT" } },
    { "BELL2","The bell again","Fire in town",WHENNEVER,0,0,
        "It rang again. This time only {half/the ones who weren't tired of @/you and the ~n} got up. There's an orange light over by ~l.", {
        "Run|It was #'s barn. You were first, and you were enough.|b+9 a+4 hurtyou+10 town+4 did:RAN",
        "Wake the others|60t|You got forty of them up by saying a very bad word very loudly.|town+5 b+5 did:RAN|They came, slowly. It was mostly over.|b-2 town+1",
        "Roll over|It's always nothing. It was #'s barn.|b-6 calm-10 cashb-6 did:NOBODYCAME" } }
};
/* End comma spacing override */

/* ═══ the stories, part 4 ═══════════════════════════════════════════════ */

/* stories, see tales.c for how to read one */
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_step tale_book4[]={
    { "CROW1","The crows have a king","Crows",WHENFARM,0,0,
        "There's one big crow that all the other crows listen to. It's {got a white feather/missing a foot/the size of a dog}. This morning it sat on your fence and looked at your corn, and then at you. It wants something.", {
        "Leave it a pile of corn|It ate that and left the rest of your corn alone. It left you a button.|harvest+3 calm+4 >CROW2:2",
        "Shoot near it, to scare it|45g|They all left, and moved to @'s field. @ isn't happy with you.|harvest+4 a-3 learn+4|You shot your own barn. The crows laughed, and stayed.|harvest-4 >CROW3:1",
        "Put up a scarecrow|It's wearing the scarecrow's hat.|harvest-1 >CROW3:1" } },
    { "CROW2","What the crow brings","The heirloom",WHENNEVER,0,0,
        "The crow you fed brings you presents now. So far it's left you {nine buttons, a key and a tooth/a ring/half a letter}. This morning it brought @'s good spoon.", {
        "Give @ the spoon|\"I've been blaming #,\" said @.|a+4 b+1 did:CROWSPOON >CROW4:3",
        "Try the key on things|50s|It opened a box in your own attic. You'd forgotten the box.|money+12 calm+6 did:CROWKEY|It opens nothing. Somewhere there's something.|calm+2 did:CROWKEY",
        "Say thank you|It nodded. You're nearly sure.|calm+6 >CROW4:3" } },
    { "CROW3","War with the crows","Crows",WHENNEVER,0,0,
        "They've eaten {the corn, the seed and the scarecrow/only the best ears/one row, exactly, all the way down}. They've started following you to the store. @ won't walk with you anymore.", {
        "Apologize|You felt like an idiot, out there with your hat off. In the morning they were gone.|calm+3 harvest+2 did:CROWPEACE",
        "Get @ and # and all the pots|60m|You never heard such a noise. Neither did they.|harvest+4 a+2 b+2 did:CROWWAR|They like music.|harvest-5",
        "Wear a different hat|They know your walk.|harvest-3" } },
    { "CROW4","The crow's old","A funeral",WHENNEVER,0,0,
        "The crow you fed all those years ago is old. It came and sat on your post all day, and it didn't bring anything. By evening there were hundreds of crows on the fence, all quiet.", {
        "Stay with it|You sat out there with it until dark. In the morning it was gone, and there were a hundred buttons on the ground.|calm+12 money+3 did:CROWFUNERAL",
        "Take your hat off|They all left at once. It sounded like clapping.|calm+8 did:CROWFUNERAL",NULL } },
    { "PIG1","Your pig can count","Pig Escape",WHENFARM,0,0,
        "@ was there. You said \"three\" and it {stamped three times/went and got three/looked tired}. @ says do it again. It did it again.", {
        "Take it to the fair|60t|It did sums for an hour and a half, and it corrected the judge.|money+12 town+2 did:PIGSUM >PIG2:2|It ate the numbers.|calm+4 did:PIGSUM",
        "Have it do your books|They're the best they've ever been. You owe @ $4.|harvest+3 a+1 >PIG3:2",
        "Say it's just scratching at flies|\"It's flies,\" you said. The pig looked at you for a long time.|calm+2 >PIG3:2" } },
    { "PIG2","A man with a contract","Circus",WHENNEVER,0,0,
        "A man in a {checked/very checked/fur} coat would like to buy the pig. He's got a car for it on the train, with a window. The pig's reading the contract.", {
        "Sell|It looked out the window until it couldn't see you. You bought a new wagon and you don't like it.|money+45 calm-8 did:PIGGONE >PIG4:4",
        "Say no|It moved into the kitchen.|calm+8 mood+4 did:PIGSTAYS",
        "Ask the pig|It sat down on the contract. That's a no.|calm+9 town+1 did:PIGSTAYS" } },
    { "PIG3","The pig's been doing some thinking","Pig Escape",WHENNEVER,0,0,
        "Your counting pig is smart, and now it's worked out {how to open the gate/what the wagon's for/what happens to pigs}. It's blocking the shed door, with all the other pigs lined up behind it.", {
        "Promise never to eat one|No more bacon, but they pull the plow now.|harvest+6 calm+4 did:PIGDEAL",
        "Put the pig in charge of the yard|@ asked who's in charge out here. Everybody looked at the pig.|harvest+3 a+1 did:PIGDEAL",
        "Open the gate|They went out in a line, in order of size.|harvest-3 calm+3 did:PIGWALK" } },
    { "PIG4","The pig came home","knock at the door",WHENNEVER,0,0,
        "You sold the pig that could count to a circus ~y years ago. This morning it was at your gate, with {a ribbon on/a bank book around its neck/a second, smaller pig}. It walked four hundred miles.", {
        "Open the gate|It went right to its old spot, and turned round three times. It counted them.|money+20 calm+14 did:PIGHOME",
        "Get everybody|They came with lanterns. @ gave a speech, and nobody minded.|town+4 calm+10 did:PIGHOME",NULL } },
    { "DRY1","The rain man","Drought",WHENDRY,0,0,
        "There's been no rain. A man's at your gate with {a cannon/a box of smoke/a very sad accordion} who says he can make it rain. It's $7 now, or $10 after.", {
        "Pay him now|55f|It rained! Only on your farm and @'s, and nowhere else.|pay harvest+12 a+3 did:RAINMAN >DRY2:1|He played until the dogs left. It didn't rain.|pay harvest-1 >DRY2:1",
        "Say you'll pay after it rains|He said no, and went to ask @.|a-1 >DRY2:1",
        "Do your own rain dance|You, @ and # danced around in a dry field. It didn't rain, but it was fun.|calm+7 a+2 b+2" } },
    { "DRY2","The creek's down to the bottom","Dry Creek",WHENNEVER,0,0,
        "There are things on the bottom nobody's seen in years: {a wagon, with a team/four hats and a piano/a church bell}. # and @ are both standing next to it saying \"mine\".", {
        "Dig for water at the bottom|50f|There's water under it. There's a lot of water under it.|harvest+9 town+4 did:CREEKBED|It goes on down.|a+2 >DRY3:1",
        "Ask who the things belong to|It was @'s grandmother's. She'd never said.|a+3 calm+3 did:CREEKBED",
        "Carry water|You and forty other people, in a line, with every pot there is. It kept one field going.|harvest+3 town+3 hurtyou+10" } },
    { "DRY3","The witch hazel stick","Dry Farming",WHENNEVER,0,0,
        "@ has a forked stick that points at water. It's pointed at {the church/#/your kitchen, twice}. @ says the stick's never been wrong, only early.", {
        "Dig where it says|50f|Forty feet, and then you heard it. You've never heard anything so nice.|harvest+10 a+5 did:STICKWELL|Forty feet of nothing. You have the deepest nothing around.|hurtyou+10 a-1 did:STICKHOLE",
        "Point it at yourself|It pointed straight down. You'd rather not know.|calm-2",
        "Let # dig|# found a different well, and it's got a door in it.|b+1 >WELL2:1" } },
    { "WET1","The river's in the yard","Flood",WHENWET,0,0,
        "It came up in the night. There's {a cow on the roof, not yours/@, going by on a door/a church pew with a hymn book still on it}. The bottom field's a lake now, with your fence around it.", {
        "Go out in the washtub|55f|You got @, # and a very wet ~n. You can't fit in a washtub now without somebody saying something.|a+8 b+8 town+4 did:WASHTUB >WET2:1|They had to come and get you with a bigger washtub.|hurtyou+15 town+1 a+2 did:WASHTUB",
        "Save the seed|You saved the seed.|harvest+7",
        "Sit on the roof and wait|You had a cow for company.|calm+6 harvest-3 >WET2:1" } },
    { "WET2","What the river left","Buried Treasure",WHENNEVER,0,0,
        "It went down again. It left {mud, a foot of it, black as a hat/a paddle wheel/a whole house, with the lamps in it} on your bottom field. @ says finders keepers. # says it isn't.", {
        "Plow it all in|Your whole field's covered in the best dirt in the county now.|harvest+11 did:RIVERMUD",
        "Look for who it belongs to|60t|They came for it with a wagon and a cake. They wrote every year after.|calm+8 near+6 did:RIVERHOUSE|Nobody ever came for it, so you sold it.|calm+3 money+8",
        "Let @ and # argue|They were so busy arguing that you sold it.|ab-10 money+5" } },
    { "CREW1","Your workers have stopped","Strike",WHENCREW,0,0,
        "They're all sitting on the fence. @'s with them. They want {Sundays/a different hat for the scarecrow, it's upsetting/meat that's from this year}. They've made a sign, and it's spelled right.", {
        "Give it to them|They were back in the field before you'd finished saying it.|harvest+4 morale+15 did:SITDOWN >CREW2:2",
        "Sit on the fence too|50t|You all sat there. Somebody started laughing. You split it down the middle.|morale+10 harvest+3 calm+4 did:SITDOWN|It was a long fence and nobody laughed.|morale-6 harvest-4",
        "Say the corn won't wait|It didn't.|morale-12 harvest-6 >CREW3:1" } },
    { "CREW2","The best worker you ever had","Singing Worker",WHENNEVER,0,0,
        "One of them can {plow in a perfect circle/talk to mules/do the work of three, and it's making the others sad}. @ is trying to hire that one away from you.", {
        "Match what @ offered, $6|The mules looked relieved.|pay harvest+8 morale+5",
        "Say goodbye right|Every fall there's a jar of something on your step.|a+3 harvest+2 calm+4 did:GOODWORKER",
        "Let @ have a go|@ sent them both back.|harvest+4 a-1" } },
    { "CREW3","Somebody left the gate open","Lost Cow",WHENNEVER,0,0,
        "All of it's out: {the cows/the cows, the hens and the good chair/everything with legs}. The workers are being very helpful in a slow way. It's halfway to ~o.", {
        "Say you were wrong|They got it all back by dark. They'd known where it was.|harvest+3 morale+18 town+1 did:GATEOPEN",
        "Run after it|50f|You got everything but one hen.|harvest-1 hurtyou+5 did:GATEOPEN|You got one hen.|harvest-6 did:GATEOPEN",NULL } },
    { "WAR1","A man with a drum","A wagon and a flag",WHENWAR,0,0,
        "There's a war on, and an army man with a drum is in front of the store, getting people to sign up. {Three boys/# and three boys} have already signed. @ is looking for a pen.", {
        "Hide @'s pen|@ couldn't sign, and was mad at you for a year. Then the list of the dead came.|a+7 did:PEN >WAR2:2",
        "Knit the soldiers some socks, $3|They sent back a letter about how good the socks were.|pay town+4 did:SOCKS >WAR2:2",
        "Clap for the drum|He was very good. Everybody's quiet now that he's gone.|town+2 >WAR2:2" } },
    { "WAR2","The list","letter from the war",WHENNEVER,0,0,
        "They put up a list by the pump of who died in the war. Everybody's standing back, and nobody wants to be the one to read it. # has somebody out there.", {
        "Go up and read it for them|You read it out. You said every name slowly. # sat down on the ground, laughing and crying. It wasn't there.|b+8 town+7 calm-6 did:THELIST >WAR3:3",
        "Stand with #|You read it together with your finger. It wasn't there.|b+9 calm-3 did:THELIST >WAR3:3",
        "Go home|You heard later.|calm-6" } },
    { "WAR3","What came home","Home from the war",WHENNEVER,0,0,
        "The soldiers are home from the war. They sit on the bench by the pump, and don't say much, and jump when a door slams. @ asked them if it was exciting.", {
        "Sit with them|After a while one of them said, \"Good socks.\" That was all. It was enough.|town+4 calm+4 a+1 did:BENCH",
        "Take @ aside and explain|@ never asked again. @ brings them ~p.|a+3 town+3 did:BENCH",NULL } },
    { "RICHY1","Everybody knows you've got money","Hat in hand",WHENYOURICH,0,0,
        "Everybody knows you've got money now, and there's a line at your gate. @ wants help with {a bad back/a boat/nothing special, but heard about the line}. # is behind @. A man from ~o says he's your brother.", {
        "Give everybody $1, $15|You're ruined for quiet mornings.|pay town+8 a+3 b+3 did:GATELINE >RICHY2:2",
        "Give them all a job instead|55t|They built you a road, a pond, and a statue. You're not sure who it's of.|town+5 harvest+5 did:GATELINE|They built the pond on top of the road.|town+3 harvest-2 did:GATELINE",
        "Sneak out the back|The man from ~o was waiting for you there.|town-2 >RICHY2:2" } },
    { "RICHY2","Your brother from ~o","The cousin from",WHENNEVER,0,0,
        "A man from ~o said he's your brother and moved in. He isn't your brother. But he's {fixed the pump/taught the ~n tricks/done the dishes every night since harvest}, and @ likes him.", {
        "Ask him who he is|60t|\"I had nobody,\" he said, \"and you've got a big table.\" You passed him the potatoes. He's staying.|calm+8 town+2 harvest+3 did:NOTBROTHER|He asked who you were. You talked till morning, and nobody got an answer.|calm+3",
        "Let him stay|You've got a brother now, and he's a hard worker.|harvest+5 calm+6 did:NOTBROTHER",
        "Give him $5 and send him home|He went, and wrote to say thank you.|pay near+3" } },
    { "POORY1","There's not much in the pantry","Hat in hand",WHENYOUPOOR,0,0,
        "There's {a turnip/half a turnip and a good story about the other half/a jar nobody'll open}. @ came by and looked at the shelf and then very hard at the ceiling.", {
        "Say you're fine|There was a sack on the step in the morning with no name on it. It had @'s name on it.|money+6 harvest+2 calm-3 did:SACK >POORY2:3",
        "Say you're not|@ went and got #, and # went and got everybody.|money+10 a+4 b+3 town-1 did:SACK >POORY2:3",
        "Open the jar|It was plums. They were from before you were born, and they were perfect.|calm+9 money+1" } },
    { "POORY2","You could pay @ back","The money comes back",WHENNEVER,0,0,
        "It's been ~y years since the sack on the step. @ has never said a word about it. This winter @'s own chimney isn't {smoking/smoking much/there}.", {
        "Leave a sack, $4|You left your name on it. You did that on purpose.|pay a+9 calm+10 did:SACKBACK",
        "Bring wood|@ let you carry it in. It's a kind of present, letting somebody.|a+6 calm+6 hurtyou+4 did:SACKBACK",
        "You're still poor|@ knows. You sat there in your coats together.|a+4 calm+4" } },
    { "STRESS1","You've been talking to the fence","Heat Wave",WHENSTRESS,0,0,
        "You've been worried and worn out for a while. @ heard you arguing with a fence, and the fence was winning. @ says there's a rock by the river where people go to yell.", {
        "Go and yell|You yelled until the birds left. When you turned round, there was a line.|calm+18 a+2 did:YELLROCK >STRESS2:2",
        "Work harder instead|You plowed until you couldn't see the mule. It didn't help the fence.|harvest+5 calm-6 hurtyou+10",
        "Take the week off|The world went on without you, and you felt much better.|calm+14 harvest-4" } },
    { "STRESS2","The yelling rock","A town holiday",WHENNEVER,0,0,
        "It's got {a bench/a sign-up sheet/a bench and a lemonade stand} now. ~m would like to know if it can be Tuesdays only. The people downriver have written in.", {
        "Hold a contest|# won. Nobody had ever heard # raise a voice before.|town+4 b+4 calm+6 did:YELLWON",
        "Keep it quiet|\"Keep the yelling quiet,\" said @.|calm+5 a+2",NULL } },
    { "LIKED1","They want to give you something","A town holiday",WHENLIKED,0,0,
        "There's going to be a {plaque/chair with your name on it/parade, it's four people and a drum}. @ is organizing it, and it's supposed to be a surprise. The drum's been practicing for a month outside your window.", {
        "Act surprised|45t|Somebody said it was the best thing they'd ever seen on a face.|town+5 calm+8 did:PARADE >LIKED2:3|You were surprised by how bad the drummer was, so it worked.|calm+5 did:PARADE",
        "Say give it to @ instead|@ fell off the platform.|a+9 town+4 hurt+20 did:PARADE",
        "Hide|They had it anyway, and carried your hat.|town+2 calm+3 did:HATPARADE" } },
    { "LIKED2","The statue","The bell is gone",WHENNEVER,0,0,
        "They've gone and made a statue of you. It's by ~l. It's {got your nose, all of it/of you as a younger, better person/mostly @, the model got tired}. Pigeons love it.", {
        "Give a speech|50t|You said \"well\" and stopped. They clapped for a minute.|town+4 calm+6 did:STATUE|You said a lot more than \"well\".|town+1 calm-2 did:STATUE",
        "Have them put a bench by it|People eat lunch with you now. You go and sit by yourself sometimes.|calm+9 town+3 did:STATUE",NULL } },
    { "HATED1","They've stopped saying good morning","What people say",WHENHATED,0,0,
        "Somebody painted {\"NO\"/a duck, and everybody else seems to know why/\"ASK HIM ABOUT IT\"} on your barn. @ looked at it, and then said, very fast, that it's nice paint.", {
        "Paint over it with everybody's names and something nice|It took a week. People came to check their spelling, and stayed.|town+9 calm+4 did:NAMEBARN >HATED2:2",
        "Ask @ what you did|@ had a list. Some of it was fair.|town+3 a+3 calm-4 >HATED2:2",
        "Leave it there|It is nice paint.|calm-3" } },
    { "HATED2","# is at the gate","Hat in hand",WHENNEVER,0,0,
        "\"It was me who painted it,\" said #. \"You {splashed me/never waved/bought the last ham, in the bad winter}. It's been a while. I should've said it to your face, but it's a big barn.\"", {
        "Say sorry|# waved from the bend, and it was a big one.|b+9 town+3 calm+7 did:BARNSORRY",
        "Hand # a brush|You did the other side together. It says \"YES\".|b+8 town+4 did:BARNSORRY",NULL } },
    { "OLDY1","Your knees have a feeling","The old man's pipe",WHENYOUROLD,0,0,
        "Your knees hurt when the weather's about to change, and they've been right nine times. Now people ask them things. @ wants to know if it'll rain on Saturday, for a wedding.", {
        "Say Saturday will be dry|65f|It was. The whole town plans around your knees now.|a+3 town+3 harvest+3 did:KNEES >OLDY2:1|It poured. The wedding tent blew all the way to ~o.|a-2 calm+3",
        "Charge a nickel to ask|You've made more off your knees this year than the oats.|money+7 >OLDY2:1",
        "Say your knees are resting|You sat down for a week, and it did them good.|calm+9 hurtyou-15" } },
    { "OLDY2","Tell them how it was","The family picture",WHENNEVER,0,0,
        "@ has brought {eleven children/the school/a man with a notebook} to hear how it was. They're all sitting down. They want to know about {the bear/before there was a road/if you ever met anybody}.", {
        "Tell them the truth|It took all afternoon. Nobody moved. When you got up, somebody had put a blanket on you.|calm+14 town+4 did:HOWITWAS",
        "Tell them about the bear|60t|There wasn't a bear. There's one now, and it's got a name, and it's going to outlive you.|calm+10 town+5 did:THEBEAR|A small one in front said \"which hand did it bite?\" and you'd changed hands.|calm+8 did:THEBEAR",NULL } },
    { "TOWN1","~o stole the pump","The county seat",WHENTOWN,0,0,
        "The pump handle's gone. Somebody saw {a wagon/a wagon, and it was laughing/@'s cousin, who moved to ~o}. You can't have a town without a pump. That's just people standing around.", {
        "Go get it tonight|50g|You got it back. You also got their weathervane, their bench and somebody's uncle.|town+6 near-12 did:PUMPRAID >TOWN2:2|They were waiting, with ~f. It was a trap, but it was a nice one.|town+1 near+6 calm+4 >TOWN2:2",
        "Write them a very polite letter|55t|They sent it back, with a cake. It was a good letter.|town+3 near+10 did:PUMPLETTER|They're using it as their second pump.|town-1 near-4 >TOWN2:2",
        "Buy a new handle, $3|It squeaks in a different note.|pay town+3" } },
    { "TOWN2","They've got @","The county seat",WHENNEVER,0,0,
        "~o has caught @, and won't give @ back until they get {their bench/their weathervane/a letter that says sorry}. @ sent a note: \"Take your time. The beds are good here.\"", {
        "Trade|You met in the middle of the road and swapped. Somebody brought a fiddle, and it turned into a party.|a+4 near+15 town+3 did:TRADEBACK >TOWN3:3",
        "Say they can have # too|They sent both of them back that same night.|a+2 b-2 near+3 calm+5 did:TRADEBACK",
        "Leave @ there a while|@ got fat.|a+1 near+4" } },
    { "TOWN3","The two-town picnic","The ball game",WHENNEVER,0,0,
        "It's every year now, on the line between. There's {a rope pull/a ball game nobody's ever finished/a pie table forty feet long}. It's 0 to 0 and it's been ~y years. @ says this is the year.", {
        "Pull|50f|Everybody fell over. It was the right way.|town+5 near+6 calm+7 did:ROPEWON|Everybody fell over.|town+2 near+10 calm+7 hurtyou+8 did:ROPELOST",
        "Cut the rope|It's the only time both towns have ever agreed about anything. They threw you in the creek.|near+20 town+3 calm+6 did:ROPECUT",
        "Mind the pies|You minded eleven of them.|calm+9" } },
    { "BOAT1","A boat came up the river with nobody on it","Down the river",WHENANY,0,0,
        "A boat came up the river and stopped here, and there's nobody on it. There's supper on the table, and the stove's still warm. @ says leave it alone. # is already wearing the captain's hat.", {
        "Go aboard|50f|There's a diary, and the last page says \"gone to see what the noise is.\" You found some money, too.|money+9 calm-3 >BOAT2:1|You heard something move. It was you. You came home.|calm+2 >BOAT2:1",
        "Tie it up|In the morning it was tied up on the other side.|calm-3 >BOAT2:1",
        "Push it off|It went back up the river by itself. Rivers don't go up.|calm-5 did:UPRIVER" } },
    { "BOAT2","The captain's hat","Somebody's still here",WHENNEVER,0,0,
        "# put on the hat from the empty boat, and now it won't come off. # says \"port\" and \"starboard\" about everything, and sleeps on the boat. @ is worried.", {
        "Pull the hat off #|50t|You asked the hat nicely, and it came right off. # is fine, and doesn't remember any of it.|b+7 calm+5 did:CAPTAINHAT|It won't move.|b+2 >BOAT3:2",
        "Let # sail away on it|The whole town waved.|b+4 >BOAT3:4",
        "Call # captain and go home|# saluted you. The boat rang its own bell.|b+3 calm-2 >BOAT3:2" } },
    { "BOAT3","The boat's back","The other side",WHENNEVER,0,0,
        "It's come round the bend with all the lamps lit. # is at the wheel, {fat and brown as a boot/not a day older/with nine people nobody knows}. It's been ~y years. \"~g!\" said #. \"Is there any ~p?\"", {
        "Get the ~p|# ate it standing up and told it all. You believed about half, and the other half's the good half.|b+9 calm+9 town+4 did:CAPTAINBACK",
        "Ask for a job|You did a week on the river. You've got a hat now.|money+10 calm+10 did:CAPTAINBACK",NULL } },
    { "BEAR1","There's something big in ~l","Where it lives",WHENFARM,0,0,
        "It's {taken two sheep and a door/left a footprint you can sit in/scratched its back on @'s house, and moved the house}. # wants to get everybody together. @ wants to move.", {
        "Go with #|45g|It looked at all of you, decided you weren't worth it, and went over the hill.|b+5 town+5 did:BIGTHING >BEAR2:4|It took #'s hat, and it took its time doing it.|hurtb+25 b+3 did:BIGTHING >BEAR2:2",
        "Leave a sheep out for it|It left the bones in a neat little pile, like a thank-you.|harvest-2 calm+4 >BEAR2:3",
        "Stay home with the lamp lit|Everybody's been buying lamps.|calm-3" } },
    { "BEAR2","It's got a little one","In the woods",WHENNEVER,0,0,
        "You came round the corner of the barn and there was a small one, eating {the soap/an apple, out of ~j's hand/your other hat}. The big one's by the fence. She isn't moving, and neither are you.", {
        "Back up, slow|60f|She nodded. Bears don't nod. She did, though.|calm+10 did:SHENODDED|You backed into the hen house. It's very hard to be scared of a man with a hen on him.|hurtyou+10 calm+4 did:SHENODDED",
        "Finish your work|You hoed that row very carefully, and so did she.|calm+6 harvest+2 did:SHENODDED",NULL } },
    { "SKY1","Lights in the field","Meteorite",WHENFARM,1880,0,
        "You and @ both saw lights over your field at two in the morning. Today your oats are lying flat, in the shape of {a circle/a circle and a square/@'s name, spelled wrong}. People have come to look.", {
        "Sell tickets to see it|# sells hats with a circle on them. You both made money.|money+11 b+1 harvest-2 did:CIRCLE >SKY2:2",
        "Sit up tonight|50g|You hid out there all night. It was # with a plank and a lamp, drawing circles. You promised not to tell.|calm-2 did:CIRCLE >SKY2:2|You slept right through it. In the morning your boots were on the roof.|calm-5 did:CIRCLE",
        "Cut the oats and forget it|Flat oats are still oats.|harvest+1" } },
    { "SKY2","They took the ~n","Somebody has a plan",WHENNEVER,0,0,
        "The lights came back over the field, and now @'s ~n is gone. There's a ring of warm grass, and a very small ladder going up into nothing. # says it was foxes.", {
        "Wait for it to come back|It was back in a week. It's fatter. It won't say.|a+3 calm+3 did:LADDER",
        "Climb the ladder|You went up four steps. You could see your whole farm, and it was tiny. Then you came down, and the ~n was standing there.|calm+12 did:LADDER",
        "Agree it was foxes|Everybody would rather it was foxes.|town+1" } },
    { "MACH1","A man left a box in your barn","The steel bottle",WHENFARM,1870,0,
        "A stranger left a box in your barn and said he'd be back for it on Thursday. He said not to {shake it/open it/listen to it}. That was six weeks ago. @ says open it.", {
        "Open it|50s|There's {a clock that runs backward/a machine that makes smaller boxes/a brass arm that waved at you} in it. You closed it again.|learn+1 calm+3 harvest+2 >MACH2:3|You couldn't get it open. When you came back later, it was open.|calm-6 >MACH2:3",
        "Shake it|It said \"ow.\"|calm-6 >MACH2:2",
        "Leave it be|You put a blanket on it. You don't know why.|calm+2 >MACH2:4" } },
    { "MACH2","He's back for the box","Mysterious Stranger",WHENNEVER,0,0,
        "The man who left the box in your barn came back for it, ~y years later. He hasn't gotten any older. \"Did you open it?\" he asked.", {
        "Say yes|\"Good,\" he said. \"It gets lonely.\" He paid you well, and one of the coins has next year's date on it.|money+26 calm-3 did:BOXMAN",
        "Say no|\"I can see that,\" he said. He tipped his hat, and the box got up and walked off after him.|money+10 calm+5 did:BOXMAN",NULL } }
};
/* End comma spacing override */

/* ═══ the stories, part 5 ═══════════════════════════════════════════════ */

/* stories, see tales.c for how to read one */
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_step tale_book5[]={
    { "GER1","The sausage question","County Fair",WHENGERMAN,0,0,
        "@ and # both make sausage, and both say theirs is the best. The whole town's picked a side. The store has a sign in the window that says \"NEUTRAL\". Now they want you to say it.", {
        "Eat one of each and pick, in public|60c|You closed your eyes, chewed, and said they're both the best. The whole room cheered.|town+6 a+3 b+3 calm+4 did:SAUSAGE >GER2:3|You said they both needed salt. Nobody's talking to you.|town-3 a-2 b-2",
        "Say @'s is better|@ hugged you. #'s side of the room stopped playing music.|a+5 b-5 >GER2:2",
        "Say you're not hungry|Nobody has ever said that at the ~a before.|town-1" } },
    { "GER2","The Sausage Society","A club",WHENNEVER,0,0,
        "@ and # made up, and started a sausage club. It has a hall, a band and a lot of rules. Rule nine says @ isn't allowed to give speeches.", {
        "Join, $2|You get a hat with a feather, and all the sausage you want.|pay a+4 b+4 town+2 calm+6 did:SOCIETY >GER3:5",
        "Ask if the town can use the hall|The town's got somewhere to dance now.|town+5 did:SOCIETY",
        "Read rule ten|It says \"see rule nine\".|calm+3" } },
    { "GER3","They want the sign down","Somebody's mad at you",WHENNEVER,0,0,
        "The sign on @'s sausage club is in German. Some people in town want it changed to English, and they're not being nice about it. @ is standing there with a ladder and can't decide.", {
        "Hold the ladder, and change it|It says SOCIETY HALL now. They still sing in German inside, and nobody minds that.|a+3 town+2 did:SIGNDOWN",
        "Take the ladder home, and leave it up|The sign's still there. Somebody threw an egg at it, and somebody else washed it off.|a+6 town-1 did:SIGNUP",NULL } },
    { "GER4","Somebody stole the maypole","A town holiday",WHENGERMAN,0,0,
        "The Germans in town put up a maypole every spring, sixty feet tall. ~o stole it in the night. It's an old game: whoever steals it gives it back for ~k.", {
        "Bring them ~k, $4|That's the right price, so they helped carry it home, and stayed for the party.|pay town+5 near+12 calm+5 did:MAYPOLE",
        "Steal theirs|50f|Now you've got two. @ hasn't stopped smiling.|town+6 near-4 did:MAYPOLE2|They heard you. It's hard to be quiet with a sixty-foot pole.|town+2 near+5 hurtyou+10 did:MAYPOLE",
        "Dance around the empty hole|It's harder than it looks.|calm+4" } },
    { "GER5","The Christmas tree","Christmas",WHENGERMAN,0,0,
        "@ cut down a whole tree, put it in the parlor for Christmas, and put lit candles on it. Nobody here has ever seen that. # is standing next to it with a bucket of water.", {
        "Hold a second bucket, and look|It was the prettiest thing any of you had ever seen. You didn't blink once.|town+4 a+4 calm+8 did:TREE",
        "Get a tree for your house too|Nine families had one by the weekend. The store's sold out of buckets.|calm+9 town+2 did:TREE",
        "Say it's just a tree|\"Yes,\" said @, and lit another one.|a+1" } },
    { "FRE1","The bread's wrong","Bake Sale",WHENFRENCH,0,0,
        "There's a new baker in town, and he makes the bread soft. French people don't want soft bread. @ is so upset that @ won't get out of bed, and # wrote to France about it.", {
        "Taste it in front of everybody|60c|You took one bite, put it down, and shook your head. They'd never been so proud of anybody.|town+6 a+3 did:BREAD >FRE2:2|You liked it, and had more. Nobody will look at you.|town-3 calm+4",
        "Teach the baker, with @|It took nine nights. Then one morning the crust cracked just right, and @ cried on it.|a+7 b+3 town+4 learn+3 did:BREAD",
        "Eat ~f|It goes with everything except this.|calm+2" } },
    { "FRE2","The baker's in love","Supper for two",WHENNEVER,0,0,
        "The baker's bread is perfect now, and it's all for @. Every day there's a fresh loaf on @'s step, and today it's shaped like a heart. @ hasn't noticed. # has, and likes @ too.", {
        "Tell @ to look at the bread|@ stepped on it first. Then @ understood, and went red.|a+3 calm+4 sa-20 did:HEARTLOAF",
        "Tell # to do something about it|# baked a cake, and walked across the road with it.|ab+35 b+4 did:HEARTLOAF",NULL } },
    { "FRE3","A very slow protest","Strike",WHENFRENCH,0,0,
        "Everybody's sitting in the road on chairs, to protest {the new tax/the new bridge/something, they forgot what}. Nobody can get past. @ brought a table, and # brought wine glasses. It's been days.", {
        "Join them, and bring cheese|It went on for nine more days, and they won.|a+3 b+3 town+5 calm+7 did:CHAIRS >FRE4:4",
        "Try to get your wagon through|45t|They moved over for you, and handed you a glass.|town+1 calm+3|You ended up holding a sign.|calm+4 town+2 did:CHAIRS",
        "Read the sign|It says \"NO\". It's well made.|calm+2" } },
    { "FRE4","The ~a's gone on too long","Harvest Dance",WHENNEVER,0,0,
        "Every year since the chairs, there's a party in the road. It's sunup, and they're still dancing. @ hasn't sat down since last night.", {
        "One more|60m|You danced four more after that.|calm+12 a+3 town+3 learn+8 did:SUNUP|Your feet gave out.|calm+10 hurtyou+5 did:SUNUP",
        "Hold everybody's coats|There's something in every pocket, and it's all cheese.|calm+6",NULL } },
    { "IRI1","A wake","A funeral",WHENIRISH,0,0,
        "@'s uncle has died, and they've got him {on the good table/sitting up/by the fire, he always liked it there}. There's ~k, a fiddle, and a lady nobody knows who cries for a living. # says he looks well.", {
        "Tell a story about him|55t|You never met him. By the end they were holding on to each other laughing, and it was all true enough.|town+4 a+6 calm+7 did:WAKE >IRI2:1|It was the wrong uncle. They loved it.|a+3 calm+6 did:WAKE >IRI2:1",
        "Sit by him a while|Somebody should. He was good company.|a+4 calm+6 did:WAKE >IRI2:1",
        "Bring $1 of ~k|They were down to their last four barrels.|pay a+4 town+2 did:WAKE >IRI2:1" } },
    { "IRI2","He sat up","The other side",WHENNEVER,0,0,
        "@'s uncle was dead, and everybody was at his wake, drinking and telling stories. At two in the morning he sat up and asked who was singing. He was only asleep. The fiddler jumped out the window.", {
        "Give him a chair and a drink|He wanted to hear everything they'd said about him, again, slowly.|a+6 town+4 calm+8 did:SATUP",
        "Jump out the window too|You weren't even the first one.|calm-3 did:SATUP",NULL } },
    { "IRI3","A stone nobody will move","Fence Dispute",WHENIRISH,0,0,
        "There's a big stone in the middle of @'s field, and @ plows around it. @ says fairies live under it, and it's bad luck to move it. # says that's silly, and a waste of dirt. You own a chain.", {
        "Pull the stone out|50f|It came right out, and there was a tiny shoe under it. You put it all back, fast.|calm-8 a-2 did:STONEOUT >IRI4:1|The chain broke, and the mule won't look at you.|harvest-2 calm-3 >IRI4:1",
        "Leave the fairies some milk|It was gone in the morning, and your barn had been swept.|harvest+4 calm+5 did:MILKSTONE",
        "Say to leave it alone|You took your hat off too. It's just manners.|harvest+1 a+2" } },
    { "IRI4","Everything's going wrong","Haunted Barn",WHENNEVER,0,0,
        "Ever since you moved the fairy stone in @'s field, you've had bad luck. {The milk's gone blue/All your left socks are gone/The hens lay eggs upside down}. @ told you so.", {
        "Say sorry to the stone|You felt silly, but the bad luck stopped by supper.|calm+6 harvest+4 a+3 did:SORRYSTONE",
        "Sew the fairies tiny shoes|60e|That night you heard music and dancing in the field, and there was nobody there. Your luck's never been better.|calm+10 harvest+6 learn+9 did:SORRYSTONE|You made two left ones. You heard somebody small laughing.|calm+3 harvest+1 did:SORRYSTONE",NULL } },
    { "POL1","The picture that cries","The family picture",WHENPOLISH,0,0,
        "@ has a holy picture at home, and there are tears running down it. People line up to pray to it. # knelt down in front of it, and confessed to stealing {a goose/two geese/something nobody had asked about}.", {
        "Get in the line|You weren't going to confess anything. Then you did, and you felt better.|calm+10 a+2 did:PICTURE >POL2:3",
        "Look behind it|50t|There's a leak in the roof behind it. You saw everybody's faces, and didn't say anything.|calm+4 a+3 did:PICTURE >POL2:3|There's an old letter behind it, from @'s mother. @ had never seen it, and read it to everybody.|a+7 did:PICTURE",
        "Say it's probably a leak|It got very quiet. Now they're all mad at you.|town-4 a-5" } },
    { "POL2","They fixed the roof","church roof",WHENNEVER,0,0,
        "People came for years to see @'s crying picture. Then @ fixed the roof, and it stopped. \"It's happy now,\" said an old lady. You and @ both know it was a leak.", {
        "Keep the secret|@ squeezed your arm so hard it left a mark. There were dumplings on your step for a month.|a+8 calm+8 did:HAPPYNOW",
        "Say it looks happy|It does, though. Look at it.|a+4 town+2 did:HAPPYNOW",NULL } },
    { "POL3","A three-day wedding","The wedding",WHENPOLISH,0,0,
        "It's day three of a Polish wedding, and nobody's allowed to leave while there's food. @ is asleep in the hay. All that's left is dumplings, and there are a lot of those.", {
        "Dance with the bride, $1|That's how it's done: you pin the money on her dress. She looked like a tree in the fall.|pay town+4 calm+8 did:THREEDAY",
        "Eat until the dumplings are gone|40f|You did it. Everybody can go home. An old man stood up and saluted you.|town+6 calm+7 did:DUMPLINGS|There are always more dumplings. You had to be carried.|hurtyou+8 calm+7 did:THREEDAY",
        "Wake @|\"Is it Monday?\" said @. It was.|a+2" } },
    { "POL4","The brass band","Singing Worker",WHENPOLISH,1850,0,
        "@ started a brass band, with nine horns and no drum. They only know one song. They play it at weddings, and slower at funerals.", {
        "Learn the big horn|55m|You're good at it. People cross the road to hear you.|learn+8 a+5 town+3 calm+5 did:BRASS|Your cow lay down in the road and wouldn't get up.|a+3 calm+3 did:BRASS",
        "Buy them a second song, $2|You could hear the first one coming through it.|pay a+4 town+3 did:BRASS",
        "Hum along|You'll never not know it now.|calm+3" } },
    { "NOR1","The smell from @'s cellar","Her cooking",WHENNORDIC,0,0,
        "@ makes fish the old way, soaked in lye since the fall. It shakes like jelly, and you can smell it from the road. @ is very proud of it, and is holding out a plate for you.", {
        "Eat it|50c|It was like eating a cold ghost. You asked for more, and the whole room stood up and clapped.|town+5 a+6 did:LYEFISH >NOR2:3|You got it down. Then you had to lie down.|hurtyou+8 a+4 did:LYEFISH >NOR2:3",
        "Hide it in your hat|Everybody could smell which hat.|calm-2 a+1",
        "Say you're full|\"Yes,\" said @. \"That's what I'd say too.\"|a+1" } },
    { "NOR2","The quiet step","Not speaking",WHENNEVER,0,0,
        "@ and # are sitting on a step, and they haven't said a word all day. That's how they like it. You sat down with them. You think you're not supposed to talk.", {
        "Sit there and don't talk|60t|At sundown @ said \"well\", and you nodded. It was the best day you've had in years.|a+7 b+5 calm+15 did:QUIET|You said \"nice evening\". They looked at you kindly, and went inside.|calm+3",
        "Nod|It was a bit much, but they let it go.|calm+7 a+2 did:QUIET",NULL } },
    { "NOR3","Skis","Snowed In",WHENNORDIC,0,0,
        "@ tied two boards to @'s feet and went down {the hill/the church roof/the hill, right through #'s washing}. It's called skiing, and nobody here has seen it before. \"~g!\" yelled @, going by.", {
        "Try it yourself|50f|You went from the top of the hill right into the store, standing up.|calm+12 town+2 did:SKIS >NOR4:1|You got halfway down the hill, and then you were in several places.|hurtyou+25 calm+5 did:SKIS",
        "Hold the finish line|@ went through it, and through #'s fence.|calm+4 a+2 did:SKIS >NOR4:1",
        "Go back in|The stove's nice.|calm+3" } },
    { "NOR4","The mail got through","Letter",WHENNEVER,0,0,
        "It's snowed for nine days, up to the windows, and nobody can get out. @ took {the mail/medicine for ~o} and skied off out of an upstairs window. That was yesterday.", {
        "Go out after @|55f|You met @ coming back with {a letter for everybody/a cheese/the answer}. @ said \"why are you out in this?\"|a+8 calm+4 near+6 town+3 did:SNOWMAIL|You're both lost. You found each other. It's a start. You got in at dawn.|a+6 hurtyou+15 near+4 did:SNOWMAIL",
        "Keep a lamp lit in the window|@ saw it from a mile off, and followed it home.|a+6 near+4 did:SNOWMAIL",NULL } },
    { "ENG1","Somebody cut the line","Somebody's mad at you",WHENENGLISH,0,0,
        "@ went ahead of # in the line at the store. # didn't yell. # just said \"after you\", so politely that everybody else left. English people take lines very seriously.", {
        "Tell everybody to line up again|The whole line started over, from the back. It took an hour, and everybody felt better.|town+5 ab+15 did:QUEUE",
        "Say sorry, just in case|55t|Then everybody said sorry to everybody, and it was fine.|town+4 ab+20 calm+3 did:QUEUE|You said it too loud, and made it worse.|town-1 >ENG2:1",
        "Buy your nails|You held them very quietly.|" } },
    { "ENG2","Tea","knock at the door",WHENNEVER,0,0,
        "You and @ are having tea at #'s house. It's raining indoors. There's a hole in the roof, right over the table, and everybody's too polite to say anything.", {
        "Say it's raining on the cake|Everybody was so relieved. They laughed, and talked for hours, and # got the roof fixed.|a+4 b+4 ab+30 calm+5 did:TEA",
        "Drink your tea politely|50t|You didn't say a word about it. # says you've got lovely manners.|b+5 calm+3 did:TEA|You didn't say anything, and slipped on the wet floor.|hurtyou+4 b+1 did:TEA",NULL } },
    { "ENG3","The Society for Improving the Town","A club",WHENENGLISH,0,0,
        "@ started a committee to make the town better. It's had eleven meetings, and all they've picked is who sits where. They'd like to fix the drain. They'd like you to join.", {
        "Join|You're in charge of the drain committee now. It has meetings.|a+4 town+2 calm-4 did:COMMITTEE >ENG4:2",
        "Just go and fix the drain|It took you till supper. They wrote a letter to thank themselves.|town+6 hurtyou+5 did:COMMITTEE",
        "Say no thank you|They've been noted.|a-1" } },
    { "ENG4","The committee has a report","mayor",WHENNEVER,0,0,
        "@'s committee wrote a report about the town. It's ninety pages long, and @ is going to read all of it out loud. # is already standing by the door.", {
        "Clap after page one|55t|Everybody else clapped too. @ thought it was over, bowed, and sat down, very happy.|town+8 a+2 did:REPORT|\"I haven't started yet,\" said @.|a-2 town+1 did:REPORT",
        "Listen to all of it|Page forty's actually very good.|a+6 town+1 calm-3 did:REPORT",
        "Sneak out with #|There were already thirty people out there.|b+4 calm+5" } },
    { "NAT1","A better way to plant corn","New Crop: Pumpkins",WHENNATIVE,0,0,
        "@ looked at your cornfield and laughed. @'s family plants corn, beans and squash together on one little hill. The beans climb the corn and feed the dirt, and the squash keeps the weeds down.", {
        "Let @ show you how|It looks like a mess. It's twice the corn.|harvest+9 a+7 learn+0 did:HILLS >NAT2:2",
        "Try it on one row|That row did better than all the others.|harvest+4 a+3 did:HILLS >NAT2:2",
        "Say you like straight lines|\"I can see that,\" said @.|a-1" } },
    { "NAT2","@'s family wants you to come","Supper for two",WHENNEVER,0,0,
        "@'s family invited you to a feast. You're {the only one who doesn't know when to stand up/a little sunburned/the only one who brought pie}. An old woman said something about you, and everybody's laughing.", {
        "Laugh along|She patted your face, and gave you a name in her language. @ won't tell you what it means.|a+8 calm+12 did:NEWNAME",
        "Give her the pie|She ate it, and sent you home with food for a week.|a+6 calm+8 harvest+2 did:NEWNAME",
        "Ask @ what she said|\"She says you've got a good heart and somebody should do something about the hat.\"|a+7 calm+8 did:NEWNAME" } },
    { "NAT3","A man is dividing up the land","Treaty",WHENNATIVE,1800,1880,
        "The government sent a man to measure the land for settlers, and he's putting a line right through {@'s house/a graveyard/the creek}. @'s family has lived there longer than there's been a government.", {
        "Move his markers at night|55f|He measured for a month, and never got the same number twice. In the end he wrote \"swamp\" on the map and went home. @'s family keeps the land.|a+9 did:PEGS >NAT4:4|He had a second set. The line stayed.|a+4 did:LINE",
        "Go to the land office with @|45t|You brought the treaty and read it out loud to the men who'd signed it. @'s family keeps the land.|a+9 town+1 did:PEGS >NAT4:4|They were very polite, and they didn't change anything.|a+5 calm-8 did:LINE",
        "Stay out of it|There's a fence there now, and @'s family had to move. @ doesn't come by anymore.|a-10 calm-6 did:LINE" } },
    { "NAT4","Still there","Christmas",WHENNEVER,0,0,
        "~y years ago a man from the government tried to take @'s land, and gave up and wrote \"swamp\" on his map. It still says that. @'s family is still there, with a cornfield in the \"swamp\".", {
        "Ask to buy a bit of swamp|\"Not for sale,\" said @, and gave you a squash the size of a dog.|a+5 harvest+3 calm+9 did:SWAMP",
        "Wave as you go by|They all waved, all the way back to the old woman.|a+4 calm+10 did:SWAMP",NULL } },
    { "MAY1","A flag for the town","mayor",WHENMAYOR,0,0,
        "@ is the mayor, and wants the town to have its own flag. There are three drawings: a ~n, #'s face, and a plain blue one. @ can't pick, and asked you.", {
        "Pick the ~n|It's up on the pole now. In the wind it looks like it's running.|town+3 a+2 calm+3 did:FLAG >MAY2:3",
        "Pick #'s face|# hasn't come out of the house since.|b-3 calm+5 did:FACEFLAG >MAY2:3",
        "Pick the plain one|It got muddy on the first day, and now it looks like a ~n.|town+1 did:FLAG" } },
    { "MAY2","The mayor's portrait","The money vote",WHENNEVER,0,0,
        "@ wants a big painting of the mayor for the town hall. # painted it, and the nose is enormous. @ says that's not what the nose looks like. It is, though.", {
        "Hold a ruler up to @'s nose|55k|It's exactly right. @ laughed, and hung it up.|town+5 a+3 did:HAMVOTE|You poked @ in the eye.|town-1 calm-2 did:HAMVOTE",
        "Tell # to paint everybody else in too|The whole town's in it now, and everybody's nose is big. It's the best thing in the hall.|town+6 did:FEETVOTE",
        "Say it's a good hat|@ does like the hat.|calm+2" } },
    { "MAY3","A road through somebody's kitchen","A road to the next",WHENMAYOR,0,0,
        "@ the mayor wants a straight road to ~o. A straight road goes right through #'s kitchen. # won't move.", {
        "Build the road around #'s kitchen|There's a bend in it now, called #'s Elbow.|b+7 town+2 near+3 did:ELBOW",
        "Pick up the kitchen and move it|50w|Sixty people carried it across the road. # never stopped cooking.|b+4 a+4 town+6 near+6 did:KITCHEN|They dropped it. # has two small kitchens now.|b-3 a+1 hurtb+20 did:KITCHEN",
        "Don't build it|It's still mud, but it's old mud.|a-1" } },
    { "EDT1","The paper got it wrong","The newspaper came",WHENEDITOR,0,0,
        "@'s newspaper got it wrong, and printed that you died. People have been bringing flowers. There's a woman in black on your step, crying, and you've never seen her before.", {
        "Ask her in|\"He was the love of my life,\" she said. You didn't have the heart to tell her. It sounded like a nice life.|calm+8 did:WRONGPAPER",
        "Go and make @ fix it|50t|@ printed \"NOT DEAD\" on the front page, with your name under it.|a+2 town+3 did:WRONGPAPER|@ said it's cheaper to leave it the way it is.|a-2 did:WRONGPAPER",
        "Keep the flowers|They were good flowers.|calm+4 mood+3 did:WRONGPAPER" } },
    { "EDT2","@ has a story and nobody'll like it","The newspaper came",WHENEDITOR,0,0,
        "@ runs the paper, and found out that # stole {the school money/the church roof money/the prize money from the fair}. The story's ready to print. @ asks you if it should run.", {
        "Say print it|The whole town read it by noon. # gave the money back and left town for a month.|a+7 b-8 town+3 sb+30 did:PRINTED >EDT3:2",
        "Ask # about it first|60t|# told you everything, and gave it back, and @ printed that too. People were kinder than you'd think.|a+4 b+4 town+5 did:PRINTED2|# asked how much it would cost not to print it.|b-2 >EDT3:1",
        "Say don't print it|@ put it in a drawer, and is disappointed in you.|a-4 b+2 did:NOTPRINTED" } },
    { "EDT3","Somebody broke the press","Tractor Trouble",WHENNEVER,0,0,
        "Somebody poured porridge into @'s printing press, after that story about #. # says it's a shame, and has porridge on both sleeves.", {
        "Help @ clean it up|There was a paper on Friday, but you couldn't find the letter E. It sold out.|a+7 town+4 cash+4 did:NOLETTERE",
        "Help pay for a new press, $8|It's a better one. It even prints pictures. The first one was of #'s sleeves.|pay a+9 town+3 cash+3 did:NOLETTERE",
        "Read last week's paper again|It holds up.|" } },
    { "TEA1","The school's cold","School",WHENTEACHER,0,0,
        "@ is teaching {forty kids/forty kids, one book/sixty kids and #, who never learned} in a room with one stove, and the stove's got {a hole/a bird in it/one more winter}. They've burned the maps.", {
        "Bring wood all winter|You know all the capitals now. You learned them through the wall.|a+6 town+3 hurtyou+3 did:SCHOOLWOOD >TEA2:6",
        "Buy maps, $4|There's still a country missing, but it's not one anybody goes to.|pay a+7 town+3 did:SCHOOLWOOD >TEA2:6",
        "Send a blanket|There's a kid in every corner of it.|a+3" } },
    { "TEA2","One of @'s","School",WHENNEVER,0,0,
        "It's been ~y years since that cold winter. A {doctor/judge/lady in a very good coat} got off at the crossroads and asked for @. \"I sat by the wall,\" she said. \"There was somebody out there every morning, saying the capitals wrong.\"", {
        "Say them again for her|You still get three of them wrong. She laughed and laughed, and then she had to sit down.|calm+14 a+5 town+3 did:CAPITALS",
        "Fetch @|@ said \"Ruth. You owe me a map.\"|a+7 calm+8 did:CAPITALS",NULL } },
    { "UND1","@ measured you","A funeral",WHENUNDERTAKER,0,0,
        "@ is the undertaker. @ looked you up and down, and wrote down a number. \"Just in case,\" said @. You think you were measured for a coffin.", {
        "Buy one early, $3|It's very comfortable. You read in it.|pay a+5 calm+6 did:COFFIN >UND2:3",
        "Measure @ back|@ had never been measured. @ went quite pale, and bought you a drink.|a+4 calm+4 >UND2:3",
        "Stand up straight and look healthy|\"Hm,\" said @, and rubbed a bit out.|calm-3" } },
    { "UND2","Too many, all at once","The Flu",WHENNEVER,0,0,
        "It's a bad winter. @ can't keep up. @ is {out of wood/asleep on one/apologizing to them}. # is digging and nobody asked #. The ground's like iron.", {
        "Dig|You dug next to # for four days. Neither of you said a thing. There was a thing said, though.|b+8 a+6 town+5 hurtyou+8 calm-4 did:DUG",
        "Give @ your lumber|You'll build the shed next year. Nobody'll ask where it went.|a+9 town+4 harvest-2 did:DUG",
        "Stay in with the door shut|It's what the doctor said.|calm-4" } },
    { "HIST1","They're still arguing about it","What people say",WHENHISTORY,0,0,
        "@ and # are at it again, over something in the town books. ~d \"That's not how it was,\" said @. \"{I was there/My mother was there/Nobody was there, that's how we know}.\"", {
        "Look it up|60t|It's right there in ink. @ wants to know who wrote it.|ab+15 town+2 >HIST2:2|The page has jam on it.|ab-10 >HIST2:2",
        "Say they're both right|Now they're both mad at you, and on the same side.|ab+25 calm-2",
        "Put it to music|50m|It's got nine verses now, and in the last one it's a bear.|song town+3 calm+5 learn+8 did:NINEVERSE|It doesn't rhyme with anything.|calm+2" } },
    { "HIST2","A play about it","Picture Show",WHENNEVER,0,0,
        "The school's doing it as a play. ~d @ is playing the {tree/lead, and a tree/horse, both ends}. # says it's an outrage, and has asked twice who's playing #.", {
        "Play the part nobody wants|60t|You were the storm. Three people got wet. They still talk about you as \"the storm\".|town+6 calm+6 a+3 did:PLAY|You forgot it, and said the Lord's Prayer. It fit.|town+4 calm+3 did:PLAY",
        "Tell # it's # who's in it|# learned everybody's lines. # said them all, at the same time.|b+6 calm+5 did:PLAY",
        "Clap at the end|It hadn't ended.|a+1 did:PLAY" } },
    { "HIST3","A plaque","The bell is gone",WHENHISTORY,0,0,
        "Somebody thinks there ought to be a plaque about it. ~d The {spelling/size/part where it says whose fault it was} is being discussed. @ would like it known that @'s family {was there/wasn't there/has always been sorry}.", {
        "Pay for it, $5|It's bronze. It's got one word wrong. It'll be wrong for a thousand years.|pay town+5 a+3 calm+3 did:PLAQUE",
        "Say plant a tree instead|You can't spell a tree wrong.|town+4 calm+5 did:TREEPLAQUE",
        "Say to forget about it|@ looked grateful.|a+3" } },
    { "HIST4","A stranger's asking","Mysterious Stranger",WHENHISTORY,0,0,
        "A stranger's at the store, asking about something that happened here a long time ago. ~d Nobody wants to talk about it. \"It was my {father/mother/brother},\" said the stranger.", {
        "Tell the stranger everything|The stranger listened, and thanked you. \"It's better to know,\" said the stranger.|calm+8 town+1 did:TOLDALL",
        "Send the stranger to @|@ was there when it happened, and finally told somebody. @ slept that night, for the first time in years.|a+5 sa-30 did:TOLDALL",
        "Say you don't know anything|So did everybody else. The stranger left.|calm-5" } },
    { "BRO1","Everything must go","A shop went broke",WHENDEED+DEEDBROKE,0,0,
        "@ is selling what's left of %. It's {string/a hundred left gloves/the shelves the things were on}. @ made a sign, and then sold the sign. # is buying it all for nothing, whistling.", {
        "Pay a fair price for something, $4|It was worth more than # was going to pay. @ won't forget it.|pay a+7 cash+4 b-1 did:MUSTGO >BRO2:2",
        "Bid against #|50k|It went up to something decent. You've got a hundred left gloves.|cash+5 a+4 b-2 did:MUSTGO >BRO2:2|You've got two hundred gloves, and they're all left.|money-4 cash+5 a+4 calm+2 did:MUSTGO",
        "Stay with @ while it's sold|Somebody has to, at a time like that.|a+2 >BRO2:2" } },
    { "BRO2","@ is telling people it was the bank","Bank Panic",WHENNEVER,0,0,
        "@'s shop went broke ~y years ago, and @ blames {the bank/the railroad/#}. Today @ said so to a man who works for them, and now they're about to fight.", {
        "Get between them|50f|@ hit you by mistake, and they were both so sorry that they stopped.|a+4 hurtyou+8 ab+10 did:EAR|They both hit you, on both ears.|a+3 hurtyou+18 did:EAR",
        "Say the whole town let the shop down|It got quiet, because it's true. People went and bought things from their neighbors that day.|town+5 a+4 cash+3 calm+3 did:EAR",
        "Stay out of it|It went past your head and out the window.|" } },
    { "BRN1","Who lit it","Jury duty",WHENDEED+DEEDBURNED,0,0,
        "@'s house burned down, and people think # did it. # was {seen there/seen with a lamp}, and has been very, very helpful ever since.", {
        "Ask # straight|55t|\"I knocked over the lamp,\" said #. \"I was only in there to leave a pie.\" # went and told @, and said sorry.|ab+20 b+2 did:WHOLIT|\"Good,\" said #. \"I mean, good question.\"|b-3 >BRN2:1",
        "Help build @ another|It's got a door on every side now. @ insisted.|a+7 town+3 fix did:FOURDOORS",
        "Say lamps fall over|They do.|calm-2 >BRN2:2" } },
    { "BRN2","It's in the ashes","Fire in town",WHENNEVER,0,0,
        "@ found something in the ashes of the house: {a belt buckle/a button/a pocket knife} that isn't @'s. @ is looking across the street at #.", {
        "Stand up for #|\"It isn't mine,\" said #, and proved it. @ said sorry.|b+6 ab+15 did:BUCKLE",
        "Walk @ home|On the way, @ threw it in the river. \"I'd rather not know,\" said @.|a+6 sa-15 did:BUCKLE",
        "Ask # whose it is|# ran. So now everybody knows.|ab-40 feud town+1 did:BUCKLE" } },
    { "JAI1","Letters from inside","Letter",WHENDEED+DEEDJAILED,0,0,
        "@ is in jail, and there've been letters. They're {to everybody/about the food/in rhyme}. # won't open them. # has them in a drawer, in order.", {
        "Open one for #|It just said \"How's the window? I never fixed the window.\"|ab+30 b+3 did:WINDOW >JAI2:3",
        "Fix #'s window|# stood there touching the frame. # opened them all that night.|b+6 ab+25 did:WINDOW",
        "Put it back in the drawer|It's a neat drawer.|calm-2" } },
    { "JAI2","@ is out","Home for good",WHENNEVER,0,0,
        "@ is out of jail, after ~y years, and just got off the wagon. Nobody's come out to say hello. They're all watching from behind their curtains.", {
        "Walk the whole street next to @|You talked about the weather the whole way. By the end there were four of you.|a+10 town-1 calm+8 cash+3 did:THESTREET",
        "Yell \"@'s back\"|Doors opened. First one, and then all of them.|a+7 town+2 did:THESTREET",
        "Watch from behind your curtain|@ saw the curtain move.|a-3 calm-4" } },
    { "MUS1","The mustache has rivals","What people say",WHENDEED+DEEDMUSTACHE,0,0,
        "@'s mustache won, and # has been {growing one in secret/using lard on it/seen behind the barn with a small comb}. # says a real one curls {up/down/twice}.", {
        "Lend # your comb|# is up to the ears with it. @ was seen measuring.|b+4 calm+3 did:MUSTWAR >MUS2:1",
        "Tell @|@ sleeps in a net now.|a+3 >MUS2:1",
        "Shave yours off|You feel like you've resigned from something.|calm+2" } },
    { "MUS2","Somebody cut it off","Somebody's mad at you",WHENNEVER,0,0,
        "@ woke up with half a mustache. There's {a pair of scissors on the sill/hair on the ~n/a note that says \"HA\", in lard}. # has never looked so sorry, or stood so far away.", {
        "Cut the other half off|@ looked like a peeled egg. @ looked ten years younger. They're dancing with @ now.|a+5 calm+4 town+2 did:HALFMUST",
        "Say half's the fashion|50t|There were six halves in church on Sunday.|a+6 town+5 calm+5 did:HALFMUST|@ found a mirror.|a-3 ab-20 did:HALFMUST",
        "Laugh|You had to lie down in the road.|calm+9 a-4" } },
    { "FEA1","The holiday's getting bigger","A town holiday",WHENDEED+DEEDFEAST,0,0,
        "@ started a town holiday, and it's gotten huge. There are {two parades/three bands/a queen, and she's a ~n}. Nobody remembers what it's for. @ keeps trying to give a speech about it, but the tuba's too loud.", {
        "Pay for the tuba to stop, $1|@ said it, all of it, in the quiet. People had wet eyes. Then the tuba started again.|pay a+6 town+4 calm+4 did:HOLIDAY",
        "Be the back end of the horse costume|60f|Nobody knew it was you. It's the best you've ever been at anything.|town+4 calm+9 did:HOLIDAY|You came apart in front of the church.|town+3 hurtyou+5 calm+5 did:HOLIDAY",
        "Watch|It went by twice. It'd got lost.|calm+5" } },
    { "SON1","They won't stop singing it","A song at the store",WHENDEED+DEEDSONG,0,0,
        "@'s song's everywhere. {The kids sing it wrong/The ~n sings it/It's at funerals}. # says the second verse is about #, and wants it taken out. The second verse is definitely about #.", {
        "Change a word|55m|It's about \"a man named Mum\" now. Everybody knows.|b+4 a+1 learn+8 did:VERSE2|It scans worse, and it's ruder.|b-3 calm+4 did:VERSE2",
        "Sing it louder|# joined in, at the end. It's catchy.|town+3 ab+10 calm+5 did:VERSE2",
        "Put wool in your ears|You can still feel it.|calm+3" } },
    { "SLA1","What to do with the head","A thing with a name",WHENDEED+DEEDSLAIN,0,0,
        "@ killed the beast that was scaring everybody, and its head's hanging in the tavern. People pay to touch it. But @ won't go outside anymore. \"It looked at me,\" said @, \"like a person.\"", {
        "Help @ bury the head|You both took your hats off. @ slept that night.|a+8 sa-30 calm+5 did:HEAD",
        "Buy @ a ~k, $1|\"To the beast,\" said @, and drank it slow.|pay a+5 sa-15 did:HEAD",
        "Touch it|It's warm. It shouldn't be warm.|calm-6 >SLA2:1" } },
    { "SLA2","It wasn't the only one","Where it lives",WHENNEVER,0,0,
        "@ killed a beast, and its head hangs in the tavern. Last night something big stood at the tavern window, looking in at the head. There's more than one of them, and they want it back.", {
        "Take the head back to the woods|50f|You left it at ~l. In the morning it was gone, and they never came back.|a+7 calm+9 did:GAVEBACK|You left it at ~l. Something walked home next to you in the dark, and it knows where you live now.|a+6 calm-8 beast did:GAVEBACK",
        "Nail the window shut|You can still hear it out there.|beast calm-6",NULL } },
    { "CLU1","The club wants a building","A club",WHENDEED+DEEDCLUB,0,0,
        "@'s club has {outgrown the table/been asked to leave the church/broken the bench}. They want to build a hall. # says they'll be in there all night. That's the idea, says @.", {
        "Give them your old barn|It's got a sign on it. It says NO, and then smaller, KNOCK.|a+7 calm+3 did:HALL",
        "Build with them|60w|It's up. It's got a secret door and everybody knows where it is.|a+5 town+3 learn+2 did:HALL|It's up. It's got a secret lean.|a+4 did:HALL",
        "Say you don't want it next to you|They built it next to you.|a-2 calm-3 did:HALL" } },
    { "NCH1","The first day in the new church","church roof",WHENDEED+DEEDNEWCHURCH,0,0,
        "@'s new church is finished, except that somebody has to climb the steeple and hang the bell. It's very high. Everybody's looking at their shoes. # pointed at you.", {
        "Go up|55w|You hung it, and rang it once. You could see everything from up there.|calm+12 a+7 town+5 did:STEEPLE1|You slipped, and got stuck on the weather vane. It took four people and a mattress to get you down.|hurtyou+15 a+4 town+4 did:STEEPLE1",
        "Hold the rope|It's the most important rope there is, they said. There were nine people on it.|a+4 town+2 did:STEEPLE1",
        "Look at your shoes|They need polish. Somebody else did it.|" } },
    { "BUY1","@'s first day","General Store",WHENDEED+DEEDBOUGHT,0,0,
        "@ just bought %, and it's opening day. @ has {a new apron/#'s apron/swept it nine times}. Nobody's come in. @ is standing very straight behind the counter, and # is across the street, counting how many.", {
        "Go in and make a noise about it|60t|\"WELL, LOOK AT THIS,\" you said. They heard you at the pump. There was a line by ten.|a+7 shop+8 town+2 did:FIRSTDAY >BUY2:3|You knocked over the only shelf. People came in to see.|a+3 shop+5 did:FIRSTDAY",
        "Buy the first thing, $2|@ won't spend it. It's nailed up over the door.|pay a+8 shop+5 did:FIRSTDAY >BUY2:3",
        "Go and stand with #|\"One,\" said #, when you crossed the road, \"less.\"|b+2 a-2" } },
    { "BUY2","The first money","The money comes back",WHENNEVER,0,0,
        "@ still has your coin nailed over the door of %, after ~y years. A man from ~o noticed it. It's {a very old one/one of eleven/spelled wrong}. He's offered a stupid amount of money for it.", {
        "Tell @ to take it|@ did, and built a second floor. There's a new nail up there with a note on it.|a+6 shop+20 cash+8 fix did:FIRSTCOIN",
        "Say nothing|@ said no before he'd finished. \"That's what holds the door up,\" said @.|a+9 calm+9 town+2 did:FIRSTCOIN",NULL } },
    { "GHO1","@ isn't gone all the way","Somebody's still here",WHENDEED+DEEDHEIR,0,0,
        "@ just moved into a dead relative's house, and it isn't empty. {There's a cough from the empty chair/The pipe's still warm/The clock stops at the same minute every night}. Something keeps moving the salt.", {
        "Sit up with @|60t|At midnight you both said \"~g\" to the empty chair. It creaked back. @ isn't scared anymore.|a+6 calm+8 did:CHAIRCREAK|You both ran. You met at the gate.|a+4 calm-4 did:CHAIRCREAK",
        "Say to put the salt back where it was|The ghost stopped. It just liked the salt there.|a+4 did:CHAIRCREAK",NULL } },
    { "FND1","What was in the mud","The heirloom",WHENDEED+DEEDFOUND,0,0,
        "@ found something nice in the river mud, and wants to keep it. # says it belonged to #'s grandfather, and can say what's written on the bottom.", {
        "Look at the bottom|It says #'s last name. @ gave it back, and said sorry.|ab+20 b+5 a+2 did:MUDFIND",
        "Say they should take turns with it|60t|They swap it every Sunday, and have supper together when they do.|ab+40 a+4 b+4 did:MUDFIND|They both looked at you like you'd asked them to cut it in half.|ab-10",
        "Go and dig in the mud too|You found a boot, and it's a good one. It's #'s grandfather's.|b+3 calm+4" } }
};
/* End comma spacing override */

/* ═══ the stories, part 6 ═══════════════════════════════════════════════ */

/* stories, see tales.c for how to read one */
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_step tale_book6[]={
    { "PET1","@'s ~n has a job","The dog",WHENANY,0,0,
        "@'s ~n {delivers the mail/minds the store on Mondays/leads the choir} now, and it's better at it than #, who used to have that job. # is out of work because of a ~n.", {
        "Give the ~n a penny for its work|It bit the penny to check.|calm+4 a+1 did:PETJOB >PET2:2",
        "Find # another job|55t|@ hired # to look after the ~n. It pays more than the old job.|b+6 cashb+3 did:PETJOB >PET2:3|\"I had a job,\" said #, and threw your hat in the creek.|b-3 did:PETJOB",
        "Say it's only a ~n|\"And you're a farmer,\" said @.|a-1" } },
    { "PET2","It wants a day off","Strike",WHENNEVER,0,0,
        "@'s ~n, the one with the job, lay down in the road this morning and won't work. There's mail everywhere. @ thinks it wants a day off. # is thrilled.", {
        "Lie down in the road with it|By noon there were eleven of you. It gets Sundays off now, and so does everybody.|calm+8 town+3 did:PETSUNDAY",
        "Offer it a carrot|It ate the carrot, and stayed where it was.|calm+2",NULL } },
    { "HOLE1","A hole with no bottom","Down the river",WHENANY,0,1900,
        "A perfectly round hole opened up in the ground by ~l. @ dropped a ~t in it, and nobody heard it land. People have started coming to throw things in.", {
        "Drop something bigger|You dropped a stove. Something said \"hey.\"|calm-2 did:THEHOLE >HOLE2:2",
        "Put up a fence so nobody falls in, $1|In the morning the fence was folded up neatly next to the hole.|pay town+2 did:THEHOLE >HOLE2:2",
        "Stay away from it|You'll always wonder, but you'll sleep.|calm+1" } },
    { "HOLE2","The hole gave everything back","The money comes back",WHENNEVER,0,0,
        "This morning, everything anybody ever threw down the hole was lined up on the grass, and cleaner than before. There was a note: \"No, thank you.\" So somebody lives down there.", {
        "Write back to say sorry|50t|The hole was gone by supper, and there were flowers there.|calm+8 town+3 did:HOLECLOSED|It wrote back that it likes ~f. Somebody leaves it some every Friday now.|calm+3 did:HOLEFOOD",
        "Take home a nice clean stove|It works better than it ever did. The hole closed up that night.|harvest+3 calm+3 did:HOLECLOSED",NULL } },
    { "SLEEP1","@ walks at night","Haunted Barn",WHENANY,0,0,
        "@ sleepwalks. In the last week @ has {milked #'s cow/been to church/painted somebody's door}, all fast asleep, and did a good job of it. People say not to wake a sleepwalker.", {
        "Walk along, so nothing happens|@ held your hand the whole way, and called you Mother.|a+6 calm+5 did:SLEEPWALK >SLEEP2:2",
        "Leave out a list of your chores|They were all done by morning. Then @ found out.|harvest+4 a-1 did:SLEEPWALK >SLEEP2:2",
        "Wake @ up|@ was standing in the road in a nightshirt with a paint brush, and very upset.|a+2 sa+5" } },
    { "SLEEP2","@ said something, asleep","Somebody's secret",WHENNEVER,0,0,
        "@ talked while sleepwalking last night, with eleven people listening. @ said: \"{I love #/I broke the church bell/My money's hidden in the pump}.\" Now everybody knows but @.", {
        "Tell @ what was said|@ sat down for a while, and then went and had a long talk with #.|a+4 ab+30 sa+5 did:SAIDASLEEP",
        "Go and look in the pump|There was some money in there. Eleven people had the same idea, and you were first.|money+5 calm+2 did:SAIDASLEEP",
        "Don't say anything|Nobody's telling. @ keeps asking why everybody's smiling.|" } },
    { "HAIR1","The barber's had some ~k","The snake oil",WHENANY,0,0,
        "@ the barber drank too much last night, and then cut #'s hair. It's {only half cut/in three layers/shaved in the shape of a ~n}. # hasn't seen a mirror yet, and wants to know how it looks.", {
        "Tell # the truth|# put on a hat, and hasn't taken it off since.|b+3 ab-10 did:HAIRCUT",
        "Say it looks great|55t|# believed you, and walked around so proudly that nine more people asked for the same one.|b+5 ab+15 town+2 near+2 did:HAIRCUT >HAIR2:2|Then # found a mirror.|b-2 ab-15 did:HAIRCUT",
        "Get the same haircut|Now nobody can laugh at #. They laugh at both of you.|b+7 a+3 calm+3 did:HAIRCUT >HAIR2:2" } },
    { "HAIR2","A man's come about the haircut","Traveling Salesman",WHENNEVER,0,0,
        "That awful haircut @ gave # is in fashion now, and a man from the city wants to pay @ to teach it. But @ did it drunk, and can't remember how.", {
        "Buy @ a few drinks, $1|After the third one it all came back. The man took notes, and paid.|pay a+4 cash+10 cashb+5 did:THELOOK",
        "Tell him it's a secret|It is a secret. Not even @ knows it. He paid something just for that.|cash+5 town+1 did:THELOOK",NULL } },
    { "WAGER1","A bet","Card Game",WHENPALS,0,0,
        "@ bet # that @ can {eat a whole wheel of cheese/go to ~o walking on both hands/not talk for a month}. If @ does it, # has to give up a cow. @ is close, and # is getting nervous.", {
        "Cheer for @|@ did it! # handed over the cow, and cried a bit.|a+3 ab+10 cash+2 did:WAGER >WAGER2:3",
        "Help # by getting in @'s way|50t|It worked. @ lost, and knows it was you.|a-3 b+4 cashb+2 did:WAGERLOST|@ looked at you, and kept going, faster.|a+1 cash+2 did:WAGER >WAGER2:3",
        "Hold the cow and watch|It's a good cow.|calm+4" } },
    { "WAGER2","# wants it back","Lost Cow",WHENNEVER,0,0,
        "@ and # kept betting, double or nothing, for ~y years. On paper, # owes @ {ninety-six cows/three barns and the moon/the whole farm, twice}. They can't stop, and it's making them both miserable.", {
        "Burn the paper|Nobody owes anybody anything now. They looked like two people who'd just put down a piano.|ab+40 a+2 b+2 calm+4 did:BETPAPER",
        "Join the bet|50k|You won, so you own the moon now. You've got it in writing.|calm+8 money+4 did:MOONBET|You owe # a cow, and @ a piece of the moon.|money-6 calm+3 did:MOONBET",NULL } },
    { "TOOTH1","@ has a tooth","The snake oil",WHENTEMPER,0,0,
        "@ has a terrible toothache, and has been throwing chairs out the window about it. There's no dentist closer than ~o.", {
        "Pull the tooth yourself|50d|It came right out. @ hugged you off the ground.|a+8 sa-30 learn+5 did:TOOTH|You pulled the wrong one. @ threw you out the window after the chairs.|a-3 hurt+20 sa+10 >TOOTH2:1",
        "Tie it to the ~n with a string|The ~n ran, and the tooth went with it. So did @, for the first mile.|a+2 calm+4 sa-20 did:TOOTH",
        "Stay out of the way|Another chair just went by.|" } },
    { "TOOTH2","Nobody's going near @","Somebody's mad at you",WHENNEVER,0,0,
        "You pulled the wrong tooth, and @ still has the bad one. @ has locked the door and is breaking the furniture. Somebody has to go in there. You all drew straws, and yours is the short one.", {
        "Go in with ~k|You drank it together until nothing hurt. Then you pulled the right one.|a+9 sa-30 calm+2 learn+5 did:TOOTH",
        "Send ~r in first|You heard praying, then a thud, then singing. The tooth's out.|a+1 sa-20 did:TOOTH",
        "Say you never saw a short straw|You ate it, so there's no proof. People saw you chewing.|calm+2 town-1" } },
    { "GOSS1","You heard it at the pump","What people say",WHENANY,0,0,
        "There's a rumor about #. @ says # {has a wooden bottom/used to be married to a duke/can't read}. It isn't true, and everybody at the pump is repeating it.", {
        "Ask # if it's true|\"I wish,\" said #.|b+4 calm+3 >GOSS2:1",
        "Tell it again, with more in it|55t|By Friday, # had been to the moon. # likes it that way.|b+2 town+2 did:TALLTALE >GOSS2:2|It came back around, and now it's about you.|town-1 calm-2 did:TALLTALE",
        "Don't repeat it|It got around without you.|calm+1" } },
    { "GOSS2","# is telling it now","Harvest Dance",WHENNEVER,0,0,
        "# got tired of the rumor, and now tells it on stage, as a story, with {costumes/a map/@ playing the duke}. People come from ~o to hear it. None of it's true, and it's very good.", {
        "Yell \"it's all true!\"|You've never seen anybody look at you so gratefully.|b+6 town+2 calm+4 did:TELLSIT",
        "Write it down, $1|It sold. # signs them, and # signs them with an X, and that's part of the story too.|pay money+9 cashb+8 b+5 did:TELLSIT",
        "Ask who's playing the duke|@ bowed.|a+3 calm+3" } },
    { "BIRTH1","It's coming now","Baby",WHENANY,0,0,
        "A woman's having a baby on the floor of the store, right now. The doctor's in ~o. @ has fainted. # is boiling {water/eggs/a shirt}. Everybody's looking at you, because you've helped cows do it.", {
        "Deliver the baby|55d|It's a girl, and she's loud. They named her after your cow. You didn't have the heart to say so.|town+8 calm+10 learn+5 did:STOREBABY >BIRTH2:9|She did it all herself while you were washing your hands. It's a girl. She says you were a big help.|town+4 calm+5 did:STOREBABY >BIRTH2:9",
        "Hold her hand|It's still a bit flat, your hand.|town+4 calm+4 hurtyou+3 did:STOREBABY >BIRTH2:9",
        "Go for the doctor|By the time you got back, there was a baby, and cake.|town+1" } },
    { "BIRTH2","The girl with the cow's name","knock at the door",WHENNEVER,0,0,
        "The girl who was born on the store floor is ~y now, and came to your gate. \"They named me after your cow,\" she said. \"Can I meet her?\"", {
        "Show her the cow's granddaughter|It licked her. \"Yes,\" she said, \"that makes sense.\"|calm+14 town+2 did:COWNAME",
        "Give her a calf|She walked it home on a ribbon, and named it after you.|harvest-1 calm+12 town+3 did:COWNAME",NULL } },
    { "BOOK1","The library","School",WHENTEACHER,0,0,
        "@ started a library, with nine books in it. # borrowed one months ago and hasn't brought it back. @ is very disappointed, and asked you to do something.", {
        "Go and get it back|50t|# is still reading it, one word at a time, with a finger. You sat down and did the last chapter together.|b+7 a+5 did:LIBRARY >BOOK2:3|# is using it to hold up the stove. You left it there.|a-1 b+1",
        "Give it a book, $1|There are ten. Six are the same one.|pay a+4 town+2 did:LIBRARY",
        "Say you'll whisper in there|You're very good at it.|a+1" } },
    { "BOOK2","# wrote one","The newspaper came",WHENNEVER,0,0,
        "# learned to read ~y years ago with one finger. # has written a book. It's called \"{My Stove/What I Think of @/Nine Books, and What Was Wrong with Them}\". It's six pages. @ has read it forty times and won't let anybody take it out.", {
        "Ask for the next one|It's eight pages. You're in it. You come out of it quite well.|b+7 a+3 calm+8 did:SIXPAGES",
        "Put it on the shelf yourself|There's ten, now, and one of them's from here.|b+5 a+4 town+4 did:SIXPAGES",NULL } },
    { "SNOW1","Snowed in at the store","Snowed In",WHENSHOP,0,0,
        "A blizzard came down so fast that eleven of you are stuck in % for the night. There's one stove, and @ only has beans. # snores. People are already getting on each other's nerves.", {
        "Play cards for boots|50k|You won everybody's boots. You gave them back, one at a time, for songs.|town+5 calm+8 learn+7 did:SNOWSTORE|You lost your boots. You walked home in two buckets.|calm+3 hurtyou+8 town+2 did:SNOWSTORE",
        "Start by telling them a secret|60t|Everybody told one after that. By morning you were all friends, and nobody will ever say what was said.|town+6 a+3 b+3 did:SNOWSECRET|Nobody else told one. It was very quiet.|town-1 calm+4 did:SNOWSECRET",
        "Go to sleep on the flour sacks|You woke up white all over, and @ screamed.|calm+5" } },
    { "TWIG1","The old tree","In the woods",WHENANY,0,0,
        "They want to cut down the big old oak to make the road straight. @ climbed up it on Wednesday, and won't come down until they stop.", {
        "Send up supper in a basket|Then other people did too. There's a line for the basket now.|a+7 town+3 did:OAK >TWIG2:1",
        "Climb up too|55w|There were nine of you up there by dark. You can see ~o.|a+8 calm+9 town+3 did:OAK >TWIG2:1|You fell on #, who was coming up behind you.|hurtyou+18 b+1 a+3 did:OAK >TWIG2:1",
        "Say it's only a tree|Everybody took a step away from you.|town-2" } },
    { "TWIG2","They've brought the big saw","In the woods",WHENNEVER,0,0,
        "The man who's supposed to cut the oak down is here, with a saw that needs two people. Nobody will hold the other end. @ is up in the tree, throwing acorns at him.", {
        "Take the other end, and saw badly|You pulled whenever he pulled. After an hour he worked it out, laughed, and went home. The tree stays.|a+8 town+4 calm+4 did:OAKSTANDS",
        "Say the road could go around it|60t|It does now, and there's a bench.|a+7 town+5 did:OAKSTANDS|He said the paper says straight. It took him four days. The tree's gone.|a+2 calm-8 did:OAKFELL >TWIG3:3",
        "Go home and shut the window|You heard it fall from your kitchen.|a-6 calm-8 did:OAKFELL >TWIG3:3" } },
    { "TWIG3","There's one coming up","Haunted Barn",WHENNEVER,0,0,
        "They cut down the big oak ~y years ago. This morning @ took you out there and moved some grass. There's a new one coming up, as long as your finger. @ put a tiny fence around it.", {
        "Bring it water|You take turns with @. Neither of you will ever sit under it, and that's all right.|a+7 calm+14 did:ACORN",
        "Keep it a secret|Nine people come out there at night with a cup of water, and each one thinks nobody else knows.|a+4 calm+10 did:ACORN",NULL } },
    { "FIDDLE1","A fiddle nobody can play","The heirloom",WHENSHOP,0,0,
        "There's an old fiddle in the window of %. Anybody who picks it up can play it, even if they never learned, and can't stop. # played for two days. @ wants to get rid of it.", {
        "Buy it, $3|It plays by itself in your barn at night, very softly. The cows give more milk.|pay harvest+4 a+3 calm+3 did:FIDDLE >FIDDLE2:3",
        "Play it|55m|You played till morning, beautifully, and you don't know how.|calm+12 learn+8 did:FIDDLE >FIDDLE2:2|You couldn't let go. They had to pull it off you on the second day.|hurtyou+15 calm-4 learn+8 did:FIDDLE >FIDDLE2:2",
        "Leave it alone|You were tapping your foot. You were halfway to ~o, tapping your foot.|calm-1" } },
    { "FIDDLE2","Whose fiddle it is","Mysterious Stranger",WHENNEVER,0,0,
        "{A very thin man/A lady with no shadow/A boy in a very old coat} knocked on your door after dark. \"That's my fiddle,\" the stranger said. \"I've been looking for it for ~y years.\"", {
        "Hand it over|The stranger played one last tune in your yard, so well that the frogs stopped to listen. Then there was nobody there.|calm+14 b+3 did:FIDDLEGONE",
        "Ask to hear it played first|50t|You and # heard the whole song, right to the end. Nobody else has ever heard the end.|calm+16 b+5 song did:FIDDLEGONE|You fell asleep listening, and woke up on the step. It was spring.|harvest-3 calm+4 did:FIDDLEGONE",NULL } },
    { "COW1","# says that's #'s cow","Lost Cow",WHENFARM,0,0,
        "There's a cow in your field. You're sure it's yours. # is sure it's #'s. @ came along to be the judge.", {
        "Let the cow decide|50f|It walked to you, and @ said that's that. # went home mad.|town+2 a+1 did:COWCOURT >COW2:2|It walked over to @, so nobody's sure now, and # took it home.|a+2 harvest-1 did:COWCOURT >COW2:2",
        "Let # have it|It really was yours. # brought it back on Thursday, very sorry.|b+5 calm+4 did:COWCOURT",
        "Say it's a bull|They both bent down to look, and you ran home with the cow.|harvest+1 b-3" } },
    { "COW2","There are two of them","Baby",WHENNEVER,0,0,
        "The cow you and # fought over had a calf. Now you're fighting over the calf. There's a lawyer, and @ brought a judge's hammer. # looks tired of it, to be honest.", {
        "Give # the calf|# named it Sorry. It's a lovely calf.|b+7 calm+6 town+2 did:SORRYCALF",
        "Share it, and name it Half|It lives with you on odd days and with # on even ones.|b+4 a+2 harvest+1 calm+3 did:SORRYCALF",
        "Let the lawyers decide|They said you each get half a calf, and sent a bill. You both kept the calf whole.|money-2 town+1" } },
    { "POT1","The biggest one ever","New Crop: Pumpkins",WHENFARM,0,0,
        "There's a pumpkin behind your barn, and it won't stop growing. It's {as big as a cow/pushing the barn over/big enough that kids play inside}. @ says somebody in ~o has a bigger one.", {
        "Feed it milk every night|50f|It took nine horses to get it to the fair, and it won.|money+13 town+4 near-2 did:PUMPKIN >POT2:1|It blew up in the night, like a cannon. They found seeds in the church.|harvest+2 calm+5 town+3 did:PUMPKINBANG",
        "Sing to it|It grew toward you, a bit.|calm+7 harvest+1 did:PUMPKIN >POT2:1",
        "Eat it|It's all you've eaten for a hundred days.|harvest+3 calm-2" } },
    { "POT2","What to do with it","Down the river",WHENNEVER,0,0,
        "The fair's over, and you've still got a pumpkin as big as a wagon. # says to hollow it out and float down the river in it. A crowd's already waiting at the water.", {
        "Get in and paddle|50f|You went eleven miles. People stood on the banks and took off their hats.|calm+15 town+7 b+4 did:PUMPKINBOAT|You went eleven feet. It was still the best thing anybody's seen all year.|calm+7 town+5 hurtyou+5 did:PUMPKINBOAT",
        "Put # in it|# floated off waving, and walked home the next day.|b+4 town+3 did:PUMPKINBOAT",
        "Make ~p out of it|There was some for everybody, twice.|town+4 calm+3" } },
    { "LETT1","A letter, forty years late","Letter",WHENOLD,0,0,
        "They took up the floor at the post office, and found a letter to @ under it. It got lost there forty years ago. It's from {somebody named Rose/a sweetheart who went west}, and @ is scared to open it.", {
        "Read it to @|\"I'll wait at the bridge on Sunday,\" it said. \"Marry me?\" @ never came, because @ never got it. \"I thought they'd changed their mind,\" said @.|a+8 calm+3 did:LATELETTER >LETT2:1",
        "Let @ read it alone|@'s lamp was on all night. It asked @ to come to the bridge on a Sunday, forty years ago, and get married.|a+4 did:LATELETTER >LETT2:1",
        "Say it's only an old letter|\"Yes,\" said @.|a-1" } },
    { "LETT2","It's Sunday","Supper for two",WHENNEVER,0,0,
        "The lost letter asked @ to come to the bridge on Sunday. That was forty years ago. Today's Sunday, and @ is going anyway. \"It's silly,\" said @. \"Nobody's going to be there.\"", {
        "Walk @ there|There was somebody standing on the bridge. \"You're late,\" they said.|a+12 calm+16 town+3 did:THEBRIDGE",
        "Run ahead and look first|There was somebody there. You ran back and couldn't get the words out, so you pointed. @ started running.|a+10 calm+16 hurt+10 did:THEBRIDGE",
        "Wish @ luck|@ came home after dark, whistling. That's all anybody knows.|a+5 calm+8 did:THEBRIDGE" } },
    { "CAR1","@ bought a car","The car",WHENRICH,1903,0,
        "@ bought a car, the first one in town. It goes {nine miles an hour/when it feels like it/very well, but backward}. @ wants to take you for a ride. # just had one, and is kissing the ground.", {
        "Get in|50s|You went fourteen miles an hour, downhill. You couldn't stop smiling for a week.|a+5 calm+10 learn+1 did:MOTORCAR >CAR2:2|You drove through the wall of #'s kitchen.|hurtyou+18 a+3 b-1 did:MOTORCAR >CAR2:1",
        "Race it with the ~n|The ~n won. It wasn't close. It didn't even know it was racing.|calm+8 town+3 a-1 did:CARRACE",
        "Offer to push it|It goes a lot better downhill.|a+2 calm+2" } },
    { "CAR2","The first ticket","Speed Trap",WHENNEVER,0,0,
        "~s stopped @ for driving too fast. It's the only car in town, and nobody has any way to tell how fast it was going. @ is asking for proof, and you were there.", {
        "Say you were walking beside it|That was true. ~s tore up the ticket.|a+5 town+1 did:TICKET",
        "Pay the ticket for @, $1|@ framed it. It's the first one in the county.|pay a+4 town+2 did:TICKET",
        "Hide in the bush with ~s|It's nice back there. ~s has sandwiches.|calm+5" } },
    { "PHONE1","The line's shared","The telephone",WHENSHOP,1895,0,
        "There's a telephone now, with nine houses on one wire, so everybody can hear everybody. You picked it up, and @ was telling somebody in ~o what's wrong with you.", {
        "Say \"I can hear you, you know\"|It got very quiet. Then you heard nine people hang up. @ sent a pie.|calm+4 town+2 did:PARTYLINE >PHONE2:1",
        "Say there's gold under your ~t|55t|You weren't talking to anybody. But in the morning there were forty people digging, and none of them would say why.|calm+10 town+1 did:PARTYLINE >PHONE2:1|You started laughing, so nobody believed it.|calm+4",
        "Hang up|You can still hear them. It's a small town.|" } },
    { "PHONE2","It rang in the middle of the night","The telephone",WHENNEVER,0,0,
        "It's two in the morning, and every telephone on the wire's ringing. It's #. \"I'm sick,\" said #. \"I didn't know who to call, so I called everybody.\"", {
        "Keep # talking till help comes|You talked about the weather. Nine other people were listening the whole time, and nobody hung up. # is fine now.|b+9 town+5 calm+6 did:NINEBREATHING",
        "Run over there|You got there in your nightshirt, and so did eight others. # is fine now.|b+8 town+5 hurtyou+3 did:NINEBREATHING",NULL } },
    { "MOVIE1","They're making a picture here","Picture Show",WHENANY,1912,0,
        "A man's making a moving picture in town, and needs somebody to be {the sheriff/the bad guy/the dead body}. He keeps looking at @, and says it's the perfect face.", {
        "Tell @ to do it|@ died nine times, and it got better every time. It showed in ~o, and people fainted.|a+4 cash+8 town+3 did:MOVIESTAR >MOVIE2:2",
        "Ask if you can be in it too|45t|You can see your elbow near the end. You've been to see it six times.|calm+9 town+2 did:MOVIESTAR|He said \"hold the horse\".|calm+3 did:MOVIESTAR",
        "Walk through the back of a scene|They left it in. People ask who that was.|calm+5 town+1" } },
    { "MOVIE2","@ is famous","Circus",WHENNEVER,0,0,
        "The moving picture came out, and @ is famous. Now @ wears sunglasses indoors and won't talk to old friends. # says @ still has a rake that belongs to #.", {
        "Make @ give the rake back|@ looked at it for a long time. \"I used to rake,\" said @. Then @ raked #'s whole yard, and was just @ again.|a+6 ab+20 sa-20 did:THERAKE",
        "Ask @ to sign a picture|It says \"To my friend, me.\" You could get $2 for it.|money+2 a+2 calm+2",NULL } }
};
/* End comma spacing override */

/* ═══ the stories, part 7 ═══════════════════════════════════════════════ */

/* stories, see tales.c for how to read one */
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_step tale_book7[]={
    { "TAX1","A new tax","Tax Collector",WHENMAYOR,0,0,
        "@ the mayor put a tax on {windows/hats/talking after nine at night}. It's to pay for {a statue of @/the man who collects the tax}. Everybody's found a way around it, and everybody's angry.", {
        "Pay it, $2|You were the only one in town who did.|pay a+4 town-1 did:DUMBTAX",
        "Throw your hats in the river to protest|The whole town came and did it with you.|town+5 a-4 calm+6 did:DUMBTAX >TAX2:1",
        "Just grumble about it|Everybody else is grumbling too.|calm+1 >TAX2:1" } },
    { "TAX2","@ would like to take it back","Hat in hand",WHENNEVER,0,0,
        "@ the mayor is sorry about that silly tax, and is standing at the pump with a bucket, giving everybody's money back. Nobody knows what to do. This has never happened before.", {
        "Clap|You got your money back, and everybody clapped till @ went red.|a+5 town+3 money+3 did:TAXBACK",
        "Say to fix the road with it|The road's fixed. You can still see where, because it's the only bit that is.|a+4 town+5 harvest+2 near+2 did:TAXBACK",NULL } },
    { "BANKER1","There's a new man at the bank","Bank Panic",WHENRICH,0,0,
        "There's a new man at the bank in very clean gloves. He says he'll give everybody $10 back for every $9 they put in. @ and # put in everything they have. You notice he always keeps a bag packed.", {
        "Put in $9 and get out fast|60t|You took yours out on Thursday, and told everybody. They all got out in time.|pay money+13 town+3 did:SWINDLE >BANKER2:1|He's gone, and so is everybody's money.|pay cash-9 cashb-5 did:SWINDLE >BANKER2:1",
        "Ask to see the vault|The vault was just painted on the wall. @ and # got their money back before he could run.|town+5 a+4 calm+2 did:VAULTPAINT",
        "Keep your money at home|Yours is safe. He ran off that week with everybody else's.|cash-8 cashb-4 did:SWINDLE >BANKER2:2" } },
    { "BANKER2","They found him","High noon",WHENNEVER,0,0,
        "They caught the crooked banker in ~o. He'd spent most of the money. Everybody went over there with rope. @ just wants to ask him why.", {
        "Make him work to pay it back|He's washing dishes at the tavern for the next forty years. He's very cheerful about it.|cash+7 cashb+5 town+4 did:DISHES",
        "Let @ talk to him|He said sorry, and he meant it. He's paying it back, and they play chess on Sundays.|a+7 cash+4 did:DISHES",NULL } },
    { "LAND1","A man's selling land on the moon","Land Boom",WHENANY,0,0,
        "A man's selling land in a brand new town out west, $5 a lot. There's a lovely map, with an opera house on it. @ bought the opera house. You've got a feeling the town isn't there.", {
        "Buy one, $5|45k|It's a swamp. But the railroad wants to go through it, and they paid you well for your bit.|pay money+30 calm+3 did:LOTS >LAND2:2|It's a swamp. There's a fish on yours.|pay calm+1 did:LOTS >LAND2:2",
        "Go and look at it|50f|It's an empty field with one chair in it. You told @, and @ got the money back.|calm+7 cash+3 a+4 did:LOTS|You couldn't find it. Nobody there's ever heard of it.|calm-2 a+1",
        "Say this town's good enough|Everybody looked around, and thought about it, and agreed.|town+3 calm+4" } },
    { "LAND2","@ is really going","Neighbors Moving West",WHENNEVER,0,0,
        "@ is packing up to go and live in that town out west, the one that's only on a map. # has been saying \"it's a swamp\" for an hour, and is holding on to the wagon.", {
        "Let the wagon go|@ got as far as ~o, and came back. \"It's a swamp,\" said @. # didn't say a word.|a+4 ab+30 did:FIRSTONE",
        "Give @ $2 and a chicken|@ went, and built it. There's a real town there now, with a one-room opera house and a chicken on the sign.|pay a+7 near+3 calm+6 did:OPERA",
        "Wave goodbye|You waved for a long time, and then noticed that @ hadn't left.|a+2" } },
    { "RAIL1","The train doesn't stop here","Railroad Comes to Town",WHENTOWN,1855,0,
        "The train goes right through town at forty miles an hour. It throws the mail out the window at #, and only stops in ~o. @ says they'd have to stop if something was on the track.", {
        "Put a cow on the track|50f|It stopped, and the driver patted her. It stops every day now. The station's called Cow.|town+7 near-3 harvest+3 did:COWSTOP|It hit her, and there's a dent in the train. She's fine. It still doesn't stop.|town+4 did:COWSTOP",
        "Have a pretend wedding on the track|@ and # stood there in good clothes with a cake. The train stopped to congratulate them, and it's stopped here ever since.|town+7 a+3 b+3 near-2 did:WEDSTOP >RAIL2:2",
        "Learn to duck|You're quick, for your age.|" } },
    { "RAIL2","They have to keep it up","The wedding",WHENNEVER,0,0,
        "@ and # had a pretend wedding, so the train would stop here. The driver still asks about the happy couple. So every Tuesday, for ~y years, they've had to go down there arm in arm and wave.", {
        "Say they could stop pretending|\"Pretending what?\" said @. They're really married now.|ab+40 wed did:TUESDAYS",
        "Let them keep doing it|They've started going on Thursdays, too, and there's no train on Thursdays.|ab+25 calm+3 did:TUESDAYS",NULL } },
    { "SPY1","Somebody's drawing the fort","Mysterious Stranger",WHENWAR,0,0,
        "There's a war on, and a stranger's hiding behind the hay, drawing {the bridge/the mill/the fort}. @ says he's a spy. He says he's only watching birds.", {
        "Ask him to name some birds|55t|He got them all wrong. They took him away.|town+5 calm+2 did:SPY >SPY2:2|He named forty of them. One was made up, and you only noticed later. He's gone.|calm-3 did:SPY >SPY2:2",
        "Draw a picture of him|He didn't like that, and left in a hurry.|town+2 calm+4 did:SPY",
        "Watch birds with him|You had a nice afternoon. You're nearly sure it was about birds.|calm+3 >SPY2:2" } },
    { "SPY2","A parcel from the other side","Letter",WHENNEVER,0,0,
        "A package came from the other side of the war, from the spy with the pencil. There's {a real bird book/a drawing of your house/a cheese} in it, and a letter: \"I did like the birds in the end. This war is stupid.\"", {
        "Write back|50t|He writes every spring now. He's got a farm like yours, and a neighbor like @.|calm+12 near+2 did:BIRDMAN|Your letter never got through. You tried, though.|calm+5 did:BIRDMAN",
        "Keep it and don't tell anybody|You think about him now and then.|calm+6 did:BIRDMAN",NULL } },
    { "DROW1","@ fell in","Down the river",WHENWET,0,0,
        "@ fell off the bridge by ~l, and the water's high. # can't swim, and jumped in after @ anyway. So now there are two of them drowning.", {
        "Jump in after them|50f|You got them both out, one under each arm.|a+10 b+8 town+6 hurtyou+12 did:BRIDGEFALL >DROW2:3|Then there were three of you. A nine-year-old boy threw a rope, and got everybody out.|a+5 b+5 town+3 hurtyou+20 did:BRIDGEFALL",
        "Throw a ~t with a rope on it|They both grabbed on, and you pulled them in.|a+6 b+5 town+4 did:BRIDGEFALL >DROW2:3",
        "Yell for help|Somebody came with a boat, just in time.|town+1 a+1 did:BRIDGEFALL" } },
    { "DROW2","@ says the river owes @","The money comes back",WHENNEVER,0,0,
        "@ nearly drowned ~y years ago, and yells at the river every year on that day. This year the river gave something back. It's the {watch/left boot/wedding ring} that @ lost in it.", {
        "Say you're even now|\"We're even,\" said @ to the river, and never yelled at it again.|a+5 calm+9 did:EVEN",
        "Throw the river a hat, to say thanks|@ threw one in too.|calm+7 a+3 did:EVEN",NULL } },
    { "ICE1","The fish under the ice","Down the river",WHENANY,0,0,
        "There's a giant fish under the ice by ~l, as long as a door. @ has been trying to catch it since @ was a kid. So did @'s father. It's got a name: {Mister/Grandpa/Old Tax}.", {
        "Fish for it with @|50f|It bit! It took the line, the pole and the stool. @ has never been so happy.|a+7 calm+10 did:BIGFISH >ICE2:4|It didn't bite. It just looked at you, for nine hours.|a+5 calm+8 did:BIGFISH >ICE2:4",
        "Bang on the ice|It banged back.|calm+3 a-1 >ICE2:4",
        "Go home and have ~f|It's what's for supper. It always was going to be.|calm+3" } },
    { "ICE2","@ has it on the line","Down the river",WHENNEVER,0,0,
        "After ~y years @ finally caught the giant fish. It's lying on the ice, with forty old hooks in its lip. @ is standing over it, and can't do it.", {
        "Don't say anything|@ took out all forty hooks, one at a time, and put it back in the water. \"What would I do tomorrow?\" said @.|a+8 calm+15 town+2 did:LETGOFISH",
        "Say it would feed the whole town|It did. It didn't taste like much. @ hasn't gone fishing since.|a-3 town+3 sa+15 did:ATEFISH",NULL } },
    { "TRADE1","Everybody's swapped","General Store",WHENPOOR,0,0,
        "@ started with a button, and swapped it with # for a spoon, and swapped that for a chair. That was three weeks ago. Now @ has a horse, and wants to know what you'll swap for it.", {
        "Swap your hat for the horse|It's a good horse! @ swapped your hat for a boat.|horse+1 a+3 cash+4 did:SWAPS >TRADE2:1",
        "Swap a ~t|You got a goat for it. @ wins again, somehow.|calm+5 a+2 cash+2 did:SWAPS >TRADE2:1",
        "Don't swap anything|It's a strong hat.|calm+1" } },
    { "TRADE2","It's gone all the way round","The money comes back",WHENNEVER,0,0,
        "@ kept swapping, up to a boat, a house, and then a bigger house. This morning @ swapped the big house for a button. It's the same button @ started with.", {
        "Ask why|\"I missed it,\" said @.|a+5 calm+10 did:SAMEBUTTON",
        "Offer your barn for it|@ really thought about it. \"No,\" said @.|a+4 calm+5 did:SAMEBUTTON",NULL } },
    { "CHESS1","Checkers","The old man's pipe",WHENOLD,0,0,
        "@ and # have been playing the same game of checkers for {six years/longer than anybody remembers}. You just sneezed on it, and now there are checkers all over the road.", {
        "Put them all back from memory|40t|You got every one right. @ made a move, like nothing had happened.|a+6 b+6 calm+4 did:CHECKERS|\"That one was a king,\" said #. They can't go on.|a+1 b+1 calm-3 did:CHECKERS >CHESS2:1",
        "Run|You were in the paper.|town-2 a-2 b-2 did:CHECKERS",
        "Blame the ~n|They didn't believe you, but they forgave you. The game's ruined, though.|calm+2 did:CHECKERS >CHESS2:1" } },
    { "CHESS2","They don't know what to do","Not speaking",WHENNEVER,0,0,
        "You ruined the checkers game that @ and # had played for years. They don't know what to do now. They've sat across from each other all that time, and never once talked.", {
        "Leave them alone together|\"What's your wife's name?\" said @. They were still talking when the lamp went out.|ab+45 pals a+2 b+2 did:TALKED",
        "Set the board up again|\"In a minute,\" said #. They were busy talking.|ab+40 pals calm+5 did:TALKED",NULL } },
    { "HAT1","A hat came down in the wind","The hat mill",WHENANY,0,0,
        "A hat came down out of the sky in the wind, and landed on @. Since then @ has had nothing but good luck. # tried it on and won at cards. Now it's your turn.", {
        "Try it on|Your corn stood up straighter. You had a very good week.|harvest+4 calm+6 mood+4 did:LUCKYHAT >HAT2:2",
        "Buy it, $4|Everything's gone right since you bought it.|pay harvest+5 calm+5 did:LUCKYHAT >HAT2:2",
        "Let the wind have it|You'd rather have your own luck.|calm+5" } },
    { "HAT2","The wind's back","Tornado",WHENNEVER,0,0,
        "The wind has come back for its lucky hat. It's pulling hats off everybody in town and dropping them. @ is holding the lucky one down with both hands, and @'s feet are off the ground.", {
        "Tell @ to let go|It went straight up, turned once, like somebody saying thanks, and was gone. The wind stopped.|a+3 calm+10 town+3 did:HATWIND",
        "Hold on to @|60f|You won. The wind gave up, and you've still got the hat.|a+7 town+2 harvest+2 did:HATWIND|You both went up. You came down in a tree. The hat didn't.|a+5 hurtyou+18 calm+8 did:HATWIND",NULL } },
    { "EGG1","An egg","Baby",WHENFARM,0,0,
        "One of your hens has laid an egg, and it's {square/blue/heavier than the hen}. She looks as surprised as anybody. @ offered $2. # offered to eat it.", {
        "Sit on it yourself|Nineteen days. You did your books. You got quite good at it.|calm+8 >EGG2:1",
        "Sell it to @|@ sold it to a man for forty.|money+3 cash+8 a+2 did:ODDEGG",
        "Leave it with the hen|She's telling the others about it.|calm+3 >EGG2:1" } },
    { "EGG2","It's hatching","Baby",WHENNEVER,0,0,
        "That strange egg's hatching, and @ and half the road came to watch. It's out. It isn't a chicken. Nobody knows what it is. It looked at everybody, and then it walked over to you.", {
        "Say hello|It follows you everywhere now, and sleeps in your hat.|calm+14 mood+6 did:HATCHLING >EGG3:4",
        "Give it to #|It walked all the way back to you.|b+3 calm+10 did:HATCHLING >EGG3:4",NULL } },
    { "EGG3","It's time for it to go","Neighbors Moving West",WHENNEVER,0,0,
        "The thing that hatched from the strange egg is as big as {a mule/the barn door} now. Every night it stands on the hill, looks west and calls. Last night something called back.", {
        "Walk up the hill with it|It put its head on your shoulder. Then it flew, and there were two of them in the sky.|calm+18 a+3 did:WENTWEST",
        "Leave the gate open|In the morning it was gone. There was one feather on the post, as long as your arm.|calm+14 money+5 did:WENTWEST",NULL } },
    { "PRANK1","The outhouse is on the roof","Mischief",WHENANY,0,0,
        "Some kids put @'s outhouse on the roof of {the church/the store/#'s house} in the night. They're hiding behind a wagon now, trying not to laugh. @ {was in it/hasn't noticed yet/is looking for it}.", {
        "Hide their ladder, so they aren't caught|You didn't tell anybody. The kids think you're wonderful.|calm+7 town+1 did:OUTHOUSE >PRANK2:1",
        "Help get it down|55w|You got it down with a mule and a lot of advice.|a+6 town+3 did:OUTHOUSE|It came down. It came down very well.|a-1 town+2 hurtyou+8 did:OUTHOUSE",
        "Say you didn't see anything|Everybody saw everything.|calm+4 did:OUTHOUSE" } },
    { "PRANK2","It's your turn","Mischief",WHENNEVER,0,0,
        "You helped the kids get away with the outhouse, so they want to pay you back with a prank on anybody you like. They've got {a bucket of paint/nine geese/#'s front door}.", {
        "Point at @'s house|@ woke up to a goose in every room, and laughed for a week. @ is going to get you back.|a+3 calm+8 did:GOOSEROOMS",
        "Send them home with some ~p|They ate it on your step, all in a row. \"You're all right,\" said one of them.|town+3 calm+9 did:GOOSEROOMS",NULL } },
    { "DOLL1","The doll","The heirloom",WHENHOUSE,0,0,
        "@ found an old doll inside the wall. It's in a different chair every morning. @ has been leaving it notes, and it's been writing back.", {
        "Ask to hold it|It's heavier than it should be. It's warmer, too.|calm-4 a+1 >DOLL2:1",
        "Say burn it|@ was very shocked, and so was the doll.|a-2 calm-2 >DOLL2:1",
        "Sew it a new eye|60e|It was very pleased. When you got home, all your mending was done.|calm+5 learn+9 a+3 did:DOLL|You put it on crooked. It only looks at the door now, like a guard dog.|learn+9 calm+1 did:DOLL" } },
    { "DOLL2","It's in your house","Haunted Barn",WHENNEVER,0,0,
        "@'s doll is sitting at your kitchen table this morning. @ says it must have walked. It's a mile, in the snow, and there are tiny footprints.", {
        "Set it a place|It doesn't eat. But the mice are gone, and the house is always clean.|calm+6 harvest+2 did:DOLLSTAYS",
        "Take it home to @|@ had a cake ready for it. You all had some, and one slice went missing.|a+5 calm+2 did:DOLLSTAYS",NULL } },
    { "CIRC1","The circus left something","Circus",WHENANY,1830,0,
        "The circus left town, and forgot {an elephant/the strongman/a giraffe}. @ found it asleep in the barn. It's friendly, and it eats a lot.", {
        "Ask it to help on the farms|It plowed your field by ten in the morning, and everybody else's by noon.|harvest+9 a+3 town+3 did:CIRCUSLEFT >CIRC2:1",
        "Bring it food, $2|It picked up your hat and put it back on your head, very carefully.|pay calm+9 a+4 did:CIRCUSLEFT >CIRC2:1",
        "Shut your gate|It can see over your gate.|calm+2" } },
    { "CIRC2","The circus is back for it","Circus",WHENNEVER,0,0,
        "The circus came back for the one it left here, with a chain and a whip. It's hiding behind @. The whole town's standing in the road, and nobody's saying a word.", {
        "Stand in the road with them|He looked at everybody, and went home without it. It lives here now.|town+7 a+6 calm+10 did:STAYINROAD",
        "Buy it from him, $9|It lives here now, and it carried you and @ home.|pay a+8 town+5 harvest+5 calm+8 did:STAYINROAD",
        "Get out of his way|He took it. You can't stop thinking about how it looked at everybody.|a-5 town-2 calm-10" } },
    { "CLOCK1","The town clock","The locked barn",WHENSMITH,1820,0,
        "@ built the town a clock. It has four faces, and they all show different times. It rang for the first time this morning, and it rang {forty-one times/nothing, and then \"ow\"}.", {
        "Go by it anyway|You had supper at breakfast. You liked it.|a+4 calm+6 did:TOWNCLOCK >CLOCK2:3",
        "Help @ fix it|50s|It works, and a little wooden man comes out and bows. People cried.|a+7 town+5 learn+1 did:TOWNCLOCK >CLOCK2:3|It's still wrong. Now a little wooden man comes out, and won't go back in.|a+3 town+2 learn+1 did:TOWNCLOCK >CLOCK2:2",
        "Go by the sun|It's about ten.|calm+1" } },
    { "CLOCK2","The clock knows","Somebody's still here",WHENNEVER,0,0,
        "The town clock's never been right. But when it stops, somebody dies at the time it says. That's happened {twice/three times/more than people like to say}. Last night it stopped at a time that hasn't come yet.", {
        "Wind it past that time|Everybody held their breath. Nothing happened. Then # hit it with a broom, and it's been right ever since.|town+6 calm+8 b+3 did:CLOCKKNEW",
        "Get everybody together for that hour|You had food, and counted heads, and the hour went by with everybody there. It was the best party there's ever been.|town+7 calm+12 did:CLOCKKNEW",
        "Go to bed and try not to think|You lay there and listened to it. Nothing happened.|calm-6" } },
    { "SHIP1","A bottle","Letter",WHENWET,0,0,
        "There's a bottle in the river with a letter in it. \"I am the queen of an island,\" it says. \"It's lovely here, but it's too quiet. Please write.\" @ believes it.", {
        "Write back|In the spring there was another bottle, with an answer.|calm+8 did:BOTTLE >SHIP2:3",
        "Write back and send $5|In the spring there was another bottle, with a thank you, and a receipt.|pay calm+5 did:BOTTLE >SHIP2:3",
        "Keep the bottle|It's a good bottle.|calm+2" } },
    { "SHIP2","She's here","Mysterious Stranger",WHENNEVER,0,0,
        "The queen from the bottle letters is here. She came up the river in a very small boat, with a crown made of shells, and ~y years of your letters. \"It got too quiet,\" she said.", {
        "Show her around town|She already knew everybody, from your letters. @ kissed her hand. She's got a house by the river now.|calm+16 town+5 a+4 did:THEQUEEN",
        "Ask about her parrot|\"He's for you,\" she said. He knows your name. She's got a house by the river now.|calm+14 town+2 did:THEQUEEN",NULL } },
    { "RIVAL1","The other farmer's corn","Rival Farmer",WHENFARM,0,0,
        "@'s corn is a foot taller than yours, and @ put out a chair so you can sit and look at it. # says @ goes out there every night and does something to it.", {
        "Sneak over at night and watch|50g|@ was saying good night to it, one plant at a time. You tried it at home, feeling silly, and it worked.|harvest+7 a+2 did:GOODNIGHT >RIVAL2:1|You sneezed, and @ chased you off.|harvest+1 calm-2 >RIVAL2:1",
        "Say yours is a different kind|\"Yes,\" said @. \"Short.\"|a-1 >RIVAL2:1",
        "Sit in the chair and enjoy it|It's a good chair, and it's good corn.|calm+5 a+2" } },
    { "RIVAL2","The fair will settle it","Corn Show",WHENNEVER,0,0,
        "You and @ are tied for the best corn at the fair. The judge has measured both of them three times. There's a fly sitting on yours, and it makes yours just a bit taller.", {
        "Say the fly counts|45t|The judge counted it. You won, and you thanked the fly.|money+6 harvest+2 calm+8 town+2 did:CORNFAIR|The fly left. @ won.|calm-2 did:CORNLOST",
        "Give @ the ribbon|@ tore it in half, and you've each got a piece.|a+9 town+3 calm+7 did:CORNFAIR",NULL } }
};
/* End comma spacing override */

/* ═══ the stories, part 8 ═══════════════════════════════════════════════ */

/* stories, see tales.c for how to read one */
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_step tale_book8[]={
    { "CHT1","The fifth ace","Card Game",WHENDEED+DEEDCHEAT,0,0,
        "@ beat # at cards a while ago. Now # found a fifth ace, and there are only four in a deck. So @ cheated. # wants to know what you'd do about it.", {
        "Make them play again, fairly|50d|# won it all back. It took eleven hours.|town+3 ab+25 calm+4 did:ACEBACK|@ won again, fairly this time. # is even madder.|ab-20 did:ACEBACK >CHT2:3",
        "Tell # to get even|# thought about it, and went to buy a deck of cards.|b+5 a-4 ab-30 >CHT2:1",
        "Eat the ace, so there's no proof|It tasted like shoe. @ owes you one.|a+5 calm+1 >CHT2:4" } },
    { "CHT2","# has learned to cheat","The brown jug",WHENNEVER,0,0,
        "@ cheated # at cards ~y years ago. # has practiced cheating every day since, and got very good at it. Tonight # wants one more game with @.", {
        "Blow out the lamp|They both cheated all night in the dark, and it came out exactly even. They laughed about it.|ab+35 town+3 did:CHTEVEN",
        "Play too|40d|You won, and you don't know how. Neither of them will play with you again.|money+6 learn+5 did:CHTEVEN|They both cheated you.|money-2 calm+2 did:CHTEVEN",
        "Tell them to do it as a stage show|It's called \"The Two Liars\". It sold out in ~o.|near+4 cash+6 cashb+6 pals did:LIARS" } },
    { "THF1","Whose is that","Somebody was in",WHENDEED+DEEDSTOLE,0,0,
        "Something of #'s was stolen a while ago. Today # had coffee at @'s house, and there it was, on the shelf, under a cloth. # didn't say anything to @, and came to you.", {
        "Steal it back for #|50t|In and out, and nobody saw you but the ~n.|b+6 ab-5 did:SHELF|You got your foot stuck in a bucket. @ caught you, cried, and gave the thing back.|a+3 b+4 did:SHELF >THF2:2",
        "Ask @ to give it back|It took @ all day to walk over there with it. # said thank you.|a+3 b+3 ab+15 town+2 did:SHELF",
        "Say it's probably a different one|# has started to wonder about you.|b-3 a+3 >THF2:3" } },
    { "THF2","@ can't stop giving things away","Somebody's secret",WHENNEVER,0,0,
        "After @ gave back what was stolen from #, it felt so good that @ couldn't stop giving things away: {the boots/the stove/a cow}. Now @'s house is empty, and @ sleeps on the floor.", {
        "Bring @ a chair|@ gave it to #, and # gave it to you. It's a very nice chair.|a+4 b+3 calm+5 did:GIVER",
        "Tell @ that's enough now|\"Is it?\" said @. Nobody had told @ that. @ bought a stove.|a+7 cash-3 did:GIVER",
        "Take a cow|It's a good cow. Everybody saw you take it.|money+7 town-6 did:GIVER" } },
    { "CHK1","There's a chicken trail","Chicken Thief",WHENDEED+DEEDTHEFT,0,0,
        "Somebody stole #'s chickens. There's a trail of feathers from #'s house right to @'s. @ had no chickens yesterday, and has eleven today, and says they {came with the wind/are cousins}.", {
        "Call the chickens by name|60f|They came out, lined up, and walked home to #'s.|town+4 b+4 did:LINEUP|They all followed you home instead.|b-2 harvest+2 did:LINEUP >CHK2:2",
        "Sweep up the feathers for @|# never found out. @ can't look you in the eye.|a+4 b-1 >CHK2:3",NULL } },
    { "CHK2","The chickens have come to a decision","Supper for two",WHENNEVER,0,0,
        "The stolen chickens don't want to live at #'s anymore, and they don't want to live at @'s. They sleep in the middle of the road. @ and # both come out every night with a lamp to look at them.", {
        "Build them a coop in the road|Wagons go around it. @ and # feed them together now.|ab+30 near+1 harvest+1 did:ROADCOOP",
        "Wait|One night it rained, and there was only one umbrella. They're friends now.|ab+40 calm+3 did:ROADCOOP",
        "Make soup out of them|It was so good that they both forgave you, in the end.|a-5 b-5 calm+4" } },
    { "HAY1","One haystack short","Fire on the hill",WHENDEED+DEEDFIRE,0,0,
        "Somebody burned down #'s haystack, so #'s cows have nothing to eat this winter. @ smells like {smoke/a lot of soap/lamp oil}, and doesn't like #.", {
        "Bring # some of your hay, at night|You didn't leave a name. # thinks it was @, to say sorry.|harvest-3 b+5 ab+20 calm+5 did:HAYGIFT >HAY2:2",
        "Get everybody to bring one forkful|It's the biggest haystack # has ever had. There's a boot in it.|town+5 b+5 near+1 did:HAYGIFT",
        "Follow the smell of smoke|55t|It went right to @'s door. @ told you everything, and went to jail.|a-4 town+4 jail+1 did:HAYSMELL|It went to the bakery. You bought some ~p.|calm+3 >HAY2:1" } },
    { "HAY2","# is thanking the wrong person","Neighbors Moving West",WHENNEVER,0,0,
        "@ burned #'s hay ~y years ago. You replaced it in secret, and # thinks @ did that. So every fall # brings @ a ham, to say thank you. It's making @ feel terrible.", {
        "Tell @ to tell the truth|@ did. \"I know,\" said #. \"I just wanted to see how many hams it would take.\"|ab+35 a+3 town+3 did:HAMS",
        "Let it go on|@ feels so bad that @ has fixed #'s fence, roof and well.|ab+15 calm+2 did:HAMS",NULL } },
    { "KIL1","# was somebody","Behind the tavern",WHENDEED+DEEDKILLED,0,0,
        "Somebody in town was killed, and nobody knows who did it. @ came to the funeral, and stood {right at the back/facing the wrong way}. Your ~n growled at @ the whole time.", {
        "Tell the sheriff about your ~n|50t|He asked @ one question, and it was the right one. @ is in jail.|town+6 jail+3 calm-3 did:DOGKNEW|He wrote down \"dog\". That's all he wrote.|calm-5 >KIL2:4",
        "Go home and lock the door|You did. You lay there and listened to the lock.|calm-7 >KIL2:4",NULL } },
    { "KIL2","@ wants to show you something","Hat in hand",WHENNEVER,0,0,
        "It's been ~y years since the killing nobody solved. @ is at your gate, looking old. \"I want to show you something,\" said @, and took you to where it happened. There's a chair there, worn out from sitting.", {
        "Stand there with @|You stood there till dark. Then @ walked to the jail, and told them everything.|jail+3 calm+2 town+3 did:KNOCKED",
        "Go for the sheriff|@ was still sitting there when you got back, and went along quietly.|jail+3 a-6 town+5 did:KNOCKED",
        "Say it was a long time ago|\"Not to me,\" said @, and left town that night.|leaves calm-6" } },
    { "SOAP1","Everybody's got the soap","Bake Sale",WHENDEED+DEEDSOAP,0,0,
        "Somebody put soap in #'s pie at the fair, and now all the judges are burping bubbles. # is {crying/swinging a rolling pin}. @ is laughing a bit too hard, and has soap on both hands.", {
        "Laugh about it too|Then # laughed, and then everybody did, and that was the end of it.|town+5 ab+10 b+3 did:BUBBLE",
        "Sell it as soap, $1|60c|\"The pie that washes up after itself.\" You sold forty of them for #.|pay money+8 cashb+6 did:BUBBLE >SOAP2:3|You sold two, and they both came back.|pay calm-1 did:BUBBLE",
        "Hand # another pie to throw at @|# doesn't miss.|a-2 b+5 ab-15 calm+4 did:BUBBLE" } },
    { "SOAP2","The soap people","New at the General Store",WHENNEVER,0,0,
        "A man from a soap company heard about #'s pie with soap in it. He wants to sell soap that looks like pie. # says it's #'s pie. @ says it was @'s soap.", {
        "Tell them to split the money|It's in every store now. It says \"don't eat it\" on the box.|cash+15 cashb+15 ab+30 near+2 did:PIESOAP",
        "Tell him it's just a pie|He washed his hands with it to be sure. He left, very clean.|b+4 a-2",NULL } },
    { "WRG1","It wasn't @","gun in the yard",WHENDEED+DEEDWRONGED,0,0,
        "@ is in jail for something @ didn't do. You've thought about it, and @ was {at your house that night/ninety miles away/asleep in church}. Nobody else has worked that out.", {
        "Tell the judge|50t|You forgot half of what you wanted to say, but the other half was enough. @ is free.|town+5 a+12 jail-3 did:NINEMIN|The judge said it was a nice speech, and didn't change anything.|town-2 a+7 >WRG2:2",
        "Bake a file into some ~f for @|50c|@ sawed through the bars and got away.|a+10 jail-3 calm-3 did:FILECAKE|The sheriff ate it, and broke a tooth.|a+3 pay town-4 >WRG2:2",
        "Think about it some more|You did. For weeks. At night, mainly.|calm-6 >WRG2:3" } },
    { "WRG2","Somebody else says they did it","High noon",WHENNEVER,0,0,
        "@ went to jail for something @ didn't do. Now, ~y years later, a letter turned up that says who really did it. # found it, and gave it to you.", {
        "Read it out loud at the pump|Nobody said a word. Then they all went to @'s gate with food, to say sorry.|town+4 a+8 sa+30 calm+4 did:STOODTHERE",
        "Give it to @|@ read it and folded it very small. \"Well,\" said @. \"It's a nice evening, though.\"|a+9 calm+6 did:STOODTHERE",NULL } },
    { "FRD1","@ is home","Looking for Work",WHENDEED+DEEDFREED,0,0,
        "@ just got out of jail, and is standing outside % with everything @ owns in one {sock/hat/bag}. Nobody will say hello. # crossed the street to get away.", {
        "Say ~g|Then somebody else did, and then everybody was doing it.|a+7 town+2 sa+15 calm+3 did:SAIDHI",
        "Give @ work, $2|@ came before sunup every day, and works hard.|pay a+8 harvest+5 did:SAIDHI >FRD2:4",
        "Help #, who fell in a ditch|@ came over and helped with the other arm. # said sorry.|b+4 ab+20 a+2" } },
    { "FRD2","@ knows about locks","Pickpocket",WHENNEVER,0,0,
        "The bank's door locked itself, with # inside. The man with the key is in ~o, and it's getting hot in there. @ learned about locks in jail. Everybody's looking at @.", {
        "Tell @ to go ahead|It took @ nine seconds. Everybody clapped, and then thought about it.|a+6 town+4 sa+20 b+3 did:NINESEC",
        "Have your mule kick the door in|She kicked it open, and also the wall, and the next wall.|town+3 near+1 calm+3 did:NINESEC",NULL } },
    { "LGO1","They let @ off","Hat in hand",WHENDEED+DEEDLETGO,0,0,
        "@ was on trial for something @ did to #, and the jury let @ go. # is furious. \"You know what @ did,\" said #. You do know.", {
        "Say the jury decided|# said so is a bunch of twelve fools, and named them. You were nine.|b-3 a+3 town+1",
        "Tell # what you know|60t|Half the jury was listening. They can't change it now, but they brought # a pie each, and said sorry.|b+5 a-5 town+2 did:TWELVE >LGO2:3|You had it wrong. @ was at church, and so were you.|calm-3 b+1",NULL } },
    { "LGO2","@ moved the goalposts, then the fence","The fence line",WHENNEVER,0,0,
        "Ever since the trial, @ thinks nobody can stop @ from doing anything. Now there's a wagon parked in #'s garden, and @ named a pig after #.", {
        "Get everybody to do whatever they like to @|By noon there were nine cows in @'s house. @ said sorry by one.|town+6 a-4 calm+7 did:LIKEDAY",
        "Put @ on a jury|It was a chicken case. @ cried and voted guilty on everybody, @ included.|a+5 ab+15 did:LIKEDAY",NULL } },
    { "RAD1","It'll be back","A thing with a name",WHENDEED+DEEDRAID,0,0,
        "Something big came out of the woods and got into @'s barn. ~d The tracks are the size of {soup plates/hats}. It'll be back tonight. # says to leave town.", {
        "Sit up all night with a gun|50g|You hit it in the leg, and it ran off.|town+4 a+3 learn+4 did:TROUGH|You fell asleep. When you woke up, it was asleep next to you. You tiptoed home.|hurtyou+5 calm+4 did:TROUGH >RAD2:2",
        "Leave it a ham by the river, $1|It takes the ham every Tuesday now, and leaves everybody alone.|pay town+3 calm+2 did:TUESHAM >RAD2:3",NULL } },
    { "RAD2","It's bringing friends","In the woods",WHENNEVER,0,0,
        "The thing from the woods brought friends. There are four of them, sitting in a row at the edge of ~l at sundown, watching the town. They aren't doing anything.", {
        "Sing to them|45m|They joined in. It was beautiful. Then they went home.|town+4 near+2 calm+8 did:CHOIR|They left during the second verse.|town+2 calm+2 did:CHOIR",
        "Ring every bell in town|You haven't seen them since. You haven't heard anything since, either.|town+3 calm-1",NULL } },
    { "BIT1","@ has a new way of walking","Mule Kick",WHENDEED+DEEDBITE,0,0,
        "Something in the river bit @'s leg, and @ is scared of the river now. @ {shows people the bite for a penny/won't sit near a window}. # carved @ a walking stick shaped like what did it.", {
        "Go to the river with @|You stood there together until @ stopped shaking. @ threw the stick in, and then wanted it back.|a+7 calm+4 did:STICK",
        "Pay a penny to see the bite|You looked. You wish you hadn't. It was worth a penny.|a+3 cash+4 calm-1 did:PENNY >BIT2:3",NULL } },
    { "BIT2","The bite's gotten bigger","What people say",WHENNEVER,0,0,
        "@ keeps telling the story of how the river bit @'s leg, and it gets bigger every time. A doctor from ~o came to see the leg that was {bitten clean off/bitten by two crocodiles and a bear}.", {
        "Help @ make it look worse|You used jam. He put it in a medical book.|a+5 near+3 cash+6 did:LEGBOOK",
        "Tell him what really happened|@ looked at you. Then @ showed him the real one. It's plenty.|a-2 town+2 calm+1 did:LEGBOOK",NULL } },
    { "MAS1","They've come to learn from @","What you know",WHENDEED+DEEDMASTER,0,0,
        "@ is the best in the county at what @ does, and people have come from all over to learn it. But @ can't explain how it's done, and keeps yelling. # is in the line, pretending not to be.", {
        "Explain it for @|55t|You said what @ meant, and they got it.|a+5 town+3 learn+5 cash+6 did:MASTERS >MAS2:4|You explained it all wrong. Now there are forty people doing it wrong, and it looks good.|a+1 town+3 cash+4 did:MASTERS >MAS2:4",
        "Get in the line and learn|@ hit you on the hand with a spoon. You're better at it now.|a+2 learn+8 did:MASTERS",NULL } },
    { "MAS2","# is better than @ now","The reunion",WHENNEVER,0,0,
        "@ was the best there was for ~y years, and taught #. Yesterday # did it better, and everybody saw. @ is standing by the window alone.", {
        "Clap for both of them|@ clapped too, and louder than anybody.|a+4 b+4 ab+30 town+2 did:SPOON",
        "Go and stand with @|\"I taught # that,\" said @, after a while, and smiled.|a+7 calm+4 did:SPOON",NULL } },
    { "LOV1","@ went to the wedding","The wedding",WHENDEED+DEEDLOVE,0,0,
        "@ was always in love with #, and never said so. Then # married somebody else. @ came to the wedding, and has {taken up the tuba/dug a pond/written nine letters} since.", {
        "Teach @ to dance|50m|@ was awful, and then @ wasn't. Somebody noticed.|a+6 calm+4 sa-20 did:TUBA >LOV2:3|@ stepped on your toe, and laughed for the first time in a month.|a+5 hurtyou+4 sa-15 did:TUBA >LOV2:3",
        "Ask where the love letter went|@ had mailed it to the wrong house. It got read out loud at the store. Everybody cried.|town+3 a-1 did:LETTERHOUSE >LOV2:2",
        "Sit and listen to @ play|It was sad, and long, and it helped.|a+4 calm-2" } },
    { "LOV2","Somebody's here about the letter","A letter you",WHENNEVER,0,0,
        "Somebody walked here from ~o. They heard about the love letter that @ wrote to #, and want to meet whoever could write like that. @ is hiding behind your ~n.", {
        "Move the ~n|They sat down on the bench together. It got dark, and they were still talking.|a+6 calm+7 near+2 did:LETBENCH",
        "Say @ is shy|\"Good,\" they said.|a+4 calm+4 near+1 did:LETBENCH",NULL } },
    { "SAV1","@ won't leave # alone","Flood",WHENDEED+DEEDSAVED,0,0,
        "@ saved # from drowning, and now can't stop. @ checks on # every day, walks # around puddles, and came in through the window while # was in the bath. # has had enough.", {
        "Teach # to swim|55f|# swam across the river and back. @ cried, and went home.|b+5 ab+20 town+2 did:SWIM|# sank, and @ jumped in. It's worse now.|ab+30 b-1 did:SWIM",
        "Fall in the river yourself|@ got you out, and checks on you now. # sent you some ~p.|b+7 calm-3 a+5 did:SWIM",NULL } },
    { "FEL1","About the ladder","Fence Dispute",WHENDEED+DEEDFELLOUT,0,0,
        "@ and # used to share a ladder. Then they had a fight and sawed it in half. Now neither half's long enough, and they've both got a hole in the roof.", {
        "Nail the ladder back together, at night|50w|In the morning they were each holding an end. They fixed one roof, and then the other.|ab+45 town+3 calm+3 did:HALFLADDER|It's crooked. They came over to your house to argue about it, together.|ab+20 did:HALFLADDER",
        "Have them stand on each other's shoulders|All three of you fell off, and it was so funny that they made up.|ab+35 hurtyou+4 a+2 b+2 did:HALFLADDER",
        "Buy both halves, $1|They found something else to fight about.|pay ab-5 harvest+1" } },
    { "WSH1","And now what","You sat down in the",WHENDEED+DEEDWISH,0,0,
        "@ finally got the thing @ always wanted. Now @ is sitting on the step, looking sad. \"I thought it would feel like more,\" said @.", {
        "Ask @ to tell you all about it|It took till supper, and by the end @ was smiling.|a+6 calm+4 did:STEP",
        "Bring music and throw a party|45m|It wasn't good, but it was there, and so was everybody.|a+7 town+4 calm+5 did:STEP|You only know one song, and it's sad. It helped anyway.|a+4 calm+2 did:STEP",
        "Tell @ what you want|You'd never said it out loud before. It sounded possible.|calm+9 a+2" } },
    { "RUM1","They're saying it about @","What people say",WHENDEED+DEEDRUMOR,0,0,
        "~d There's a rumor about it, and it's all about @. It gets worse every time somebody tells it. # told you, and heard it from {the preacher's sister/a man leaving town}. @ just wants to go to the store in peace.", {
        "Say it was really you|Now they talk about you, and @ sends you some ~p every year.|a+9 town-4 calm+2 did:RUMOUT",
        "Start a bigger rumor|60t|You said there's gold on the hill. Everybody forgot about @.|a+4 town+3 calm+4 did:NETS|You said there's a monster on the hill. They sent for the army.|town-3 a+3 near-2 did:NETS",
        "Ask @ if it's true|\"Only the last bit,\" said @. You've been thinking about the last bit all week.|a+3 calm+1" } },
    { "DUG1","There's more down there","The door under",WHENDEED+DEEDDUG,0,0,
        "~d @ keeps digging, and won't say what for. There's a hill of dirt behind the barn, and #'s house next door has started to lean.", {
        "Go down there with a lamp|45k|There's a stone staircase, a very old one, and nobody who's lived here made it. You both sat down on it.|a+5 calm+3 learn+5 did:STAIR >DUG2:3|There's a staircase. Your lamp went out, and you heard somebody else breathing.|a+2 calm-7 did:STAIR >DUG2:3",
        "Put posts under #'s house|It's higher than it was. # can see ~o from the kitchen.|b+6 near+1 harvest-1 did:PROP",
        "Fill it in at night|@ dug it out again every day. You both got very strong.|learn+2 calm-2" } },
    { "DUG2","There's a light under the barn","Buried Treasure",WHENNEVER,0,0,
        "@ found an old staircase under the barn, and now there's a light coming up from it at night. @ says it's all right. # put a piano on top of the barn door, just in case.", {
        "Go all the way down|40k|There was a table set for four, and the food was warm. You ate. When you got home, it was Thursday.|calm+12 a+6 learn+8 did:TABLE4|You counted nine hundred steps, and came up in #'s pantry.|b-2 calm+3 did:TABLE4",
        "Leave some ~p on the top step|In the morning the plate was empty, and washed.|calm+6 a+3 did:TABLE4",
        "Board it up|It still comes through the nail holes. It's quite pretty.|calm-2 town+2" } },
    { "CAV1","@ is talking from the hole","Somebody's still here",WHENDEED+DEEDCAVEIN,0,0,
        "The hole @ was digging fell in, with @ at the bottom. You can hear @ {singing/giving orders/asking what's for supper}. The preacher has already started the funeral, and @ is yelling \"NOT YET\".", {
        "Dig from the side|50w|You came through right next to @, who's fine.|a+10 town+5 learn+4 did:NOTYET|You dug all day and came out in the river. @ climbed up through your tunnel.|a+6 town+3 did:NOTYET",
        "Send @ some ~f on a rope|@ said it could've been hotter. Then they got @ out.|a+7 town+4 did:NOTYET",NULL } },
    { "GRF1","After the fire","Fire in town",WHENDEED+DEEDGREATFIRE,0,0,
        "There was a huge fire, and half the town's gone. Everybody's in the church in {nightshirts/each other's coats}. @ saved one sock. # saved @. People don't know what to do now.", {
        "Pay for the first load of bricks, $4|They're building it back in brick. It'll take years, and it won't burn.|pay town+9 near+2 roof did:BRICKS >GRF2:4",
        "Make the soup|60c|It took nine hours. By the end you knew everybody's name.|town+7 calm+6 learn+4 did:SOUPLINE >GRF2:4|You burned it. It got very quiet, and then @ laughed, and then everybody did.|town+6 calm+8 did:SOUPLINE >GRF2:4",
        "Find the cat|She was on the church roof, a bit black, and very pleased with herself.|calm+5 town+2 did:CIGARCAT" } },
    { "GRF2","The last burned wall","The bell is gone",WHENNEVER,0,0,
        "It's ~y years since the big fire, and the town's all brick now. There's one black wall still standing from before. @ wants to do something with it. # goes and stands next to it every day at noon.", {
        "Leave it the way it is|Somebody plants flowers there every spring, and nobody knows who.|town+3 calm+4 did:WALL",
        "Put a door in it|It doesn't go anywhere. But people walk through it, and feel better.|town+4 calm+6 a+3 did:WALL",NULL } },
    { "SCH1","There's two of everything now","Somebody from church",WHENDEED+DEEDSCHISM,0,0,
        "@ had a fight with # about church, and walked out with half the people. So now there are two churches, two bells and two picnics. They both want {the hymn books/the graveyard/the actual benches}.", {
        "Get them to share one picnic|50t|They sat on two sides of a creek and sang at each other. By the end it was one song.|town+6 ab+25 did:CREEKSING >SCH2:5|It rained on one side only. They've both got a sermon out of it.|town-1 did:CREEKSING >SCH2:5",
        "Go to both|It's the same sermon. You're the only one who knows.|calm+3 learn+4 b+2 a+2 >SCH2:3",
        "Go fishing|There were nine other people there already.|calm+7 a-1 b-1" } },
    { "SCH2","Nobody remembers what it was about","Pick a side",WHENNEVER,0,0,
        "The two churches split up ~y years ago. Some kid asked why. @ and # both thought about it for a long time, and neither one can remember.", {
        "Look it up in the old church book|It says they had a fight about cake. They've both been having cake.|town+4 ab+35 did:CAKE",
        "Say it was about you|They thought about it. They both nodded. They'd like you to apologize.|town-3 ab+30 calm+5 did:CAKE",NULL } },
    { "CHE1","The empty church","The bell is gone",WHENDEED+DEEDCHURCHEND,0,0,
        "Nobody goes to @'s church anymore, so it's closed. @ still has the key, and doesn't know what to do on Sundays. # wants to keep goats in there.", {
        "Say yes to the goats|They're very well behaved. They all face the front.|b+5 a+3 harvest+2 did:PEWGOATS",
        "Go and sit in there with @|It was nice, and quiet. The next week there were four of you.|a+8 calm+7 did:QUIETCHURCH",NULL } },
    { "REV1","They've all been good for nine days","Somebody from church",WHENDEED+DEEDREVIVAL,0,0,
        "@ gave a sermon so good that the whole town has behaved for nine days. Nobody's sworn. The tavern's giving money back. # paid you for a chicken stolen years ago. It can't last.", {
        "Behave too|It was hard. You found out you hum.|calm+4 town+4 did:NINEGOOD",
        "Buy a horse while they're honest, $4|60t|You paid what it was worth. That's never happened before.|pay horse+1 calm+2 did:NINEGOOD|They told you everything that was wrong with every horse, so you didn't buy one.|calm+2 did:NINEGOOD",
        "Try not to swear when you drop an anvil|You held it in till you got to the barn. The whole town heard you anyway, and that was the end of it.|hurtyou+4 calm+6 town+1" } },
    { "CLE1","What's left of the club","A club",WHENDEED+DEEDCLUBEND,0,0,
        "@'s club broke up. @ has the flag, {the stuffed owl/nine cents in dues}, and nobody to do the secret handshake with. # says all they ever did was plan the next meeting.", {
        "Meet once a year to say it's over|It's the best attended club in the state. It's got a waiting list.|town+4 a+5 ab+15 did:OVERCLUB",
        "Buy the club's stuffed owl, $1|It looks at you. You've started telling it things. It's a good listener for an owl.|pay calm+5 a+3 did:OWL",NULL } },
    { "FEE1","The day they didn't have it","A town holiday",WHENDEED+DEEDFEASTEND,0,0,
        "Nobody came to the town holiday this year. @ is standing there alone with {the drum/forty pies/the costume on}, and says people just got older.", {
        "Dance with @ anyway|There were two of you, and then three. Then you could hear doors opening all over town.|a+8 town+5 calm+5 did:TWOOFUS",
        "Eat the pies|You did your best. You got to eleven.|a+3 calm+3 hurtyou+3",
        "Move it to a warmer month|It's gone very well since. Everybody says it's a new holiday, and @ lets them.|town+4 a+3 near+1 did:TWOOFUS" } },
    { "FGT1","They want to see it again","Behind the tavern",WHENDEED+DEEDFOUGHT,0,0,
        "~d Everybody wants to see @ and # fight again. Somebody's already put up ropes and sold you a seat. # says # only slipped the first time.", {
        "Hold their coats|50g|They circled for an hour, got tired, and ended up leaning on each other. They're friends now.|town+3 ab+25 did:ROPES|# won this one. So now it's even, and there has to be a third.|ab-10 did:ROPES >FGT2:2",
        "Take the ropes home, so they can't|You're using them for the cow. The fight's off.|harvest+1 ab+5 a-1 b-1",
        "Charge people to get in|You made $6, and they each want half, and there are two of them and one of you.|money+6 a-2 b-2 hurtyou+5 did:ROPES" } },
    { "FGT2","The third one","High noon",WHENNEVER,0,0,
        "@ and # have each won one fight. They trained two years for the third one, and the whole town came, and ~o too. Now they're in the ring, and neither of them wants to hit the other.", {
        "Ring the bell for supper|They both stopped, went to eat, and sat next to each other.|pals town+5 near+3 did:THIRD",
        "Shout \"KISS\"|Everybody laughed so hard that the seats fell down. The fight's off.|town+4 calm+9 ab+20 near+2 did:THIRD",NULL } },
    { "DRM1","@ did it","You had an idea",WHENDEED+DEEDDREAM,0,0,
        "@ always said \"one day I'll do it\", and now @ has really done it. # is happy for @, and also hasn't slept. # had a dream like that too, and never did anything about it.", {
        "Ask # what the dream is|It was so small. You both went and did it on Thursday, before lunch.|b+8 calm+6 did:SMALLTHING",
        "Have a party for @|@ told it four times. It didn't get any bigger. It didn't need to.|a+6 town+4 calm+3 did:SMALLTHING",NULL } },
    { "RST1","The house is warm","Moving in",WHENDEED+DEEDREST,0,0,
        "There was a ghost at #'s house, and now it's gone. It finished what it stayed for. # had gotten used to the {knocking/humming at two in the morning}, and can't sleep without it.", {
        "Go over at two and knock on the wall|\"QUIET!\" yelled #, and then opened the door, laughing. You had a drink.|b+7 calm+5 did:KNOCKTWO",
        "Put a hat on the ghost's chair|# says good night to it.|b+5 calm+3 did:KNOCKTWO",NULL } },
    { "CAU1","After they caught @","It came out",WHENDEED+DEEDCAUGHT,0,0,
        "~d Everybody knows what @ did now. # isn't saying anything, and that's worse. Somebody painted {\"SHAME\"/\"SHAM\"/a very bad word} on @'s wall.", {
        "Help @ scrub it off|Then two more people came, and then # came, and brought a brush.|a+7 ab+25 town+2 did:SCRUB",
        "Change it to \"SHAMPOO\"|A man came in and asked for some. @ sells it now.|a+4 calm+6 cash+7 did:SHAMPOO",
        "Let # decide the punishment|@ had to carry water for the whole town for a year. Then they were even.|b+4 ab+15 town+3 did:SCRUB" } },
    { "TRN1","There's a gap in the street","A shop went broke",WHENDEED+DEEDTORN,0,0,
        "They tore down an old shop, and now there's a gap in the street. @ used to go there every day, and still {says good morning to it/walks in where the door was}.", {
        "Put a bench in it, $1|Everybody's always on it now.|pay town+6 near+1 calm+3 did:GAPBENCH",
        "Plant corn|60f|It did better than yours.|harvest+3 town+2 did:GAPCORN|It came up as {beans/a tree/something with a face}.|calm+3 did:GAPCORN",NULL } },
    { "PIN1","There's one in your barn","Crows",WHENDEED+DEEDPIGEONS,0,0,
        "Millions of passenger pigeons flew over town for two days. One stayed behind, and it's sitting on your {plow/hat/ladder}. @ says there used to be more of them. # says there'll always be plenty.", {
        "Keep it|It talks to itself at night. You like the company.|calm+3 a+4 b-2 did:ONEBIRD >PIN2:9",
        "Let it go after the others|It went the right way. You watched until it was a dot, and then you watched the dot.|calm+6 a+3 did:ONEBIRD",NULL } },
    { "PIN2","It's the last one","Crows",WHENNEVER,0,0,
        "Hunters shot nearly all the passenger pigeons. A man from a museum came to see yours, and says it's the last one in the world. It's been ~y years. It's sitting on @, eating his notes.", {
        "Tell him it's staying here|He understood. It lived nine more years, and the whole town came to say goodbye.|town+5 near+3 a+5 calm+2 did:LASTBIRD",
        "Ask what it was like when there were millions|\"You were there,\" he said. You were. You'd looked up for a minute, and then gone in for lunch.|calm-4 learn+6 did:LASTBIRD",NULL } },
    { "HOP1","What the grasshoppers left","Grasshoppers",WHENDEED+DEEDHOPPERS,0,0,
        "Grasshoppers ate everything: the corn, the fence, and #'s green shirt while # had it on. There's no food for the winter. But there are a lot of grasshoppers.", {
        "Fry some|50c|It's not bad. It's mostly crunch. @'s selling them in a cone.|town+5 cash+6 calm+4 did:CRUNCH|They're awful. You all ate them anyway.|town+4 calm-2 did:CRUNCH",
        "Share out what's in your cellar|It was just enough to get everybody through, and nobody can work out how.|harvest-4 town+10 near+1 calm+5 did:ENOUGH",
        "Sell your chickens to ~o, $1|They'd eaten so many grasshoppers that one needed its own wagon.|pay money+9 near+2 did:CRUNCH" } },
    { "PRA1","Forty rabbits","In the woods",WHENDEED+DEEDPRAIRIE,0,0,
        "When the prairie burned, forty rabbits ran into @'s house to hide, and they never left. Now there are two hundred. They're in {the bed/the stove/every drawer}.", {
        "Open the door|One went out, and then all of them did, like somebody pulling a rug.|a+3 calm+4 b+2 did:RUG",
        "Give everybody in town a rabbit|There's one in every house now. It's called Forty, all of them are.|town+5 a+5 calm+2 did:FORTY",NULL } },
    { "WEN1","A letter from where @ went","The letter with no",WHENDEED+DEEDWENTTO,0,0,
        "@ moved away, and a letter came. @ is doing well and says so nine times, so probably isn't. # read it out loud at the store, and everybody got quiet.", {
        "Get the whole town to write back|It took two days. Even a horse signed it.|town+4 near+3 calm+3 did:HOOFPRINT",
        "Go and see|You got there, and @ was at the gate already. \"I had a feeling,\" said @. You had one too.|near+4 calm+8 money-2 did:HOOFPRINT",NULL } },
    { "OPN1","Opening day at %","New at the General Store",WHENDEED+DEEDOPENED,0,0,
        "It's opening day at %. There's cake and a ribbon. @ has been up since three in the morning, moving one jar a bit to the left. People are standing outside, and nobody wants to go in first.", {
        "Buy the first thing, $1|The money's in a frame on the wall now.|pay shop+5 a+7 did:FIRSTSALE >OPN2:3",
        "Send # in|# only went in for the cake, and came out with a job there.|shop+3 a+3 b+3 did:FIRSTSALE >OPN2:3",
        "Bite through the ribbon|There weren't any scissors. Everybody cheered.|town+4 a+5 calm+3 did:FIRSTSALE" } },
    { "OPN2","There's another one across the road","Fad",WHENNEVER,0,0,
        "# opened a shop right across from @'s, and it sells all the same things for a penny less. So @ went down a penny, and then # did. Now they're both paying people to take things.", {
        "Let them, and go shopping|You got a ~t, a hat, and forty cents.|money+4 shop-4 cashb-4 >OPN2B:1",
        "Lock them in one shop until they agree|They came out with one shop, one sign, and one price.|share ab+30 town+3 did:PENNYWAR",NULL } },
    { "OPN2B","They've run out of pennies","The money comes back",WHENNEVER,0,0,
        "@ and # kept cutting prices to beat each other, and now they're both out of money. They're sitting on the step between their empty shops.", {
        "Lend them $4 to start one shop together|It's called \"The Penny\". Nothing in it costs a penny.|pay shop+10 cashb+4 ab+25 a+5 b+5 did:PENNYWAR",
        "Sit with them|\"Was it the cake?\" said @. # thinks it was the cake.|a+4 b+4 ab+15 calm+2 did:PENNYWAR",NULL } },
    { "STP1","A steeple's gone up","church roof",WHENDEED+DEEDSTEEPLE,0,0,
        "@ climbed up the new church steeple to put the last piece on, and then looked down. That was yesterday. @ is still up there and too scared to move. # has been sending up soup.", {
        "Go up and get @|50g|You both looked at the view for a while, and then you climbed down together.|a+9 calm+7 town+3 did:POINTY|Now there are two of you stuck up there. # sent more soup.|a+6 calm+2 did:POINTY",
        "Yell that lunch is ready|@ came down very fast.|a-1 town+4 calm+3 did:POINTY",NULL } },
    { "PAP1","Nobody can find the paper","The newspaper came",WHENDEED+DEEDPAPER,0,0,
        "@ changed the name of the newspaper, and now nobody knows it's the same one, so nobody's buying it. @ is standing at the pump, yelling the news instead.", {
        "Yell the news with @|By noon it's how everybody got it. They've sold the press. They've bought it back.|a+5 town+4 calm+4 did:SHOUT",
        "Buy one, $1|It said you were buying it. It's very up to date.|pay a+4 cash+3 calm+2 did:SHOUT",NULL } },
    { "LEF1","She's got a house in ~o","A letter you",WHENDEED+DEEDLEFTYOU,0,0,
        "Your wife left you, and she's got a house in ~o now. @ saw her there, and she was laughing. You've been fixing the same gate for a month. # brought you a stew, and said you can eat it or throw it.", {
        "Throw it|It was a good stew. # said that's what it was for.|b+4 calm+10 did:STEWWALL",
        "Eat it|You had two bowls, and slept. The gate had been fixed for weeks.|b+6 calm+9 did:STEWWALL",
        "Write to her about the clock|\"It was always five minutes slow,\" she wrote back. \"I liked that about it.\"|calm+7 near+1 did:CLOCKLETTER" } }
};
/* End comma spacing override */

/* ═══ the stories, part 9 ═══════════════════════════════════════════════ */

/* stories, see tales.c for how to read one */
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_step tale_book9[]={
    { "GBAND1","There's a tuba in the river","Down the river",WHENGERMAN,0,0,
        "@ was leading the brass band down the street, walking backward, and walked right off the bridge. The band is still playing without a tuba. @ is standing in the river and won't get out until somebody finds it.", {
        "Dive for it|50f|You got it. There's a catfish living in it, and they play it that way now.|a+6 town+4 did:CATTUBA >GBAND2:3|You found a boot, and then another boot. The tuba's gone down the river.|a+2 calm+3 did:CATTUBA",
        "Sing the tuba part yourself|45m|\"Oom, oom,\" you went, all the way through. Nobody could tell the difference. @ cried.|a+5 town+5 calm+3 did:CATTUBA >GBAND2:3|Everybody could tell. They clapped anyway.|town+2 a+2 calm+4",NULL } },
    { "GBAND2","The other town has a better band","The ball game",WHENNEVER,0,0,
        "~o's band has uniforms, and they can read music. They're coming to play here on Saturday, to show off. @ has had your band practicing till two every night, and # lost the triangle.", {
        "Tell the band to play louder than them|They played louder back. Then somehow both bands were playing the same song, and even the cows came to listen.|town+7 near+4 calm+6 did:COWBAND",
        "Put sausage in their horns|60c|Not one note came out. Then everybody gave up and had lunch together, out of the horns.|town+4 near-2 a+4 calm+5 did:COWBAND|They played with the sausage in, and it sounded better. They do it that way now.|near+3 a-1 did:COWBAND",NULL } },
    { "GCLOCK1","The clock that swears","The heirloom",WHENGERMAN,1840,0,
        "@ carved a big wooden clock. Every hour a bird pops out and says a word, and it isn't \"cuckoo\". It's German, and @ won't say what it means. The preacher does speak German, and he's gone pink.", {
        "Buy one, $3|It wakes you up at night, but you've learned a lot of German.|pay a+4 cash+6 calm+2 learn+4 did:BIRDWORD >GCLOCK2:2",
        "Ask @ what the word means|\"It's what my father said when he hit his thumb,\" said @.|a+4 calm+5 did:BIRDWORD",NULL } },
    { "GCLOCK2","The clocks all struck thirteen","Somebody's still here",WHENNEVER,0,0,
        "Everybody bought one of @'s swearing clocks. Last night, at midnight, all of them struck thirteen times at once, and the birds came out and didn't go back in. @ says they aren't built to do that.", {
        "Talk to your bird|It said your name. Then it went back in, and it's been polite since.|calm-3 a+3 learn+5 did:THIRTEEN",
        "Bring all the clocks to @|@ sat up with them all night. In the morning they all said \"cuckoo\", and looked sorry.|a+5 town+4 did:THIRTEEN",NULL } },
    { "FTRAP1","An old trapper came home","Home from the war",WHENFRENCH,0,1850,
        "An old man walked out of the woods with a canoe on his head. He's been trapping furs out there for thirty years. He's somebody's grandfather, but he forgot whose. @ says he's @'s. # says he's #'s.", {
        "Let him choose|He picked both. He lives a week with @ and a week with #, and they have to talk to each other now.|ab+30 town+4 did:CANOE >FTRAP2:2",
        "Ask what's out there|45w|He carved you a map in your table with a knife. It's a very good map.|learn+8 calm+5 near+2 did:CANOE >FTRAP2:2|\"Trees,\" he said.|calm+4 did:CANOE >FTRAP2:2",NULL } },
    { "FTRAP2","The old trapper is leaving","On the road",WHENNEVER,0,0,
        "The old trapper lived with @ and # for ~y years, but he never got used to houses. He slept on the roof. Now he's going back to the woods, and there's room for one more in his canoe. @ can't decide.", {
        "Tell @ to go with him|@ went. They came back at Christmas with a pile of furs and the same mustache.|a+5 cash+12 near+2 did:BACKEND",
        "Go along yourself, for a day|He sang the whole way down the river. You know all the words now, and not what a single one means.|calm+12 learn+5 did:BACKEND",
        "Say goodbye|He tipped the canoe at you. @ watched the river for a long time.|calm+3 a+4 did:BACKEND" } },
    { "FCHEESE1","@'s cheese is out of control","Something in the corn",WHENFRENCH,0,0,
        "@ left a cheese in the cellar too long. It's grown, it's eaten through the shelf, and you can smell it from the road. People cross the street to stay away from it.", {
        "Taste it|65c|It's the best thing you've ever eaten. You couldn't smell anything else until June.|a+5 cash+7 calm+6 did:CHEESE >FCHEESE2:3|You fainted. \"It takes some people that way,\" said @, very proud.|a+3 calm-2 hurtyou+5 did:CHEESE >FCHEESE2:3",
        "Bury it|It grew back up out of the ground by Tuesday.|calm-2 town+2 did:CHEESE >FCHEESE2:2",NULL } },
    { "FCHEESE2","A famous cheese","Fad",WHENNEVER,0,0,
        "A cheese expert came all the way from Paris to buy @'s smelly cheese. He says it's the best in the world and wants the recipe. @ doesn't have one. The cheese fell off the shelf once into #'s boots, and it's been like that since.", {
        "Give him #'s boots|He put the boots in a museum and paid well for them. @ makes nine cheeses a year now, all in boots.|cash+20 cashb+6 a+5 near+3 did:BOOTCHEESE",
        "Tell him it's the air here|He bought a jar of the air. He says he'll be back for more.|cash+9 money+3 calm+4 did:BOOTCHEESE",NULL } },
    { "ILEP1","@ caught a leprechaun","A thing with a name",WHENIRISH,0,0,
        "@ has something under a bucket and says it's a leprechaun. If you catch one, he has to give you his gold. # says it's a frog. Whatever it is, it's swearing, and there's pipe smoke coming out.", {
        "Lift the bucket and look|There's a frog under it, and a very small pipe, and the pipe's lit.|calm+5 a+2 did:SMALLMAN",
        "Offer to let him go for gold|50t|In the morning there were nine coins on your step, and a small, rude note.|money+9 calm+3 a+2 did:SMALLMAN >ILEP2:3|He sold you your own fence. You've got a paper that says so.|money-2 calm+3 did:SMALLMAN >ILEP2:3",
        "Sit on the bucket|You could feel him tickling you through the bucket. When you looked, he was gone. His pipe wasn't.|calm+4 a+1 >ILEP2:3" } },
    { "ILEP2","He wants his pipe back","Something in the corn",WHENNEVER,0,0,
        "The leprechaun @ caught got away, but he left his tiny pipe. It's still lit, ~y years later. Now something's knocking very low on your door, and your milk's turned green. @ says to give it back, and never say thank you to one.", {
        "Hand it over|You gave it back and didn't say thank you. The milk's fine again, and so is the corn.|calm+4 harvest+4 a+3 did:PIPE",
        "Give it back and say thank you|You couldn't stop hopping until Sunday. The whole town came to watch.|calm+2 harvest-1 town+3 did:PIPE",NULL } },
    { "IPOT1","Nineteen hungry cousins","Hat in hand",WHENIRISH,1846,1875,
        "There's no food in Ireland, because the potatoes rotted. So nineteen of @'s family just got off the boat, and they're all sleeping at @'s, in two beds. One of them's staring at your potato field.", {
        "Give them a row of potatoes|They ate the whole pot before anybody talked. Then the smallest girl said \"~g\". It was her first word here.|harvest-3 town+6 a+9 calm+7 did:ROW >IPOT2:6",
        "Hire four of them, $2|You've never seen a field dug that fast. They sang the whole time.|pay harvest+7 a+6 did:ROW >IPOT2:6",
        "Say you've got nothing to spare|@ looked at your field. \"It's a lot of nothing,\" said @, and went home.|a-7 calm-8 town-3" } },
    { "IPOT2","The girl with the potatoes","Visitors at the crossing",WHENNEVER,0,0,
        "~y years ago nineteen of @'s hungry cousins came from Ireland, and you fed them. The smallest girl is grown up now. She's at your gate with a sack of forty-one potatoes. \"I counted what we ate,\" she said. \"I'm paying you back.\"", {
        "Keep one, to remember it|It's on your windowsill. She laughs every time she goes by and sees it.|calm+9 a+6 town+3 did:FORTYONE",
        "Cook them all and invite everybody|She told the whole table about it. You had to go and look at the stove for a while.|calm+12 town+6 a+6 did:FORTYONE",NULL } },
    { "PDUCK1","There's a duck in the soup, alive","Something in the corn",WHENPOLISH,0,0,
        "@ is making duck soup, the old way, for {Easter/a wedding/Sunday}. But @ couldn't kill the duck. So it's alive, and it's swimming around in the pot. # has been waiting to eat since noon.", {
        "Eat the soup around the duck|You all ate very politely, and the duck watched. It has a name now. Nobody's ever going to eat it.|a+5 ab+15 calm+5 did:DUCKSOUP >PDUCK2:2",
        "Catch the duck|45f|You chased it nine times around the house and fell in the soup. @ is keeping the duck.|a+3 calm+6 did:DUCKSOUP|It flew up on the roof with #'s hat. @ is keeping it, if it comes down.|b-1 a+3 calm+4 did:DUCKSOUP >PDUCK2:2",NULL } },
    { "PDUCK2","A wedding for a duck","The wedding",WHENNEVER,0,0,
        "@'s pet duck, the one from the soup, is getting married to #'s duck. @ is doing it properly, with a priest and a cake. Fourteen aunts came over from Poland for it, and nobody told them it's a duck.", {
        "Go along with it|The aunts cried. They said it was a lovely wedding and a very short groom.|a+5 town+6 calm+6 did:DUCKWED",
        "Tell the aunts it's a duck|\"We know,\" they said. \"It's our third one.\"|calm+7 a+3 did:DUCKWED",NULL } },
    { "PSALT1","@ misses the salt mine","Buried Treasure",WHENPOLISH,0,0,
        "Back in Poland, @ dug salt, and on Sundays carved a whole church down in the mine. @ misses it. There's no salt here, just clay, and @ has been looking down your well for days.", {
        "Let @ carve in your well|50w|There's a little church in the wall of your well now, nine feet wide. People come to see it, and the water still tastes fine.|a+8 town+5 calm+6 harvest+2 did:WELLCHURCH|There's a little church in your well now. There isn't any water in it anymore.|a+7 town+4 harvest-3 did:WELLCHURCH",
        "Dig @ a hole to carve in, and bring candles|@ carved saints all over the walls. At night it's all lit up, and people come down and stand there.|a+6 calm+9 did:WELLCHURCH",NULL } },
    { "NSAUNA1","@'s hot little house","Heat Wave",WHENNORDIC,0,0,
        "@ built a sauna. People sit in it till they can't stand it, hit each other with branches, and run out and lie in the snow. # has never seen one, thinks they're all dying, and is running for the doctor.", {
        "Go in and try it|You came out bright red, lay down in the snow, and never felt so good in your life.|a+5 calm+14 town+2 did:HOTBOX >NSAUNA2:2",
        "Go after # and explain|# had already run back and gone in to save them. # is still in there, and wants more wood on the fire.|b+4 ab+25 calm+3 did:HOTBOX >NSAUNA2:2",NULL } },
    { "NSAUNA2","A peace talk in the sauna","mayor",WHENNEVER,0,0,
        "Your town and ~o have fought for years over who owns the creek. @ says to hold the meeting in the sauna, because nobody can stay mad in there, or keep a hat on.", {
        "Hold the meeting in there|It took nine minutes. Both towns share the creek now, and everybody went for a swim in it.|near+7 town+5 calm+4 did:HOTPEACE",
        "Make it hotter until they agree|There was a lot of yelling, and then they signed it. They'd have signed anything.|near+5 calm+4 did:HOTPEACE",NULL } },
    { "NRUNE1","Old writing on a rock","Meteorite",WHENNORDIC,1870,0,
        "@ dug up a rock with Viking letters on it. If it's real, Vikings were here hundreds of years before anybody. # says @ carved it last week and still has rock dust in the beard.", {
        "Tell everybody it's real|One professor came to say it's fake, and another came to say he's a fool. They both live at the tavern now, and spend money.|town+4 near+4 cash+5 did:RUNE >NRUNE2:4",
        "Ask @, in private, if it's fake|@ looked at the rock for a while. \"Well, somebody carved it,\" said @.|a+5 calm+5 did:RUNE",
        "Ask what the last line says|It says \"bring fish\". You both agreed that sounds real.|calm+5 learn+3 did:RUNE >NRUNE2:4" } },
    { "NRUNE2","A ship in the hill","Snag",WHENNEVER,0,0,
        "A storm blew down a big tree, and there's the front of a Viking ship sticking out of the dirt under it. So maybe @'s rock was real after all. # is buying @ drinks to say sorry. @ looks as surprised as anybody.", {
        "Dig it out|45w|It's a whole ship, and there's a small shoe in it. Everybody took their hats off. People come from all over to see it.|town+7 near+5 a+6 calm+6 did:HILLSHIP|It fell to dust as soon as the air got to it. But forty people saw it.|town+4 calm+4 did:HILLSHIP",
        "Cover it up again|Only you, @ and # know what's under that hill. You say good morning to it.|calm+8 a+5 b+5 did:HILLSHIP",NULL } },
    { "EGHOST1","@ is a lord","Letter",WHENENGLISH,0,0,
        "A letter came from England. A rich uncle died, and now @ is a lord, with a castle. The castle has {no roof/water in it/nine aunts in it}, and it's deep in debt. # keeps bowing to @ and can't stop.", {
        "Bow too|@ hated it. \"I came here to get away from bowing,\" said @, and went back to fixing the wagon.|a+3 town+3 calm+3 did:LORD",
        "Tell @ to sell the castle|@ sold it and gave you some of the money, and also an old suit of armor. It's in your barn. You think it moves.|cash+15 money+4 calm-1 did:LORD >EGHOST2:3",NULL } },
    { "EGHOST2","The armor is moving","Haunted Barn",WHENNEVER,0,0,
        "You keep the suit of armor from @'s castle in your barn. Every morning it's standing somewhere else, and there's jam missing from your kitchen. There are crumbs in the helmet. \"That'll be my uncle,\" said @.", {
        "Leave it some tea and talk to it|The tea was gone in the morning. You tell it about your day now. It nods.|calm+8 a+3 did:JAM",
        "Put it in the corn as a scarecrow|There hasn't been a crow since. There hasn't been a visitor, either.|harvest+6 town-1 did:JAM",NULL } },
    { "NCORN1","Seeds from @'s grandmother","The heirloom",WHENNATIVE,0,0,
        "@'s grandmother has corn seeds older than the state, {blue/red/black} ones. She'll share them, but only with somebody who learns the story that goes with them first. It's a long one.", {
        "Learn the story|55t|It took all winter. It has a flood in it, and a very funny dog. She gave you a handful of seeds, and they came up strong.|a+8 harvest+6 learn+6 calm+4 did:SEEDSTORY >NCORN2:5|You keep telling the part with the dog wrong. She laughs till she has to sit down. She says come back next year.|a+7 calm+7 did:SEEDSTORY >NCORN2:5",
        "Write the story down for her|She checked every page, and made you put the dog back in. It's kept with the seeds now.|a+6 town+3 learn+5 did:SEEDSTORY >NCORN2:5",NULL } },
    { "NCORN2","Only the old corn came up","Dry Creek",WHENNEVER,0,0,
        "It's a terrible year, and everybody's corn died. All but the patch @'s family planted from grandmother's old seeds. She said it would. @ asks what you'd do with it.", {
        "Share the corn with the town|Everybody who got some had to learn the story first. The whole town ate, and most of them tell it wrong.|town+9 harvest+5 near+3 a+7 calm+5 did:BLUEROW",
        "Save it all for seed|It was a hungry winter. But nine families have the old corn growing now, and it won't die out.|harvest+2 town+4 a+9 learn+4 did:BLUEROW",NULL } },
    { "NSTAR1","@ tells about the stars","You had an idea",WHENNATIVE,0,0,
        "Everybody's up on ~l in blankets tonight, and @ is telling the old stories about the stars: the bear, the fisher, and the ones who danced too long. In the middle of one, a star fell.", {
        "Ask @ if that means something|\"That one was in the story,\" said @. You lay awake thinking about it. It was a good kind of awake.|a+6 calm+9 learn+5 did:FELLSTAR",
        "Tell a star story of your own|You only know one, from your grandfather. @ liked it so much that @ tells it now, right after the bear.|a+8 town+3 calm+9 did:FELLSTAR",NULL } },
    { "BALL1","A balloon's coming down","Barnstormer",WHENFARM,1840,0,
        "A hot air balloon is about to land on your {barn/corn/washing}. There's a man in it, and a sheep. He's shouting. @ thinks it's \"MOVE\". # thinks it's \"GOOD AFTERNOON\".", {
        "Catch the rope|50f|You held on and got him down safely. He gave you the sheep.|harvest+2 town+5 calm+6 near+1 did:BALLOON >BALL2:1|It dragged you a mile and a half before it stopped.|hurtyou+6 calm+7 town+4 did:BALLOON >BALL2:1",
        "Wave and shout good afternoon|That's what he was shouting. He waved back, and crashed through your barn.|town+3 calm+4 a+2 did:BALLOON >BALL2:1",NULL } },
    { "BALL2","The balloon can take one person","On the road",WHENNEVER,0,0,
        "The balloon man patched it up and he's ready to leave. He has room for one more. @ has been standing in the basket since four in the morning, hoping.", {
        "Go up yourself|You saw your whole farm from up there. It's so small. You could see the paths you've worn into the grass.|calm+18 learn+6 did:UPTHERE",
        "Let @ go|@ came back by train a week later. \"The world's round,\" said @, and hasn't stopped smiling.|a+9 town+3 calm+3 did:UPTHERE",
        "Give him back the sheep|She climbed right in. She's done this before.|calm+4 near+2 did:UPTHERE" } },
    { "CREWG1","Your workers say there's a ghost","Bunkhouse",WHENCREW,0,0,
        "Something in the bunkhouse folds their shirts at night and polishes their boots. They've all moved their beds to one end, and nobody's sleeping. They want you to do something.", {
        "Spend a night in there|Something tucked you in. When you woke up your boots were shined. You told them it's a nice ghost, and they went back to sleep.|morale+8 calm+7 did:BUNKGHOST",
        "Leave it $1 for its trouble|In the morning the dollar was in a neat pile and the {roof/pump/plow} was fixed. The workers have stopped being scared.|pay harvest+5 morale+4 did:BUNKGHOST",NULL } },
    { "CREWS1","Your workers put on a play about you","Union",WHENCREW,0,0,
        "It's called \"{The Boss's Boots/More Beans/No, It Isn't Raining}\". @ is playing you, with a pillow for a belly and your walk. The whole town bought tickets.", {
        "Sit in the front row and laugh|You laughed harder than anybody. The workers like you a lot better now, and you've noticed how you walk.|morale+10 town+6 calm+7 did:BOSSPLAY",
        "Get on the stage and play yourself|45m|It was the best part of the show. They said you were a little too much like you.|morale+7 town+5 calm+8 did:BOSSPLAY|They booed you, and cheered for @.|morale+6 town+3 calm+2 did:BOSSPLAY",
        "Shut it down|They put it on in ~o instead, and it ran for a month. Your workers are mad, and now two towns have seen it.|morale-9 town-5 near+2 did:BOSSPLAY" } },
    { "WFLY1","~i went out at night","Running away to sea",WHENWIFE,0,0,
        "You woke up and your wife was gone. She left a note, \"back later\", and took your {good boots/ladder/lantern}. @ saw her run by, laughing. It's the third night in a row.", {
        "Follow her tracks|55w|She was up on ~l in the dark, watching a fox with her babies. She'd wanted to be sure before she showed you. You watched them together till morning.|trust+2 calm+10 did:FOXHILL|You got lost in the dark. She found you on her way home. She'd been watching a family of foxes.|trust+1 calm+6 did:FOXHILL",
        "Go back to bed and wait|She came in with leaves in her hair and wouldn't say where she'd been. She was in a good mood for nine days.|trust+1 calm+4",
        "Ask @ what's so funny|\"You went by after her last night with a bucket on your head,\" said @. You'd walked in your sleep.|a+3 calm+3 trust+1" } },
    { "WVOTE1","~i wants women to vote","vote",WHENWIFE,1848,1917,
        "Your wife is standing on a crate by the pump, giving a speech. She says women should get to vote. @ is throwing cabbages at her. She's seen you in the crowd.", {
        "Get up on the crate with her|You don't remember a word you said, but she does. Half the town is mad at you, and she isn't.|trust+2 town-1 calm+6 a+2 did:CRATE >WVOTE2:3",
        "Catch the cabbages|You caught eleven. She finished her speech, and you ate cabbage till Friday.|trust+2 calm+5 harvest+1 did:CRATE >WVOTE2:3",
        "Pretend you don't know her|She saw you do it. It was a long, quiet walk home.|trust-2 calm-6 did:CRATE >WVOTE2:3" } },
    { "WVOTE2","~i got arrested for voting","Women Vote",WHENNEVER,0,0,
        "Women aren't allowed to vote. Your wife did it anyway, {wearing your hat/wearing a fake mustache/under her own name}. Now the sheriff's at the door, very sorry about it. It's jail or a $2 fine.", {
        "Pay the $2 fine|She's mad at you. She wanted to go to jail, so people would hear about it.|pay town+1 trust-1 did:SHEVOTED",
        "Let her go to jail, like she wants|She got the whole jail singing. It was in the paper. They let her out by supper to make it stop.|trust+2 town+5 calm+3 did:SHEVOTED",
        "Say it was you who voted twice|He looked at your mustache and at hers. \"Hers is better,\" he said, and went home.|town+3 trust+1 calm+7 did:SHEVOTED" } },
    { "JTEL1","~j took the clock apart","School",WHENKIDS,0,0,
        "Your clock ran slow, so ~j took it apart to see why. It's all over the floor in rows, and there are nine pieces left over. @ says that kid could fix anything, or break it.", {
        "Let ~j fix up the plow|60d|The plow does two rows at once now. Nobody knows how. It's loud.|harvest+8 calm+3 did:TINKER >JTEL2:5|You don't have a plow anymore. You have a very good chair.|harvest-2 calm+5 did:TINKER >JTEL2:5",
        "Say put it back|It works, but it runs backward. You get up earlier every day.|calm+2 harvest+1 did:TINKER",
        "Help ~j put it back together|You got it going by midnight, the two of you. It's four minutes off, and neither of you wants to fix that.|calm+10 did:TINKER >JTEL2:5" } },
    { "JTEL2","~j built a telegraph","Radio",WHENNEVER,1845,0,
        "~j ran a wire along the fence posts to @'s house, and it clicks out messages. So far it's said \"{HELLO/COW IS OUT/WHAT IS FOR SUPPER}\". @ hits it when it does that. ~j wants to run one to ~o.", {
        "Pay for the wire, $4|Now you hear the price of corn in ~o before anybody else in town does. You sold at just the right time.|pay money+10 near+5 harvest+2 did:WIRE",
        "Send @ a message|You clicked \"good night\". It was quiet a while. Then it clicked back \"good night\".|calm+9 a+4 did:WIRE",NULL } },
    { "JFR1","~j has an invisible friend","Something in the corn",WHENKIDS,0,0,
        "~j has a friend nobody else can see, called {Mister Tub/Nine/the Colonel}, and wants a plate for him at supper. You'd laugh, but the dog is sitting by the empty chair, and something is petting him.", {
        "Set a plate and pass the peas|You looked away for a second, and the peas were gone. \"He says thank you,\" said ~j.|calm+3 did:TUB >JFR2:9",
        "Ask the friend about the harvest|~j listened to the chair. \"He says dig a ditch by Thursday.\" You did. It poured on Friday, and your corn was the only corn that didn't drown.|harvest+7 calm+2 did:TUB >JFR2:9",NULL } },
    { "JFR2","The empty chair","Somebody's still here",WHENNEVER,0,0,
        "~j is too old for invisible friends now. It's been ~y years. But tonight ~j pulled out the old empty chair without thinking, and the dog went and sat next to it, wagging.", {
        "Set a plate for him again|Nobody said a word about it. By the end of supper the peas were gone.|calm+10 did:TUBCHAIR",
        "Push the chair back in|In the morning it was pulled out again, and somebody had wiped it clean.|calm+4 did:TUBCHAIR",NULL } },
    { "TWGHOST1","A customer from a burned town","The empty town",WHENTOWN,0,0,
        "A man bought flour from @ and said he lives in Paradise Flats. That town burned down {in 1790/before anybody here was born/a hundred years ago}, and everybody in it died. He left without his change, and # ran after him with it.", {
        "Go after #|55w|You found # in an empty field at midnight, dancing in the street of a town that wasn't there. You grabbed #'s coat, and the town went out like a lamp.|b+9 calm-3 near+1 did:FLATS >TWGHOST2:9|You met # walking home. # had a flower on that doesn't grow around here, and wouldn't talk about it.|b+3 calm+2 did:FLATS >TWGHOST2:9",
        "Look at the money he paid with|It's warm, and the man on it was never president. @ let you keep it.|money+4 calm-1 did:FLATS",NULL } },
    { "TWGHOST2","# wants to go back to the ghosts","The empty town",WHENNEVER,0,0,
        "~y years ago # danced one night in the ghost town. # is old now, and says there was a girl there who saved a dance. It comes back one night a year, and that's tonight.", {
        "Walk # to the edge of the field|# went on without you. You heard a fiddle, and saw a light, and then it was just a field. Nobody ever saw # again.|calm+6 b+6 dies did:LASTDANCE",
        "Talk # out of going|You sat in the road together until the music stopped. \"It was a very good dance,\" said #, and came home.|b+4 calm+2 did:LASTDANCE",
        "Dance with # here instead|You could just hear the fiddle from the road, and it was enough. # went home happy.|b+9 calm+11 did:LASTDANCE" } },
    { "TWBRI1","The bridge that doesn't meet","Bridge Out",WHENTOWN,0,0,
        "Your town and ~o each built half of a bridge. Somebody measured wrong, and {the halves don't meet/one half is a foot higher/there's a gap in the middle}. @ stands on the end of your half every day and yells at the man on theirs.", {
        "Put a plank across|Everybody walks over the plank. It works fine. Nobody's going to fix the bridge now.|near+6 town+5 did:PLANK",
        "Jump the gap|50f|You made it, and both towns cheered. There's a yearly holiday for it now.|town+6 near+5 calm+7 did:PLANK|You missed, and fell in the river. Both towns cheered anyway.|town+5 near+6 calm+4 hurtyou+4 did:PLANK",NULL } },
    { "FORT1","A woman reads hands for a ~f","Fortune Teller",WHENANY,0,0,
        "A woman with a tent reads people's hands, and you pay her in ~f. She told @ to look under the stairs for something lucky, and @ has torn up the whole staircase. Now she's reading yours.", {
        "Ask her what she sees|\"The best part of your life hasn't happened yet,\" she said, and wouldn't take the ~f.|calm+12 a+2 did:HANDS >FORT2:7",
        "Read hers|60t|You said there's somebody she misses. She went quiet, held your hand, and closed the tent early.|calm+4 learn+4 near+1 did:HANDS >FORT2:7|You said she'd go on a long journey. \"I live in a wagon,\" she said.|calm+3 did:HANDS",NULL } },
    { "FORT2","The fortune came true","The money comes back",WHENNEVER,0,0,
        "~y years ago a woman with a tent read @'s hand and said there was luck under the stairs. @ just found {a gold ring/a bag of coins/a love letter from #} there. Now her tent is back in town.", {
        "Ask her how she does it|\"I make it all up,\" she said. \"I tell people the thing they're hoping for. Then they go and look for it.\"|calm+14 learn+6 did:TENT",
        "Send # in to have a reading|# came out, went straight across the road, and told @ something # had been scared to say for years. They're friends now.|ab+40 b+4 did:TENT",NULL } },
    { "STAT1","Somebody ordered a cannon","Army Supply",WHENANY,1815,0,
        "A cannon came by mail, and now it sits in the middle of town. @ ordered it, for {the Fourth of July/how it looks/the next town over, just in case}. # looked down the barrel. It might be loaded. Nobody can tell.", {
        "Fire it and see|50g|It was loaded. The ball went through nine sheds and landed in a pond. Nobody was hurt, and it's all anybody talks about.|town+6 near-3 calm+8 did:CANNON >STAT2:4|It wasn't loaded. A family of owls lived in it, and they came out furious.|town+4 calm+4 did:CANNON >STAT2:4",
        "Plant flowers in it|They're the best flowers in the county. People still duck when they walk past.|town+5 calm+3 did:CANNON >STAT2:4",NULL } },
    { "STAT2","The army wants its cannon back","quartermaster",WHENNEVER,0,0,
        "An army captain says the cannon was sent here by mistake ~y years ago. His fort got the bandstand your town ordered. @ is sitting on the cannon so he can't take it, and # is chained to the wheel.", {
        "Offer to trade it for the bandstand|It turns out the soldiers love their bandstand and don't want to trade. The captain went home without the cannon.|town+7 a+3 b+3 calm+3 did:BANDSTAND",
        "Say he can have @ instead|The army took @. @ likes it there and outranks the captain now. You kept the cannon.|town+4 near+3 leaves did:BANDSTAND",NULL } },
    { "MEDSH1","The doctor's shocking cure","Snake Oil",WHENDOCTOR,1885,0,
        "@ the doctor bought a machine that gives people electric shocks. He says it cures everything. # went first, and now # {can't let go of the ~n/tastes blue/has hair pointing straight up}. There's a line around the block.", {
        "Get in the line and try it|55d|It hurt, and then your bad knee stopped hurting. Now the other knee does. You can also hear the telegraph.|calm+6 cash+7 learn+3 did:LIGHTNING|All your hair stood up and stayed up. Somebody said it suits you.|hurtyou+5 cash+6 town+4 calm+4 did:LIGHTNING",
        "Unplug the machine|\"Oh, thank God,\" said #, and lay down. \"I didn't want to be rude and ask him to stop.\"|b+6 a-1 town+3 did:LIGHTNING",NULL } },
    { "PERF1","The perfect day","Long Warm Fall",WHENOLD,0,0,
        "@ is old, and remembers one perfect morning from sixty years ago. @ wants to feel it once more, so @ got the whole town up at five and told everybody where to stand and who to be. # has to play @'s {mother/horse/late wife}.", {
        "Do what @ says|You played a neighbor named Pete, standing by a gate. The sun came up over ~l just like it did back then. Nobody made a sound. \"There,\" said @. \"That's it.\"|a+10 town+5 calm+12 did:PETE",
        "Bake the bread they had that morning|55c|You baked it the old way, and one bite took @ right back sixty years. It wasn't the sunrise. It was the bread.|a+11 town+4 calm+8 did:PETE|Your bread came out wrong. \"My wife couldn't bake either,\" said @, very happy. So it was perfect after all.|a+10 calm+8 did:PETE",NULL } },
    { "QUIL1","A quilt with a mistake in it","The heirloom",WHENANY,0,0,
        "The women in town sewed a quilt together, one square each. It's done, and one square in the middle is {sewn in upside down/got a word stitched on it/just a piece of somebody's shirt}. Nobody will say who made it. @ is staring at a needle and has gone red.", {
        "Say it's the best square|Everybody agreed so fast that it was @'s, @ cried. Now every quilt here gets one square wrong on purpose.|a+8 town+5 calm+3 did:SQUARE",
        "Look closer at the square|45t|There's tiny stitching on it. It says \"SORRY\". It was @'s way of saying it to #, over an old fight. # read it too, and went and hugged @.|ab+45 town+3 did:SQUARE|There's tiny stitching on it. It says \"SORRY\" or \"SAUSAGE\". You couldn't tell. It's nice stitching.|calm+4 a+3 did:SQUARE",NULL } },
    { "LAMP1","One street lamp too many","Riders at night",WHENANY,1820,1905,
        "@ lights the street lamps every evening. There are four. Tonight there are five, and nobody knows whose the last one is. # counted too. The fifth one is moving, and it's coming closer.", {
        "Go with @ and put it out|50g|It was a traveler with a lantern, counting your lamps because he thought he was lost. You walked him to the tavern.|a+5 calm+6 near+2 did:EXTRALAMP|You blew it out. Then you saw another one, behind you. You both walked home in the middle of the road, quite fast.|a+5 calm-4 did:EXTRALAMP",
        "Wave a lamp back at it|The light went up and down twice, like somebody tipping a hat. Then it went away. @ waves at it every night now.|a+6 calm+7 did:EXTRALAMP",NULL } }
};
/* End comma spacing override */

/* ═══ the stories, part 10 ══════════════════════════════════════════════ */

/* stories, see tales.c for how to read one */
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_step tale_book10[]={
    { "RVB1","@ wants to jump the river","Bridge Out",WHENRIVER,0,0,
        "@ built a ramp out of {church pews/a barn door/somebody's porch} and wants to go over ~e on {a horse/a very fast cow/a wheelbarrow}. # is selling tickets, and also bandages.", {
        "Help fix the ramp|50w|@ went up, over the river, and into #'s laundry. Everybody cheered.|town+4 a+5 did:RIVERJUMP|@ went up, and came down in the middle of the river.|hurt+30 a-2 did:RIVERWET >RVB2:2",
        "Buy a ticket $2|It was over in a second. You've thought about it for {a week/a month/years}.|pay calm+5 cashb+2 did:RIVERJUMP",
        "Hide the ramp|@ jumped anyway, off the roof.|a-4 hurt+20 did:RIVERWET >RVB2:3" } },
    { "RVB2","@ is building a bigger ramp","Bridge Out",WHENNEVER,0,0,
        "@ has spent ~y years building an even bigger ramp to jump the river. It's so tall that birds live on it. @ is standing at the bottom, looking up, and doesn't look well.", {
        "Say you're scared for @|\"Me too,\" said @. You both climbed up and had lunch there instead. It's a nice view.|a+6 calm+6 did:RAMPVIEW",
        "Say go for it|60s|@ flew over the river, over the trees, and landed in ~o.|near+6 a+4 did:RAMPFLY|The ramp fell over before @ got to the top. @ is fine.|a+2 calm+3 did:RAMPVIEW",NULL } },
    { "FRY1","Two owners, one ferry","Bridge Out",WHENRIVER,0,0,
        "There's a raft that takes people across ~e. @ built the raft, and # owns the rope. They're fighting over who gets the money, and the raft's stuck in the middle with {a cow/the preacher/a wedding} on it.", {
        "Cut the rope|It floated off to ~o, with everybody on it. They like it there.|a-4 b-4 near+3 did:RAFTGONE",
        "Pull it in yourself|45f|You got everybody to shore. They call you captain now.|town+5 a+3 b+3 money+3 did:RAFTCAPTAIN|You fell in. It's nice in there.|calm+3 a+2",
        "Say each of them owns one end|It works as long as nobody asks who owns the middle.|ab+25 did:RAFTEND >FRY2:3" } },
    { "FRY2","Somebody asked who owns the middle","Fence Dispute",WHENNEVER,0,0,
        "@ owns one end of the raft, and # owns the other. Now {a man with a stove/a goat/a small school} has moved into the middle, and they can't agree who gets the rent. They're sawing it in half.", {
        "Buy the middle $3|You own six feet of raft. It's the best six feet you've ever had.|pay town+3 calm+4 did:RAFTMID",
        "Make them nail it back together|They nailed it to each other's pants, too, and had to laugh.|ab+30 did:RAFTMID",
        "Let them saw it|Now there are two rafts, and they both go in circles.|ab-30 feud did:RAFTHALF" } },
    { "WHL1","The wheel's stopped","The hat mill",WHENMILLER,0,0,
        "The mill wheel's stuck. Something's alive down in there, and @ can hear it breathing. There's no flour until it comes out, and # needs a wedding cake.", {
        "Reach in|50g|You pulled out {a giant catfish/a very wet dog/a beaver}. It lives with @ now.|a+6 shop+10 did:WHEELFISH|It bit you.|hurtyou+20 a+3 did:WHEELBITE",
        "Play it a song|40m|It was a beaver. It came out to listen, and it clapped.|a+5 calm+4 shop+8 did:WHEELFISH|It went further in.|shop-5",
        "Tell # there won't be a cake|# made one out of potatoes. Everybody was very polite about it.|b+3 shop-4" } },
    { "WHL2","The strange flour","The hat mill",WHENMILLER,0,0,
        "@ found out the mill will grind anything, and it's cheaper than wheat. So far it's been {acorns/chairs/a piano}. Everybody's bread tastes strange, and # broke a tooth.", {
        "Eat some and say it's fine|You're regular now, in a way you weren't.|a+5 calm-3 >WHL3:2",
        "Tell @ it has to be wheat|\"All of it?\" said @. Business is up.|shop+12 a+2 did:JUSTWHEAT",
        "Bring your old fence to grind up|You got four sacks of fence flour back. The pigs love it.|harvest+2 a+4 did:FENCEFLOUR" } },
    { "WHL3","The doctor's asking about the bread","Health Scare",WHENNEVER,0,0,
        "People got sick from the bread, and # worked out it's because @ grinds up chairs in the mill. Now @ is on trial.", {
        "Speak up for @|45t|You said nobody ever died from eating chair. They let @ go.|a+8 town+3 did:BREADTRIAL|You ate some to prove it was safe. Everybody heard the crunch.|town-3 shop-10 did:BREADTRIAL",
        "Speak up for the sick people|@ had to give everybody real flour, all winter.|a-4 b+4 shop-8 town+4 did:BREADTRIAL",NULL } },
    { "RVF1","The monster in the river","Fishing Day",WHENRIVER,0,0,
        "There's something huge in ~e. It {ate a duck/pulls boats around}. @ has been out in a boat for days, trying to catch it with {a ham on a hook/a rope}, and won't come home.", {
        "Get in the boat with @|45g|You caught it. It pulled you both all the way to ~o and back, so you let it go. It waved.|a+7 near+3 calm+5 did:OURFISH|It got the ham, the hook and the boat.|a+4 money-2 did:FISHBOAT >RVF2:4",
        "Say it's only a log|\"Logs don't eat ducks,\" said @.|a-3 >RVF2:3",
        "Feed it|It comes when you ring the dinner bell. So does @.|calm+4 a+2 did:OURFISH" } },
    { "RVF2","Somebody wants to buy the river monster","Fishing Day",WHENNEVER,0,0,
        "People love the river monster now. It's got a name, a birthday, and a bill at the store that @ pays. A man from the circus wants to buy it, and # already shook his hand and said yes.", {
        "Show him where it lives|He looked at it, and it looked at him. He left without his hat.|town+4 a+5 did:FISHVOTE",
        "Buy it first, $5|You own a fish you've never been in the same room as.|pay a+8 town+3 did:FISHVOTE",
        "Say a deal's a deal|It wouldn't fit in the wagon, so it ate the wagon.|b-4 a-3 did:FISHWAGON" } },
    { "DIP1","The whole church is in the river","By the pond",WHENRIVER,0,0,
        "~r is baptizing people in the river on Sunday, all the way under. @ is supposed to go, and can't swim, and is too embarrassed to say so.", {
        "Stand next to @ and hold on|You held @ by the belt the whole time, and nobody noticed.|a+9 calm+4 did:HELDBELT",
        "Teach @ to swim|45f|@ learned in one afternoon, and swam all the way to ~o.|a+7 learn+0 did:SWIMMER|@ sank.|a-2 hurt+20",
        "Ask if a cup of water would do|They argued about it for hours, and nobody went in at all.|town-3 calm+3" } },
    { "RICE1","It'll hold","River Frozen",WHENRIVER,0,0,
        "~e froze over. @ drove {a wagon/a piano/nine cows} out on the ice to show # it was safe. Now it's cracking, and @ is standing very still.", {
        "Crawl out there with a rope|55f|You got @, and most of the rest. You're friends with the ice now.|a+9 town+4 did:ICEOUT|You got @. Everything else went through the ice, and hit the bridge.|a+6 bridge-20 did:ICELOST",
        "Yell at @ to throw things off|@ threw off everything heavy, and walked home.|a+3 did:ICEOUT",
        "Bet # that it breaks|You won $3. @ got out, wet, and heard about the bet.|money+3 a-5 did:ICELOST" } },
    { "HGH1","@ is moving out to ~w","Moving in",WHENHIGH,0,0,
        "@ says there are too many people in town, and is moving out to ~w to live alone. # is helping to carry things.", {
        "Help carry a chair up|You both sat up there for an hour, and didn't talk. You can see why @ likes it.|a+6 calm+9 did:MOVEDUP >HGH2:3",
        "Tell @ you'd miss them|@ put the bags down. Nobody had ever said that before. @ is staying.|a+9 did:STAYEDDOWN",
        "Ask if you can have @'s house|@ gave you the key. # didn't like that.|money+4 b-4 did:MOVEDUP >HGH2:2" } },
    { "HGH2","There's a line to see @","The new preacher",WHENNEVER,0,0,
        "@ moved out to ~w to be alone, and now people think @ is a wise old hermit. There's a line to ask @ questions. @ isn't wise, and just wants some quiet.", {
        "Ask @ something you really want to know|\"I don't know,\" said @. It was a relief to hear somebody say it.|calm+12 a+5 did:WISEONE",
        "Tell everybody that @ bites|The line got longer.|a-2 town+2 cashb+5 did:WISEONE",
        "Bring @ some soup|@ came home with you to get more, and stayed in town.|a+9 did:CAMEDOWN" } },
    { "HGH3","@ wants a straight road","Railroad",WHENHIGH,0,0,
        "The road goes around ~w. @ has a barrel of gunpowder, and wants to blow a hole through so it can go straight. # lives over there, and likes it the way it is.", {
        "Light the gunpowder|45s|There's a hole now, but it doesn't go all the way through. Bats live in it.|town+3 a+4 did:BATHOLE|It blew up the road instead.|town-6 a-2 did:BOOMROAD",
        "Turn @'s map a bit|If you hold it like that, the road's straight. @ went home happy.|a+6 b+5 did:STRAIGHT",
        "Bring # a cake|# was glad somebody came the long way.|b+8 calm+4" } },
    { "LED1","@ is mad at the spoon","Health Scare",WHENLEAD,0,0,
        "@ used to be the nicest person on the street. Now @ yells at everybody, {even spoons/even the sun}, and shakes, and has a blue line on the gums. It's lead, from the well water. Nobody knows that yet.", {
        "Go and look down @'s well|50d|There's a gray stripe of lead right across the bottom. You bring @ your water now, and @ is getting better.|a+10 lead-30 did:GRAYSEAM|It's a well, and it's wet. You didn't see anything wrong.|a+2 >LED2:3",
        "Bring @ a present|@ cried, hugged you, and then yelled at you.|a+4 >LED2:2",
        "Ask # what it is|# says it's the moon.|b+2 >LED2:2" } },
    { "LED2","@ can't hold the pen","Health Scare",WHENNEVER,0,0,
        "@ is worse. @'s hands hang down, and can't hold a pen. The cow that drinks from the same well {walks backward/keeps falling over}. # looked at the cow, and then at the well. It's the water.", {
        "Fill in the well|@ was furious for a month. Then @ picked up a pen.|a+8 lead-35 did:WELLFILLED",
        "Take @ to the hot springs, $5|The water there smells terrible and it's the best thing @ ever drank.|pay a+9 lead-45 calm+4 did:HOTWATER",
        "Help # dig @ a new well|# dug it all night, and hit # in the foot. @ is getting better.|ab+45 lead-25 cashb-2 did:WELLFILLED" } },
    { "LED3","#'s kids are slow at school","School",WHENLEAD,0,0,
        "The teacher noticed that all the kids who can't learn or sit still live on one street, and drink from one pump. #'s kids are on that street, and so is @. There's lead in the water.", {
        "Take the handle off the pump|Everybody was mad, because they had to walk farther. By summer the kids could add.|town-2 calm+4 lead-25 leadb-25 did:PUMPHANDLE",
        "Show ~m the teacher's map|55t|~m had grown up on that street, and closed the pump that day.|town+7 lead-20 leadb-20 did:PUMPHANDLE|~m says it's a very nice map.|town-1",
        "Say some kids are just like that|They weren't.|calm-6" } },
    { "SWT1","@'s cider is the sweetest","Bootlegger",WHENLEAD,0,0,
        "@'s cider is the sweetest in town, and nobody knows why. It's the barrel. It's made of lead, and lead tastes sweet, and it makes you sick. # drinks it every night, and can't remember what day it is.", {
        "Give @ a wooden barrel, $2|The cider's sour now, and # is getting better.|pay b+7 leadb-30 a+3 did:WOODBARREL",
        "Drink a mug|It's delicious. Your stomach hurts, and you're mad at a chair.|a+4 calm-4 >SWT2:2",
        "Bake it in a pie|Everybody at the bake sale felt terrible.|town+2 lead+10 leadb+10 >SWT2:2" } },
    { "SWT2","First prize","County Fair",WHENNEVER,0,0,
        "@'s cider won first prize at the fair, and three judges had to be helped home. A company wants to sell it all over the country. # is the only one who thinks something's wrong with it.", {
        "Prove that # is right|You boiled a cup of it dry in front of everybody, and there was a little gray button of lead left in it.|town+8 b+6 a-2 lead-20 leadb-20 did:GRAYBUTTON",
        "Ask for a share of the money|You got paid. ~o buys it by the barrel, and everybody in ~o has gotten strange.|money+6 near-10 calm-5 did:SWEETCIDER",
        "Swap the lead barrel at night|60t|Nobody ever found out why it stopped winning, or why they felt better.|calm+5 lead-20 leadb-20 did:WOODBARREL|@ caught you. You explained, and @ got very quiet, and thanked you.|a+6 lead-20 did:WOODBARREL" } },
    { "BFL1","Whose fault is the bridge","Bridge Out",WHENDEED+DEEDBRIDGEFELL,0,0,
        "The bridge fell down, and everybody wants somebody to blame. Most of them blame #, who {built it/painted it/leaned on it once}.", {
        "Say it was the river's fault|Everybody knew that, really.|b+7 town+3 did:RIVERSFAULT",
        "Blame #|# hasn't talked to anybody since.|b-8 town+2 >BFL2:2",
        "Get everybody a hammer|55w|It was up again by Sunday, and nobody remembers who they were mad at.|bridge+1 town+7 ab+20 did:HAMMERS|It was up by Sunday, and down again by Monday. It was a nice Sunday.|town+3 did:HAMMERS" } },
    { "BFL2","# is building one alone","Bridge Out",WHENNEVER,0,0,
        "Everybody blamed # when the bridge fell. So # has been building a new one, alone, every night, for ~y years, and won't talk to anybody. @ goes and holds the lamp.", {
        "Hold the other end of the board|# looked at you for a while, and then said \"nail\".|b+9 bridge+1 calm+6 did:LONEBRIDGE",
        "Name it after #|It's the only one in the state with \"SORRY\" carved in the railing.|b+7 town+4 bridge+1 did:LONEBRIDGE",NULL } },
    { "BSW1","@ and the goose","Chicken Thief",WHENDEED+DEEDBRIDGESWAM,0,0,
        "@ was on the bridge when it fell, and says a goose pulled @ out of the river. They haven't been apart since. The goose {sleeps in the bed/goes to church/hates #}.", {
        "Ask @ how it happened|@ told it all day, and the goose nodded at the right places. You believe it.|a+6 calm+5 did:GOOSEHERO",
        "Give the goose a medal|There was a band. The goose bit the band.|town+5 a+5 did:GOOSEHERO >BSW2:4",
        "Ask if it's for Christmas dinner|@ won't have you over anymore. The goose follows you home and hisses.|a-7 >BSW2:2" } },
    { "BSW2","The goose is sick","A funeral",WHENNEVER,0,0,
        "The goose that saved @'s life is old and sick. @ won't leave it. Everybody it ever bit came by to say goodbye, and that's everybody.", {
        "Sit up with them all night|It died near morning. There's a stone for it by the river now.|a+10 calm+4 did:GOOSESTONE",
        "Get the doctor $2|\"I treat people,\" said the doctor. @ looked at him, so he did it. It got better, and bit him.|pay a+9 town+3 did:GOOSEWELL",NULL } },
    { "BUP1","The first toll","Tax Collector",WHENDEED+DEEDBRIDGEUP,0,0,
        "There's a new bridge, and this morning @ is sitting on it in a chair, asking everybody for a penny to cross. Nobody told @ to do that. # has crossed eleven times to argue about it.", {
        "Pay the penny|@ wrote your name in a book. It's the only name in the book.|a+4 calm+2 >BUP2:3",
        "Swim across|You saved a penny, and ruined your pants.|money-2 a+2 calm+4",
        "Say the bridge belongs to everybody|@ thought about it, and went home.|town+4 a-2 did:NOTOLL" } },
    { "BUP2","@ lives on the bridge now","Moving in",WHENNEVER,0,0,
        "@ charged people a penny on the bridge for so long that @ lives on it now, with {a stove/a garden/a bed}. @ writes down who crosses, and when. # crosses at night, and doesn't want anybody to know.", {
        "Ask to read @'s book|45t|You've never read anything so good. There's a chapter about you.|calm+8 a+3 did:BRIDGEBOOK|@ wrote down that you asked.|a-2 did:BRIDGEBOOK",
        "Warn #|# wades across the river now, in a hat.|b+7 a-3",
        "Bring @ curtains|It's a real home now. You have to knock to cross.|a+8 did:BRIDGEHOUSE" } },
    { "FLD1","It isn't @'s piano","Flood",WHENDEED+DEEDFLOOD,0,0,
        "There was a flood, and when the water went down there was a piano in @'s kitchen. It isn't @'s. #'s stove floated away, and # thinks whoever has a piano should give it to #.", {
        "Find who it belongs to|You rowed it eleven miles up the river. A woman on a porch cried when she saw it.|a+4 town+3 calm+4 did:PIANOHOME",
        "Learn to play it|45m|You and @ know one song. It's the only one with fish in it.|a+7 calm+6 did:FISHPIANO|You're no good at it, and there's a fish in it.|a+2 did:FISHPIANO",
        "Give it to # for some firewood|@ has wood and # has a piano, and everybody's happy.|ab+30 did:PIANOWALL" } },
    { "FLD2","The mark on the wall","Flood",WHENDEED+DEEDFLOOD,0,0,
        "@ painted a line on the {church/store} to show how high the flood came. # says it was higher, and painted another one. They keep going, and now there's a line on the steeple.", {
        "Ask somebody who was in the water|It was an old man in a tree. He showed them, and they were both wrong.|calm+5 ab+15 did:HIGHWATER",
        "Paint one yourself|Yours is the one they show visitors. It's a foot off the ground and shaped like a duck.|town+4 did:HIGHWATER",
        "Say it doesn't matter|They both turned around, with brushes.|a-3 b-3 ab+25" } },
    { "LDF1","Nobody'll drink with @","Health Scare",WHENDEED+DEEDLEADFOUND,0,0,
        "@ found out there was lead in the water, and told everybody to close their wells. Now they're mad at @ for it. # ran the pump, and is out of work, and put {a dead duck/a bucket of the bad water} on @'s step.", {
        "Drink clean water with @, in public|Everybody saw you both get healthier, and they came around.|a+10 town+5 did:STOODBY",
        "Get # a job digging new wells|# has dug eleven, all clean, and said sorry to @.|b+8 ab+35 town+4 did:NEWWELLS",
        "Stay out of it|You heard the glass break from the porch.|calm-6 a-4 >LDF2:4" } },
    { "LDF2","They want to give @ a statue","What people say",WHENNEVER,0,0,
        "~y years ago @ warned everybody about lead in the water, and they were awful about it. Now they know @ was right. They want to say sorry with a statue of @. # had it made, out of lead.", {
        "Tell them it's made of lead|It got quiet, and then somebody laughed, and it was @.|town+5 a+8 b-2 did:LEADSTATUE",
        "Paint it so nobody can tell|@ can tell. @ waves at it.|a+3 b+4 did:LEADSTATUE",
        "Ask for a clean new pump instead|It has @'s name on it, and everybody touches it twice a day.|a+10 town+6 did:PUMPNAME" } },
    { "PIP1","There's somebody in @'s pipes","Somebody's still here",WHENDEED+DEEDPIPES,0,0,
        "@ just got a faucet, and at night there's a voice in it. It's #, next door, on the same pipe. # thinks nobody can hear, and tells the faucet everything.", {
        "Listen|You know what # thinks of everybody now. It's mostly nice.|calm+4 b+3 did:PIPETALK",
        "Talk back through the pipe|50t|\"This is your conscience,\" you said. # paid every bill and fixed the fence.|town+5 b+4 did:PIPETALK|# knew it was you right away.|b+4 a+2",
        "Tell # that people can hear|# went white. Now they just talk to each other, over supper.|ab+40 did:PIPESUPPER" } },
    { "DRN1","The frogs want it back","The swamp",WHENDEED+DEEDDRAINED,0,0,
        "@ dug a ditch to dry out the swamp, and all the frogs moved into town. They're in {@'s bed/the church/the soup}. # built a house where the swamp was, and it's sinking.", {
        "Dig them a pond|They moved in that night. One stayed at @'s, and has its own chair.|a+5 town+4 calm+4 did:FROGPOND",
        "Lift up #'s house|50w|It's level. It's level with the roof next door, but it's level.|b+8 did:SINKHOUSE|It sank again. It's a one-story house now.|b+3 did:SINKHOUSE",
        "Have a frog supper|Everybody came. The ones in rows watched.|town+4 calm-3 a+2" } },
    { "LVE1","There's a hole in the wall","Flood",WHENDEED+DEEDLEVEE,0,0,
        "There's a leak in the wall that holds the river back, and @ is plugging it with one arm. @ has been there since supper, can't let go, and would like some soup.", {
        "Take a turn holding it|You held it all night, and in the morning they fixed it.|a+8 calm+6 did:HOLEWATCH",
        "Fill it properly|60f|Dirt, straw and one hat. It held, and @ shook your hand.|a+6 town+4 did:HOLEWATCH|The hole got bigger. You've both got an arm in it now.|a+5 calm-2 did:HOLEWATCH",
        "Go get #|# laughed so hard that # fell down on the hole, and plugged it.|b+3 a-3 ab-10 did:HOLESAT" } },
    { "SPR1","@ sells the bad water","Snake Oil",WHENANY,0,0,
        "The water in @'s well stinks of {eggs/wet dog}. So @ painted \"HEALTH\" on a sign, and charges people to sit in it. # has been in there since Monday.", {
        "Get in|60d|Your back stopped hurting. You smell awful.|calm+9 a+4 cash+5 did:SMELLYBATH|You came out orange.|calm+3 cash+3 a+3 did:SMELLYBATH",
        "Write @ a better sign|\"CAN'T HURT, PROBABLY.\" People came from three counties.|a+6 cash+9 near+4 did:SMELLYBATH",
        "Pull the plug|# is mad at @, and @ is mad at you.|a-5 b+2" } },
    { "NCK1","Everybody's wearing scarves","General Store",WHENANY,0,0,
        "Everybody's wearing a scarf, and it's July. There's no iodine in the water here, so people's necks swell up, and @ and # don't want anybody to see. The doctor says people who live by the sea never get it.", {
        "Send away for sea salt, $2|That was it. By spring the scarves were off.|pay a+5 b+5 town+5 did:SEASALT",
        "Wear a scarf too|Now it's in fashion, and nobody has to be embarrassed.|a+4 b+4 near+3 did:SCARVES",
        "Say it's a nice scarf|\"Thank you,\" said @, and pulled it up higher.|calm+5" } }
};
/* End comma spacing override */

/* ═══ the stories, part 11 ══════════════════════════════════════════════ */

/* stories, see tales.c for how to read one */
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_step tale_book11[]={
    { "ZIDX1","@ says it out loud at the store","General Store",WHENDEED+DEEDIDEA,0,0,
        "@ has a new idea about farming, and nobody will listen. So now @ has made {a sign/a song/a booklet with drawings} about it. # says if it was true, somebody would have thought of it already.", {
        "Say you think @ is right|45t|If two people say it, it must be true. By Friday everybody was doing it.|a+8 town+4 did:BELIEVED|Now nobody listens to either of you.|a+5 calm-3 >ZIDX2:3",
        "Bet # that @ is wrong|50t|@'s idea didn't work. # paid you anyway, to be nice.|cash+4 a-4 did:PAMPHLET|@ was right. You owe #, somehow.|a-3 did:PAMPHLET",
        "Buy @'s booklet, $1|There's a map on the back, and it isn't of here.|pay a+4 calm+3 >ZIDX2:4" } },
    { "ZIDX2","@ was right the whole time","General Store",WHENNEVER,0,0,
        "A man came from ~o, selling the same idea that @ has been telling everybody for ~y years. He's got a certificate for it, and people are paying him.", {
        "Tell him @ said it first|40t|He took off his hat, and put @'s name on the certificate.|a+10 town+5 did:CREDITED|He said everybody in every town says that.|a+4 did:UNCREDITED",
        "Let @ talk to him|He left at a run, and @ kept his money box.|a+6 calm+4 did:NODDER",NULL } },
    { "ZLST1","Nobody remembers how","Tale of the house",WHENDEED+DEEDIDEALOST,0,0,
        "# wanted to do something the old way, like people here used to. You both thought about it. Nobody alive remembers how.", {
        "Try to work it out together|40w|It took all winter, and # burned off an eyebrow, but you did it.|b+9 calm+5 town+4 did:REMEMBERED|You made something. It isn't that.|b+4 calm+3 did:NOTTHAT",
        "Look for it in old letters|@'s mother wrote it down, on the back of a list of people she didn't like. It's a long list.|a+4 cash+2 did:ATTICLIST",
        "Say it never worked anyway|# looked at you for a while, and then agreed, and it felt bad for both of you.|b-3 calm-4" } },
    { "ZBKS1","You're in @'s book","General Store",WHENDEED+DEEDBOOK,0,0,
        "@ wrote a book, and you're in it. It doesn't say your name, just \"a neighbor with {a loud laugh/that hat/opinions about fences}\". # read that page out loud at the store, and looked right at you.", {
        "Laugh, loudly|That's how they knew for sure.|town+4 a+3 did:LOUDLAUGH",
        "Write what you think of it in the paper|50t|\"It has a cover,\" you wrote. Everybody bought it to see why you were mad.|a-4 town+3 cash+3 did:BADREVIEW|You wrote \"it is not good\", and the paper left out the \"not\".|a+6 did:GOODREVIEW",
        "Ask @ what happens at the end|\"You'll see,\" @ said, and wrote something down.|a+3 >ZBKS2:4" } },
    { "ZBKS2","The second book","General Store",WHENNEVER,0,0,
        "@ wrote a second book, and you're in it even more. This time you {marry a duke/turn out to be the villain/die on page nine, of soup}. # wants you to sign a copy.", {
        "Sign it with the character's name|Now people call you that. It's got a nice sound to it.|a+7 b+4 town+5 did:BECAMEBOOK",
        "Ask for a share of the money|45t|You got a third, and page nine got rewritten.|cash+12 a-2|You got a free copy.|a+1 calm+2",
        "Stop eating soup, just in case|There's still some in the pot.|calm-3 a+2" } },
    { "ZHNG1","@ won't say it's empty","Tale of the pantry",WHENDEED+DEEDHUNGRY,0,0,
        "@ invited everybody for supper, and served {hot water with a spoon in it/one bean, cut up}. @ has nothing left to eat, and is too proud to say so. # said it was delicious, and asked for more.", {
        "Leave flour on the porch by accident|\"OH NO, I FORGOT MY FLOUR,\" you yelled, all the way home.|a+8 town+3 did:FORGOTFLOUR",
        "Say next time everybody brings a dish|There were eleven pies, and @ brought a bean. Everybody wanted some of the bean.|a+7 b+4 town+5 did:BEANFIRST",
        "Say there's only water in here|@ didn't look at you for a week.|a-6 calm-4" } },
    { "ZFED1","The pot goes back full","Tale of the door",WHENDEED+DEEDFEDTHEM,0,0,
        "@ lent # a pot of soup once, and # gave the pot back with a pie in it. So @ had to put something in it too. It's been going back and forth ever since, and it's never empty. They're both tired of it.", {
        "Tell them to pass it to you too|Now it comes by your house, too. You're up two pies and a duck.|a+4 b+4 cash+2 did:POTROUND",
        "Hide the pot|Nobody owes anybody now. It got quiet, and they both came to look for it together.|a+3 b+3 calm+2 did:POTHID",
        "Put $3 in it|They don't know what to do with that. Nobody will touch it.|pay a+2 b+2 town+2 did:POTMONEY" } },
    { "ZFAM1","The church ran out of candles","Tale of the church",WHENDEED+DEEDFAMINE,0,0,
        "There was a winter when people here starved. # kept a list of who shared their food back then, and who hid it. # is going to read it out loud on Sunday.", {
        "Ask # to burn the list|45t|# held it over the stove for a long time, and then let go.|town+8 b+4 did:BURNEDLIST|# read it, slowly.|town-3 b-2 did:READLIST",
        "Say first what you hid|Then everybody else did too. It took all morning, and then there was lunch.|town+7 calm+8 did:SAIDFIRST",
        "Sit in the back|You were on page two. That was the good page.|town+2 calm+2 did:READLIST" } },
    { "ZWNT1","The words are thawing out","Tale of the winter",WHENDEED+DEEDWINTER,0,0,
        "It was so cold this winter that people's words froze in the air. Now it's April and they're thawing, and you can hear everything anybody said in January. @ just heard what # said about @.", {
        "Shovel the words into the river|~o heard them all.|near-2 a+4 b+4 did:WORDSRIVER",
        "Stand there and listen|You were in there twice. You sounded cold.|calm+3 a+2 did:HEARDWORDS",
        "Say something nice into the last snow|It came out in May, right when # walked by.|b+7 a+3 calm+4 did:NICESNOW" } },
    { "ZDRY1","The barrel says nothing","Tale of the tavern",WHENDEED+DEEDDRYTOWN,0,0,
        "The tavern ran out of everything to drink, and the whole town's been sober for a month. @ and # have been friends for years, and it turns out that they'd never met sober.", {
        "Bring your own barrel, $3|You're the most popular person in town until Tuesday.|pay town+8 a+4 b+4 did:YOURBARREL",
        "Get them to play checkers instead|They threw the checkers at each other.|town+2 a-2 b+1 did:CHECKERSZ",
        "Make some whiskey behind the barn|50s|It takes the paint off things. They bought all of it.|cash+10 town+2 did:BARNBREW|The barn door landed on the church.|harvest-3 did:BARNBOOM" } },
    { "ZOWE1","@ crosses the street now","A hat full of buttons",WHENDEED+DEEDCANTPAY,0,0,
        "@ owes # money, and can't pay it. So @ has been {hiding behind a cow/wearing a fake mustache/living on the roof}, to keep away from #. # is too polite to say anything about it.", {
        "Sit them both down to talk|45t|They added it up, and it was less than either of them thought.|a+6 b+6 town+3 did:SATDOWN|They sat. Nobody said anything.|a+1 b+1",
        "Give @ work to pay it off|It's nine rows a week and one very quiet lunch.|harvest+2 a+5 b+2 did:NINEROWS",
        "Wear a fake mustache too|\"Good morning, gentlemen,\" said #.|calm+6 a+4 did:TWOMUSTACHES" } },
    { "ZHSE1","@ lives in #'s house now","Tale of the door",WHENDEED+DEEDTOOKHOUSE,0,0,
        "# couldn't pay a debt, so @ took #'s house. # still comes by every evening to {look at the porch/feed the cat}, and @ hides inside with the lamp out.", {
        "Ask @ to rent it back to #|40t|# lives there again, and pays @ in eggs.|b+9 a+3 town+5 did:RENTBACK|\"It's mine,\" said @, and shut the door.|a-4 b+3 >ZHSE2:3",
        "Help # build a new house|It's small, and it leans at the old one.|harvest-3 b+10 town+4 did:LEANHOUSE",
        "Buy #'s old clock back, $2|# winds it every night.|pay b+7 calm+3" } },
    { "ZHSE2","@ can't sleep in that house","Tale of the ghost",WHENNEVER,0,0,
        "@ took #'s house ~y years ago over a debt, and it still smells like #'s {soup/pipe/dog}. @ can't sleep there, and wants to sell it.", {
        "Buy it back for #, $8|# stood in the door and couldn't find the light, and then could.|pay b+14 a+3 town+9 did:BOUGHTBACK",
        "Tell @ it's just the wind|@ pays people to come over and make noise.|cash+4 a+2 did:PAIDCOMPANY",
        "Go in and wind the clock|It stopped. That was worse.|a-2 calm-3 did:PAIDCOMPANY" } },
    { "ZPAN1","The bank's got a line outside","Tale of the bank",WHENDEED+DEEDPANIC,0,0,
        "Everybody thinks the bank's out of money, and they're all lined up to get theirs out. @ is at the front of the line. # works there, and says it's fine, through a locked window.", {
        "Walk in and put $5 in|It got quiet. Then somebody else did it too, and then it was over.|pay cashb+7 town+12 b+6 did:PUTIN",
        "Get in the line|You got most of yours back, and a chair.|cash+4 town-4 did:GOTCHAIR",
        "Sell soup to the people in the line|It's a long line and a cold day.|cash+9 town+3 did:LINESOUP" } },
    { "ZLNG1","@ doesn't like being a word","Tale of the paper",WHENDEED+DEEDWORD,0,0,
        "Something embarrassing happened to @ once, and now people use @'s name as a word for it. It's on the school's spelling test. @ hates it.", {
        "Do something worse, so they use your name|You fell in the pump, on purpose. It worked. @ sent you a cake.|a+10 town+3 calm+3 did:NEWWORD",
        "Put up a sign with the real story|Now they say it slower.|a-3 town+2 did:SIGNWORD",
        "Tell @ to make it mean something nice|40t|@ kept at it, and it means something else now.|a+7 town+3 did:NICEWORD|Nobody went along with it.|a-1" } },
    { "ZLEG1","@ made # a new leg","Tale of the leg",WHENDEED+DEEDLEGOFF,0,0,
        "# lost a leg, and @ made # a new one out of {a very nice table/oak, with a drawer in it}. # says it aches before it rains.", {
        "Ask what's in the drawer|A smaller leg.|b+5 calm+5 did:LEGDRAWER",
        "Race #|50w|You won, and felt terrible about it.|b+3 did:LEGRACE|# won, by a lot. Everybody in town had money on it.|town+4 b+8 cash-3 did:LEGRACE",
        "Plant when the leg says so|It rained on the day the leg said, all summer.|harvest+4 b+5 did:RAINLEG" } },
    { "ZTWR1","There's one part left over","Tale of the bell",WHENDEED+DEEDSITEDONE,0,0,
        "The big building @ was making is finished, and everybody loves it. But there's one piece left over, and nobody knows what it was for. # has it in a hat.", {
        "Climb up and look|55s|It wasn't a piece of the building. It was @'s old sandwich.|a+6 town+5 did:SANDWICH|You fell off.|hurt+25 a+4 did:SANDWICH",
        "Have a party for it anyway|Everybody danced, but not too close to it.|town+6 calm+6 a+5 did:NOTCLOSE",
        "Ask # to see the piece|# says there isn't one, and never was.|b-2 calm+2" } },
    { "ZSTG1","@ has a drawing","Tale of the house",WHENDEED+DEEDSITESTART,0,0,
        "@ wants to build something huge for the town, and hung a drawing of it in the store. @ needs rope, forty people and a big rock. # asks which way it'll fall.", {
        "Give @ your biggest rock, $2|You had a good rock. It's in there somewhere, holding up the left side.|pay a+7 town+3 did:YOURROCK",
        "Say # has a point|They moved it eleven feet over. Then it fell, right where it would have hit the store. They're starting again.|b+6 a-3 town+4 did:ELEVENFEET",
        "Hold the rope|50w|It went up! You couldn't open your hands until Sunday.|a+8 town+4 harvest-2 did:HELDROPE|It went up, and so did you. You let go about twenty feet up.|hurt+15 a+5 did:HELDROPE" } },
    { "ZGNG1","# is quiet about the hat","Tale of the jail",WHENDEED+DEEDGANGCAUGHT,0,0,
        "@ robbed wagons, and now @ is in jail. Everybody liked @. {@ taught half the kids here to whistle/The church wants its candlesticks back}. @ is waving out of the window.", {
        "Bring @ a pie|They all checked it for a file, and then there wasn't much pie.|a+8 town-1 calm+3 did:NOFILE",
        "Ask @ where the money is|45t|It's under your own barn. It's been there for years.|cash+18 did:UNDERBARN|\"I spent it on boots for everybody,\" said @. \"Look around.\"|a+2 calm+2 did:BOOTS",
        "Ask # who else was in on it|# has a list. # folded it up, and put it back.|b+3 town+2 did:FOLDEDLIST" } },
    { "ZWAG1","The driver came in without socks","Tale of the tavern",WHENDEED+DEEDWAGONROBBED,0,0,
        "Robbers stopped the supply wagon, and took everything, even the driver's socks. He's telling everybody about it at the tavern. @ is staring at the floor. # is staring at @.", {
        "Ride along on the next wagon|50s|You shot one robber's hat off, and they ran.|town+7 cash+6 did:SHOTHAT|They got you, too. You have no socks.|town+2 calm-3 did:YOURSOCKS",
        "Ask @ what's so interesting about the floor|\"It's a nice floor,\" said @.|a-3 calm-2",
        "Buy the driver new socks, $1|He's coming this way every time now, on purpose.|pay town+5 near+4 did:DRIVERSOCKS" } },
    { "ZBRB1","The bank wants everybody to look at a drawing","Tale of the bank",WHENDEED+DEEDBANKROBBED,0,0,
        "Somebody robbed the bank, wearing sacks on their heads. There's a drawing of them on the wall, and a reward. @ says it looks like #. # says it looks like @. It's a drawing of a sack.", {
        "Say it looks like the banker|45t|Everybody looked at him. He went red, and gave some of it back.|town+5 cash+4 did:BANKERFACE|He laughed, and then he checked your account.|cash-2 calm-2",
        "Draw a better one|You can't draw sacks, so you drew a horse. They hung it in the bank.|calm+7 town+3 did:NICEHORSE",
        "Turn them both in for the reward|They were let go in a week. They're best friends now, and they both hate you.|a-6 b-6 cash+5 did:SHAREDCELL" } },
    { "ZSHF1","The step's got soup on it again","Tale of the jail",WHENDEED+DEEDSHOTSHERIFF,0,0,
        "Somebody shot #, the sheriff, in the leg. Every morning since, there's been a pot of soup on #'s step, with a note that says SORRY. @ says whoever makes the soup did it.", {
        "Hide and see who brings it|You saw who it was, and didn't tell anybody. # is getting better.|b+4 calm+5 did:SOUPSACK",
        "Follow the soup drips|45s|They went right to the robber's back door.|town+9 cash+6 did:SOUPTRAIL|They went to your own kitchen. You'd made soup for # too.|calm+4 b+5",
        "Try the soup|It needs salt. You wrote that on the note.|calm+4 b+2" } },
    { "ZMIN1","@ needs forty shovels by Monday","The door under",WHENDEED+DEEDMINEOPEN,0,0,
        "@ is opening a mine, and half the town's lined up to dig, with {spoons/a goat/shovels they borrowed from you}. # already found something shiny. It was #'s own watch.", {
        "Sell shovels|That's where the real money is.|cash+14 a+3 did:SOLDSHOVELS",
        "Go down and look|50s|You found a nice piece, and put it in your pocket.|cash+7 calm+3 did:POCKETPIECE|You fell down the hole.|hurt+25 did:FOUNDBOTTOM",
        "Ask what's holding the roof up|\"Good question,\" said @. So you sent some boards.|harvest-1 a+2 town+6 did:SENTBOARDS" } },
    { "ZMFL1","The one who came up last","Tale of the church",WHENDEED+DEEDMINEFELL,0,0,
        "The mine fell in, and # was the last one to get out. # sits outside every night, won't talk, and won't put down the lamp. @, who owns the mine, sent flowers with the price still on them.", {
        "Sit outside with #|You sat there until the lamp went out, and # didn't light it again.|b+12 calm+4 did:LAMPOUT",
        "Take the flowers back to @|50t|You read the price out loud, in the street. @ was so ashamed that @ paid everybody's wages for the year.|a-7 town+12 did:READPRICE|@ said thank you, and put them in water.|a-2 calm-4",
        "Ask # what happened down there|# told you. It took two words.|b+6 calm-2" } },
    { "ZSTR1","They're singing at #'s window","Tale of the protest",WHENDEED+DEEDSTRIKE,0,0,
        "The miners stopped work, and they've been singing under #'s window for nine days. They want better pay. # owns the mine, won't come out, and knows all the words by now.", {
        "Sing with them|It needed one.|a+7 b-4 town+5 did:LOWPART",
        "Pass # a sandwich through the window|# cried, and opened the door. They worked it out over lunch.|b+6 a+4 town+6 did:WINDOWSANDWICH",
        "Sell them all umbrellas|Both sides bought one.|cash+8 did:BOTHSIDES" } },
    { "ZSNK1","You can still hear the clock","Tale of the hole",WHENDEED+DEEDSINKHOLE,0,0,
        "The ground opened up, and swallowed @'s house. @ is fine, but you can still hear @'s clock ticking, way down there. # has tied a rope to the pump, and is looking at you.", {
        "Go down for it|45s|You came up with the clock, a chair, and a cat who was fine.|a+11 town+5 did:CLOCKUP|The rope held. The pump didn't.|hurt+30 a+6 did:PUMPDOWN",
        "Put a fence around it|It's a park now. People eat lunch there, and listen to the clock.|town+7 did:CLOCKPARK",
        "Yell down the right time|The clock fixed itself.|calm+6 a+3 did:YELLEDTIME" } },
    { "ZKNK1","It knocked back","The door under",WHENDEED+DEEDKNOCKING,0,0,
        "The miners hear knocking from under the mine, where there isn't anybody. @ knocked half a song on the floor, and something knocked the other half back. # wants to go home.", {
        "Let @ keep knocking|Whoever it is knows a verse that nobody up here has ever heard.|a+8 calm+3 did:EXTRAVERSE",
        "Push a letter through a crack|It came back, with the spelling fixed.|calm-3 b+3 >ZKNK2:5",
        "Nail boards over it|You hammered on your side, and something hammered on the other.|a-3 town+2 did:HAMMERED" } },
    { "ZKNK2","A letter came up in the bucket","The door under",WHENNEVER,0,0,
        "You sent a letter down to whoever lives under the mine, ~y years ago. Now there's an answer, in very neat handwriting: TOO LOUD ON SUNDAYS. There's a fish with it. The fish has no eyes, and looks happy.", {
        "Keep it quiet on Sundays|Everybody walks softly now. Every spring there's a fish.|town+3 cash+5 calm+4 did:QUIETSUNDAY",
        "Write back, and say sorry|They were nice about it. You write to each other now.|calm+2 a+4 did:SMELLSTOPPED",
        "Send down a pie|The pan came back clean, with a present in it.|calm+8 town+4 cash+4 did:BETTERPAN" } },
    { "ZDOG1","There's going to be a statue of a dog","Tale of the dog",WHENDEED+DEEDDOGSAVED,0,0,
        "A dog pulled @ out of the creek by the pants. Now it's a hero, and the town wants to put up a statue of it. # says it was only after @'s sandwich.", {
        "Give a speech for the dog|45t|Everybody cried. The dog got a statue, a sash, and its own chair in the tavern.|town+7 calm+7 did:DOGWON|You called it by the wrong name. It got the statue anyway.|town+2 calm+4 did:DOGSECOND",
        "Look in the creek for a sandwich|There it was. You ate it, so nobody has to know. The dog got its statue.|calm+4 a+3 did:DOGSECOND",
        "Get it to do it again, for money|@ has been in the creek nine times. The pants are done.|a-3 cash+5 did:NINETIMES" } },
    { "ZCTH1","@ can't find the chair","Tale of the cats",WHENDEED+DEEDCATHOUSE,0,0,
        "@ has too many cats. There's a chair in there somewhere, under them, and a piano that plays itself at night because they walk on it. @ would like some help, and won't say with what.", {
        "Take four of them home|They let you.|a+6 calm+5 did:FOURHOME",
        "Open a can and run|45s|They all followed you to ~o, and stayed there.|near-5 a+5 town+5 did:CATPARADE|You weren't fast enough. They sat on you till Thursday.|calm+6 a+4 did:YOUREACHAIR",
        "Count them|You got to nineteen, twice.|a+3 calm+3" } },
    { "ZPLE1","@ would like the window nailed shut","Tale of the ghost",WHENDEED+DEEDPALE,0,0,
        "@ woke up pale, with two little marks on the neck, and says it was {a dream about Vienna/a very polite bat}. # is selling garlic, just in case.", {
        "Nail @'s window shut|In the morning there was a note on the outside. \"I'll try the door,\" it said.|a+4 calm-4 did:TRYTHEDOOR",
        "Buy garlic $1|Nobody's been bitten since. Nobody's been kissed, either.|pay b+4 calm+2 did:GARLICTOWN",
        "Ask @ about the dream|There was dancing, and a very nice man. @ wouldn't mind going back.|a+7 calm+5 did:VIENNA" } },
    { "ZBLM1","Nobody sits by @ in church","Tale of the church",WHENDEED+DEEDBLAMED,0,0,
        "Somebody in town was biting people's necks at night, and # told everybody it was @. It wasn't. Everybody knows that now, but nobody will sit next to @ in church.", {
        "Sit next to @|Then somebody else did too. By spring there wasn't room.|a+14 town+3 did:SATNEXT",
        "Make # say sorry, out loud|45t|# stood up in church and said it. Then everybody was saying it.|a+8 b-2 town+6 did:SAIDSORRY|# said it to a cake.|b-3 a+3",
        "Bring @ a cake, and eat it together|You did it so @ wouldn't have to.|a+6 calm-2" } },
    { "ZFND9","The coat's still warm","Tale of the ghost",WHENDEED+DEEDFOUNDOUT,0,0,
        "They found out who was biting people: somebody a hundred and fifty years old. The house is empty now, and the desk's full of old letters, to everybody's grandparents. One starts \"Dear @, you don't know me.\"", {
        "Hand out the letters|People sat on their steps and read all day. Nobody's scared anymore.|town+10 calm+6 did:OLDLETTERS",
        "Read them all yourself|You know what everybody's grandmother was like now. You wish you'd met her.|calm+4 a+2 did:OLDLETTERS",
        "Burn them|It smelled like violets for a week, and everybody felt a little lonely.|calm-6 did:VIOLETS" } },
    { "ZORD1","There's a new sign","Tale of the sign",WHENDEED+DEEDORDER,0,0,
        "@ made a new rule for the town, and put up a sign about it. Now everybody has to follow it, and there's a man with a badge who checks. # says it's a silly rule.", {
        "Follow it harder than anybody|45t|It turned into a parade.|a+7 town+3 did:LOUDSIGN|You hurt yourself doing it.|hurt+12 a+3 did:LOUDSIGN",
        "Put up a sign under it that says \"WHY?\"|By noon there were nine more signs under yours.|town+7 a-6 did:SMALLSIGN",
        "Sell badges to everybody|Everybody's got one now. They're all counting each other.|cash+9 town+2 did:ALLBADGES" } },
    { "ZOJL1","@ is in jail over a sign","Tale of the jail",WHENDEED+DEEDORDERJAIL,0,0,
        "@ broke a silly rule on purpose, wouldn't pay the fine, and now is in jail for it. # thinks it's gone too far.", {
        "Get everybody to break the rule too|50t|Forty people came, and there's only one cell. They had to let @ go.|a+9 town+8 did:ONECELL|Nobody came but you. Now you're in there with @, till supper.|a+8 calm-2 did:CELLMATES",
        "Pay @ out $2|\"I was winning,\" said @.|pay a+4 did:WASWINNING",
        "Bring checkers on Sundays|@ cheats.|a+7 calm+4 did:CELLMATES" } },
    { "GYPA1","Gypsies are camped by the creek","Gypsy Camp",WHENANY,0,0,
        "Nine painted wagons came in last night. An old man named Zindelo is mending pots, and # has already sent him one. @ says nobody should talk to them. Everybody's talking to them.", {
        "Go over and say hello|You got soup, and a nickname. Nobody will tell you what it means.|calm+6 a-1 >GYPA2:2",
        "Ask @ what's wrong with them|55t|@ thought about it for a long time, and couldn't come up with anything.|a+3 town+3 >GYPA2:2|\"They're not from here,\" said @, who isn't from here.|a-3 >GYPA2:2",
        "Trade them a ~t for a horse|Zindelo walked around it twice and shook your hand. You both think you won.|horse+1 calm+3 did:GYPTRADE >GYPA2:2" } },
    { "GYPA2","The Gypsies are back, and @ wants a fiddle","Gypsy Camp",WHENNEVER,0,0,
        "The same nine wagons are by the creek again. Zindelo's daughter Mirela plays the fiddle at night, and @, who told everybody to stay away from them, has been asking her how it's done. @ is very bad at it, and very happy. # wants it to stop.", {
        "Lend @ the money for a fiddle, $2|Mirela picked it out. It's a good one. That's a waste, so far.|pay a+9 b-2 >GYPA3:3",
        "Tell # to put wool in their ears|# did. # says it was the nicest month of their life.|a+3 b+4 calm+3 >GYPA3:3",
        "Ask Mirela to play for the town|60t|Four hundred people came. A dog cried.|town+7 calm+8 did:GYPSONG >GYPA3:3|It rained, so she played in the barn, and everybody who came says it was the best night of the year.|calm+9 did:GYPSONG >GYPA3:3" } },
    { "GYPA3","@ got good","Gypsy Camp",WHENNEVER,0,0,
        "The wagons came back, and @ took the fiddle down to the creek and played. It got quiet. Then Mirela picked up hers and played along. Zindelo says @ can come with them this summer. # says @ will never come home again.", {
        "Tell @ to go|@ was gone till the snow, and came home brown, and thin, and talking with both hands.|a+10 calm+4 song did:GYPSUMMER",
        "Tell @ to stay|@ stayed, and plays at the creek every night in case they come back.|a-4 calm-3 song did:GYPSTAYED",
        "Ask them all to spend the winter|50t|They did! Every pot in town is fixed, and nobody slept before midnight till March.|town+5 calm+9 harvest+2 song did:GYPWINTER|Zindelo laughed for a while. \"You haven't fixed your roads,\" he said. He left you a horse.|horse+1 calm+4 song did:GYPSUMMER" } }
};
/* End comma spacing override */

/* ═══ stories that go on for years ══════════════════════════════════════ */

#define TALEBOOKS 11
const struct tale_step* const tale_books[TALEBOOKS]={ tale_book1,tale_book2,tale_book3,tale_book4,tale_book5,tale_book6,tale_book7,tale_book8,tale_book9,tale_book10,tale_book11 };
const int tale_sizes[TALEBOOKS]={ sizeof(tale_book1)/sizeof(struct tale_step),sizeof(tale_book2)/sizeof(struct tale_step),sizeof(tale_book3)/sizeof(struct tale_step),sizeof(tale_book4)/sizeof(struct tale_step),sizeof(tale_book5)/sizeof(struct tale_step),sizeof(tale_book6)/sizeof(struct tale_step),sizeof(tale_book7)/sizeof(struct tale_step),sizeof(tale_book8)/sizeof(struct tale_step),sizeof(tale_book9)/sizeof(struct tale_step),sizeof(tale_book10)/sizeof(struct tale_step),sizeof(tale_book11)/sizeof(struct tale_step) };

int tale_count() { int n,sum=0;for (n=0;n<TALEBOOKS;n++) { sum+=tale_sizes[n]; } return sum; }
const struct tale_step* tale_step_at(int n) { int k;for (k=0;k<TALEBOOKS;k++) { if (n<tale_sizes[k]) { return &tale_books[k][n]; } n-=tale_sizes[k]; } return &tale_books[0][0]; }
int name_ends(char c) { return c=='\0'||c==':'||c==' '||c==','||c=='|'; }
int same_name(const char* name,const char* in) { for (;*name&&*name==*in;name++,in++) { } return !*name&&name_ends(*in); }
int find_step(const char* name) { int n;for (n=0;n<tale_count();n++) { if (same_name(tale_step_at(n)->name,name)) { return n; } } return -1; }
int find_tale_line(const char* name) { int n;for (n=0;n<TALELINES;n++) { if (same_name(tale_lines[n].name,name)) { return n; } } return -1; }

/* ─── the words ─────────────────────────────────────────────────── */

#define TALETHINGS 24
#define TALEANIMALS 16
#define TALEPLACES 16
/* Begin comma spacing override so lots of rows fit on a line */
const char* tale_things[TALETHINGS]={ "ladder","pumpkin","clock","left boot","tuba","quilt","barrel of nails","stove","rocking chair","wheelbarrow","false teeth","church bell rope","fence post","umbrella","butter churn","stuffed owl","accordion","bathtub","weather vane","chess set","good spoon","wooden leg","pickle jar","painting of a cow" };
const char* tale_animals[TALEANIMALS]={ "goose","mule","pig","rooster","one-eyed cat","goat","skunk","turkey","old dog","raccoon","bull","duck","blind horse","crow","badger","hen" };
const char* tale_places[TALEPLACES]={ "the mill pond","the crooked bridge","the old well","Snake Hill","the swamp","the hay barn","the back of the church","the empty mine","the river bend","the graveyard","the big oak","the covered bridge","the chicken yard","the crossroads","the ice house","the third row of the corn" };
/* End comma spacing override */

const char* add_first(int rec) { return rec==RECYOU?"you":rec?person_first(&world.rec[rec].person,world.rec[rec].name):"nobody"; }
const char* wife_name() { return house.married?local_name(house.partner):"your wife"; }
void add_job_holder(char* text,int job,const char* nobody) { int n;for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&town.who[n].job==job) { add_resident(text,n);return; } } text_add(text,nobody); }
int tale_church(const struct tale* t) {
    int i=spot_of(t->a),n;
    if (i!=NOBODY&&world.soul[i].faith) { return world.soul[i].faith-1; }
    for (n=0;n<SECTS;n++) { if (sect_here(n)) { return n; } }
    return -1;
}
/* all of it the first time you hear about them, and then what you'd call them. 1 is @ and 2 is # */
int names_said=0;
void tale_name(char* text,const struct tale* t,int which) {
    int rec=which==1?t->a:t->b;
    if (!rec||!(names_said&which)||(t->a&&t->b&&same_text(add_first(rec),add_first(which==1?t->b:t->a)))) { add_record(text,rec);names_said|=which;return; }
    text_add(text,add_first(rec));
}
void tale_word(char* text,char c,const struct tale* t) {
    int n,k;
    switch (c) {
        case 't': { text_add(text,tale_things[t->seed%TALETHINGS]);break; }
        case 'n': { text_add(text,tale_animals[t->seed/7%TALEANIMALS]);break; }
        case 'l': { text_add(text,tale_places[t->seed/3%TALEPLACES]);break; }
        case 'o': { for (n=0,k=t->seed%(NEARS-1)+1;n<NEARS&&!near_here(k);n++) { k=k%(NEARS-1)+1; } text_add(text,near_here(k)?near_name(k):"the next town");break; }
        case 'f': { text_add(text,town_word(SAYFOOD,world.now));break; }
        case 'p': { text_add(text,town_word(SAYPIE,world.now));break; }
        case 'k': { text_add(text,town_word(SAYDRINK,world.now));break; }
        case 'g': { text_add(text,town_word(SAYHELLO,world.now));break; }
        case 'b': { text_add(text,town_word(SAYBYE,world.now));break; }
        case 'u': { text_add(text,town_word(SAYOATH,world.now));break; }
        case 'a': { text_add(text,town_word(SAYDANCE,world.now));break; }
        case 'h': { text_add(text,my_home()->name);break; }
        case 'c': { n=tale_church(t);if (n<0) { text_add(text,"the church"); } else { add_the_sect(text,n); } break; }
        case 'r': { n=tale_church(t);if (n<0||spot_of(world.sect[n].preacher)==NOBODY) { text_add(text,"the preacher"); } else { text_add(text,creed_table[world.sect[n].creed].preacher);text_add(text," ");text_add(text,surnames[world.rec[world.sect[n].preacher].family]); } break; }
        case 'm': { if (town.mayor==TOWNYOU||town.mayor==NOBODY) { text_add(text,"the town clerk"); } else { text_add(text,town_word(SAYMAYOR,world.now));text_add(text," ");text_add(text,surnames[town.who[town.mayor].family]); } break; }
        case 's': { add_job_holder(text,WORKSHERIFF,"the sheriff's dog");break; }
        case 'e': { text_add(text,world.land.river?river_name():"the creek");break; }
        case 'w': { text_add(text,high_name());break; }
        case 'i': { text_add(text,wife_name());break; }
        case 'j': { text_add(text,labor.kid_count?kid_names[labor.kids[t->seed%labor.kid_count].name]:"the neighbor's kid");break; }
        case 'y': { text_add_int(text,bigger(world.now-t->began,1));break; }
        case 'd': { if (t->year) { text_add(text,"In ");text_add_int(text,t->year);text_add(text,": ");copied_deed(text,t->kind,t->from_a,t->from_b,t->thing); } else { text_add(text,"Nobody wrote it down."); } break; }
    }
}
/* "{one/two/three}". which is how many of these there have been already. Returns where it ends */
const char* tale_choice(char* text,const char* in,int which,const struct tale* t) {
    const char* p;
    int count=1,want;
    for (p=in;*p&&*p!='}';p++) { count+=*p=='/'; }
    want=(t->seed/(which*2+1)+which)%count;
    for (p=in;*p&&*p!='}';p++) {
        if (*p=='/') { want--;continue; }
        if (want) { continue; }
        if (*p=='~'&&p[1]) { tale_word(text,p[1],t);p++; } else if (*p=='@') { tale_name(text,t,1); } else if (*p=='#') { tale_name(text,t,2); } else { text_add_char(text,*p); }
    }
    return p;
}
/* stops at the end or at a | */
void tale_story(char* text,const char* in,const struct tale* t) {
    int which=0;
    for (;*in&&*in!='|';in++) {
        if (*in=='@') { tale_name(text,t,1); }
        else if (*in=='#') { tale_name(text,t,2); }
        else if (*in=='%') { if (t->plot>=0) { char name[90];name[0]='\0';plot_name(name,t->plot);if (t->was) { name[0]='\0';add_plot(name,t->was); } text_add(text,name); } else { text_add(text,"the shop"); } }
        else if (*in=='~'&&in[1]) { in++;tale_word(text,*in,t); }
        else if (*in=='{') { in=tale_choice(text,in+1,which++,t);if (!*in) { return; } }
        else { text_add_char(text,*in); }
    }
}
const char* tale_field(const char* pick,int n) { for (;n>0&&*pick;pick++) { n-=*pick=='|'; } return pick; }
int tale_fields(const char* pick) { int n=1;for (;*pick;pick++) { n+=*pick=='|'; } return n; }

/* ─── who's in it ───────────────────────────────────────────────── */

int any_worker(int job) { int n;for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&town.who[n].job==job&&resident_age(n,world.now)>=18) { return n; } } return NOBODY; }
int kind_town(int kind) { return town_culture(world.now)==kind; }
int near_pick_any() { int n;for (n=0;n<NEARS;n++) { if (n!=NEARHOME&&near_here(n)) { return 1; } } return 0; }
/* a random plot like that, or -1. 0 any open shop, 1 one for sale, 2 a house falling down with somebody in it, 3 an empty house, 4 one of yours */
int tale_plot(int sort) {
    int n,k,at,at_shop;
    for (k=0,n=rand_range(0,PLOTS-1);k<PLOTS;k++) {
        const struct building *p;
        n=(n+1)%PLOTS;p=&world.plot[n];if (!p->used||plot_kind(n)==PLOTASHES) { continue; }
        at=spot_of(p->closed?p->ran:p->owner);at_shop=plot_table[plot_kind(n)].shop;
        if (sort==0?at_shop&&!p->closed&&at!=NOBODY:sort==1?at_shop&&p->closed&&at!=NOBODY:sort==2?plot_kind(n)==PLOTHOUSE&&at!=NOBODY&&p->shape<55:sort==3?plot_kind(n)==PLOTHOUSE&&!p->owner:at_shop&&!p->closed&&at!=NOBODY&&p->yours) { return n; }
    }
    return -1;
}
int tale_cast(const struct tale_step* s,struct tale* t,const struct game* g) {
    int i=NOBODY,j=NOBODY,k,n,year=world.now;
    if ((s->first&&year<s->first)||(s->last&&year>s->last)) { return 0; }
    for (k=0;k<12&&i==NOBODY;k++) {
        n=pick_resident(year,0,NOBODY);if (n==NOBODY) { return 0; }
        switch (s->when) {
            case WHENFOES: { if (town.who[n].foe!=NOBODY) { i=n;j=town.who[n].foe; } break; }
            case WHENPALS: { if (town.who[n].pal!=NOBODY) { i=n;j=town.who[n].pal; } break; }
            case WHENCOUPLE: { if (town.who[n].spouse!=NOBODY) { i=n;j=town.who[n].spouse; } break; }
            case WHENSINGLES: {
                j=pick_resident(year,town.who[n].person.female?1:2,n);
                if (town.who[n].spouse==NOBODY&&j!=NOBODY&&town.who[j].spouse==NOBODY&&!close_kin(n,j)&&resident_age(n,year)<=44&&resident_age(j,year)<=44) { i=n; } else { j=NOBODY; }
                break;
            }
            case WHENPARENT: { for (j=TOWNSPOTS-1;j>=0;j--) { if (town.who[j].used&&(town.who[j].father==n||town.who[j].mother==n)&&resident_age(j,year)>=5&&resident_age(j,year)<=16) { i=n;break; } } if (j<0) { j=NOBODY; } break; }
            case WHENOLD: { if (resident_age(n,year)>=65) { i=n; } break; }
            case WHENRICH: { if (town.who[n].money>=28) { i=n; } break; }
            case WHENPOOR: { if (town.who[n].money<=2) { i=n; } break; }
            case WHENTEMPER: { if (world.soul[n].nature[NATURETEMPER]>=66) { i=n; } break; }
            case WHENPREACHER: { k=20;for (n=0;n<SECTS;n++) { if (sect_here(n)&&spot_of(world.sect[n].preacher)!=NOBODY&&(i==NOBODY||rand_range(0,1))) { i=spot_of(world.sect[n].preacher); } } break; }
            case WHENCHURCHES: { k=20;for (n=0;n<SECTS;n++) { if (sect_here(n)&&spot_of(world.sect[n].preacher)!=NOBODY) { if (i==NOBODY) { i=spot_of(world.sect[n].preacher); } else if (spot_of(world.sect[n].preacher)!=i) { j=spot_of(world.sect[n].preacher); } } } if (j==NOBODY) { return 0; } break; }
            case WHENMAYOR: { i=town.mayor;if (i<0) { return 0; } break; }
            case WHENSHERIFF: { i=any_worker(WORKSHERIFF);k=20;break; }
            case WHENDOCTOR: { i=any_worker(WORKDOCTOR);k=20;break; }
            case WHENEDITOR: { i=paper_editor();k=20;break; }
            case WHENTEACHER: { i=any_worker(WORKTEACHER);k=20;break; }
            case WHENBARKEEP: { i=any_worker(WORKBARKEEP);k=20;break; }
            case WHENSMITH: { i=any_worker(WORKSMITH);k=20;break; }
            case WHENSTORE: { i=any_worker(WORKSTORE);k=20;break; }
            case WHENUNDERTAKER: { i=any_worker(WORKUNDERTAKER);k=20;break; }
            case WHENMILLER: { i=any_worker(WORKMILLER);k=20;break; }
            case WHENJUDGE: { i=any_worker(WORKJUDGE);k=20;break; }
            case WHENSHOP: case WHENSALE: case WHENHOUSE: case WHENEMPTY: case WHENYOURSHOP: {
                t->plot=tale_plot(s->when==WHENSHOP?0:s->when==WHENSALE?1:s->when==WHENHOUSE?2:s->when==WHENEMPTY?3:4);if (t->plot<0) { return 0; }
                i=s->when==WHENEMPTY?n:spot_of(s->when==WHENSALE?world.plot[t->plot].ran:world.plot[t->plot].owner);break;
            }
            case WHENTOWN: { if (!near_pick_any()) { return 0; } i=n;break; }
            case WHENGERMAN: { if (!kind_town(GERMAN)) { return 0; } i=n;break; }
            case WHENFRENCH: { if (!kind_town(FRENCH)) { return 0; } i=n;break; }
            case WHENIRISH: { if (!kind_town(IRISH)) { return 0; } i=n;break; }
            case WHENPOLISH: { if (!kind_town(KINDEAST)) { return 0; } i=n;break; }
            case WHENNORDIC: { if (!kind_town(KINDNORDIC)) { return 0; } i=n;break; }
            case WHENENGLISH: { if (!kind_town(KINDENGLISH)) { return 0; } i=n;break; }
            case WHENNATIVE: { if (is_native(town.who[n].person.origin)) { i=n; } break; }
            case WHENHISTORY: {
                n=good_story(15,90,60);if (n<0) { return 0; }
                k=20;t->kind=deed_at(n)->kind;t->from_a=deed_at(n)->a;t->from_b=deed_at(n)->b;t->thing=deed_at(n)->thing;t->year=deed_at(n)->year;
                i=spot_of(t->from_a);if (i==NOBODY||resident_age(i,year)<18) { i=pick_resident(year,0,NOBODY); }
                break;
            }
            case WHENRIVER: { if (!world.land.river) { return 0; } i=n;break; }
            case WHENHIGH: { if (!world.land.high) { return 0; } i=n;break; }
            case WHENLEAD: { if (town.who[n].person.lead>=LEADTIRED) { i=n; } break; }
            case WHENANY: { i=n;break; }
            default: {
                if (g==NULL) { return 0; }
                i=n;
                if (s->when==WHENWIFE&&!house.married) { return 0; }
                if (s->when==WHENMADWIFE&&(!house.married||life.trust>1)) { return 0; }
                if (s->when==WHENKIDS&&!labor.kid_count) { return 0; }
                if (s->when==WHENCREW&&!labor.hired) { return 0; }
                if (s->when==WHENYOURICH&&g->money<bigger(40,town_dollars(160))) { return 0; }
                if (s->when==WHENYOUPOOR&&g->money>bigger(4,town_dollars(14))) { return 0; }
                if (s->when==WHENDRY&&weather.rain[home_area()]>=85) { return 0; }
                if (s->when==WHENWET&&weather.rain[home_area()]<=118) { return 0; }
                if (s->when==WHENWAR&&!draft_war_going()) { return 0; }
                if (s->when==WHENSTRESS&&world.mind.stress<55) { return 0; }
                if (s->when==WHENLIKED&&town.standing<60) { return 0; }
                if (s->when==WHENHATED&&town.standing>25) { return 0; }
                if (s->when==WHENYOUROLD&&farmer_age(year)<56) { return 0; }
            }
        }
    }
    if (i==NOBODY||i<0||resident_age(i,year)<16||world.soul[i].jail) { return 0; }
    if (j==NOBODY) { for (k=0;k<12&&j==NOBODY;k++) { j=pick_resident(year,0,i);if (j!=NOBODY&&(town.who[i].spouse==j||close_kin(i,j)||world.soul[j].jail)) { j=NOBODY; } } }
    if (j==NOBODY) { return 0; }
    t->a=rec_of(i);t->b=rec_of(j);
    if (t->plot<0) { for (n=0;n<PLOTS;n++) { if (world.plot[n].used&&world.plot[n].owner==t->a&&plot_table[plot_kind(n)].shop) { t->plot=n;break; } } }
    if (t->plot<0) { t->plot=home_plot(i); }
    if (t->plot>=0) { t->built=world.plot[t->plot].built;t->was=plot_table[plot_kind(t->plot)].shop?pack_plot(t->plot):0; }
    return 1;
}
/* somebody left or died. Their kids carry on with it, or it's over. Returns 0 when it's over */
int tale_goes_on(struct tale* t) {
    int n,k,*who;
    for (k=0;k<2;k++) {
        who=k?&t->b:&t->a;
        if (spot_of(*who)!=NOBODY) { continue; }
        for (n=0;n<TOWNSPOTS;n++) { if (*who&&town.who[n].used&&resident_age(n,world.now)>=16&&(world.rec[world.soul[n].rec].father==*who||world.rec[world.soul[n].rec].mother==*who)&&world.soul[n].rec!=(k?t->a:t->b)) { break; } }
        if (n==TOWNSPOTS) { return 0; }
        *who=world.soul[n].rec;
    }
    if (t->plot>=0&&(!world.plot[t->plot].used||world.plot[t->plot].built!=t->built)) { return 0; }
    return 1;
}

/* ─── what it does ──────────────────────────────────────────────── */

int number_at(const char* p) { int n=0,minus=0;if (*p=='-'||*p=='+') { minus=*p=='-';p++; } for (;*p>='0'&&*p<='9';p++) { n=n*10+*p-'0'; } return minus?-n:n; }
int is_word(const char* p,const char* word) { for (;*word;word++,p++) { if (*p!=*word) { return 0; } } return *p=='\0'||*p=='|'||*p==' '||*p=='+'||*p=='-'||*p==':'; }
int word_number(const char* p) { for (;*p&&*p!=' '&&*p!='|';p++) { if (*p=='+'||*p=='-') { return number_at(p); } } return 0; }
struct tale* free_tale() { int n;for (n=0;n<TALES;n++) { if (!world.tale[n].used) { return &world.tale[n]; } } return NULL; }

/* one word. g is NULL when you aren't there. Returns 0 for a word nobody knows, so a test can find it */
int tale_does(struct game* g,struct tale* t,const char* p,int cost,int* ans) {
    int n=word_number(p),i=spot_of(t->a),j=spot_of(t->b),you=g!=NULL;
    struct building *plot=t->plot>=0?&world.plot[t->plot]:NULL;
    if (i==NOBODY||j==NOBODY) { return 1; }
    if (is_word(p,"pay")) { if (you&&cost) { pay_town(g,cost,"Things in town"); } }
    else if (is_word(p,"money")) { if (you) { n=n<0?-bigger(1,town_dollars(-n)):bigger(1,town_dollars(n));if (n<0) { n=-smaller(-n,bigger(g->money,0)); } g->money+=n;if (n) { book_add("Things in town",n);town_pay(JOBSHOPKEEPERS,-n); } } }
    else if (is_word(p,"harvest")) { if (you) { labor.bonus+=n; } }
    else if (is_word(p,"town")) { if (you) { standing_add(n>0?(n+1)/2:n); } }
    else if (is_word(p,"a")) { if (you) { bond_add(i,n>0?(n+2)/4:(n-2)/4); } }
    else if (is_word(p,"b")) { if (you) { bond_add(j,n>0?(n+2)/4:(n-2)/4); } }
    else if (is_word(p,"calm")) { if (you) { mind_calm(n); } }
    else if (is_word(p,"mood")) { if (you) { life.self.mood=keep_between(life.self.mood+n,0,100); } }
    else if (is_word(p,"trust")) { if (you&&house.married) { life.trust=keep_between(life.trust+n,0,5); } }
    else if (is_word(p,"morale")) { if (you&&labor.hired) { labor.morale=keep_between(labor.morale+n,0,100); } }
    else if (is_word(p,"learn")) { if (you) { mind_learn(keep_between(n,0,SKILLS-1),80); } }
    else if (is_word(p,"hurtyou")) { if (you) { world.mind.hurt=keep_between(world.mind.hurt+bigger(n,10),0,100); } }
    else if (is_word(p,"fightyou")) { if (you) { brawl(TOWNYOU,i); } }
    else if (is_word(p,"horse")) { if (you) { horses_add(n); } }
    else if (is_word(p,"divorce")) { if (you&&house.married) { outcome_more();divorce_talk(g,1,ans); } }
    else if (is_word(p,"near")) { for (n=0;n<NEARS;n++) { if (n!=NEARHOME&&world.near[n].used) { world.near[n].feel[NEARHOME]=keep_between(world.near[n].feel[NEARHOME]+word_number(p),-100,100); } } }
    else if (is_word(p,"ab")) { feel_add(i,j,n);feel_add(j,i,n); }
    else if (is_word(p,"sa")) { world.soul[i].stress=keep_between(world.soul[i].stress+n,0,99); }
    else if (is_word(p,"sb")) { world.soul[j].stress=keep_between(world.soul[j].stress+n,0,99); }
    else if (is_word(p,"cash")) { town.who[i].money=bigger(town.who[i].money+n,0); }
    else if (is_word(p,"cashb")) { town.who[j].money=bigger(town.who[j].money+n,0); }
    else if (is_word(p,"teach")) { learn(i,keep_between(n,0,SKILLS-1),100); }
    else if (is_word(p,"shop")) { if (plot!=NULL) { plot->cash=keep_between(plot->cash+n,-9,90); } }
    else if (is_word(p,"close")) { if (plot!=NULL&&plot_table[plot_kind(t->plot)].shop&&!plot->closed) { shop_fails(t->plot,world.now); } }
    else if (is_word(p,"reopen")) { if (plot!=NULL&&plot->closed&&plot_table[plot_kind(t->plot)].shop) { sell_shop(t->plot,i,world.now); } }
    else if (is_word(p,"sell")) { if (plot!=NULL&&plot->closed&&plot_table[plot_kind(t->plot)].shop) { sell_shop(t->plot,j,world.now); } }
    else if (is_word(p,"share")) { if (you&&plot!=NULL&&plot_table[plot_kind(t->plot)].shop) { plot->yours=1; } }
    else if (is_word(p,"burn")) { if (plot!=NULL) { plots_burn(t->plot,60); } }
    else if (is_word(p,"fix")) { if (plot!=NULL) { fix_up(plot,world.now); } }
    else if (is_word(p,"roof")) { if (plot!=NULL) { plot->shape=keep_between(plot->shape+n,5,100); } }
    else if (is_word(p,"movein")) { if (plot!=NULL&&plot_kind(t->plot)==PLOTHOUSE&&!plot->owner) { plot->owner=t->a; } }
    else if (is_word(p,"wed")) { if (town.who[i].spouse==NOBODY&&town.who[j].spouse==NOBODY&&!close_kin(i,j)&&town.who[i].person.female!=town.who[j].person.female&&resident_age(i,world.now)>=18&&resident_age(j,world.now)>=18) { marry_residents(i,j); } }
    else if (is_word(p,"part")) { if (town.who[i].spouse==j) { town.who[i].spouse=town.who[j].spouse=NOBODY;deed_add(DEEDDIVORCE,t->a,t->b,-1); } }
    else if (is_word(p,"dies")) { resident_dies(i,world.now," didn't make it home."); }
    else if (is_word(p,"leaves")) { town_tell(world.now,GRAY,"@ packed up and left without saying where.",i,NOBODY);resident_gone(i); }
    else if (is_word(p,"hurt")) { hurt_person(i,rand_range(1,WOUNDKINDS-1),bigger(n,25)); }
    else if (is_word(p,"hurtb")) { hurt_person(j,rand_range(1,WOUNDKINDS-1),bigger(n,25)); }
    else if (is_word(p,"jail")) { if (i!=town.mayor) { world.soul[i].jail=world.now+bigger(n,1);soul_memory(i,MEMWRONG,0,-40); } }
    else if (is_word(p,"jailb")) { if (j!=town.mayor) { world.soul[j].jail=world.now+bigger(n,1);soul_memory(j,MEMWRONG,0,-40); } }
    else if (is_word(p,"fight")) { brawl(i,j); }
    else if (is_word(p,"feud")) { start_feud(i,j,world.now);feel_add(i,j,-30);feel_add(j,i,-30); }
    else if (is_word(p,"peace")) { if (town.who[i].foe==j) { town.who[i].foe=town.who[j].foe=NOBODY; } feel_add(i,j,30);feel_add(j,i,30); }
    else if (is_word(p,"pals")) { if (town.who[i].pal==NOBODY&&town.who[j].pal==NOBODY&&town.who[i].foe!=j) { town.who[i].pal=j;town.who[j].pal=i; } feel_add(i,j,30);feel_add(j,i,30); }
    else if (is_word(p,"song")) { write_song(i); }
    else if (is_word(p,"make")) { make_thing(i); }
    else if (is_word(p,"gift")) { n=make_thing(i);if (you) { world.thing[n].owner=RECYOU; } else { world.thing[n].owner=t->b; } }
    else if (is_word(p,"join")) { if (world.soul[j].faith) { world.soul[i].faith=world.soul[j].faith; } }
    else if (is_word(p,"quitchurch")) { world.soul[i].faith=0; }
    else if (is_word(p,"beast")) { new_beast(world.now,-1); }
    else if (is_word(p,"bridge")) { int at=bridge_down();if (n>0) { if (at>=0) { build_bridge(at,world.now,j); } } else { for (at=0;at<BRIDGES;at++) { world.land.bridge[at].shape=keep_between(world.land.bridge[at].shape+n,0,100); } } }
    else if (is_word(p,"lead")) { town.who[i].person.lead=keep_between(town.who[i].person.lead+n,0,100); }
    else if (is_word(p,"leadb")) { town.who[j].person.lead=keep_between(town.who[j].person.lead+n,0,100); }
    else if (is_word(p,"mayor")) { if (town.mayor!=TOWNYOU) { town.mayor=i; } }
    else if (is_word(p,"did")) { for (;*p&&*p!=':';p++) { } n=find_tale_line(p+1);if (n<0) { return 0; } deed_add(DEEDTALE,t->a,t->b,n); }
    else { return 0; }
    return 1;
}
/* the whole list. The next step, if there's one, goes in t. Returns 0 when the story's over */
int tale_effects(struct game* g,struct tale* t,const char* p,int cost,int* ans) {
    int next=-1,wait=1,n,count;
    for (;*p&&*p!='|';) {
        if (*p==' ') { p++;continue; }
        if (*p=='>') {
            /* ">ONE,TWO:3" is either of them, in 3 years */
            const char* q;
            for (q=p+1,count=1;*q&&*q!=':'&&*q!=' '&&*q!='|';q++) { count+=*q==','; }
            wait=*q==':'?number_at(q+1):1;n=rand_range(1,count);
            for (q=p+1;n>1;q++) { n-=*q==','; }
            next=find_step(q);if (next<0) { print_text("NO STEP "); }
        } else if (!tale_does(g,t,p,cost,ans)) { print_text("NO WORD ");print_text(p);print_text("\n"); }
        while (*p&&*p!=' '&&*p!='|') { p++; }
    }
    if (next<0||!t->used) { mem_set(t,0,sizeof(*t));return 0; }
    t->used=next+1;t->due=world.now+wait;
    return 1;
}

/* ─── showing it ────────────────────────────────────────────────── */

int tale_luck=-1;                /* a test can set it to 0 or 1 */
const char* tale_letters="fswcgdtkme"; /* the skills, in order */
int tale_odds(const char* field,int* skill) {
    int n=number_at(field),k;
    for (;*field>='0'&&*field<='9';field++) { }
    for (*skill=-1,k=0;k<SKILLS;k++) { if (*field==tale_letters[k]) { *skill=k; } }
    return *skill<0?n:keep_between(n-15+world.mind.skill[*skill]*3,5,95);
}
/* "Buy it $8" costs what 8 dollars in 1800 is now. Returns how much */
int tale_label(char* out,const char* pick,const struct tale* t) {
    int cost=0,skill,at;
    char raw[200];
    raw[0]='\0';tale_story(raw,pick,t);
    for (at=0;raw[at];at++) {
        if (raw[at]!='$') { text_add_char(out,raw[at]);continue; }
        cost=bigger(1,town_dollars(number_at(raw+at+1)));text_add(out,"$");text_add_int(out,cost);while (raw[at+1]>='0'&&raw[at+1]<='9') { at++; }
    }
    if (tale_fields(pick)>=6) { text_add(out," (");text_add_int(out,tale_odds(tale_field(pick,1),&skill));text_add(out,"%)"); }
    return cost;
}
int has_word(const char* p,const char* word,int sign) { for (;*p&&*p!='|';p++) { if (is_word(p,word)) { return !sign||word_number(p)*sign>0; } while (*p&&*p!='|'&&*p!=' ') { p++; } if (*p!=' ') { return 0; } } return 0; }
/* what a list of words does, for people */
void tale_notes(const struct tale* t,const char* p,int on) {
    const char *a=add_first(t->a),*b=add_first(t->b);
    char x[200];
    int n;
    for (n=0;n<2;n++) {
        x[0]='\0';text_add(x,n?b:a);
        if (has_word(p,n?"b":"a",1)) { text_add(x," likes you more.");outcome_note(x,GREEN); } else if (has_word(p,n?"b":"a",-1)) { text_add(x," likes you less.");outcome_note(x,RED); }
    }
    x[0]='\0';text_add(x,a);text_add(x," and ");text_add(x,b);
    if (has_word(p,"wed",0)&&spot_of(t->a)!=NOBODY&&town.who[spot_of(t->a)].spouse!=NOBODY&&town.who[spot_of(t->a)].spouse==spot_of(t->b)) { text_add(x," are married.");outcome_note(x,GOLD); }
    else if (has_word(p,"part",0)) { text_add(x," are divorced.");outcome_note(x,ORANGE); }
    else if (has_word(p,"feud",0)||has_word(p,"ab",-1)) { text_add(x," get on worse now.");outcome_note(x,ORANGE); }
    else if (has_word(p,"ab",1)||has_word(p,"peace",0)||has_word(p,"pals",0)) { text_add(x," get on better now.");outcome_note(x,GREEN); }
    if (has_word(p,"near",0)) { outcome_note(has_word(p,"near",1)?"The other towns like yours more.":"The other towns like yours less.",has_word(p,"near",1)?GREEN:RED); }
    if (has_word(p,"did",0)) { outcome_note("It's in the town's book now.",CYAN); }
    if (on) { outcome_note("This isn't over.",YELLOW); }
}
/* what happened the last time, for when it's been a few years. how is the pick times 3 plus how it went, and one more, or 0 when you weren't in it */
void tale_before(const struct tale* t) {
    const struct tale_step* s;
    int how=t->how-1;
    event_before[0]='\0';
    if (!t->last) { return; }
    s=tale_step_at(t->last-1);
    copy_string(event_before,"Before this, \"");names_said=3;tale_story(event_before,s->title,t);text_add(event_before,"\": ");names_said=0;
    if (how<0) { tale_story(event_before,s->text,t); }
    else { tale_story(event_before,tale_field(s->pick[how/3],how%3==2?1:how%3?2:4),t); }
}
/* one step, with you in it. Returns 1 when it goes on */
int tale_ask(struct game* g,struct tale* t,int* ans) {
    const struct tale_step *s=tale_step_at(t->used-1);
    struct event_info e;
    char text[TALETEXT],title[90],label[TALEPICKS][200],line[TALETEXT];
    const char* options[TALEPICKS];
    struct tale was;
    int cost[TALEPICKS],count,n,pick,win=2,skill,on,i=spot_of(t->a),j=spot_of(t->b);
    tale_before(t);text[0]=title[0]='\0';names_said=0;tale_story(text,s->text,t);names_said=3;tale_story(title,s->title,t);
    for (count=0;count<TALEPICKS&&s->pick[count]!=NULL;count++) { label[count][0]='\0';cost[count]=tale_label(label[count],s->pick[count],t);options[count]=label[count]; }
    if (!count) { mem_set(t,0,sizeof(*t));return 0; }
    town_event(&e,title,count==1?CYAN:GOLD);scene_now=s->scene;
    if (name_part(s->text,'@')&&i!=NOBODY) { event_faces[0]=&town.who[i].person;event_names[0]=first_name(i);if (name_part(s->text,'#')&&j!=NOBODY) { event_faces[1]=&town.who[j].person;event_names[1]=first_name(j); } }
    pick=show_event(&e,text,count==1?option_ok:options,count,ans)-1;
    event_faces[0]=event_faces[1]=NULL;scene_now=NULL;event_before[0]='\0';
    if (cost[pick]&&cant_pay(g,cost[pick])) { mem_set(t,0,sizeof(*t));return 0; }
    n=tale_fields(s->pick[pick]);line[0]='\0';
    if (n>=6) { win=rand_range(1,100)<=tale_odds(tale_field(s->pick[pick],1),&skill);if (tale_luck>=0) { win=tale_luck; } if (skill>=0) { mind_learn(skill,40); } }
    tale_story(line,tale_field(s->pick[pick],win==2?1:win?2:4),t);
    if (line[0]) {
        /* the History and the news say what it's about too */
        history_tell(line);
        if (my_strlen(title)+my_strlen(line)<HISTORYLEN-4) { char whole[HISTORYLEN];copy_string(whole,title);text_add(whole,": ");text_add(whole,line);history_add_year(history_year,win==1?GREEN:win==0?ORANGE:CYAN,whole); }
        else { history_add_year(history_year,win==1?GREEN:win==0?ORANGE:CYAN,line); }
    }
    was=*t;on=tale_effects(g,t,tale_field(s->pick[pick],win==2?2:win?3:5),cost[pick],ans);
    if (on) { t->last=was.used;t->how=pick*3+win+1; }
    tale_notes(&was,tale_field(s->pick[pick],win==2?2:win?3:5),on);
    return on;
}
/* one step without you. They pick for themselves, and nobody asks who paid */
int tale_alone(struct tale* t) {
    const struct tale_step *s=tale_step_at(t->used-1);
    int count=0,pick,win,ans=1,n;
    while (count<TALEPICKS&&s->pick[count]!=NULL) { count++; }
    if (!count) { mem_set(t,0,sizeof(*t));return 0; }
    /* it's something to talk about, and that helps */
    if (spot_of(t->a)!=NOBODY) { world.soul[spot_of(t->a)].stress=bigger(world.soul[spot_of(t->a)].stress-15,0); }
    if (spot_of(t->b)!=NOBODY) { world.soul[spot_of(t->b)].stress=bigger(world.soul[spot_of(t->b)].stress-15,0); }
    pick=rand_range(0,count-1);win=tale_luck>=0?tale_luck:rand_range(0,1);
    n=t->used;
    if (!tale_effects(NULL,t,tale_field(s->pick[pick],tale_fields(s->pick[pick])<6?2:win?3:5),0,&ans)) { return 0; }
    t->last=n;t->how=0;
    return 1;
}
void tale_begins(struct tale* t,const struct tale* made,int step,int wait) { *t=*made;t->used=step+1;t->began=world.now;t->due=world.now+wait;world.told[step]=world.now; }
/* finds one that fits how things are now, one that hasn't been told for the longest time. most is WHENFARM for town ones only */
int tale_new(const struct game* g,struct tale* made,int most) {
    int tries,n,best=-1;
    struct tale t;
    for (tries=0;tries<60;tries++) {
        const struct tale_step *s;
        n=rand_range(0,tale_count()-1);s=tale_step_at(n);
        if (s->when==WHENNEVER||s->when>=most||(world.told[n]&&world.now-world.told[n]<30)||(best>=0&&world.told[n]>=world.told[best])) { continue; }
        mem_set(&t,0,sizeof(t));t.plot=-1;t.seed=rand_range(0,99999);
        if (!tale_cast(s,&t,g)) { continue; }
        best=n;*made=t;if (!world.told[n]&&tries>=6) { break; }
    }
    return best;
}
/* every deed comes through here. Some of them have consequences */
void tale_hook(int kind,int a,int b,int thing) {
    int n,k,count=0,list[16];
    struct tale *t=free_tale(),made;
    int i=spot_of(a);
    /* the hungry winter happened to everybody, whoever got found out is already gone, and a word belongs to the whole family */
    if (kind>=DEEDIDEA&&(a==0||kind==DEEDFOUNDOUT)) { n=i;i=pick_resident(world.now,0,spot_of(b));if (i==n) { i=NOBODY; } }
    if (kind==DEEDWORD&&i==NOBODY) { for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&town.who[n].family==world.rec[a].family&&resident_age(n,world.now)>=18) { i=n; } } }
    if (kind>=DEEDIDEA&&i!=NOBODY) { a=rec_of(i); }
    /* while you live here there are only a few going at a time, so you can keep up */
    if (!watching&&history_year>=1800&&farmer_age(history_year)>=18) { for (n=0;n<TALES;n++) { if (world.tale[n].used) { count++; } } if (count>=3) { return; } count=0; }
    if (kind==DEEDTALE||t==NULL||i==NOBODY||resident_age(i,world.now)<18||world.soul[i].jail||rand_range(1,100)>35) { return; }
    for (n=0;n<tale_count()&&count<16;n++) { if (tale_step_at(n)->when==WHENDEED+kind&&(!world.told[n]||world.now-world.told[n]>=15)) { list[count++]=n; } }
    if (!count) { return; }
    mem_set(&made,0,sizeof(made));made.plot=-1;made.seed=rand_range(0,99999);made.a=a;made.b=b;made.kind=kind;made.from_a=a;made.from_b=b;made.thing=thing;made.year=world.now;
    if (spot_of(b)==NOBODY) { for (k=0;k<12;k++) { n=pick_resident(world.now,0,i);if (n!=NOBODY&&town.who[i].spouse!=n&&!close_kin(i,n)) { made.b=rec_of(n);break; } } if (k==12) { return; } }
    for (k=0;k<PLOTS;k++) { if (world.plot[k].used&&plot_table[plot_kind(k)].shop&&(world.plot[k].owner==a||world.plot[k].ran==a)) { made.plot=k; } }
    if (made.plot<0) { made.plot=home_plot(i); }
    if (made.plot>=0) { made.built=world.plot[made.plot].built;made.was=plot_table[plot_kind(made.plot)].shop?pack_plot(made.plot):0; }
    tale_begins(t,&made,list[rand_range(0,count-1)],rand_range(1,3));
}

/* before you came, and while you're a kid, they don't wait for you. rest: only the ones that are late */
void tales_alone(int year,int rest) {
    struct tale made,*t;
    int n,k;
    for (n=0;n<TALES;n++) {
        t=&world.tale[n];
        if (!t->used||t->due>year-rest) { continue; }
        for (k=0;k<6&&t->used&&t->due<=year-rest;k++) { if (!tale_goes_on(t)) { mem_set(t,0,sizeof(*t));break; } if (!tale_alone(t)) { break; } }
    }
    if (rest||rand_range(1,100)>60) { return; }
    t=free_tale();if (t==NULL) { return; }
    n=tale_new(NULL,&made,WHENFARM);
    if (n>=0) { tale_begins(t,&made,n,0); }
}
/* what kind of thing gets to ask you something this year. A story you're in the middle of comes first */
void turn_roll() {
    int n,roll=rand_range(1,100);
    turn_events=0;
    turn_kind=roll<=35?TURNTOWN:roll<=60?TURNTALE:roll<=82?TURNFAMILY:TURNFARM;
    for (n=0;n<TALES;n++) { if (world.tale[n].used&&world.tale[n].due<=history_year) { turn_kind=TURNTALE; } }
}
/* one step of a story, and any more of it that happens right away */
void tale_run(struct game* g,struct tale* t,int* ans) {
    int n;
    for (n=0;n<6&&t->used&&t->due<=g->year;n++) {
        if (n) { outcome_more(); }
        if (!tale_ask(g,t,ans)) { break; }
        if (t->used&&t->due<=g->year&&!tale_goes_on(t)) { mem_set(t,0,sizeof(*t)); }
    }
    outcome_show(ans);
}
/* the one that's been waiting longest, or a new one when none are going. One a year. Returns how many you had to decide about */
int tales_year(struct game* g,int* ans) {
    struct tale made,*t;
    int n,at=-1,going=0;
    if (farmer_age(g->year)<18) { tales_alone(g->year,0);return 0; }
    world.now=g->year;
    for (n=0;n<TALES;n++) {
        t=&world.tale[n];
        if (!t->used) { continue; }
        if (t->due<=g->year&&!tale_goes_on(t)) { mem_set(t,0,sizeof(*t));continue; }
        going++;
        if (t->due<=g->year&&(at<0||t->due<world.tale[at].due)) { at=n; }
    }
    if (at>=0) {
        if (!turn_open(TURNTALE)) { tales_alone(g->year,6);return 0; }
        tale_run(g,&world.tale[at],ans);return 1;
    }
    if (going>=2||!turn_open(TURNTALE)||(t=free_tale())==NULL) { return 0; }
    n=tale_new(g,&made,WHENDEED);if (n<0) { return 0; }
    tale_begins(t,&made,n,0);tale_run(g,t,ans);
    return 1;
}
int tales_fine() {
    int n;
    for (n=0;n<TALES;n++) { const struct tale *t=&world.tale[n];if (!in_range(t->used,tale_count()+1)||!in_range(t->a,RECORDS)||!in_range(t->b,RECORDS)||!in_range(t->from_a,RECORDS)||!in_range(t->from_b,RECORDS)||!in_range(t->kind,DEEDKINDS)||t->plot<-1||t->plot>=PLOTS||t->seed<0) { return 0; } }
    return tale_count()<=TALEMOST;
}

/* ═══ you and the town ══════════════════════════════════════════════════ */

void town_year(struct game* g,int* ans) {
    town_debts(g);shop_pay(g);mind_year(g);marriage_year(g);home_wells_year(g);deep_home_year(g);
    if (!turn_open(TURNTOWN)) { return; }
    if (farmer_age(g->year)>=18&&(world.mind.stress>=70||rand_range(1,100)<=15)&&mind_visit(ans)) { outcome_show(ans);return; }
    if (house.married&&life.trust==0&&rand_range(1,100)<=30&&divorce_talk(g,1,ans)) { outcome_show(ans);return; }
    if (town.mayor==TOWNYOU&&rand_range(1,100)<=45) { mayor_visitors(g,ans);outcome_show(ans);return; }
    if (farmer_age(g->year)>=18&&land_visits(g,ans)) { outcome_show(ans);return; }
    if (farmer_age(g->year)>=18&&soul_visits(g,ans)) { outcome_show(ans);return; }
    if (farmer_age(g->year)>=18&&rand_range(1,100)<=50) { town_visits(g,ans);outcome_show(ans); }
}

#endif
