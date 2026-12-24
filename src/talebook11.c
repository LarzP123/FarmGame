#ifndef TALEBOOK11
#define TALEBOOK11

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

#endif
