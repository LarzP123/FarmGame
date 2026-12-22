#ifndef TALEBOOK8
#define TALEBOOK8

/* stories, see tales.c for how to read one */
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_step tale_book8[]={
    { "CHT1","The fifth ace","Card Game",WHENDEED+DEEDCHEAT,0,0,
        "# found an ace in {the soup/a coat/the church piano}, and it's not from any deck in this town. # has thought about that card game ever since. @ is being {very helpful/very quiet/very sick, suddenly}.", {
        "Deal them one more hand, on your table|50d|# won it all back, fairly, and it took eleven hours. @ slept like a baby.|town+3 ab+25 calm+4 did:ACEBACK|@ won again. Fairly. That was worse.|ab-20 did:ACEBACK >CHT2:3",
        "Tell # what you know|# nodded for a long time and went to get a chair to stand on.|b+5 a-4 ab-30 >CHT2:1",
        "Eat the ace|It was the only proof. It tasted like shoe.|a+5 calm+1 >CHT2:4" } },
    { "CHT2","# has learned to cheat","The brown jug",WHENNEVER,0,0,
        "~y years of practice in {the barn/a closet/front of the ~n}. # can get a whole deck out of one ear. # doesn't want the money. # wants @ to sit down and {lose/know it/say sorry to an ear}.", {
        "Fix the lamp so nobody can see|They both cheated all night in the dark. It came out even, down to the penny.|ab+35 town+3 did:CHTEVEN",
        "Sit in|40d|You won. You don't know how. Neither of them will play with you now.|money+6 learn+5 did:CHTEVEN|You lost $2 to two people at the same time.|money-2 calm+2 did:CHTEVEN",
        "Tell them to do it as a show|People pay to see it. It's called \"The Two Liars\". It sold out in ~o.|near+4 cash+6 cashb+6 pals did:LIARS" } },
    { "THF1","Whose is that","Somebody was in",WHENDEED+DEEDSTOLE,0,0,
        "# was at @'s for {coffee/a funeral/a haircut}, and there it was on the shelf, the thing that went missing. @ had put {a doily/a hat/a ~f} over it. # said nothing, and drank the coffee, and came to you.", {
        "Steal it back for #|50t|In and out. The ~n saw you and will never tell.|b+6 ab-5 did:SHELF|You got your foot stuck in the churn. @ helped you out of it, and gave you the thing, and cried.|a+3 b+4 did:SHELF >THF2:2",
        "Ask @ to give it back|It took @ all day to walk forty yards.|a+3 b+3 ab+15 town+2 did:SHELF",
        "Say it looks different|# has started to wonder about you.|b-3 a+3 >THF2:3" } },
    { "THF2","@ can't stop giving things away","Somebody's secret",WHENNEVER,0,0,
        "It started with giving the one thing back. @ felt so good that @ gave {the boots/the stove/a cow} away the next day. Now there's nothing in the house but @. People have started {leaving a chair by the gate/bringing supper/taking turns}.", {
        "Bring @ a chair|@ gave it to #. # gave it to you. It's a very good chair, and it's been all over.|a+4 b+3 calm+5 did:GIVER",
        "Tell @ that's enough now|\"Is it?\" said @. It turned out nobody had ever said so. @ bought a stove.|a+7 cash-3 did:GIVER",
        "Take the cow|It's a good cow. Everybody saw you take it.|money+7 town-6 did:GIVER" } },
    { "CHK1","There's a chicken trail","Chicken Thief",WHENDEED+DEEDTHEFT,0,0,
        "Feathers, all the way from #'s to @'s, and {a ladder/one shoe/a very full ~n} on the way. # is following it with a lamp. @ has eleven chickens today and had none yesterday, and says they {came with the wind/are cousins/are a surprise}.", {
        "Ask the chickens|60f|You called them by name. They walked home in a line.|town+4 b+4 did:LINEUP|They all came to you. You have eleven chickens now, and a problem.|b-2 harvest+2 did:LINEUP >CHK2:2",
        "Sweep up the feathers|# lost the trail at the pump. @ can't look you in the eye. Neither can the chickens.|a+4 b-1 >CHK2:3",NULL } },
    { "CHK2","The chickens have come to a decision","Supper for two",WHENNEVER,0,0,
        "They won't stay at #'s and they won't stay at @'s. They sleep in the road, {halfway/on the line/under #'s old ladder}. Neither one will go near the other to get them, so they stand there every night, {ten feet apart/holding lamps/clucking}.", {
        "Build a coop in the road|It's the only coop in the state with a right of way. They feed them together now.|ab+30 near+1 harvest+1 did:ROADCOOP",
        "Wait|One night it rained and there was only one umbrella.|ab+40 calm+3 did:ROADCOOP",
        "Make soup|It was so good that they both forgave you. Not the same day.|a-5 b-5 calm+4" } },
    { "HAY1","One haystack short","Fire on the hill",WHENDEED+DEEDFIRE,0,0,
        "#'s hay is a black ring, and the cows are {looking at it/looking at #/looking at you}. Winter's coming whether there's hay or not. @ smells like {smoke/a lot of soap/lamp oil and lilacs}.", {
        "Bring over some of yours|You left it at the gate, and # thinks it was @. You let it be.|harvest-3 b+5 ab+20 calm+5 did:HAYGIFT >HAY2:2",
        "Get everybody to bring one forkful|It's the biggest haystack # has ever had. It's got a hat, a boot and a cat in it.|town+5 b+5 near+1 did:HAYGIFT",
        "Follow the smell|55t|@ took one look at your nose and told you all of it.|a-4 town+4 jail+1 did:HAYSMELL|It led you to the bakery. You bought a ~p. You forgot why you'd come.|calm+3 >HAY2:1" } },
    { "HAY2","# is thanking the wrong person","Neighbors Moving West",WHENNEVER,0,0,
        "# has brought @ {a ham/a quilt/a carved duck} every fall for ~y years, for the hay. @ never brought any hay. @ burned the hay. @'s eaten {all of it/none of it/half of it, crying}.", {
        "Tell @ it's time|@ told #. # said, \"I know. I just wanted to see how many hams it'd take.\"|ab+35 a+3 town+3 did:HAMS",
        "Let the hams go on|@ has fixed #'s fence, roof and well since. It's the best thing that ever happened to #'s farm.|ab+15 calm+2 did:HAMS",NULL } },
    { "KIL1","# was somebody","Behind the tavern",WHENDEED+DEEDKILLED,0,0,
        "Nobody saw it. There's {a hat behind the mill/a boot in the race/a dog that won't leave the mill}, and everybody's got a door locked. @ came to the funeral and stood {right at the back/right at the front/facing the wrong way}. Your ~n growled.", {
        "Tell the sheriff about your ~n|50t|He asked @ one question. It was the right one.|town+6 jail+3 calm-3 did:DOGKNEW|He wrote down \"dog\". That's all he wrote.|calm-5 >KIL2:4",
        "Go home and lock it|You did. You lay there and listened to the lock.|calm-7 >KIL2:4",NULL } },
    { "KIL2","@ wants to show you something","Hat in hand",WHENNEVER,0,0,
        "@ is at your gate, old in the face. It's ~y years. \"Come to the mill,\" said @. There's {a stone there with no name on it/flowers there, fresh/a chair there, worn out from sitting}. @ has been going every {Sunday/night/time it rains}.", {
        "Stand there with @|You stood there till dark. Then @ walked to the jail, and knocked.|jail+3 calm+2 town+3 did:KNOCKED",
        "Go for the sheriff|@ was still in the chair when you both got back. @ had put a clean shirt on.|jail+3 a-6 town+5 did:KNOCKED",
        "Say it was a long time ago|\"Not to me,\" said @. @ was gone by the morning.|leaves calm-6" } },
    { "SOAP1","Everybody's got the soap","Bake Sale",WHENDEED+DEEDSOAP,0,0,
        "The whole judging table is blowing bubbles. #'s {crying/swinging a rolling pin/blowing the biggest one}. The judge gave the pie {a ribbon for cleanliness/a second bite, to be sure/to the ~n}. @ is laughing a little too soon.", {
        "Laugh first|Then # laughed, and it was over. @ had to laugh the longest.|town+5 ab+10 b+3 did:BUBBLE",
        "Sell it, $1|60c|\"Pie That Washes Up After Itself.\" You sold forty.|pay money+8 cashb+6 did:BUBBLE >SOAP2:3|You sold two, and they both came back, clean and mad.|pay calm-1 did:BUBBLE",
        "Hand # another pie|# doesn't miss.|a-2 b+5 ab-15 calm+4 did:BUBBLE" } },
    { "SOAP2","The soap people","New at the General Store",WHENNEVER,0,0,
        "A man in a white suit wants to buy #'s pie. As soap. He's got {a jingle/a contract/a picture of a lady smiling at a pie}. @ says it was @'s idea. It was a crime, but it was @'s crime.", {
        "Half each|It's in every store between here and ~o. You can't eat it. People keep trying.|cash+15 cashb+15 ab+30 near+2 did:PIESOAP",
        "Tell him it's only a pie|He washed his hands with it to be sure. He left, very clean.|b+4 a-2",NULL } },
    { "WRG1","It wasn't @","gun in the yard",WHENDEED+DEEDWRONGED,0,0,
        "@ is sitting in there {scratching days on the wall/teaching the mouse to read/not eating}, for what happened to #, and you've been counting it up. @ was {at your place that night/ninety miles off/asleep in the choir}. You're nearly sure.", {
        "Stand up in court about it|50t|You talked for nine minutes and forgot half, and the judge let @ go on the other half.|town+5 a+12 jail-3 did:NINEMIN|The judge said it was a nice speech.|town-2 a+7 >WRG2:2",
        "Send a ~f with a file in it|50c|It was a good ~f, and @ didn't get to the file till Thursday.|a+10 jail-3 calm-3 did:FILECAKE|The sheriff ate it. He's got a gold tooth now, and @'s got nobody.|a+3 pay town-4 >WRG2:2",
        "Think about it some more|You did. For weeks. At night, mainly.|calm-6 >WRG2:3" } },
    { "WRG2","Somebody else says they did it","High noon",WHENNEVER,0,0,
        "~y years too late. # has a letter that {came with no name/was in a coat/was under the church}, and it says who did it, and why, and that @ never knew a thing. @ is {out by now/used to it/in the garden, looking at one cabbage}.", {
        "Read it out at the pump|Nobody said a word. Then they all went to @'s gate and stood there, with ~f.|town+4 a+8 sa+30 calm+4 did:STOODTHERE",
        "Give it to @|@ read it and folded it very small. \"Well,\" said @. \"It's a nice evening, though.\"|a+9 calm+6 did:STOODTHERE",NULL } },
    { "FRD1","@ is home","Looking for Work",WHENDEED+DEEDFREED,0,0,
        "@ has stood outside % since {morning/the rooster/last night}, holding everything @ owns in one {sock/hat/flour bag}. Nobody will be the first to say hello. # crossed the road so hard # fell in the ditch.", {
        "Say ~g|Then somebody else did, and it went down the street like a yawn.|a+7 town+2 sa+15 calm+3 did:SAIDHI",
        "Give @ work, $2|@ was there before the sun, every day, and fixed things you hadn't noticed were broken.|pay a+8 harvest+5 did:SAIDHI >FRD2:4",
        "Help # out of the ditch|# is grateful. @ helped with the other arm.|b+4 ab+20 a+2" } },
    { "FRD2","@ knows about locks","Pickpocket",WHENNEVER,0,0,
        "It's a thing you learn in there. The bank's shut itself, with {the teller inside/everybody's money inside/#'s wedding ring and # inside}, and the man with the key is in ~o. It's getting hot. They've all turned round and they're looking at @.", {
        "Say go on|It took nine seconds. It was a bit worrying how it took nine seconds. They gave @ a badge.|a+6 town+4 sa+20 b+3 did:NINESEC",
        "Offer them your mule|She kicked it open, and also the wall, and the next wall.|town+3 near+1 calm+3 did:NINESEC",NULL } },
    { "LGO1","They let @ off","Hat in hand",WHENDEED+DEEDLETGO,0,0,
        "The jury took {ten minutes/lunch/a vote and then a nap}. # hasn't put the hat back on since, and wants {another trial/a word with you/the hat back, @'s standing on it}. \"You know what @ did,\" said #. You do, a bit.", {
        "Say a jury's a jury|# said so is a bunch of twelve fools, and named them. You were nine.|b-3 a+3 town+1",
        "Tell # what you know|60t|Half the jury was listening. They'd like to do it over. They can't. They're very sorry, and it's a lot of pie.|b+5 a-5 town+2 did:TWELVE >LGO2:3|You'd got it wrong. @ was at church. You were there.|calm-3 b+1",NULL } },
    { "LGO2","@ moved the goalposts, then the fence","The fence line",WHENNEVER,0,0,
        "Ever since the trial @ does what @ likes. @ has {parked a wagon in #'s kitchen garden/named a pig #/been buying up both sides of #'s road}. \"They let me go,\" says @, about everything.", {
        "Get everybody to do what they like, for a day|By noon there were nine cows in @'s parlor. @ gave in by one.|town+6 a-4 calm+7 did:LIKEDAY",
        "Have @ sit on a jury|It was a chicken case. @ cried and voted guilty on everybody, @ included.|a+5 ab+15 did:LIKEDAY",NULL } },
    { "RAD1","It'll be back","A thing with a name",WHENDEED+DEEDRAID,0,0,
        "~d @ slept in the {tree/wagon/pantry with the door shut}. There are tracks round the barn like {soup plates/hats/a dance}. # says you only have to be faster than @.", {
        "Sit up with a lamp|50g|You got it in the leg, or it got you, or you both fell in the trough. It went off, thinking.|town+4 a+3 learn+4 did:TROUGH|You nodded off. When you woke up, it was asleep too. You left quietly. It's your barn.|hurtyou+5 calm+4 did:TROUGH >RAD2:2",
        "Leave it a ham by the river, $1|It hasn't been back up. It waits there Tuesdays, and it's got good manners.|pay town+3 calm+2 did:TUESHAM >RAD2:3",NULL } },
    { "RAD2","It's bringing friends","In the woods",WHENNEVER,0,0,
        "There's {two of them/four of them/one of them and a very small one} at the edge of ~l at dusk. They sit down in a row. @ says they look hungry. # says they look like {a jury/a choir/#'s family}.", {
        "Sing to them|45m|They joined in. It carried nine miles. Babies slept through it.|town+4 near+2 calm+8 did:CHOIR|They left in the second verse. Everything did.|town+2 calm+2 did:CHOIR",
        "Ring every bell you've got|You haven't seen them since. You haven't heard anything since, either.|town+3 calm-1",NULL } },
    { "BIT1","@ has a new way of walking","Mule Kick",WHENDEED+DEEDBITE,0,0,
        "It took the doctor's whole spool. @ {shows people for a penny/walks like a gate/won't sit with a window behind}. # has carved @ {a stick/a leg, in case/the thing itself, very lifelike}. @ took one look and went up the curtain.", {
        "Go with @ to the river|You stood there. The river went by. @ threw the stick in. Then @ wanted it back.|a+7 calm+4 did:STICK",
        "Buy a penny's worth|You looked. You wish you hadn't. It was worth a penny.|a+3 cash+4 calm-1 did:PENNY >BIT2:3",NULL } },
    { "BIT2","The bite's gotten bigger","What people say",WHENNEVER,0,0,
        "Not on @'s leg. In the story. It was {a dog's worth/nine inches/a scratch} and now it's {a crocodile/the whole leg/two of them, and a bear watching}. A man from ~o has come to see the leg, with a tape.", {
        "Lend @ a pillow and a red shirt|It was the best leg he ever saw. He put it in a book.|a+5 near+3 cash+6 did:LEGBOOK",
        "Say what it really was|@ looked at you. Then @ showed him the real one. It's plenty.|a-2 town+2 calm+1 did:LEGBOOK",NULL } },
    { "MAS1","They've come to learn from @","What you know",WHENDEED+DEEDMASTER,0,0,
        "There's a line down the road. Nobody in the county's better at it, and they've brought {stools/their sons/a note from their mothers}. @ can do it, but @ can't {say how/stop yelling/stand being looked at}. # is third in the line and pretending not to be.", {
        "Do the talking for @|55t|You said what @ meant. It turned out @ meant a lot.|a+5 town+3 learn+5 cash+6 did:MASTERS >MAS2:4|You said it all wrong and they learned that instead. It's a style now.|a+1 town+3 cash+4 did:MASTERS >MAS2:4",
        "Get in the line|@ hit you on the knuckles with a spoon. You're better at it. It could be the spoon.|a+2 learn+8 did:MASTERS",NULL } },
    { "MAS2","# is better than @ now","The reunion",WHENNEVER,0,0,
        "It happened on a Wednesday. # did it once, without looking, and {everybody went quiet/the ~n sat down/@ dropped the spoon}. ~y years @ was the best there was. @ is standing by the window with ~f, not eating.", {
        "Clap for both|@ clapped too, about a minute later. It was the loudest.|a+4 b+4 ab+30 town+2 did:SPOON",
        "Go and stand by the window|\"I taught #,\" said @. \"That's harder.\" You hadn't thought of that. Neither had @.|a+7 calm+4 did:SPOON",NULL } },
    { "LOV1","@ went to the wedding","The wedding",WHENDEED+DEEDLOVE,0,0,
        "@ stood at the back and {threw the rice too hard/held the ~n/sang the high part}. It was # @ wanted. It was always #. Now @ has {taken up the tuba/dug a pond/written nine letters and mailed one to the wrong house}.", {
        "Teach @ to dance|50m|@ was awful, and then @ wasn't, and somebody noticed.|a+6 calm+4 sa-20 did:TUBA >LOV2:3|@ broke your toe. @ laughed for the first time since.|a+5 hurtyou+4 sa-15 did:TUBA >LOV2:3",
        "Find out who got the letter|Everybody. It was read out at the store. It was a very good letter.|town+3 a-1 did:LETTERHOUSE >LOV2:2",
        "Listen to the tuba|Somebody has to. It was sad, and long, and in B flat.|a+4 calm-2" } },
    { "LOV2","A person with the letter","A letter you",WHENNEVER,0,0,
        "Somebody's come from ~o on foot. They heard the letter, {third hand/set to music/off a man selling buttons}, and they'd like to meet whoever wrote it. \"I know it wasn't to me,\" they said. \"I just want to see the hand.\" @ is behind your ~n.", {
        "Move the ~n|They're still out there on the bench. It's got dark. Nobody's moved.|a+6 calm+7 near+2 did:LETBENCH",
        "Tell them @ is shorter than that|\"Good,\" they said.|a+4 calm+4 near+1 did:LETBENCH",NULL } },
    { "SAV1","@ won't leave # alone","Flood",WHENDEED+DEEDSAVED,0,0,
        "Since the river, @ comes round every day to {check # is dry/count #/walk # past puddles}. # was grateful. # was grateful for {a week/a month/one whole year}. # had a bath on Saturday, and @ came in through the window.", {
        "Teach # to swim|55f|# swam to the other side and back and said \"There.\" @ cried with relief and went home.|b+5 ab+20 town+2 did:SWIM|# sank. @ was ready. @ has been ready for months.|ab+30 b-1 did:SWIM",
        "Fall in yourself|@ got you out in no time. @ checks you now. # sent you a ~p.|b+7 calm-3 a+5 did:SWIM",NULL } },
    { "FEL1","About the ladder","Fence Dispute",WHENDEED+DEEDFELLOUT,0,0,
        "@ and # both have half of it. It was {ten feet/twelve feet/their fathers'}, and they sawed it across {the middle/the rungs, the wrong way/on purpose, in church}. Neither half reaches anything. Both of them have a hole in the roof.", {
        "Nail it back together in the night|50w|By the morning they were both holding an end. Neither would let go, so they fixed one roof and then the other.|ab+45 town+3 calm+3 did:HALFLADDER|It's two feet longer than it was. You don't know how. They came to your place to argue about that.|ab+20 did:HALFLADDER",
        "Get up on their shoulders|All three of you fell, and it was a very good fall. They've told it together ever since.|ab+35 hurtyou+4 a+2 b+2 did:HALFLADDER",
        "Buy both halves, $1|It's a chair and a gate now. They've got nothing left to fight over, and they fight about that.|pay ab-5 harvest+1" } },
    { "WSH1","And now what","You sat down in the",WHENDEED+DEEDWISH,0,0,
        "@ always wanted it, and it's happened, and @'s sitting on the step. \"I thought there'd be {music/more of it/somebody here},\" said @. It's a Tuesday. # is trying to think of something else to want.", {
        "Ask for the whole story|It took till supper. @ got to the end and wanted to do it again.|a+6 calm+4 did:STEP",
        "Bring the music|45m|It wasn't good, but it was there, and so was everybody.|a+7 town+4 calm+5 did:STEP|You only know the one song, and it's about a horse that dies. It worked out all right.|a+4 calm+2 did:STEP",
        "Tell @ what you want|You'd never said it out loud. It's smaller than you thought. It might fit.|calm+9 a+2" } },
    { "RUM1","They're saying it about @","What people say",WHENDEED+DEEDRUMOR,0,0,
        "~d It's gone round the pump {twice/nine times/and come back with a hat on}. # told you, and # had it from {the ~n's owner/the preacher's wife's sister/a man leaving town}. @ just wants to buy a ~t and go home.", {
        "Say it's you they're talking about|Now they're saying it about you. @ sends you a ~p on the anniversary.|a+9 town-4 calm+2 did:RUMOUT",
        "Make up a better one|60t|Nobody even remembers @'s. They're all up on the hill with nets.|a+4 town+3 calm+4 did:NETS|It was too good. They've sent for the army.|town-3 a+3 near-2 did:NETS",
        "Ask @ if it's true|\"Only the last bit,\" said @. You've been thinking about the last bit all week.|a+3 calm+1" } },
    { "DUG1","There's more down there","The door under",WHENDEED+DEEDDUG,0,0,
        "~d Ever since, @'s been digging {by lamp/with a spoon, for quiet/in good clothes}. There's a hill behind the barn that wasn't there in spring. # lives next door, and #'s {stove/bed/grandmother} has started to tilt.", {
        "Go down with a lamp|45k|There's a stair. Somebody made it, a long time before anybody. You both sat on the bottom step and didn't say much.|a+5 calm+3 learn+5 did:STAIR >DUG2:3|You held the lamp and it went out, and something else breathed out.|a+2 calm-7 did:STAIR >DUG2:3",
        "Prop up #|You put nine posts under #'s house. It's higher than it was. # can see ~o.|b+6 near+1 harvest-1 did:PROP",
        "Fill it in at night|@ dug it out by day. You both got very strong.|learn+2 calm-2" } },
    { "DUG2","There's a light under the barn","Buried Treasure",WHENNEVER,0,0,
        "It comes up between the boards at {two in the morning/supper/the full moon}. @ says it's only the stairs. \"They're lit, some nights.\" # has put {a rug/a cow/the piano} on top of @'s barn door, to be safe.", {
        "Go down as far as it goes|40k|There's a table, laid for four, warm. You sat down. It'd have been rude. You were home by morning and it was Thursday.|calm+12 a+6 learn+8 did:TABLE4|You counted nine hundred steps and came up in #'s pantry.|b-2 calm+3 did:TABLE4",
        "Leave a ~p on the top step|The plate comes back. It's cleaner than it was.|calm+6 a+3 did:TABLE4",
        "Board it up|It still comes through the nail holes. It's quite pretty.|calm-2 town+2" } },
    { "CAV1","@ is talking from the hole","Somebody's still here",WHENDEED+DEEDCAVEIN,0,0,
        "It came down with @ at the bottom of it. You can hear @ {singing/giving orders/asking what's for supper}. # says dig from the side. The preacher's started the nice words, and @ is {correcting him/joining in/shouting \"NOT YET\"}.", {
        "Dig from the side|50w|You came through by @'s left boot. @ had been standing on a chair the whole time.|a+10 town+5 learn+4 did:NOTYET|You dug for a day and came out in the river. @ climbed up your tunnel after, and shook your hand.|a+6 town+3 did:NOTYET",
        "Lower a ~f on a rope first|@ said it could've been hotter. It gave everybody time to think.|a+7 town+4 did:NOTYET",NULL } },
    { "GRF1","After the fire","Fire in town",WHENDEED+DEEDGREATFIRE,0,0,
        "Everybody's in the church, in {nightshirts/each other's coats/one very long line for soup}. Half the town's {a smell/chimneys/out on the grass, in piles}. @ saved {a clock/the wrong baby, they've swapped back/one sock}. # saved @.", {
        "Say you'll build it back in brick, $4|You put in the first load. It'll take years. It won't take an afternoon.|pay town+9 near+2 roof did:BRICKS >GRF2:4",
        "Make the soup|60c|It was nine hours of soup. You knew everybody's name by the end, and their stories, and how they take their salt.|town+7 calm+6 learn+4 did:SOUPLINE >GRF2:4|You burned it. There was a silence. Then @ laughed, and it all came out, crying, laughing, all of it.|town+6 calm+8 did:SOUPLINE >GRF2:4",
        "Find the cat|She was on the church roof with a cigar. Nobody's saying anything.|calm+5 town+2 did:CIGARCAT" } },
    { "GRF2","The bell they melted","The bell is gone",WHENNEVER,0,0,
        "~y years since the fire. The new street's {straight/too straight, people get lost/got a pump at both ends}. There's one black wall they left standing. @ wants to {paint it/knock it down/put a door in it, just the door}. # goes and stands by it at noon.", {
        "Leave it like it is|Somebody plants something at the bottom of it every spring. You've never seen who. It's got dirt on its knees, whoever it is.|town+3 calm+4 did:WALL",
        "Put the door in|People go through it. It doesn't go anywhere. They come out the other side a bit better.|town+4 calm+6 a+3 did:WALL",NULL } },
    { "SCH1","There's two of everything now","Somebody from church",WHENDEED+DEEDSCHISM,0,0,
        "Two bells, two picnics, two {hams/choirs/preachers with a cold}. @ walked out on #'s sermon and half the pews went too. They {took the actual pews/took the hymn books and # kept the tunes/both want the graveyard}.", {
        "Get one picnic for both|50t|They sat on two sides of a creek and sang at each other. By the pie they were doing harmonies.|town+6 ab+25 did:CREEKSING >SCH2:5|It rained on one side. They've both got a sermon out of it.|town-1 did:CREEKSING >SCH2:5",
        "Go to both|You're the only one who knows it was the same sermon.|calm+3 learn+4 b+2 a+2 >SCH2:3",
        "Go fishing|There were nine other people there already.|calm+7 a-1 b-1" } },
    { "SCH2","Nobody remembers what it was about","Pick a side",WHENNEVER,0,0,
        "It's ~y years. The kids asked. @ said it was {the chair/the wine/the word \"the\"}. # said it was @. They went to look it up, and the book is {in the other church/two half books/holding up a table}.", {
        "Bring the table|It says \"let there be cake at Easter\" and somebody crossed out \"cake\". They've both been having cake.|town+4 ab+35 did:CAKE",
        "Say it was over you|They thought about it. They both nodded. They'd like you to apologize.|town-3 ab+30 calm+5 did:CAKE",NULL } },
    { "CHE1","The empty church","The bell is gone",WHENDEED+DEEDCHURCHEND,0,0,
        "Nobody came on Sunday, so that was that. @ has the key and {nine hymn books/a barrel of candles/one hat nobody claimed}, and doesn't know where to put @'s hands. # wants to keep {goats/hay/bees} in it.", {
        "Say yes to #|They're the best behaved in the county. They face front.|b+5 a+3 harvest+2 did:PEWGOATS",
        "Go and sit in it with @|Nobody preached. It was the best one yet. Next week there were four.|a+8 calm+7 did:QUIETCHURCH",NULL } },
    { "REV1","They've all been good for nine days","Somebody from church",WHENDEED+DEEDREVIVAL,0,0,
        "Since @'s sermon nobody's {sworn/sold anything short/kicked anything}. The tavern's {full of tea/shut/giving back money}. # paid you for a chicken from ~y years ago, and then confessed about {the other chicken/a wheel/your grandfather}. It can't last.", {
        "Be good too|It was hard. You found out you hum.|calm+4 town+4 did:NINEGOOD",
        "Buy things while they're honest, $4|60t|You got a horse for what a horse is worth. It's never happened before.|pay money+9 calm+1 did:NINEGOOD|They were so honest you bought nothing. \"Oh, it's lame,\" they said. \"Oh, it bites.\"|calm+2 did:NINEGOOD",
        "Drop an anvil on your foot|You held it in till you got to the barn. The barn's never been the same.|hurtyou+4 calm+6 town+1" } },
    { "CLE1","What's left of the club","A club",WHENDEED+DEEDCLUBEND,0,0,
        "The club's over. @ has the flag, the {secret handshake/stuffed owl/nine cents in dues} and nobody to {shake it with/show it to/tell}. # says they only ever met to decide when to meet.", {
        "Meet once a year to say it's over|It's the best attended club in the state. It's got a waiting list.|town+4 a+5 ab+15 did:OVERCLUB",
        "Buy the owl, $1|It looks at you. You've started telling it things. It's a good listener for an owl.|pay calm+5 a+3 did:OWL",NULL } },
    { "FEE1","The day they didn't have it","A town holiday",WHENDEED+DEEDFEASTEND,0,0,
        "Nobody came to the holiday this year. @ stood there with {the drum/forty pies/the costume on}. # says people {forgot/got older/didn't like the bit with the goose}. There's a wind blowing a bit of ribbon round and round.", {
        "Dance with @ anyhow|There were two of you, and then there were three, and then you could hear doors.|a+8 town+5 calm+5 did:TWOOFUS",
        "Eat the pies|You did your best. You got to eleven.|a+3 calm+3 hurtyou+3",
        "Change the day to one with better weather|It's gone very well since. Everybody says it's a new holiday, and @ lets them.|town+4 a+3 near+1 did:TWOOFUS" } },
    { "FGT1","They want to see it again","Behind the tavern",WHENDEED+DEEDFOUGHT,0,0,
        "~d People have been {acting it out/drawing it/betting on the next one}. # says # slipped. @ says that's right, on @'s fist. Somebody has already {put up ropes/baked for it/sold you a seat}.", {
        "Hold the coats|50g|They circled for an hour, got tired, and leaned on each other. It looked like dancing. It sort of was.|town+3 ab+25 did:ROPES|# won this one. They're even. Oh no. They'll need a third.|ab-10 did:ROPES >FGT2:2",
        "Take the ropes for your cow|The fight's off. The cow's got ropes.|harvest+1 ab+5 a-1 b-1",
        "Charge at the gate|You made $6, and they each want half, and there are two of them and one of you.|money+6 a-2 b-2 hurtyou+5 did:ROPES" } },
    { "FGT2","The third one","High noon",WHENNEVER,0,0,
        "Two years they've trained. @ has been {lifting the ~n/hitting a ham/running up ~l with # on a drawing}. # has gotten very wide. The whole of ~o has come. They're in the ring. They're looking at each other. Nobody's hit anybody. It's been twenty minutes.", {
        "Ring the bell for supper|They both turned round and went. They sat next to each other. They'd nobody else to talk to about training.|pals town+5 near+3 did:THIRD",
        "Shout \"KISS\"|You could've heard a pin. Then everybody laughed so hard the seats fell in.|town+4 calm+9 ab+20 near+2 did:THIRD",NULL } },
    { "DRM1","@ did it","You had an idea",WHENDEED+DEEDDREAM,0,0,
        "The one thing. @ said they'd do it, and they'd said it so long that # stopped listening, and now {there it is/they're back, sunburned/the whole street's seen}. # says # is happy for @, and has {kicked the pump/bought a map/gone quiet}.", {
        "Ask # what #'s one thing is|# told you. It was so small. You did it on Thursday, the two of you, before lunch.|b+8 calm+6 did:SMALLTHING",
        "Have a party for @|@ told it four times. It didn't get any bigger. It didn't need to.|a+6 town+4 calm+3 did:SMALLTHING",NULL } },
    { "RST1","The house is warm","Moving in",WHENDEED+DEEDREST,0,0,
        "Whatever it was that @ left unfinished is finished. The chairs are {where you left them/facing the window/warm}. # had gotten used to {the knocking/losing the argument/somebody humming at two}. It's very quiet at #'s.", {
        "Go round and knock at two|# yelled \"QUIET!\" and then opened the door, and you both had a drink.|b+7 calm+5 did:KNOCKTWO",
        "Leave a hat on the chair|# says good night to it. It's a good hat.|b+5 calm+3 did:KNOCKTWO",NULL } },
    { "CAU1","After they caught @","It came out",WHENDEED+DEEDCAUGHT,0,0,
        "~d It's all come out. @ has {shaved, for some reason/sat on the step since/sent the other half back}. # hasn't said a thing, which is much worse. Somebody wrote {\"SHAME\"/\"SHAM\", they ran out of paint/a very long word} on %.", {
        "Scrub it off with @|By the second bucket there were four of you. # came last, and brought a brush.|a+7 ab+25 town+2 did:SCRUB",
        "Finish the word|It says \"SHAMPOO\". A man came in and asked for some. @ sells it now.|a+4 calm+6 cash+7 did:SHAMPOO",
        "Let # decide|# made @ {carry water/teach Sunday school/walk the goose} for a year. The goose got attached.|b+4 ab+15 town+3 did:SCRUB" } },
    { "TRN1","There's a gap in the street","A shop went broke",WHENDEED+DEEDTORN,0,0,
        "They took it apart for the boards. It's just a hole now, with {a step/a drain/one sign swinging on nothing}. @ keeps {walking in through where the door was/saying good morning to it/finding #'s spoons}. The wind comes right through and gets everybody's hats.", {
        "Put a bench in it, $1|It's where everybody is now. They got more done on that bench than they ever sold in there.|pay town+6 near+1 calm+3 did:GAPBENCH",
        "Plant corn|60f|It's the only corn on the street. It did better than yours.|harvest+3 town+2 did:GAPCORN|It came up as {beans/a tree/something with a face}.|calm+3 did:GAPCORN",NULL } },
    { "PIN1","There's one in your barn","Crows",WHENDEED+DEEDPIGEONS,0,0,
        "Two days they went over, and one stayed. It's sitting on your {plow/hat/ladder} like it's waiting for something. @ says there used to be so many. # says there still are, there's always more. # {has a net/is hungry/has a big hat with room on it}.", {
        "Keep it|It talks at night. It's very sure they're coming back.|calm+3 a+4 b-2 did:ONEBIRD >PIN2:9",
        "Let it go after them|It went the right way. You watched until it was a dot, and then you watched the dot.|calm+6 a+3 did:ONEBIRD",NULL } },
    { "PIN2","It's the last one","Crows",WHENNEVER,0,0,
        "A man came from a museum. He was very polite, and he'd {a glass box/a camera/no hat on, out of respect}. He's looked everywhere, he said. ~y years. It's the only one. It's sitting on @'s shoulder eating {corn/a button/his notes}.", {
        "Tell him it's staying|He took his notes, and shook its foot. It lived nine more years. Everybody came to that one.|town+5 near+3 a+5 calm+2 did:LASTBIRD",
        "Ask him what it was like, all of them|\"You were there,\" he said. You were. You looked up, that day, and then you went in and had lunch.|calm-4 learn+6 did:LASTBIRD",NULL } },
    { "HOP1","What the grasshoppers left","Grasshoppers",WHENDEED+DEEDHOPPERS,0,0,
        "They ate the corn, the fence, and {the handles off everything/#'s green shirt, on #/the paint}. @ has a hat brim and no hat. The chickens are {too fat to walk/tired of it/asleep on their backs}. There's nothing for the winter but chickens and grasshoppers.", {
        "Fry some|50c|It's not bad. It's mostly crunch. @'s selling them in a cone.|town+5 cash+6 calm+4 did:CRUNCH|It's bad. You all ate it anyway. It was one of those winters.|town+4 calm-2 did:CRUNCH",
        "Share out what's in your cellar|It went round everybody once. It was exactly enough, and nobody can work out how.|harvest-4 town+10 near+1 calm+5 did:ENOUGH",
        "Sell chickens to ~o, $1|They'd never seen chickens like it. One had to have its own wagon.|pay money+9 near+2 did:CRUNCH" } },
    { "PRA1","Forty rabbits","In the woods",WHENDEED+DEEDPRAIRIE,0,0,
        "They came in ahead of the fire, and they've not left. @ has them in {the bed/the stove, it's off/a drawer each}. It was forty. It's {two hundred/hard to say/a lot more since you started counting}. # wants the {fur/peace and quiet/~t back, one's got it}.", {
        "Open the door|They sat there. Then one went, and it was like a rug leaving.|a+3 calm+4 b+2 did:RUG",
        "Have a rabbit each|There's one in every house now. It's called Forty, all of them are.|town+5 a+5 calm+2 did:FORTY",NULL } },
    { "WEN1","A letter from where @ went","The letter with no",WHENDEED+DEEDWENTTO,0,0,
        "@ is {well/not well, reading between it/very well, and says so nine times}. There's a {river/better pump/person called Gus}. # has read it out at the store, doing the voice. It's a good voice. Nobody's laughed. They've all gone a bit quiet.", {
        "Write back from everybody|It took two days, and there's a hoofprint on it.|town+4 near+3 calm+3 did:HOOFPRINT",
        "Go and see|You got there, and @ was at the gate already. \"I had a feeling,\" said @. You had one too.|near+4 calm+8 money-2 did:HOOFPRINT",NULL } },
    { "OPN1","Opening day at %","New at the General Store",WHENDEED+DEEDOPENED,0,0,
        "There's cake. There's {a ribbon and nobody's got scissors/a line, it's all family/a band, it's one man}. @ has been up since three, moving {one jar/the door mat/#} a bit to the left. Nobody wants to be the first one to buy something.", {
        "Buy the first thing, $1|It's framed. The money is, not the thing. The thing broke.|pay shop+5 a+7 did:FIRSTSALE >OPN2:3",
        "Send # in|# only went in for the cake, and came out with a ~t and a job.|shop+3 a+3 b+3 did:FIRSTSALE >OPN2:3",
        "Bite the ribbon|It took a while. There was a cheer.|town+4 a+5 calm+3 did:FIRSTSALE" } },
    { "OPN2","There's another one across the road","Fad",WHENNEVER,0,0,
        "Same {sign/jars/apron}. Same cake. It's #'s. It's cheaper by a penny. @ has gone down a penny. # has gone down a penny. It's been like that since {breakfast/Tuesday/the spring}, and as of now they're both paying you to come in.", {
        "Let them|You got a ~t, a hat, and forty cents.|money+4 shop-4 cashb-4 >OPN2B:1",
        "Lock them both in one shop|They came out with one sign, one price and one jar, in the middle.|share ab+30 town+3 did:PENNYWAR",NULL } },
    { "OPN2B","They've run out of pennies","The money comes back",WHENNEVER,0,0,
        "@ and # are sitting on the step between the two shops with {one apron/an empty till each/the last jar}. They've sold everything they had for less than nothing. It was the busiest year anybody's ever seen.", {
        "Lend them $4 between them|It's one shop. It's called \"The Penny\". Nothing costs a penny.|pay shop+10 cashb+4 ab+25 a+5 b+5 did:PENNYWAR",
        "Sit with them|\"Was it the cake?\" said @. # thinks it was the cake.|a+4 b+4 ab+15 calm+2 did:PENNYWAR",NULL } },
    { "STP1","A steeple's gone up","church roof",WHENDEED+DEEDSTEEPLE,0,0,
        "It's got a real building now. It's {taller than the court/a foot to the left/very pointy}. @ climbed up to put the last bit on, and it was very fine, and then @ looked down. That was yesterday. # has been sending up {soup/hymns/advice}.", {
        "Go up and get @|50g|You both looked. It's a good town from up there. You can't see who's fighting.|a+9 calm+7 town+3 did:POINTY|Now there's two of you. # sent up more soup.|a+6 calm+2 did:POINTY",
        "Tell @ the Lord's come|@ came down very fast. It wasn't him. It was a man about seeds.|a-1 town+4 calm+3 did:POINTY",NULL } },
    { "PAP1","Nobody can find the paper","The newspaper came",WHENDEED+DEEDPAPER,0,0,
        "It's got a new name, and people {think it's a different town's/are still asking for the old one/wrapped the fish in it before it got read}. @ is standing at the pump shouting the news. # is standing there shouting {the old news/\"LOUDER\"/a different version}.", {
        "Shout with @|By noon it's how everybody got it. They've sold the press. They've bought it back.|a+5 town+4 calm+4 did:SHOUT",
        "Get one, $1|It said you were buying it. It's very up to date.|pay a+4 cash+3 calm+2 did:SHOUT",NULL } },
    { "LEF1","She's got a house in ~o","A letter you",WHENDEED+DEEDLEFTYOU,0,0,
        "@ saw her. She's {got a blue door/laughing, @ said, and then said sorry/got your clock, it's right now}. You've been fixing the same gate for {a week/a month/since then}. # brought you a stew and stood there in case you wanted to throw it.", {
        "Throw it|It was a good stew. # said that's what it was for.|b+4 calm+10 did:STEWWALL",
        "Eat it|You had two bowls. You slept. The gate was fixed on Tuesday and it had been fixed for weeks.|b+6 calm+9 did:STEWWALL",
        "Write to her about the clock|\"It was always five minutes off,\" she wrote. \"I liked that. ~b.\"|calm+7 near+1 did:CLOCKLETTER" } }
};
/* End comma spacing override */

#endif
