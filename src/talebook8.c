#ifndef TALEBOOK8
#define TALEBOOK8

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

#endif
