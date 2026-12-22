#ifndef TALEBOOK7
#define TALEBOOK7

/* stories, see tales.c for how to read one */
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_step tale_book7[]={
    { "TAX1","A new tax","Tax Collector",WHENMAYOR,0,0,
        "@ has put a tax on {windows/hats/talking after nine}. It's to pay for {the statue of @/the hole in the road/the man who collects the tax}. By this morning there {wasn't a window left/were a lot of bare heads/was a lot of pointing}.", {
        "Pay it, $2|You were the only one. They gave you a ribbon. It's an awful ribbon.|pay a+4 town-1 did:DUMBTAX",
        "Dump something in the river about it|Everybody brought hats. It was a hot day and it was a good splash.|town+5 a-4 calm+6 did:DUMBTAX >TAX2:1",
        "Whisper|You've gotten good at it, lately.|calm+1 >TAX2:1" } },
    { "TAX2","@ would like to take it back","Hat in hand",WHENNEVER,0,0,
        "@ is at the pump with a bucket of {everybody's money/hats/apologies}. \"It was a bad tax,\" said @. \"I had a headache.\" It's the first time anybody's ever gotten money back from a government, and nobody knows what to do with their faces.", {
        "Clap|It went on so long that @ put another one in to stop it, and then took it out.|a+5 town+3 money+3 did:TAXBACK",
        "Say keep it and fix the road|The road's fixed. You can still see where, because it's the only bit that is.|a+4 town+5 harvest+2 near+2 did:TAXBACK",NULL } },
    { "BANKER1","There's a new man at the bank","Bank Panic",WHENRICH,0,0,
        "He's got {white gloves/a gold tooth/a very small book}. He'll give you ten for every nine you bring. @ has put in everything. # has put in everything, and the ~n. He keeps one bag packed.", {
        "Put in $9|60t|You got yours out on Thursday, with extra. You were loud about it, and so did everyone.|pay money+13 town+3 did:SWINDLE >BANKER2:1|He's gone. The bag's gone. The door's gone.|pay cash-9 cashb-5 did:SWINDLE >BANKER2:1",
        "Ask to see the vault|It's a painting of a vault. It's a good painting.|town+5 a+4 calm+2 did:VAULTPAINT",
        "Keep yours in the ~t|It's safe. It's not doing much, but it's safe.|cash-8 cashb-4 did:SWINDLE >BANKER2:2" } },
    { "BANKER2","They found him","High noon",WHENNEVER,0,0,
        "They've got him, in ~o. He's {selling a different town a bridge/in a dress/asleep on the money}. Everybody has gone over with rope, or a form to fill in. @ just wants to know if he meant any of the nice things he said.", {
        "Make him pay it back at a trot|He's washing dishes at the tavern for the next forty years. He's very good. He's cheerful, too, which is annoying.|cash+7 cashb+5 town+4 did:DISHES",
        "Let @ ask him|\"Most of them,\" he said. @ thought about that. They play chess on Sundays now.|a+7 cash+4 did:DISHES",NULL } },
    { "LAND1","A man's selling land on the moon","Land Boom",WHENANY,0,0,
        "Well, in {Nebraska/a swamp/the river}. It's got streets on the map, and an opera house. @ has bought {a corner/the opera house/next to #}. It's $5 a lot, and it's going to be six on Monday.", {
        "Buy one, $5|45k|There's a railroad going through it. Nobody was more surprised than the man.|pay money+30 calm+3 did:LOTS >LAND2:2|There's a fish on yours. You own a fish.|pay calm+1 did:LOTS >LAND2:2",
        "Go and look at it|50f|It's a very nice field. There's one chair in it. You sat in the opera house.|calm+7 cash+3 a+4 did:LOTS|You couldn't find it, and it's moved.|calm-2 a+1",
        "Say what's wrong with here|Everybody looked around. Nobody could think of anything. It was a good night.|town+3 calm+4" } },
    { "LAND2","@ is really going","Neighbors Moving West",WHENNEVER,0,0,
        "@ has {a wagon/a wagon and a map/a wagon, a map and the key to the opera house}. \"Somebody has to be first,\" said @. # is standing there saying it's a swamp. # has been saying it for an hour, and holding the wheel.", {
        "Take #'s hand off the wheel|@ got as far as ~o, and turned round. \"It's a swamp,\" said @. # didn't say one word. It nearly killed #.|a+4 ab+30 did:FIRSTONE",
        "Give @ $2 and a chicken|There's a town there now. It's small, it's dry, and it's got an opera house. It's one room. There's a chicken on the sign.|pay a+7 near+3 calm+6 did:OPERA",
        "Wave|You waved, and you kept waving, and it came to you that @ was still there.|a+2" } },
    { "RAIL1","The train doesn't stop here","Railroad Comes to Town",WHENTOWN,1855,0,
        "It goes right through at forty miles an hour and {throws the mail at you/throws the mail at #/takes the mail}. It stops in ~o. @ says they'd have to stop for {a cow/a wedding/the Pope}.", {
        "Try the cow|50f|It stopped. The man got down and patted her. It's a stop now. It's called Cow.|town+7 near-3 harvest+3 did:COWSTOP|It slowed down. She didn't move. She's never moved for anybody. There's a dent in the train.|town+4 did:COWSTOP",
        "Have a wedding on the track|@ and # just stood there in good clothes, holding a cake. By the time anybody asked, it was a station.|town+7 a+3 b+3 near-2 did:WEDSTOP >RAIL2:2",
        "Duck|You're quick, for your age.|" } },
    { "RAIL2","They have to keep it up","The wedding",WHENNEVER,0,0,
        "The railroad sent a silver {spoon/clock/train} to the happy couple. The conductor asks after them. @ and # aren't married. It's been ~y years, and they have to run down there every Tuesday, arm in arm, and wave.", {
        "Tell them they could stop|\"Stop what?\" said @. # was already putting on the hat.|ab+40 wed did:TUESDAYS",
        "Hold the spoon|It's a good spoon.|ab+25 calm+3 did:TUESDAYS",NULL } },
    { "SPY1","Somebody's drawing the fort","Mysterious Stranger",WHENWAR,0,0,
        "There's a stranger behind the hay with a pencil. He's drawing {the bridge/the mill/#, and quite well}. @ says spy. He says he likes birds. He couldn't name one.", {
        "Ask him the birds|55t|He got the ~n wrong. They took him off. He left the drawing of #. It's very tender.|town+5 calm+2 did:SPY >SPY2:2|He named forty, and the fifth one was made up, and you didn't catch it.|calm-3 did:SPY >SPY2:2",
        "Draw him|You've got no gift for it. He took it badly, and left.|town+2 calm+4 did:SPY",
        "Like birds too|You had a nice afternoon. You're nearly sure it was about birds.|calm+3 >SPY2:2" } },
    { "SPY2","A parcel from the other side","Letter",WHENNEVER,0,0,
        "It's from the man with the pencil. It's got no stamp you've ever seen. There's {a bird book, a real one/a drawing of your house, from very close/a cheese}, and a letter: \"I did like the birds, in the end. The war is stupid. ~b.\"", {
        "Write back|50t|He wrote every spring. He'd a farm like yours, on the other side, and a neighbor like @.|calm+12 near+2 did:BIRDMAN|It came back stamped, by both sides.|calm+5 did:BIRDMAN",
        "Keep the cheese|You never told anybody where it was from. It was very good, for the enemy's.|calm+6 did:BIRDMAN",NULL } },
    { "DROW1","@ fell in","Down the river",WHENWET,0,0,
        "@ went off the bridge by ~l. {The hat came up/The hat came up twice/There's a hand}. # can't swim and has gone in anyway, so that's two.", {
        "Jump|50f|You had one under each arm. You've been able to lift that arm since about March.|a+10 b+8 town+6 hurtyou+12 did:BRIDGEFALL >DROW2:3|Three hats. A boy with a rope got all of you, and he's nine.|a+5 b+5 town+3 hurtyou+20 did:BRIDGEFALL",
        "Throw a ~t with a rope on it|It floated. It's never let anybody down, that ~t.|a+6 b+5 town+4 did:BRIDGEFALL >DROW2:3",
        "Shout for somebody|Somebody came. It's what shouting's for.|town+1 a+1 did:BRIDGEFALL" } },
    { "DROW2","@ says the river owes @","The money comes back",WHENNEVER,0,0,
        "Every year on the day, @ goes down there and {shouts at it/throws it a hat/gives it a very hard look}. It's been ~y years. This year it gave something back. It's @'s {watch, running/left boot/wedding ring, on a carp}.", {
        "Say you're even|\"We're even,\" said @ to the river. It went by. It's got a lot of people to be even with.|a+5 calm+9 did:EVEN",
        "Throw it a hat too|You feel you're on terms.|calm+7 a+3 did:EVEN",NULL } },
    { "ICE1","The fish under the ice","Down the river",WHENANY,0,0,
        "There's a fish under the ice by ~l. It's {as long as a door/got a hook in it from every man in town/looking up}. @ has been trying to get it since @ was a kid. So was @'s father. It has a name. It's {Mister/Grandpa/Tax}.", {
        "Sit with @|50f|It took the line, and the pole, and the stool. @ has never been so happy.|a+7 calm+10 did:BIGFISH >ICE2:4|You sat there nine hours. It looked at you the whole time.|a+5 calm+8 did:BIGFISH >ICE2:4",
        "Bang on the ice|It banged back.|calm+3 a-1 >ICE2:4",
        "Have ~f|It's what's for supper. It always was going to be.|calm+3" } },
    { "ICE2","@ has it on the line","Down the river",WHENNEVER,0,0,
        "Your whole life you've heard about this fish, and it's lying on the ice, and it's {older than the town/got forty hooks in its lip, like medals/not even fighting}. @ has {the club/the knife/both hands} up. @ isn't moving. It's been ~y years.", {
        "Say nothing|@ took the hook out. Then @ took the other forty out, one at a time, and put it back. \"Well, what would I do tomorrow?\" said @.|a+8 calm+15 town+2 did:LETGOFISH",
        "Say hurry, it's cold|It fed the whole town. It didn't taste of anything. @ hasn't been down there since.|a-3 town+3 sa+15 did:ATEFISH",NULL } },
    { "TRADE1","Everybody's swapped","General Store",WHENPOOR,0,0,
        "@ had {a button/one egg/a bent nail} and swapped it with # for {a spoon/a hat/some string}, and swapped that for a chair. It's three weeks later. @ has a horse now. @ would like your {hat/barn/other horse}.", {
        "Swap your hat for the horse|It's a good horse. You're not sure who's winning. @ is up to a boat.|harvest+3 a+3 cash+4 did:SWAPS >TRADE2:1",
        "Swap a ~t|You've got a goat. You had a goat. It's the same goat.|calm+5 a+2 cash+2 did:SWAPS >TRADE2:1",
        "Keep what you have|It's a strong hat.|calm+1" } },
    { "TRADE2","It's gone all the way round","The money comes back",WHENNEVER,0,0,
        "@ swapped the boat for a house and the house for {a mine/a bigger house/a very old violin}, and swapped that this morning for {a button/one egg/a bent nail}. It's the same one. @ is sitting there looking at it, and grinning.", {
        "Ask why|\"I missed it,\" said @. \"And I've been everywhere now.\"|a+5 calm+10 did:SAMEBUTTON",
        "Offer your barn for it|@ really thought about it. \"No,\" said @.|a+4 calm+5 did:SAMEBUTTON",NULL } },
    { "CHESS1","Checkers","The old man's pipe",WHENOLD,0,0,
        "@ and # have played the same game of checkers on the store porch for {six years/longer than the store's been there/two winters, and it's @'s move}. You've sat down. You've {leaned on the board/sneezed/put your elbow on it}. There are checkers in the road.", {
        "Put them back from memory|40t|You did it. Every one. They looked at it, and at you, and @ moved a piece, and it was as if nothing had happened.|a+6 b+6 calm+4 did:CHECKERS|\"That one was a king,\" said #.|a+1 b+1 calm-3 did:CHECKERS >CHESS2:1",
        "Run|It was in the paper.|town-2 a-2 b-2 did:CHECKERS",
        "Blame the ~n|It was forgiven. It's more than you'd have been.|calm+2 did:CHECKERS >CHESS2:1" } },
    { "CHESS2","They don't know what to do","Not speaking",WHENNEVER,0,0,
        "There's no game. @ and # just {sit there/look at the board/say \"well\" now and then}. It turns out that they'd never actually talked. \"What's your wife's name?\" said @. \"Dead,\" said #. \"What was it?\" said @.", {
        "Leave them to it|They were still there when the lamp went out. They play badly now. They're too busy.|ab+45 pals a+2 b+2 did:TALKED",
        "Set the board up again|\"In a minute,\" said #.|ab+40 pals calm+5 did:TALKED",NULL } },
    { "HAT1","A hat came down in the wind","The hat mill",WHENANY,0,0,
        "It's a very good hat. It landed on @, and @ has had {a promotion/a proposal/nothing but luck} ever since. # tried it on and {found $1/won at cards/got kissed}. It's not from around here.", {
        "Try it on|It fits. Your corn stood up straighter.|harvest+4 calm+6 mood+4 did:LUCKYHAT >HAT2:2",
        "Buy it, $4|You've had it a week, and you've found nine nails, and it's all been good weather.|pay harvest+5 calm+5 did:LUCKYHAT >HAT2:2",
        "Let the wind have it|You opened your hands. You felt like a very generous fool.|calm+5" } },
    { "HAT2","The wind's back","Tornado",WHENNEVER,0,0,
        "It came up out of nothing on a flat blue day, and it's going from door to door, and it {knows what it wants/is taking all the other hats and dropping them/isn't being rude about it}. @ is holding the lucky hat on with both hands and is about a foot off the ground.", {
        "Tell @ to let go|@ let go. It went up, turned once, like somebody tipping it, and was gone. Everybody's own hat came down on everybody's own head.|a+3 calm+10 town+3 did:HATWIND",
        "Hold @'s feet|60f|You won. It took the roof instead, and then it was a bit ashamed and dropped it back.|a+7 town+2 harvest+2 did:HATWIND|There was a time, about nine seconds, when you could see everything.|a+5 hurtyou+18 calm+8 did:HATWIND",NULL } },
    { "EGG1","An egg","Baby",WHENFARM,0,0,
        "One of your hens has laid an egg, and it's {square/blue/heavier than the hen}. She looks as surprised as anybody. @ offered $2. # offered to eat it.", {
        "Sit on it yourself|Nineteen days. You did your books. You got quite good at it.|calm+8 >EGG2:1",
        "Sell it to @|@ sold it to a man for forty.|money+3 cash+8 a+2 did:ODDEGG",
        "Give it back to her|She's telling the others about it.|calm+3 >EGG2:1" } },
    { "EGG2","It's hatching","Baby",WHENNEVER,0,0,
        "There's a tapping. There's a {beak/foot/very small voice}. @ is here, and #, and most of the road. It's out. It looks around at all of you. It's {a chicken/a duck, and nobody knows how/nothing anybody's got a word for}. It has picked you.", {
        "\"Hello.\"|It goes where you go. It sleeps in your hat. It'll be bigger than the hat by June.|calm+14 mood+6 did:HATCHLING >EGG3:4",
        "Give it to #|It walked back. It was a long walk, for something that size.|b+3 calm+10 did:HATCHLING >EGG3:4",NULL } },
    { "EGG3","It's time for it to go","Neighbors Moving West",WHENNEVER,0,0,
        "It's as big as {the mule/the barn door/the mule and the barn door}. It stands on the hill at night and looks west and makes a sound. Something answered last night. You and @ both heard it. It's been ~y years.", {
        "Walk it up the hill|It put its head on your shoulder. It weighs about what the world does. Then it went, and there were two of them against the sky.|calm+18 a+3 did:WENTWEST",
        "Leave the gate open|In the morning there was one feather on the post, as long as your arm.|calm+14 money+5 did:WENTWEST",NULL } },
    { "PRANK1","The outhouse is on the roof","Mischief",WHENANY,0,0,
        "@'s outhouse is on the roof of {the church/the store/#'s house}. It's {the right way up/got the moon still on the door/got @ in it}. There's a bunch of kids behind a wagon, not breathing.", {
        "Look for the ladder|It's behind your own barn. You carried it back at night, and you told nobody. You're one of them now.|calm+7 town+1 did:OUTHOUSE >PRANK2:1",
        "Get it down|55w|You got it down with a mule and a lot of advice.|a+6 town+3 did:OUTHOUSE|It came down. It came down very well.|a-1 town+2 hurtyou+8 did:OUTHOUSE",
        "Look somewhere else|There's nowhere else to look.|calm+4 did:OUTHOUSE" } },
    { "PRANK2","It's your turn","Mischief",WHENNEVER,0,0,
        "You moved the ladder, so the kids figure they owe you. They've come in the night with {a bucket of paint/a goose/#'s front door}. They want to know who you've never gotten along with. They've got all night.", {
        "Point at @'s|@ came out to a goose in every room. @ laughed for a week. @ knew. @ has a long memory, and is patient.|a+3 calm+8 did:GOOSEROOMS",
        "Send them home with ~p|They ate it on the step, all nine, in a row. One of them said \"you're all right\". You've had medals that meant less.|town+3 calm+9 did:GOOSEROOMS",NULL } },
    { "DOLL1","The doll","The heirloom",WHENHOUSE,0,0,
        "@ found a doll in the wall. It's {missing one eye/dressed better than #/in a different chair every morning}. @'s been leaving it notes. It's been leaving {crumbs/buttons/better notes}.", {
        "Ask to hold it|It's heavier than it should be. It's warmer, too.|calm-4 a+1 >DOLL2:1",
        "Say burn it|@ was very shocked, and so was the doll.|a-2 calm-2 >DOLL2:1",
        "Sew it a new eye|60e|It looks lovely. It looks at everything. You came home and your mending was all done.|calm+5 learn+9 a+3 did:DOLL|You sewed it on a bit sideways. It's always looking at the door now. It's quite useful.|learn+9 calm+1 did:DOLL" } },
    { "DOLL2","It's in your house","Haunted Barn",WHENNEVER,0,0,
        "It's on your table this morning, with {its hands folded/your hat on/one of ~j's marbles}. @ says it walked. It's a mile and there's snow. There are little footprints, and beside them there are other little footprints.", {
        "Set it a place|It hasn't eaten. It hasn't gone, either. It's very good company, for a doll, and the mice have left.|calm+6 harvest+2 did:DOLLSTAYS",
        "Take it home to @|@ had already baked it a cake. You all had some. One slice was gone when you looked back.|a+5 calm+2 did:DOLLSTAYS",NULL } },
    { "CIRC1","The circus left something","Circus",WHENANY,1830,0,
        "The circus went on to ~o and left behind {an elephant/a strongman/a very sad clown}, asleep in @'s barn. @ has never been so popular. It eats {everything/like nine men/the barn}.", {
        "Give it work|The field was done by ten. Everybody's field was done by noon.|harvest+9 a+3 town+3 did:CIRCUSLEFT >CIRC2:1",
        "Bring it food, $2|It put something on your head, very carefully. It was your hat.|pay calm+9 a+4 did:CIRCUSLEFT >CIRC2:1",
        "Shut your gate|It can see over your gate.|calm+2" } },
    { "CIRC2","The circus is back for it","Circus",WHENNEVER,0,0,
        "A man with a whip has come. He's got {a paper/a chain/a hoop}. It's standing behind @, and there's more of it than there is of @. It's looking at you. The whole town's come out, and nobody's said a thing, and nobody's moved out of the road either.", {
        "Stay in the road|He looked at the road. It's a lot of people, for a small town. He folded up his hoop. It's got a hat of its own now.|town+7 a+6 calm+10 did:STAYINROAD",
        "Buy it off him, $9|He'd have taken five. It carried you home. It carried @ home. It'd have carried anybody.|pay a+8 town+5 harvest+5 calm+8 did:STAYINROAD",
        "Step aside|You'll remember that road.|a-5 town-2 calm-10" } },
    { "CLOCK1","The town clock","The locked barn",WHENSMITH,1820,0,
        "@ is building a clock for the town. It's got {four faces and they all disagree/a little man who comes out/thirteen on it}. It struck this morning for the first time, and it struck {forty-one/nothing, and then \"ow\"/#}.", {
        "Set your day by it|You had supper at breakfast. You liked it.|a+4 calm+6 did:TOWNCLOCK >CLOCK2:3",
        "Help @ with the little man|50s|He comes out, he bows, he hits the bell, and he looks at his watch. People cry.|a+7 town+5 learn+1 did:TOWNCLOCK >CLOCK2:3|He comes out and doesn't go back in.|a+3 town+2 learn+1 did:TOWNCLOCK >CLOCK2:2",
        "Look at the sun|It's about ten.|calm+1" } },
    { "CLOCK2","The clock knows","Somebody's still here",WHENNEVER,0,0,
        "It's never been right once, in ~y years. Last week it stopped at {ten past four/noon/half past nine}, and somebody worked out that's when old {Mrs. Tubb/the judge/the first mule} went. It did it again last night. It's got a time on it now, and it's not yet that time.", {
        "Wind it on past|You all stood there in the square and held your breath, and it went by, and nothing happened. # hit it with a broom, and it's kept perfect time since.|town+6 calm+8 b+3 did:CLOCKKNEW",
        "Have everybody over at that time|You had ~k and ~f and every person in the town where you could count them. It struck, and nobody was missing. It was the best party there's ever been.|town+7 calm+12 did:CLOCKKNEW",
        "Go to bed early|You lay there and listened.|calm-6" } },
    { "SHIP1","A bottle","Letter",WHENWET,0,0,
        "There's a bottle in the reeds with a letter in it. It says \"{I am the queen of an island/Help, or don't, it's nice here/To whoever finds this, you owe me $5}.\" @ says it's from upriver. # says it's from the sea. The sea's a thousand miles the other way.", {
        "Write back and throw it in|The next one came in the spring. It'd come up the river.|calm+8 did:BOTTLE >SHIP2:3",
        "Send $5|There was a receipt.|pay calm+5 did:BOTTLE >SHIP2:3",
        "Keep the bottle|It's a good bottle.|calm+2" } },
    { "SHIP2","She's here","Mysterious Stranger",WHENNEVER,0,0,
        "There's a very small boat at the landing, and there's a woman in it with {a crown made of shells/a parrot that knows your name/nine years of your letters, tied with string}. \"It got too quiet,\" she said. \"You write the way people talk. Is this the town? Is that @?\"", {
        "Show her round|She knew everybody. She knew who'd fallen out, and with whom, and why. @ kissed her hand. She's got the house by the river, and they call her Your Majesty at the store.|calm+16 town+5 a+4 did:THEQUEEN",
        "Ask about the parrot|\"He's yours,\" she said. \"He was always yours. He only ever talked about you.\"|calm+14 town+2 did:THEQUEEN",NULL } },
    { "RIVAL1","The other farmer's corn","Rival Farmer",WHENFARM,0,0,
        "@'s corn is a foot higher than yours. @ has {mentioned it/put a chair out there so you can sit and look at it/named the tall ones after you}. # says @ is up at night with {a watering can/a bible/a violin}.", {
        "Go and see at night|50g|@ was telling it good night. All of it. One at a time. You went home and tried it, feeling stupid, and it worked.|harvest+7 a+2 did:GOODNIGHT >RIVAL2:1|You sneezed, and all the corn turned round.|harvest+1 calm-2 >RIVAL2:1",
        "Say yours is a different kind|\"Yes,\" said @. \"Short.\"|a-1 >RIVAL2:1",
        "Sit in the chair|It's a good chair, and it's good corn.|calm+5 a+2" } },
    { "RIVAL2","The fair will settle it","Corn Show",WHENNEVER,0,0,
        "Yours and @'s are on the same table. The judge has {a ruler/one eye/@'s eyes, he's @'s cousin}. He's measured both. He's measured them again. There's a fly on yours, and it could be a sixteenth.", {
        "Say the fly counts|45t|It counted. There's a ribbon. You offered the fly half.|money+6 harvest+2 calm+8 town+2 did:CORNFAIR|The fly left.|calm-2 did:CORNLOST",
        "Give the ribbon to @ first|@ looked at it, and at you, and tore it in half. You've each got the end with a bit of blue.|a+9 town+3 calm+7 did:CORNFAIR",NULL } }
};
/* End comma spacing override */

#endif
