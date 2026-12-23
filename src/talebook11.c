#ifndef TALEBOOK11
#define TALEBOOK11

/* stories, see tales.c for how to read one */
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_step tale_book11[]={
    { "ZIDX1","@ says it out loud at the store","General Store",WHENDEED+DEEDIDEA,0,0,
        "@ has been going around telling everybody about it. Nobody's listening, so now it's {a sign/a song/a pamphlet with a drawing}. # says if it was true somebody would've said so already.", {
        "Stand next to @|45t|Two of you is a crowd. By Friday it was common sense, and # said they'd always done it.|a+8 town+4 did:BELIEVED|Now they don't listen to two of you.|a+5 calm-3 >ZIDX2:3",
        "Bet # a dollar it's wrong|50t|It was a long year of not being told.|cash+4 a-4 did:PAMPHLET|# paid you in pamphlets.|a-3 did:PAMPHLET",
        "Buy the pamphlet $1|There's a map on the back, and it isn't of here.|pay a+4 calm+3 >ZIDX2:4" } },
    { "ZIDX2","@ was right the whole time","General Store",WHENNEVER,0,0,
        "A man came from ~o with {a certificate/a very clean hat/a machine that nods}, and he says what @ has been saying for ~y years. He's charging for it.", {
        "Tell him who said it first|40t|He took off the hat. He put @'s name on the certificate, spelled right.|a+10 town+5 did:CREDITED|He said that's what they all say in towns this size.|a+4 did:UNCREDITED",
        "Let @ have a word with him|He left at a run, and @ kept the machine that nods.|a+6 calm+4 did:NODDER",NULL } },
    { "ZLST1","Nobody remembers how","Tale of the house",WHENDEED+DEEDIDEALOST,0,0,
        "# came by and asked how it used to go. You said {ask old @/look in the drawer/it had a part you turned}. Then you both stood there. The last one who knew is under the big tree.", {
        "Try to work it out together|40w|It took all winter and # lost an eyebrow, but it works again.|b+9 calm+5 town+4 did:REMEMBERED|You made something. It isn't that.|b+4 calm+3 did:NOTTHAT",
        "Go through the attic for a letter|@'s mother wrote it down, on the back of a list of people she didn't like. It's a long list.|a+4 cash+2 did:ATTICLIST",
        "Say it never worked anyway|# looked at you for a while, and then agreed, and it felt bad for both of you.|b-3 calm-4" } },
    { "ZBKS1","You're in @'s book","General Store",WHENDEED+DEEDBOOK,0,0,
        "Page 41. It doesn't say your name. It says \"a neighbor with {a loud laugh/that hat/opinions about fences}\", and # read it out in the store and looked right at you.", {
        "Laugh, loudly|That's how they knew for sure.|town+4 a+3 did:LOUDLAUGH",
        "Write a review for the paper|50t|\"It has a cover.\" People bought it to see what you were mad about.|a-4 town+3 cash+3 did:BADREVIEW|The paper left out the word NOT. Now you love it.|a+6 did:GOODREVIEW",
        "Ask @ what happens at the end|\"You'll see,\" @ said, and wrote something down.|a+3 >ZBKS2:4" } },
    { "ZBKS2","The second book","General Store",WHENNEVER,0,0,
        "@ wrote another one, and you're in it a lot. You {marry a duke/turn out to be the villain/die on page nine, of soup}. # cried at that part. # wants you to sign it.", {
        "Sign it with the character's name|Now people call you that. It's got a nice sound to it.|a+7 b+4 town+5 did:BECAMEBOOK",
        "Ask for half|45t|You got a third, and page nine got rewritten.|cash+12 a-2|You got a free copy.|a+1 calm+2",
        "Don't eat soup|You're being careful. There's still soup in the pot.|calm-3 a+2" } },
    { "ZHNG1","@ won't say it's empty","Tale of the pantry",WHENDEED+DEEDHUNGRY,0,0,
        "@ had everybody over for supper and served {hot water with a spoon in it/a story about a ham/one bean, cut up}. # said it was the best thing they ever ate and asked for more.", {
        "Forget a sack of flour on the porch|You forgot it so loudly that the whole street heard.|a+8 town+3 did:FORGOTFLOUR",
        "Ask everybody to bring a dish next time|There were eleven pies and @'s bean. The bean went first.|a+7 b+4 town+5 did:BEANFIRST",
        "Say something about the spoon|It was the wrong thing. @ polished it for a week.|a-6 calm-4" } },
    { "ZFED1","The pot goes back full","Tale of the door",WHENDEED+DEEDFEDTHEM,0,0,
        "# is bringing back the pot @ lent them. You can't bring back a pot empty, so there's {a pie/nine eggs/another pot} in it. Now @ has to bring something back in that. This has been going since {spring/the flood/before they talked}.", {
        "Get in the middle|Now it comes by your house, too. You're up two pies and a duck.|a+4 b+4 cash+2 did:POTROUND",
        "Hide the pot|Nobody owes anybody now. It got quiet, and they both came to look for it together.|a+3 b+3 calm+2 did:POTHID",
        "Put money in it $3|You broke it. They don't know what to do with money.|pay a+2 b+2 town+2 did:POTMONEY" } },
    { "ZFAM1","The church ran out of candles","Tale of the church",WHENDEED+DEEDFAMINE,0,0,
        "That was the winter people ate {the candles/the wallpaper paste/the seed corn}. @ still can't walk past a lamp. # kept a list of who shared and who didn't, and it's getting read on Sunday.", {
        "Ask # to burn it|45t|# held it over the stove a long time. Then it was a good fire.|town+8 b+4 did:BURNEDLIST|# read it slower.|town-3 b-2 did:READLIST",
        "Stand up and say your part first|You didn't share enough. Neither did anybody. It took all morning, and then there was lunch.|town+7 calm+8 did:SAIDFIRST",
        "Sit in the back|You were on page two. It was the good page.|town+2 calm+2 did:READLIST" } },
    { "ZWNT1","The words are thawing out","Tale of the winter",WHENDEED+DEEDWINTER,0,0,
        "It's April and everything people said in January is coming out of the {snowbanks/rain barrel/church bell}. @ just heard what # said about them.", {
        "Shovel it into the river|You got most of it. ~o heard the rest.|near-2 a+4 b+4 did:WORDSRIVER",
        "Stand there and listen|You were in there twice. You sounded cold.|calm+3 a+2 did:HEARDWORDS",
        "Say something nice into the last of the snow|It came out in May, right when # walked by.|b+7 a+3 calm+4 did:NICESNOW" } },
    { "ZDRY1","The barrel says nothing","Tale of the tavern",WHENDEED+DEEDDRYTOWN,0,0,
        "Everybody's been sober {for a month/for forty days/since the wagon tipped}. @ found out what # is really like. # found out what @ is really like. They've been friends for years, and it's touch and go.", {
        "Bring your own barrel $3|You're the most popular person in town until Tuesday.|pay town+8 a+4 b+4 did:YOURBARREL",
        "Suggest checkers|The checkers got thrown. It was still cheaper.|town+2 a-2 b+1 did:CHECKERSZ",
        "Make some behind the barn|50s|It takes paint off. People asked what else it takes off.|cash+10 town+2 did:BARNBREW|It took the barn door off.|harvest-3 did:BARNBOOM" } },
    { "ZOWE1","@ crosses the street now","A hat full of buttons",WHENDEED+DEEDCANTPAY,0,0,
        "@ owes # money and has been {hiding behind a cow/wearing a mustache/living on the roof} so it doesn't come up. # has been pretending not to see the mustache.", {
        "Sit them both down|45t|They cried, and then they did the math, and it was less than either of them thought.|a+6 b+6 town+3 did:SATDOWN|They sat. That was the whole meeting.|a+1 b+1",
        "Give @ work to pay it off|It's nine rows a week and one very quiet lunch.|harvest+2 a+5 b+2 did:NINEROWS",
        "Buy a mustache too|Now there are two of you. # said good morning, gentlemen.|calm+6 a+4 did:TWOMUSTACHES" } },
    { "ZHSE1","@ lives in #'s house now","Tale of the door",WHENDEED+DEEDTOOKHOUSE,0,0,
        "The stove was still warm. # comes by every evening to {look at the porch/wind the clock/feed a cat that lives there}, and @ stands inside with the lamp out until they go.", {
        "Ask @ to rent it back|40t|# lives there again, and pays @ in eggs. The cat never noticed.|b+9 a+3 town+5 did:RENTBACK|\"It's mine,\" @ said, and sat down in the dark on somebody else's chair.|a-4 b+3 >ZHSE2:3",
        "Help # build a new one|It's small, and it leans at the old one.|harvest-3 b+10 town+4 did:LEANHOUSE",
        "Buy the clock and give it back $2|# winds it at home now.|pay b+7 calm+3" } },
    { "ZHSE2","@ can't sleep in that house","Tale of the ghost",WHENNEVER,0,0,
        "It's been ~y years and it still smells like #'s {soup/pipe/dog}. The clock's right and nobody winds it. @ wants to know what you'd take for it.", {
        "Buy it for # $8|# stood in the door and couldn't find the light, and then could.|pay b+14 a+3 town+9 did:BOUGHTBACK",
        "Tell @ it's the wind|It isn't windy. @ pays people to come over now.|cash+4 a+2 did:PAIDCOMPANY",
        "Go in and wind the clock|It stopped. That was worse.|a-2 calm-3 did:PAIDCOMPANY" } },
    { "ZPAN1","The bank's got a line outside","Tale of the bank",WHENDEED+DEEDPANIC,0,0,
        "Everybody's at the bank, and the bank's got {a door/a smile/a drawer with buttons in it}. @ is at the front of the line, and # is telling people it's fine from a window that doesn't open.", {
        "Walk in and put money IN $5|The line went quiet. Then somebody else did it. Then it was over.|pay cashb+7 town+12 b+6 did:PUTIN",
        "Get in the line|You got most of it, and a chair.|cash+4 town-4 did:GOTCHAIR",
        "Sell soup to the line|It's a long line and a cold day.|cash+9 town+3 did:LINESOUP" } },
    { "ZLNG1","@ doesn't like being a word","Tale of the paper",WHENDEED+DEEDWORD,0,0,
        "The school's put it on the spelling test. A kid used it in church. It {only happened once/was dark when it happened/was a long time ago}, but it's @'s last name, too, and now it's a thing people do.", {
        "Do something worse, so it's a new word|You fell in the pump, on purpose. It took. @ sent a cake.|a+10 town+3 calm+3 did:NEWWORD",
        "Put up a sign saying what really happened|Now they say it slower.|a-3 town+2 did:SIGNWORD",
        "Tell @ it could be a good word|40t|@ started using it. It means something else now, and it's nicer.|a+7 town+3 did:NICEWORD|\"It's about a chicken,\" said @.|a-1" } },
    { "ZLEG1","@ made # a new leg","Tale of the leg",WHENDEED+DEEDLEGOFF,0,0,
        "It's {a very nice table leg/oak, with a drawer/the third one}. # says it knows when it's going to rain. @ says that's the other one.", {
        "Ask what's in the drawer|A smaller leg.|b+5 calm+5 did:LEGDRAWER",
        "Race #|50w|You won. You felt terrible. # was very nice about it.|b+3 did:LEGRACE|You lost by a lot. Everybody in town had money on it.|town+4 b+8 cash-3 did:LEGRACE",
        "Plant by what it says|It rained on the day the leg said, all summer.|harvest+4 b+5 did:RAINLEG" } },
    { "ZTWR1","There's one part left over","Tale of the bell",WHENDEED+DEEDSITEDONE,0,0,
        "It's finished, and everybody loves it, and there's {a bird in it/a draft/a noise at night}. @ says that's how they all are. # has a hat with the leftover part in it.", {
        "Climb up and look|55s|It was a sandwich. It was in the main part. @ wondered where that went.|a+6 town+5 did:SANDWICH|You came down faster than the bird did.|hurt+25 a+4 did:SANDWICH",
        "Throw a party for it|Everybody danced next to it, not too close.|town+6 calm+6 a+5 did:NOTCLOSE",
        "Ask # for the part|# doesn't have a part. # doesn't have a hat.|b-2 calm+2" } },
    { "ZSTG1","@ has a drawing","Tale of the house",WHENDEED+DEEDSITESTART,0,0,
        "It's on the store wall, and it's {upside down/bigger than the town/mostly birds}. @ needs a rope, forty people and a rock from ~w. # is asking what happens if it falls that way.", {
        "Give up the rock $2|You had a good rock. It's in there somewhere, holding up the left side.|pay a+7 town+3 did:YOURROCK",
        "Side with #|They moved it eleven feet. It fell the other way first.|b+6 a-3 town+4 did:ELEVENFEET",
        "Hold the rope|50w|It went up! You couldn't open your hands until Sunday.|a+8 town+4 harvest-2 did:HELDROPE|You held it. It held you, about twenty feet up.|hurt+15 a+5 did:HELDROPE" } },
    { "ZGNG1","# is quiet about the hat","Tale of the jail",WHENDEED+DEEDGANGCAUGHT,0,0,
        "@ taught half the kids in town to whistle, and robbed wagons on Tuesdays. {Nobody can look at a sack/The church wants its candlesticks/The kids are still whistling}. @ is waving from the window.", {
        "Bring @ a pie|There's no file in it. Everybody checked, and then there wasn't much pie.|a+8 town-1 calm+3 did:NOFILE",
        "Ask where the money is|45t|Under your own barn. For ~y years. You'd been mad at that bump.|cash+18 did:UNDERBARN|\"Spent it,\" said @. \"On boots, mostly. Look around.\"|a+2 calm+2 did:BOOTS",
        "Ask # who else|# got a list. # folded it up and put it back.|b+3 town+2 did:FOLDEDLIST" } },
    { "ZWAG1","The driver came in without socks","Tale of the tavern",WHENDEED+DEEDWAGONROBBED,0,0,
        "He's telling it {for the ninth time/standing on a table/with a spoon as the gun}. There were four of them. Now there are twenty. One was very polite about his mother. @ is looking at the floor, and # is looking at @.", {
        "Ride with the next wagon|50s|You shot a hat. The wagon got here, and there was sugar in it.|town+7 cash+6 did:SHOTHAT|They took your socks too.|town+2 calm-3 did:YOURSOCKS",
        "Ask @ about the floor|\"It's a nice floor,\" said @.|a-3 calm-2",
        "Buy the driver socks $1|He's coming this way every time now, on purpose.|pay town+5 near+4 did:DRIVERSOCKS" } },
    { "ZBRB1","The bank wants everybody to look at a drawing","Tale of the bank",WHENDEED+DEEDBANKROBBED,0,0,
        "It's of the robbers. It's {four sacks/very good on the horses/just hats}. There's a reward. @ says it looks like #, and # says it looks like @.", {
        "Say it looks like the banker|45t|Everybody turned the drawing around. Then everybody turned the banker around.|town+5 cash+4 did:BANKERFACE|The banker laughed the longest, and then checked your account.|cash-2 calm-2",
        "Draw a better one|They hung it in the bank. It isn't a robber. It's a very nice horse.|calm+7 town+3 did:NICEHORSE",
        "Turn in both of them|They shared the cell and came out best friends. You're the one they don't like.|a-6 b-6 cash+5 did:SHAREDCELL" } },
    { "ZSHF1","The step's got soup on it again","Tale of the jail",WHENDEED+DEEDSHOTSHERIFF,0,0,
        "Every morning since somebody shot #, there's soup on the step, and it's {good/still hot/got a note that says SORRY}. # is eating it. @ thinks that's evidence.", {
        "Wait up and see who it is|It was somebody with a sack on, and an apron. They went home with an empty pot. You didn't say.|b+4 calm+5 did:SOUPSACK",
        "Follow the soup|45s|It went to a back door, and the sheriff's friends went in the front.|town+9 cash+6 did:SOUPTRAIL|You followed it to your own kitchen. You'd made soup too.|calm+4 b+5",
        "Have some|It needs salt. You wrote that on the note.|calm+4 b+2" } },
    { "ZMIN1","@ needs forty shovels by Monday","The door under",WHENDEED+DEEDMINEOPEN,0,0,
        "There's a line of people at the hole with {spoons/a goat/shovels they borrowed from you}. @ is selling hats with a candle on. # has already found something shiny, and it was #'s own watch.", {
        "Sell shovels|That's where the money is. It's never in the hole.|cash+14 a+3 did:SOLDSHOVELS",
        "Go down and look|50s|It's quiet, and it goes on, and you put a piece in your pocket.|cash+7 calm+3 did:POCKETPIECE|You found the bottom, all at once.|hurt+25 did:FOUNDBOTTOM",
        "Ask @ about the roof|\"What about it?\" said @. You sent some boards.|harvest-1 a+2 town+6 did:SENTBOARDS" } },
    { "ZMFL1","The one who came up last","Tale of the church",WHENDEED+DEEDMINEFELL,0,0,
        "# was the last one out, and hasn't {put down the lamp/said a word/slept inside} since. @ sent flowers, with the price still on them.", {
        "Sit outside with #|You sat there until the lamp went out, and # didn't light it again.|b+12 calm+4 did:LAMPOUT",
        "Take the flowers back to @|50t|You read the price out loud, in the street. @ paid for everybody's year.|a-7 town+12 did:READPRICE|@ said thank you and put them in water.|a-2 calm-4",
        "Ask what happened down there|# told you. It took two words.|b+6 calm-2" } },
    { "ZSTR1","They're singing at #'s window","Tale of the protest",WHENDEED+DEEDSTRIKE,0,0,
        "It's {day nine/raining/the one song}. The mine's quiet, and the whole hill's sitting on their shovels. # is on the porch with the door locked, and knows the words by now.", {
        "Sing the low part|It needed one.|a+7 b-4 town+5 did:LOWPART",
        "Take # a sandwich through the window|# cried on it and opened the door, and then everybody was inside, and there weren't enough sandwiches.|b+6 a+4 town+6 did:WINDOWSANDWICH",
        "Sell umbrellas|Both sides bought one.|cash+8 did:BOTHSIDES" } },
    { "ZSNK1","You can still hear the clock","Tale of the hole",WHENDEED+DEEDSINKHOLE,0,0,
        "There's a hole where @ lived, and the clock's going, way down. {It's fast/It strikes thirteen/Somebody's winding it}. # has tied a rope around the pump and is looking at you.", {
        "Go down for it|45s|You came up with the clock, a chair, and somebody's cat who was fine.|a+11 town+5 did:CLOCKUP|The rope was long enough. The pump wasn't stuck down very well.|hurt+30 a+6 did:PUMPDOWN",
        "Put a fence around it|Now it's a park. People eat lunch and listen.|town+7 did:CLOCKPARK",
        "Yell down what time it is|It fixed itself.|calm+6 a+3 did:YELLEDTIME" } },
    { "ZKNK1","It knocked back","The door under",WHENDEED+DEEDKNOCKING,0,0,
        "@ knocked {three times/the start of a song/\"hello\"} on the boards, and it knocked the rest of it. # wants to go home. @ wants to try the one about the farmer's daughter.", {
        "Let @ finish the song|It knows a verse nobody's ever heard. It's better than ours.|a+8 calm+3 did:EXTRAVERSE",
        "Slide a letter under the boards|It came back corrected.|calm-3 b+3 >ZKNK2:5",
        "Nail it shut|You hammered. It hammered.|a-3 town+2 did:HAMMERED" } },
    { "ZKNK2","A letter came up in the bucket","The door under",WHENNEVER,0,0,
        "It took ~y years. It's in good handwriting, on {birch/slate/the back of your own letter}. It says: TOO LOUD ON SUNDAYS. It's addressed to @, and there's a fish with it. The fish has no eyes, and looks happy.", {
        "Keep it quiet on Sundays|Everybody walks softly now. Every spring there's a fish.|town+3 cash+5 calm+4 did:QUIETSUNDAY",
        "Write back about the smell|They were nice about it. It stopped, and then you missed it.|calm+2 a+4 did:SMELLSTOPPED",
        "Send down a pie|The pan came back. It was a better pan.|calm+8 town+4 cash+4 did:BETTERPAN" } },
    { "ZDOG1","There's going to be a statue of a dog","Tale of the dog",WHENDEED+DEEDDOGSAVED,0,0,
        "It pulled @ out of the creek by the pants, and now it's got {a sash/its own chair at the tavern/three votes for mayor}. # says it was after the sandwich.", {
        "Vote for the dog|45t|It lost by one, and it was yours. No, it won. It's on the school board.|town+7 calm+7 did:DOGWON|It came in second. The one who won is no dog.|town+2 calm+4 did:DOGSECOND",
        "Check the creek for a sandwich|There it was. You ate it. Nobody has to know.|calm+4 a+3 did:DOGSECOND",
        "Teach it to do it again|@ has been in the creek nine times. The pants are done.|a-3 cash+5 did:NINETIMES" } },
    { "ZCTH1","@ can't find the chair","Tale of the cats",WHENDEED+DEEDCATHOUSE,0,0,
        "There's a chair in there, under the cats. There's {a # in there too, somewhere/a piano that plays itself at night/one cat who's in charge}. @ would like some help and doesn't want to say with what.", {
        "Take four home|They let you.|a+6 calm+5 did:FOURHOME",
        "Open a can and run|45s|Down the road, over the bridge and into ~o. They've got them now.|near-5 a+5 town+5 did:CATPARADE|You didn't run fast enough. You're the chair.|calm+6 a+4 did:YOUREACHAIR",
        "Count them|You got to nineteen twice. One was wearing a hat.|a+3 calm+3" } },
    { "ZPLE1","@ would like the window nailed shut","Tale of the ghost",WHENDEED+DEEDPALE,0,0,
        "@ is pale, and says it was {a dream about Vienna/a very polite bat/the best night's sleep in years}. # is selling garlic. # is also selling windows.", {
        "Nail it shut|There was a thank you note on the outside in the morning. It said they'd try the door.|a+4 calm-4 did:TRYTHEDOOR",
        "Buy garlic $1|You all smell like it now. The bad news is that it's keeping everybody else away too.|pay b+4 calm+2 did:GARLICTOWN",
        "Ask about the dream|There was dancing. You'd never heard @ talk that long.|a+7 calm+5 did:VIENNA" } },
    { "ZBLM1","Nobody sits by @ in church","Tale of the church",WHENDEED+DEEDBLAMED,0,0,
        "It wasn't @ who bites people. Everybody's pretty sure now, since {it happened again/@ was at a wedding/@ is scared of cats}. # started it, and # brought a cake, and it's got garlic in it.", {
        "Sit next to @|Then somebody else did. By spring there wasn't room.|a+14 town+3 did:SATNEXT",
        "Make # say it out loud|45t|# said it, and then it was easy, and then everybody was saying it.|a+8 b-2 town+6 did:SAIDSORRY|# said it to the cake.|b-3 a+3",
        "Eat the cake|You did it so @ wouldn't have to.|a+6 calm-2" } },
    { "ZFND9","The coat's still warm","Tale of the ghost",WHENDEED+DEEDFOUNDOUT,0,0,
        "They left the house {spotless/full of clocks/with supper on}. There's a hundred and fifty years of letters in the desk, and some are to people in town, and some are to their grandparents. @ found one that starts \"Dear @, you don't know me.\"", {
        "Hand them all out|People read on their steps all day. Nobody said what was in them, but the garlic came down.|town+10 calm+6 did:OLDLETTERS",
        "Read them by yourself|You know what everybody's grandmother was like now. You wish you'd met her.|calm+4 a+2 did:OLDLETTERS",
        "Burn them|It smelled like violets for a week, and everybody felt a little lonely.|calm-6 did:VIOLETS" } },
    { "ZORD1","There's a new sign","Tale of the sign",WHENDEED+DEEDORDER,0,0,
        "@ put it up {crooked/on the outhouse/right over the old one}, and now everybody has to. # did it once, and says that's enough for one life. There's a man with a badge who counts.", {
        "Do it louder than anybody|45t|Now @ thinks it's popular. It's kind of popular.|a+7 town+3 did:LOUDSIGN|You pulled something doing it.|hurt+12 a+3 did:LOUDSIGN",
        "Put up a smaller sign under it|It says WHY. By noon there were nine more under yours, all in different handwriting.|town+7 a-6 did:SMALLSIGN",
        "Sell badges|Everybody's got one now. They're all counting each other.|cash+9 town+2 did:ALLBADGES" } },
    { "ZOJL1","@ is in jail over a sign","Tale of the jail",WHENDEED+DEEDORDERJAIL,0,0,
        "@ wouldn't do it, and wouldn't pay for not doing it, and now @ is in there with {a goose/the man with the badge/nobody to not do it with}. # thinks it's gone far enough. # thought so before, too, from farther back.", {
        "Get everybody to break it at once|50t|There's one cell. There were forty people. @ got sent home to make room.|a+9 town+8 did:ONECELL|You broke it. It was just you. It's a small cell.|a+8 calm-2 did:CELLMATES",
        "Pay @ out $2|\"I was winning,\" said @.|pay a+4 did:WASWINNING",
        "Visit on Sundays|You brought checkers. @ cheats.|a+7 calm+4 did:CELLMATES" } }
};
/* End comma spacing override */

#endif
