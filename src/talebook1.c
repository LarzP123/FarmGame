#ifndef TALEBOOK1
#define TALEBOOK1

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

#endif
