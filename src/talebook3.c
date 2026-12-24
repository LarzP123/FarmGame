#ifndef TALEBOOK3
#define TALEBOOK3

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

#endif
