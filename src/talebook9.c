#ifndef TALEBOOK9
#define TALEBOOK9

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

#endif
