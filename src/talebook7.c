#ifndef TALEBOOK7
#define TALEBOOK7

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

#endif
