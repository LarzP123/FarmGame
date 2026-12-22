#ifndef TALEBOOK1
#define TALEBOOK1

/* stories, see tales.c for how to read one */
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_step tale_book1[]={
    { "PIE1","The pie that did it","Bake Sale",WHENSHOP,0,0,
        "@ has started selling ~p in the window of %, {next to the nails/right on top of the soap/under a small flag}. # says that recipe belongs to #'s grandmother, who is dead, and who # says is furious.", {
        "Try both and pick @'s|# watched you chew the whole time.|a+3 b-2 did:PIEWAR >PIE2:1",
        "Try both and pick #'s|@ took the flag down.|b+3 a-2 did:PIEWAR >PIE2:1",
        "Say you're full|Nobody believed you, but nobody could prove it.|ab-10 >PIE2:2" } },
    { "PIE2","The second pie","The poison pen",WHENNEVER,0,0,
        "# has opened a table right across from % and is giving ~p away for free. @ is {losing money/losing sleep/up to four pies a day}. Somebody put a ~n in the middle of it all and it's eaten both kinds.", {
        "Tell them to have a contest|You're the judge now. Nobody else would do it.|>PIE3:1",
        "Lend @ $6 to buy better flour|The flour is very good. So is @'s mood.|pay a+4 shop+5 >PIE3:1",
        "Follow the ~n|It's asleep behind the church with a crust on its nose. Best day of its life.|calm+4 >PIE4:1" } },
    { "PIE3","The Great Pie Judging","County Fair",WHENNEVER,0,0,
        "Everybody came. @'s pie is {leaning/smoking a little/enormous}. #'s pie has a face on it. The whole town's looking at your fork.", {
        "It's @'s pie|The cheer broke a window at %.|a+5 b-4 town+2 shop+6 did:PIEWON >PIE5:2",
        "It's #'s pie|# cried. @ ate the losing pie alone, all of it.|b+5 a-4 cashb+4 did:PIELOST >PIE5:2",
        "Call it a tie and run|50f|You got to the fence first.|town+1 ab+15 did:PIETIE|You did not get to the fence first. It was mostly crust.|mood-5 ab+25 did:PIETIE" } },
    { "PIE4","The ~n and the pie","What people say",WHENNEVER,0,0,
        "The ~n that ate the pies got so fat that people come from ~o to see it. @ says it's @'s ~n. # says it was #'s pie that did it.", {
        "Charge a penny to look|Turns out everybody wants to see it twice.|money+6 town+1 >PIE5:2",
        "Let them share it|Tuesdays it's @'s. Fridays it's #'s. Sundays it does what it wants.|ab+25 did:PIEBEAST",NULL } },
    { "PIE5","Pie, years later","The recipe",WHENNEVER,0,0,
        "It's been ~y years since the pie business. @ found the old recipe card. On the back, in #'s grandmother's writing, it says \"{got this one from @'s family/from the side of a box/this is terrible, add lard}.\"", {
        "Give the card to #|# read it, sat down, and laughed until people came to check.|ab+30 peace a+2 b+2 did:PIECARD",
        "Burn it|Some things are better left warm.|a+2",NULL } },
    { "RENT1","The rent on %","Loan Offer",WHENSHOP,0,0,
        "@ is behind on %. The {bank/landlord from ~o/man with the small hat} wants it by {Friday/the first snow/yesterday}. @ is selling the shelves, which makes it hard to have things on them.", {
        "Pay it, $12|@ wrote your name on the wall in chalk where the shelf was.|pay a+7 shop+12 town+1 >RENT2:3",
        "Buy a shelf, $2|It's a good shelf.|pay a+3 shop+2 >RENT3:1",
        "Tell @ to hang on|@ said hanging on was the plan already.|>RENT3:1" } },
    { "RENT2","@ remembers","The money comes back",WHENNEVER,0,0,
        "It's been ~y years since you paid the rent on %. @ came all the way out here with {an envelope/a ham/both a ham and an envelope}.", {
        "Take it|There was extra. @ said it's called interest, and it felt nice to say.|money+16 a+3 did:RENTPAID",
        "Tell @ to keep it|@ went home and put up a sign that says NO CHARGE with your name under it.|a+8 share did:RENTKEPT",NULL } },
    { "RENT3","The man with the paper","The poison pen",WHENNEVER,0,0,
        "He's nailing a paper to the door of % right now. @ is {holding the door/holding the hammer hostage/standing very still}. It says ten days.", {
        "Talk him down|55t|He took the paper off, and then he took his hat off.|a+6 shop+6 did:RENTSAVED|He nailed a second paper over the first one.|close a+2",
        "Pay it all, $18|He looked disappointed. He likes the nailing.|pay a+9 shop+15 did:RENTSAVED >RENT2:4",
        "Go home|You could hear the hammer from the road.|close" } },
    { "SALE1","The sign's still there","A shop went broke",WHENSALE,0,0,
        "The FOR SALE sign on % is {crooked now/a home for wasps/starting to look like the name of the place}. @ walks past it every morning and tips a hat to it.", {
        "Tell @ it'll come back|@ nodded a long time.|a+3 sa-10 >SALE2:1",
        "Straighten the sign|It looks worse straight.|town+1 >SALE2,SALE3:1",
        "Take the long way round|You're not the only one. There's a path now.|>SALE3:1" } },
    { "SALE2","@ wants another go","Hat in hand",WHENNEVER,0,0,
        "@ has a plan for %. It's written on {a napkin/the back of the FOR SALE sign/@'s arm}. It needs $15 and a person who doesn't ask about the arithmetic.", {
        "Put in $15|You own a piece of it now. It's one of the pieces with a leak.|pay a+8 reopen share did:SALEBACK >SALE4:3",
        "Check the arithmetic|50t|You found the mistake. It was a good mistake, it was in the right direction.|reopen a+5 did:SALEBACK >SALE4:3|There were two more mistakes behind that one.|a-1 sa+10",
        "Say it's a nice plan|@ folded it very small.|a-1" } },
    { "SALE3","A light in %","Haunted Barn",WHENNEVER,0,0,
        "The place is shut, but there's a light in the window at night. {Somebody's humming/Somebody's hammering/It smells like ~f}.", {
        "Knock|It's #. \"The rent's good,\" said #. There's no rent.|b+2 >SALE5:1",
        "Bring $1 of bread and leave it on the step|It was gone in the morning, and the step was swept.|pay calm+5 >SALE5:1",
        "Leave it be|You sleep in your own bed and wonder.|" } },
    { "SALE4","How it's going at %","General Store",WHENNEVER,0,0,
        "~y years on, and % is {packed/packed on Saturdays/open, anyway}. @ hung the old FOR SALE sign over the counter, for luck.", {
        "Ask about your share|@ counted it out in front of everybody, slowly, twice.|money+14 a+2",
        "Buy a round of ~k for the place, $3|You're the best owner of a small leaky part they've ever had.|pay town+4 a+3 shop+4",
        "Just look around|You bought something. You're not sure what it is.|calm+3" } },
    { "SALE5","# isn't leaving","Hat in hand",WHENNEVER,0,0,
        "# has been living in % so long that people have started buying things there. # didn't have anything to sell, so # sold {the shutters/advice/the previous owner's hats}. It's going great.", {
        "Help # buy it right, $8|# signed the paper with a very big signature.|pay b+7 sell did:SQUAT",
        "Tell the owner of the paper|Well, somebody had to. Nobody says so, though.|b-5 town-1",
        "Buy a hat|It fits. It has somebody else's name in it.|calm+4 >SALE6:2" } },
    { "SALE6","The hat was somebody's","The heirloom",WHENNEVER,0,0,
        "A stranger from ~o stopped you on the road. \"That's my {uncle's/dead husband's/own} hat,\" said the stranger, \"and there was a deed sewn in it.\" There is. It's for %.", {
        "Give it back|The stranger tore the deed in half and gave # one half. Nobody knows what that does, but it was kind.|b+4 town+2 sell did:HATDEED",
        "Give it to #|# framed it. The stranger framed the hole in the hat.|b+7 sell did:HATDEED",
        "Say it's a different hat|It has the name in it.|town-1" } },
    { "PART1","Partners","Somebody has a plan",WHENPALS,0,0,
        "@ and # want to go into business. They agree on {everything/the name/lunch}. They don't know what they'd sell yet.", {
        "Tell them ~f|They'd never thought of it. They eat it every day.|a+2 b+2 cash+3 cashb+3 did:PARTNERS >PART2:2",
        "Tell them don't|They shook your hand and did it anyway.|did:PARTNERS >PART2:2",
        "Put $8 in|They gave you a third of a handshake.|pay a+4 b+4 cash+5 cashb+5 did:PARTNERS >PART3:3" } },
    { "PART2","One of them's been counting","Card Game",WHENNEVER,0,0,
        "@ says the box was {short/lighter/a different box}. # says @ can't count. It's the first time they've ever stood on different sides of a room.", {
        "Count it yourself|60k|It's all there. There was a ~t on top of some of it.|ab+20 a+2 b+2|You got a third number.|ab-20 >PART4:1",
        "Ask # straight out|# went red. It was for a present. For @. It's a ~t.|ab+30 b+1 >PART3:2",
        "Stay out of it|They took one side of the room each.|ab-15 >PART4:1" } },
    { "PART3","The business grew legs","General Store",WHENNEVER,0,0,
        "It's ~y years on, and @ and # sell to three towns. They ship to ~o in barrels. Nobody's ever told you what's in the barrels.", {
        "Ask|\"Barrels,\" said @. \"Smaller ones,\" said #.|money+10 calm+3 did:BARRELS",
        "Ask for your money|They gave it to you in a barrel.|money+20 a-1 b-1",
        "Don't ask|This is why they like you.|a+2 b+2 money+6" } },
    { "PART4","They split the shop down the middle","The bell is gone",WHENNEVER,0,0,
        "@ and # sawed the counter in half. You have to pay for {the bread on one side and the butter on the other/one boot at a time/the string and then the box}.", {
        "Buy one of each, $2|It took an hour. They both said thank you and neither heard the other.|pay a+2 b+2 >PART5:3",
        "Bring a saw and offer to help|They laughed at the same time and then got angry about it.|ab+15 >PART5:2",
        "Shop in ~o|A lot of people do now.|cash-3 cashb-3 feud" } },
    { "PART5","The line on the floor","Christmas",WHENNEVER,0,0,
        "Somebody painted over the line in the middle of the floor last night. @ thinks # did it. # thinks @ did it. They've each {bought the other a present/been nice all day to get even/said \"well, well\" twice}.", {
        "Say nothing. You did it|Some things you take to the grave.|ab+35 pals calm+6 did:LINEGONE",
        "Say it was the ~n|It has paint on its feet, too. That's strange, because it was you.|ab+35 pals did:LINEGONE",NULL } },
    { "NEWSHOP1","The machine in the window","Traveling Salesman",WHENSHOP,1850,0,
        "@ put a machine in the window of % that {peels an apple in one second/sews a button to anything/counts money and is wrong}. People stand there with their mouths open. It cost @ everything.", {
        "Try it|It did something to your hat.|a+2 shop+3 >NEWSHOP2:1",
        "Buy one, $9|It's in the barn now. It's still going.|pay a+4 shop+8 harvest+3 >NEWSHOP2:1",
        "Ask what it's for|@ got quiet.|a-1 >NEWSHOP3:1" } },
    { "NEWSHOP2","The machine's loose","Tractor Trouble",WHENNEVER,0,0,
        "The machine from % got a belt around the wrong wheel and is going down the road. It has {a curtain/a small fence/#'s hat}. @ is running next to it, talking to it.", {
        "Throw a ~t in it|60s|It stopped. It had been so happy.|a+3 town+3 did:MACHINE >NEWSHOP3:2|It has the ~t now.|a-1 hurtb+30 did:MACHINE >NEWSHOP3:2",
        "Hold the gate open|It went through and out, and it's in ~o by now.|near-5 did:MACHINE",
        "Get up on the wagon|Best seat in the county.|calm+6 hurtb+25 did:MACHINE >NEWSHOP3:2" } },
    { "NEWSHOP3","What it was for","Patent Office Fire",WHENNEVER,0,0,
        "A man in a good coat came about @'s machine. He says it's really for {canning/hats/mining salt}, and he'd like to buy the idea for a lot of money.", {
        "Tell @ to hold out for more|50t|He doubled it. @ bought you lunch for a year.|cash+20 a+6 money+10 did:PATENT|He got on the train. @ is looking at the train.|a-5",
        "Tell @ to take it|@ took it and slept two days.|cash+14 a+3 did:PATENT",
        "Tell him it eats fences|He wrote that down very happily.|cash+8 a+1" } },
    { "FIREINS1","A paper that pays if it burns","The Oil Man Is Back",WHENSHOP,1825,0,
        "@ bought a paper that pays if % burns down. @ keeps saying {what a shame that would be/how dry it's been/how old the stove is}, a little cheerfully.", {
        "Tell ~s|There's a bucket by the door now, and somebody sitting on it.|a-4 town+2 did:BUCKET",
        "Tell @ about jail|@ said \"who said anything about jail,\" and sat down.|a+1 sa+10 >FIREINS3:2",
        "Say nothing|You said good night. @ said \"it might be\".|>FIREINS2:1" } },
    { "FIREINS2","It burned","Fire in town",WHENNEVER,0,0,
        "% burned last night. @ was {in ~o, and has nine witnesses/fully dressed at 3 in the morning/holding the good clock}. The man with the paper is here and he'd like to know if you saw anything.", {
        "Tell him|They took @ away in a wagon. @ waved.|burn jail+4 a-8 town+1 did:INSCAUGHT",
        "Say it was the ~n|50t|He wrote \"~n\" in his book and paid.|burn cash+15 a+7 did:INSPAID >FIREINS4:4|He talked to the ~n for an hour, and then he arrested @.|burn jail+3 did:INSCAUGHT",
        "Say you sleep well|He nodded. Everybody around here sleeps so well.|burn cash+12 did:INSPAID >FIREINS4:4" } },
    { "FIREINS3","@ couldn't do it","Hat in hand",WHENNEVER,0,0,
        "@ stood outside % with a match all night, and then went in and {swept/fixed the stove/baked}. It's never looked better.", {
        "Go in and buy something, $2|It smelled like soap in there.|pay a+4 shop+6 fix did:MATCH",
        "Tell @ it looks nice|@ cried on a box of nails.|a+4 fix sa-20 did:MATCH",NULL } },
    { "FIREINS4","@'s been carrying it","The new preacher",WHENNEVER,0,0,
        "It's been ~y years. @ got you alone at the {fence/fair/pump}. \"I burned it,\" said @. \"The shop. For the money. Everybody knows, don't they.\"", {
        "Say everybody does|\"Well,\" said @. \"That was a lot of worrying for nothing.\"|a+5 sa-30 did:FIRETOLD",
        "Say nobody does|@ told the next nine people to be sure.|a+2 town+1 did:FIRETOLD",NULL } },
    { "DOCSHOP1","The cure for everything","Snake Oil",WHENDOCTOR,0,0,
        "@ has a new medicine. It's {green/warm/moving}. It cures {coughs, sadness and mice/everything on the list, and the list's long/whatever it is you've got}. # drank a bottle and has been awake since Tuesday.", {
        "Try some|45d|You've never felt so good. You fixed the roof at midnight.|calm+10 harvest+3 a+2 >DOCSHOP2:1|You could taste colors.|hurtyou+15 a-1 >DOCSHOP2:1",
        "Buy a crate and sell it, $8|You sold it all in ~o and didn't stay.|pay money+20 near-6 did:TONIC >DOCSHOP3:2",
        "Pour it on the weeds|They're gone. So is the fence.|harvest+2 >DOCSHOP2:1" } },
    { "DOCSHOP2","Everybody's on it","What people say",WHENNEVER,0,0,
        "Half the town drinks @'s medicine now. The {choir sings twice as fast/fields are plowed by four in the morning/checkers games last nine minutes}. # hasn't blinked at you in a while.", {
        "Ask what's in it|\"Mostly the bottle,\" said @.|a-1 >DOCSHOP4:1",
        "Enjoy the choir|They did the whole book. Both ways.|calm+4 >DOCSHOP4:2",
        "Tell the paper|It ran on page one. Sales doubled.|cash+8 a-3 did:TONIC >DOCSHOP4:1" } },
    { "DOCSHOP3","People from ~o","Somebody's mad at you",WHENNEVER,0,0,
        "Some people from ~o are here about the medicine you sold. They've brought {the empty bottles/a cousin who hums now/a rope, but they say it's for the wagon}.", {
        "Give their money back, $10|They counted it and left the cousin.|pay near+8 town+1",
        "Say you're not you|40t|They bowed to you, for some reason, and left.|calm+3|Your name's on the barn.|mood-10 hurtyou+20 near-5",
        "Point at @'s house|You could hear it from here.|a-6 hurt+35 did:TONICMOB" } },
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
        "@ the smith is supposed to be making hinges. @ is making a sword. \"{It asked me to/There's enough hinges/Just the one},\" said @.", {
        "Tell @ to finish it|The hammering went on all week, and then it stopped, and everybody listened.|a+3 make >SMITH2:1",
        "Tell @ you need a hinge|You got the hinge. It's sharp.|a-1 harvest+1 >SMITH2:2",
        "Hold the light|You learned a lot about where not to stand.|learn+1 a+2 >SMITH2:1" } },
    { "SMITH2","What do you do with a sword","A thing with a name",WHENNEVER,0,0,
        "@ has a sword now and no war. @ has {cut a pumpkin/cut every pumpkin/knighted #}.", {
        "Hang it in the church|It's over the door now. People stand up straighter.|a+2 town+2 did:SWORD >SMITH3:9",
        "Buy it, $14|It's over your stove.|pay a+5 gift did:SWORD",
        "Get knighted|Rise, whoever you are.|calm+5 mood+5 did:KNIGHT" } },
    { "SMITH3","Somebody took the sword","Somebody was in",WHENNEVER,0,0,
        "The sword's gone from over the church door. It was there ~y years. There's {mud/feathers/one glove} on the floor. # is walking a little stiff on one side.", {
        "Ask # to sit down|# couldn't.|b-2 town+1 did:SWORDBACK",
        "Leave the door open tonight|It was back in the morning, polished.|b+3 did:SWORDBACK",
        "Tell ~s|# is in jail, sitting very carefully.|b-5 jailb+1 did:SWORDBACK" } },
    { "MILL1","The stone's cracked","Broken Plow",WHENMILLER,0,0,
        "The millstone cracked. @'s flour has {gravel/a lot of gravel/a coin} in it now. A new stone's $20 and comes by {river/ox/a man named Lars}.", {
        "Pay for half, $10|@ named the stone after you. It weighs a ton.|pay a+7 town+2 did:STONE >MILL2:2",
        "Buy your flour in ~o|You weren't alone on the road.|cash-6 near+4 >MILL2:1",
        "Chew carefully|You found the coin.|money+1 >MILL2:1" } },
    { "MILL2","The old stone","Buried Treasure",WHENNEVER,0,0,
        "They rolled the old stone out of the mill and it {kept rolling/went through #'s fence/is in the river, standing up}. There was a tin box under where it used to be.", {
        "Open it|Seeds. A hundred years old, and every one of them came up.|harvest+4 a+2 did:OLDSEED",
        "Give it to @|It had @'s great-grandfather's teeth in it, and a note that said \"ha\".|a+4 did:OLDTEETH",
        "Go get the stone first|50f|You stopped it with a tree.|town+3 b+2|It stopped when it was ready.|b-1" } },
    { "BARK1","Somebody never paid","Behind the tavern",WHENBARKEEP,0,0,
        "@ has a list behind the bar of who owes what. # owes for {eleven years/one very big night/a chair, a window and a piano}. # says the list's wrong. The list has little drawings.", {
        "Pay #'s, $7|# can look at the bar again.|pay b+7 a+2 did:TABPAID >BARK2:3",
        "Lose the list|50t|It was in the stove by accident. Everybody bought you a drink.|town+5 a-4 did:LISTGONE|There's a second list. You're on it.|town-1 a-3",
        "Look at the drawings|They're good. The one of # is very good.|calm+3 >BARK3:1" } },
    { "BARK2","# has something for you","The money comes back",WHENNEVER,0,0,
        "# came by. \"~y years ago you paid my list,\" said #. \"I haven't had a drink since. I've had {pie/opinions/a garden}.\" # is holding out a ~t.", {
        "Take it|You have a ~t now. It means more than a ~t.|b+5 calm+6 did:DRYYEARS",
        "Say # doesn't owe you|\"I know,\" said #. \"That's why it's a present.\"|b+5 town+2 did:DRYYEARS",NULL } },
    { "BARK3","The barkeep's a painter","The family picture",WHENNEVER,0,0,
        "Somebody framed one of @'s drawings, and a man from the city paid real money for it. @ is drawing everybody now. {# won't sit still/# insisted on the hat/# wants a thinner one}.", {
        "Sit for one|It's you all right. It's got your bad ear.|a+3 calm+4 cash+6 did:PAINTER",
        "Buy the one of #, $5|It hangs in the hall. # visits it.|pay a+4 b+3 cash+6 did:PAINTER",
        "Get your drink|It took a while. @ was shading.|cash+4" } },
    { "STORE1","The store has a cat","The dog",WHENSTORE,0,0,
        "@'s store has a cat now, and it's {on the butter/in the till/wearing a tag that says 4 cents}. The mice left. So did some of the customers.", {
        "Buy something with hair on it|It was cheese, probably.|a+2 cash+2 >STORE2:2",
        "Pay 4 cents for the cat|It cost four cents, and it walked back by lunch. You've bought it six times now.|a+3 did:STORECAT",
        "Pet it|It bit you, and then sat on you.|calm+5 >STORE2:2" } },
    { "STORE2","The cat's the boss","mayor",WHENNEVER,0,0,
        "People ask the cat now. It {sits on the one it likes/walks away from bad butter/looked at # for a full minute and # confessed}. @ says it's been a very good year.", {
        "Ask it about the harvest|It lay down on the oats.|harvest+3 calm+3 did:CATKNOWS",
        "Run it for mayor|It got votes. It got a lot of votes.|town+2 did:CATVOTE >STORE3:3",
        "Say it's a cat|Everybody looked at you, and so did the cat.|town-1" } },
    { "STORE3","What the cat left","A funeral",WHENNEVER,0,0,
        "The store cat died, after ~y years. It was {asleep on the scale/in the window/on the good hats}. @ shut the shop for a day. There's a line down the road, and it's all of them.", {
        "Say a few words|60t|\"It knew us,\" you said, \"and it stayed.\" Nobody could follow that.|town+6 a+5 did:CATGONE|You said \"cat\" and couldn't go on. It was enough.|town+4 a+4 did:CATGONE",
        "Bring fish|There was already a lot of fish.|a+3 did:CATGONE",NULL } },
    { "RICH1","@ has too much money","Rich Uncle",WHENRICH,0,0,
        "@ is building {a tower/a second house for the hats/a fountain with @ in it}. It's the tallest thing in town, and it isn't finished, and @ keeps looking at it from your yard.", {
        "Tell @ the town needs a school more|50t|@ looked at the school a while. It's the tallest school in the county now.|town+5 a+2 cash-10 did:RICHSCHOOL|\"They can look at the tower,\" said @.|a-2 >RICH2:2",
        "Say it's very tall|@ added a piece.|a+3 cash-5 >RICH2:2",
        "Rent @ your yard to look from|@ paid you anyway. It's nice to be that rich.|money+8 a+1 >RICH2:2" } },
    { "RICH2","It's leaning","Earthquake",WHENNEVER,0,0,
        "@'s tower is leaning toward {#'s house/the church/your yard, exactly}. @ says it's the ground that's leaning.", {
        "Prop it up with a tree|55w|It leans on the tree and the tree leans back. They've been together since.|a+4 town+2 did:LEANING|Now there's a tree on #'s house, and a tower on the tree.|b-3 hurtb+25 did:TOWERFELL >RICH3:1",
        "Sell tickets|People came from ~o to stand on the side it isn't leaning toward.|money+9 near+6 did:LEANING",
        "Move your chickens|That was wise.|harvest+1 did:TOWERFELL >RICH3:1" } },
    { "RICH3","@ lost it all","Hat in hand",WHENNEVER,0,0,
        "The tower took @'s money with it. @ is at your door with {the good hat/one spoon, silver/a brick, for sentimental reasons}, asking if there's work.", {
        "Give @ a job|@ is the best-dressed person who's ever shoveled for you.|a+7 harvest+4 cash+3 did:SHOVEL >RICH4:3",
        "Give @ supper|@ ate like it was the first one. It might've been.|a+4 sa-10 did:SHOVEL",
        "Say it's a nice brick|@ left it to you.|a-2" } },
    { "RICH4","@ got rich again","Railroad Survey",WHENNEVER,0,0,
        "@ worked for you ~y years ago with a shovel. Now @ {sells shovels/owns the hole/has a railroad, a small one}. There's a wagon in your yard with a bow on it.", {
        "Look in the wagon|A tool for every single thing you ever yelled at @ about.|harvest+5 a+4 did:RICHAGAIN",
        "Ask for the shovel back|It was gold. @ thought that was funny. So did the bank.|money+18 a+2 did:RICHAGAIN",NULL } },
    { "YSHOP1","Your partner wants a word","A partner",WHENYOURSHOP,0,0,
        "You own part of %, and @ runs it. @ wants to {paint it/sell fish/put a second floor on, for the view}. It's $9, and it's your money too.", {
        "Do it|It's the talk of town, and most of the talk is good.|pay a+3 fix shop+4 did:YSHOPUP >YSHOP2:2",
        "Say no|@ did half of it.|a-2 >YSHOP3:2",
        "Ask what # thinks|# thinks it's fine the way it is, and also that you look tired.|b+2 >YSHOP3:2" } },
    { "YSHOP2","A good year at %","The money comes back",WHENNEVER,0,0,
        "@ came by with a box. \"It's half,\" said @. \"I counted it with #, and # counted it with {the preacher/a pencil/some suspicion}.\"", {
        "Take it|It's heavier than it looks.|money+22 a+2",
        "Put it back into the shop|There's a bell on the door now, and a person whose job is the bell.|a+6 shop+12 town+2",NULL } },
    { "YSHOP3","A bad year at %","Hat in hand",WHENNEVER,0,0,
        "@ hasn't sold anything since {Easter/the smell/#'s sister bought the big one}. \"It'll pick up,\" said @, holding the only thing on the shelf.", {
        "Buy the thing, $5|It picked up. You have a ~t.|pay a+4 shop+6 did:PICKEDUP",
        "Put $10 in|@ bought seven more things.|pay a+5 shop+11 did:PICKEDUP",
        "Hope so|You both hoped for a while. It was nice weather for it.|shop-4" } },
    { "POOR1","@ has nothing in the house","Hat in hand",WHENPOOR,0,0,
        "@ has {a chair/two chairs, but one's a bucket/a very clean floor and nothing on it}. @ told # it's a new style. # is thinking of trying it.", {
        "Bring a wagon of food, $5|@ said it was too much, and then sat down on the bucket.|pay a+8 cash+4 town+2 sa-20 >POOR2:3",
        "Get # to bring some too|You could see # thinking about it from behind.|b+1 a+3 cash+3 ab+20 >POOR2:3",
        "Say it's a nice floor|It is.|a+1 >POOR3:1" } },
    { "POOR2","@'s doing better","Supper for two",WHENNEVER,0,0,
        "You've been asked to supper at @'s. There's a table now. There's {~f/~f, and more ~f/a chair for everybody}. @ keeps touching the table.", {
        "Eat two plates|@ watched every bite like a play.|a+5 calm+7 did:TABLE",
        "Bring a chair|It's the seventh. It goes with nothing. It's perfect.|a+6 did:TABLE",NULL } },
    { "POOR3","Something's missing from your pantry","Somebody was in",WHENNEVER,0,0,
        "You're short {a ham/two hams/exactly what a hungry person would take, and nothing else}. There's a note: \"Sorry. Good ham.\"", {
        "Leave another ham out|The next note said thank you, and the one after was a drawing.|a+7 cash+2 did:HAM >POOR2:3",
        "Go see @|@ opened the door chewing.|a+2 cash+2 did:HAM",
        "Tell ~s|@ got a month, and the jail's got better food.|a-8 jail+1 town-2" } },
    { "EMPTY1","The empty house","Haunted Barn",WHENEMPTY,0,0,
        "Nobody's lived in the house at the end of the road since {it was last painted/the business with the ladder/anybody can say}. The kids say it blinks. @ is looking for a place.", {
        "Tell @ about it|@ moved in that week with a broom and a ~n.|movein a+4 did:MOVEDIN >EMPTY2:2",
        "Look inside first|50g|Dust, a table, and a cup of coffee that's still warm.|calm-3 >EMPTY3:1|A board hit you. It was probably just a board.|hurtyou+15 >EMPTY3:1",
        "Let it blink|It's not hurting anybody.|" } },
    { "EMPTY2","Something in @'s wall","The heirloom",WHENNEVER,0,0,
        "@ has been in that house ~y years, and the wall {ticks/hums/says \"Gerald\"}. @ would like you to bring a saw.", {
        "Cut the wall|60w|It was a clock, still going. The back's full of somebody's savings.|money+8 cash+8 a+5 did:WALLCLOCK|That was the wall that holds up the other walls.|roof-30 a-2 did:WALLHOLE",
        "Tell @ to answer it|They talk most evenings now.|a+2 did:WALLTALK",NULL } },
    { "EMPTY3","Whose coffee","Somebody's still here",WHENNEVER,0,0,
        "You went back to the empty house with @. The coffee's fresh again. There's {two cups now/a chair pulled out/a note that says \"sugar?\"}.", {
        "Sit down|You sat. Nobody came. It was very good coffee.|calm+6 movein did:COFFEE",
        "Ask # to come look|# drank it before you could say anything. # is fine. # hums now.|sb+10 did:COFFEE",
        "Leave some sugar|It was the right thing to do.|calm+4 movein did:COFFEE" } },
    { "HOUSE1","@'s roof","church roof",WHENHOUSE,0,0,
        "@'s house has {more sky than roof/a tree in it, and the tree's doing well/a lean that people set clocks by}. @ says it's cozy.", {
        "Bring boards, $7|It took a day, and @ made ~f for everybody.|pay fix a+7 town+2 did:ROOFUP",
        "Get the neighbors out|60t|Twenty people and one good hammer. It was done by dark.|fix a+4 town+4 ab+15 did:ROOFUP|Four people came, and three had opinions.|roof+20 a+2",
        "Say it's cozy|@ was very pleased.|a+1 >HOUSE2:1" } },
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
