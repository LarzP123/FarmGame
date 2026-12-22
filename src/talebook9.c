#ifndef TALEBOOK9
#define TALEBOOK9

/* stories, see tales.c for how to read one */
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_step tale_book9[]={
    { "GBAND1","There's a tuba in the river","Down the river",WHENGERMAN,0,0,
        "It's @'s. @ was marching backward to conduct and {the bridge ran out/# waved/there was a bee}. The band's still playing, one short, and it sounds {better/like soup/like it's missing somebody}. @ won't get out without the tuba.", {
        "Dive for it|50f|You got it. There's a catfish in it. He's in the band now, sort of.|a+6 town+4 did:CATTUBA >GBAND2:3|You got a boot, and then a different boot.|a+2 calm+3 did:CATTUBA",
        "Play the part yourself, by mouth|45m|Nobody could tell. @ cried. You've got it stuck in your head till you die.|a+5 town+5 calm+3 did:CATTUBA >GBAND2:3|Everybody could tell.|town+2 a+2 calm+4",NULL } },
    { "GBAND2","The other band's better","The ball game",WHENNEVER,0,0,
        "~o has a band. They've got {uniforms/a drum on wheels/sheet music, they can read it}. They're playing here Saturday. @ has had everybody in the barn every night till two. # plays the triangle and has {opinions about it/a blister/lost the triangle}.", {
        "Play louder|They played louder back. Windows went. Then both bands were playing the same song, and the cows came down off ~l to hear.|town+7 near+4 calm+6 did:COWBAND",
        "Put sausage in their horns|60c|It was very quiet and then it was lunch.|town+4 near-2 a+4 calm+5 did:COWBAND|They played with it in. It was better. They've kept it.|near+3 a-1 did:COWBAND",NULL } },
    { "GCLOCK1","The clock's got a bird in it","The heirloom",WHENGERMAN,1840,0,
        "@ carved it. It's {the size of a door/very fine/got a face like #}, and a bird comes out on the hour and says a word. It isn't \"cuckoo\". @ says it's an old {farming/church/family} word. The preacher's {gone pink/asked for one/moved his chair}.", {
        "Buy one, $3|It goes off at night. You've picked up a lot of the language.|pay a+4 cash+6 calm+2 learn+4 did:BIRDWORD >GCLOCK2:2",
        "Ask what it means|\"It's what my father said when he saw the bill,\" said @.|a+4 calm+5 did:BIRDWORD",NULL } },
    { "GCLOCK2","All the clocks went off together","Somebody's still here",WHENNEVER,0,0,
        "There's one in every house now. They all went at midnight, thirteen times, and then the birds {didn't go back in/looked at each other/said a new word}. # has put {a sock/a cat/the family Bible} on #'s. @ says @ never carved any that could do that.", {
        "Ask yours|It said your name. It sounded pleased.|calm-3 a+3 learn+5 did:THIRTEEN",
        "Bring them all to @|@ sat up with them. In the morning they said \"cuckoo\", all together, looking down.|a+5 town+4 did:THIRTEEN",NULL } },
    { "FTRAP1","The voyageur","Home from the war",WHENFRENCH,0,1850,
        "Somebody's grandfather has come out of the woods after {nine/thirty/he won't say how many} years with a canoe on his head. He thinks it's {1740/still Louisiana/Tuesday}. @ thinks he's @'s. # thinks he's #'s. He's eating {a raw onion/their supper/a candle}.", {
        "Let him pick|He went and sat between them. Then he put the canoe on both their heads, and they walked him round town like that.|ab+30 town+4 did:CANOE >FTRAP2:2",
        "Ask him what's out there|45w|He drew it on your table with a knife. It's a very good map, and there's a woman in the corner of it, waving.|learn+8 calm+5 near+2 did:CANOE >FTRAP2:2|\"Trees,\" he said.|calm+4 did:CANOE >FTRAP2:2",NULL } },
    { "FTRAP2","He's going back","On the road",WHENNEVER,0,0,
        "He stood it for ~y years. He slept {on the roof/under the canoe/standing up}. This morning he's at the river with the canoe in and he's holding the back end for somebody. @ is {packing/not packing/packing and then unpacking}. \"There's room,\" he said.", {
        "Push @|@ got in. They came back at Christmas with furs, and mustaches, even the furs.|a+5 cash+12 near+2 did:BACKEND",
        "Get in for the day|You went round nine bends. He sang the whole way. You know all the words now and not what one of them means.|calm+12 learn+5 did:BACKEND",
        "Hold the rope a while|He let you. Then he put his hand on yours and took it off the rope.|calm+3 a+4 did:BACKEND" } },
    { "FCHEESE1","@'s cheese has gotten out","Something in the corn",WHENFRENCH,0,0,
        "It was only supposed to {ripen/sit there/be a small one}. It has eaten through the {shelf/cellar door/~t}. It's got a smell you can lean on. # won't walk past %, and the ~n won't leave it.", {
        "Try some|65c|It's the best thing you've ever had in your mouth. You couldn't smell anything until June.|a+5 cash+7 calm+6 did:CHEESE >FCHEESE2:3|You woke up in a chair. \"It takes some that way,\" said @, very proud.|a+3 calm-2 hurtyou+5 did:CHEESE >FCHEESE2:3",
        "Bury it|It came up.|calm-2 town+2 did:CHEESE >FCHEESE2:2",NULL } },
    { "FCHEESE2","The cheese is in the paper","Fad",WHENNEVER,0,0,
        "There's a man from {New York/Paris, he's crying/a ship} who's tried forty cheeses and says this is the one. He wants the {recipe/cellar/spoon}. @ won't say. @ doesn't know. It fell off the shelf once, onto {#'s boots/a hymnal/something}, and it was never the same.", {
        "Find #'s boots|They sent the boots to a museum and # got new ones, and @ makes nine a year, and they're spoken for till you're dead.|cash+20 cashb+6 a+5 near+3 did:BOOTCHEESE",
        "Tell him it's the air|He's bought a jar of the air. He'll be back.|cash+9 money+3 calm+4 did:BOOTCHEESE",NULL } },
    { "ILEP1","There's a small man in @'s shoe","A thing with a name",WHENIRISH,0,0,
        "@ has him under a {bucket/bonnet/pie dish}. You can hear him in there, {swearing/singing/offering terms}. @ says he's got to say where the gold is. # says it's a frog. It's got a pipe going, whatever it is.", {
        "Lift the bucket|There's a frog, and a pipe, and it's lit.|calm+5 a+2 did:SMALLMAN",
        "Ask for his terms|50t|There's nine coins on your step in the morning, and one very small, very rude note.|money+9 calm+3 a+2 did:SMALLMAN >ILEP2:3|He sold you your own fence. It's got a paper and everything.|money-2 calm+3 did:SMALLMAN >ILEP2:3",
        "Sit on the bucket|He tickles.|calm+4 a+1 >ILEP2:3" } },
    { "ILEP2","He'd like his pipe back","Something in the corn",WHENNEVER,0,0,
        "It's {in your coat/round #'s neck on a string/lit, and it's been lit for ~y years}. There's a knocking, very low down on the door. The milk's {gone green/turned its back on you/singing}. @ says hand it over and don't say thank you.", {
        "Hand it over|You didn't say thank you. You nearly did. The milk's fine.|calm+4 harvest+4 a+3 did:PIPE",
        "Say thank you|You had to hop everywhere until Sunday. You don't talk about it.|calm+2 harvest-1 town+3 did:PIPE",NULL } },
    { "IPOT1","@'s got an uncle's fiddle and an uncle's debts","Hat in hand",WHENIRISH,1846,1875,
        "Nineteen of them came on one ticket, from {Cork/Mayo/Clare}, and they're all at @'s, in {two beds/shifts/the rafters}. They haven't had a potato in two years they'd call a potato. One of them's looking at your field like it's a church.", {
        "Dig up a row|Nobody said a thing until the pot was empty. Then the smallest one said ~g, and it was her first word here.|harvest-3 town+6 a+9 calm+7 did:ROW >IPOT2:6",
        "Hire four, $2|You've never seen a field dug like it. They sang. You were told it was a happy one.|pay harvest+7 a+6 did:ROW >IPOT2:6",
        "Say it's a bad year here too|@ nodded. \"It's not,\" said @, and went home.|a-7 calm-8 town-3" } },
    { "IPOT2","The smallest one's grown","Visitors at the crossing",WHENNEVER,0,0,
        "It's ~y years. She's {a teacher/six foot/the loudest person in the county}. She's at your gate with a {sack/basket/wagon}, and there's a row of potatoes in it, washed. \"I counted,\" she said. \"It was forty-one.\" @ is behind her, being proud.", {
        "Take one|It's in the window. It's grown a bit. You talk to it.|calm+9 a+6 town+3 did:FORTYONE",
        "Cook the lot and call everybody|She told it, about the row. You had to go and look at the stove for a while.|calm+12 town+6 a+6 did:FORTYONE",NULL } },
    { "PDUCK1","There's a duck in the soup, alive","Something in the corn",WHENPOLISH,0,0,
        "It's black soup, for {Easter/a proposal, it's bad news if you get it/Saturday}, and the main part of it is sitting in it, {swimming/thinking/looking at @}. @ hadn't the heart. # has had the bread out since noon.", {
        "Say it's soup with a duck|You all ate round it. It was polite. It's still there, it's got a name.|a+5 ab+15 calm+5 did:DUCKSOUP >PDUCK2:2",
        "Catch it|45f|It went round the house nine times. So did you. You ended up in the soup.|a+3 calm+6 did:DUCKSOUP|It's on the roof. It's got #'s hat.|b-1 a+3 calm+4 did:DUCKSOUP >PDUCK2:2",NULL } },
    { "PDUCK2","The duck's gotten engaged","The wedding",WHENNEVER,0,0,
        "To {#'s duck/a decoy/the weather vane}. @ says there's going to be a wedding, a proper one, with {two priests/bread and salt/fourteen aunts}. The aunts have already come. They're from the old country, and they weren't told it's a duck.", {
        "Carry the bread and salt|The aunts cried. They said it was a lovely wedding, and a very short groom.|a+5 town+6 calm+6 did:DUCKWED",
        "Tell the aunts|They know. They've been to three of these.|calm+7 a+3 did:DUCKWED",NULL } },
    { "PSALT1","A miner, a long way from a mine","Buried Treasure",WHENPOLISH,0,0,
        "@ worked salt at home, carving {saints/stairs/a whole church} down there in the dark. There's no salt here. There's {clay/a very hard cheese/your well}. @ has been looking at it for days. # says @ is {homesick/going to be trouble/at it already, listen}.", {
        "Lend the well|50w|There's a church in your well now. It's nine feet across. The water comes up blessed, or it tastes it.|a+8 town+5 calm+6 harvest+2 did:WELLCHURCH|There's a church in your well. There isn't any water in your well.|a+7 town+4 harvest-3 did:WELLCHURCH",
        "Bring candles|You go down at night and it's all lit, and it's just clay, and it isn't.|a+6 calm+9 did:WELLCHURCH",NULL } },
    { "NSAUNA1","@ lives in a hot box","Heat Wave",WHENNORDIC,0,0,
        "It's behind the house and there's smoke, and people in it, {hitting each other with branches/not talking/counting}. They come out {red as a barn/steaming/laughing} and lie down in the snow. # has gone for the {doctor/preacher/water bucket}.", {
        "Go in|You can't remember any of it. You've never felt so well. You've got leaf on you.|a+5 calm+14 town+2 did:HOTBOX >NSAUNA2:2",
        "Stop #|You were too late. # ran in, and is still in there. # sent out for more wood.|b+4 ab+25 calm+3 did:HOTBOX >NSAUNA2:2",NULL } },
    { "NSAUNA2","The mayor's in the hot box","mayor",WHENNEVER,0,0,
        "They've moved the meetings in there. Nobody can {hold a grudge/wear a hat/read the agenda, it's wet}. They've agreed on {a bridge/everything since March/who stole the pump}. ~o wants to come and settle the border in it.", {
        "Let them in|It took nine minutes. Both sides gave the other one the creek. Nobody has it now. It's happier.|near+7 town+5 calm+4 did:HOTPEACE",
        "Throw another bucket on|There was a lot of yelling and then a treaty.|near+5 calm+4 did:HOTPEACE",NULL } },
    { "NRUNE1","There's writing on that rock","Meteorite",WHENNORDIC,1870,0,
        "@ found it under a tree root, {in the bog/by the creek/holding a door open}. It's old letters, and @ can read them, a bit. It says somebody was here {before anybody/on a bad Thursday/looking for a boat}. # says @ has got {a chisel/rock dust in the beard/form}.", {
        "Say it's real|A professor came to say it wasn't, and another came to say he was a fool. They've both moved in at the tavern.|town+4 near+4 cash+5 did:RUNE >NRUNE2:4",
        "Ask @ quietly|@ looked at the rock for a while. \"Somebody was,\" said @.|a+5 calm+5 did:RUNE",
        "Read the bottom line|It says \"bring fish\".|calm+5 learn+3 did:RUNE >NRUNE2:4" } },
    { "NRUNE2","There's a ship up on the hill","Snag",WHENNEVER,0,0,
        "It was the big wind, and a tree came down, and there's {a rib/a dragon's nose/a good bit of the front} sticking out of the hill. It's nine hundred miles from any sea. # has gone white and is buying @ {a drink/nine drinks/a hat}. @ is as surprised as you are.", {
        "Dig|45w|It goes back, and back. It's all there, and there's a shoe in it. It's small. You all took your hats off to the shoe.|town+7 near+5 a+6 calm+6 did:HILLSHIP|It was a ship until the air got to it, and then it was a very good shape in the dirt.|town+4 calm+4 did:HILLSHIP",
        "Put the dirt back|There's a lump there. You and @ and # say good morning to it.|calm+8 a+5 b+5 did:HILLSHIP",NULL } },
    { "EGHOST1","A gentleman's lost his house","Letter",WHENENGLISH,0,0,
        "@ has had word from home. It turns out @ is {a lord/a baronet/ninth in line for something damp}. There's a castle. It's got {no roof/a moat, inside/nine aunts in it}, and it owes money to everybody. # has started bowing and can't stop.", {
        "Bow too|@ hated it. \"I came here for the not-bowing,\" said @, and got back under the wagon.|a+3 town+3 calm+3 did:LORD",
        "Ask what it'd fetch|They sold it. There's a very old suit of armor in your barn, that's your share. It's facing the other way today.|cash+15 money+4 calm-1 did:LORD >EGHOST2:3",NULL } },
    { "EGHOST2","The armor's been at the jam","Haunted Barn",WHENNEVER,0,0,
        "There are {crumbs in the visor/iron footprints/sticky fingers, on the outside}. It's moved again. It was by the churn, and now it's {holding the churn/at the window/in your chair}. @ says \"That'll be Uncle ~j\", and then won't say another word about it.", {
        "Pour it some tea|It's gone down since you looked. You've had long talks. It nods, or the bolts are going.|calm+8 a+3 did:JAM",
        "Set it out in the corn|There's not been a crow since. There's not been a visitor, either.|harvest+6 town-1 did:JAM",NULL } },
    { "NCORN1","@'s grandmother's seeds","The heirloom",WHENNATIVE,0,0,
        "They're in a gourd with a wax lid, and they're {blue/red as teeth/older than the state}. @ says there's a story goes with each one, and you can't plant it unless you know the story. # has already offered {a string of beads/to plant one and see/nothing, and is sorry}.", {
        "Learn one|55t|It took all winter. There's a flood in it, and a very funny dog. You planted it right.|a+8 harvest+6 learn+6 calm+4 did:SEEDSTORY >NCORN2:5|You keep getting the dog wrong. @'s grandmother laughs till she has to sit. You're to come back.|a+7 calm+7 did:SEEDSTORY >NCORN2:5",
        "Write them all down|It's in the library, with the seeds drawn in. She checked every one. She made you put the dog back.|a+6 town+3 learn+5 did:SEEDSTORY >NCORN2:5",NULL } },
    { "NCORN2","Only the blue ones came up","Dry Creek",WHENNEVER,0,0,
        "It's the worst year anybody's had. It's all dead, @'s and #'s and yours, and then there's {one row/one corner/a patch by the creek}, up to your chest, blue. She said it would. It's in the bit about the dog. @ is standing in it with a hand on it.", {
        "Give half to everybody|You have to tell the story when you hand it over. There were a lot of people telling it wrong. She heard them all out.|town+9 harvest+5 near+3 a+7 calm+5 did:BLUEROW",
        "Save it all for seed|It was a thin winter. There's a gourd in nine houses now.|harvest+2 town+4 a+9 learn+4 did:BLUEROW",NULL } },
    { "NSTAR1","@ says look up tonight","You had an idea",WHENNATIVE,0,0,
        "Everybody's on ~l in blankets. @ is telling what they're called, {the bear/the fisher/the ones who danced too long}. # knows one, it's {the big spoon/#'s own, #'s sure/a lantern, it's moving}. A star fell. @ stopped, and then went on, a bit different.", {
        "Ask what changed|\"That one was in the story,\" said @. You've not slept through a night since. You don't mind it.|a+6 calm+9 learn+5 did:FELLSTAR",
        "Tell them yours|You only had the one, from your grandfather. @ has put it in. It goes between the bear and the river.|a+8 town+3 calm+9 did:FELLSTAR",NULL } },
    { "BALL1","A balloon's coming down","Barnstormer",WHENFARM,1840,0,
        "It's {striped/on fire a bit/full of a man and a sheep}, and it's going to land on your {barn/corn/wife's washing}. The man's shouting something. @ thinks it's \"MOVE\". # thinks it's \"GOOD AFTERNOON\".", {
        "Catch the rope|50f|You held it. You went up a bit. You came down again, and there's a sheep now.|harvest+2 town+5 calm+6 near+1 did:BALLOON >BALL2:1|You held it for a mile and a half.|hurtyou+6 calm+7 town+4 did:BALLOON >BALL2:1",
        "Say good afternoon|It was \"good afternoon\". He'd a lovely time. He went through the barn.|town+3 calm+4 a+2 did:BALLOON >BALL2:1",NULL } },
    { "BALL2","He's got room for one","On the road",WHENNEVER,0,0,
        "He's sewn it up, with {your curtains/#'s good quilt/fish glue}. He says he needs somebody lighter than a sheep to work the sand. @ has {got goggles from somewhere/eaten nothing for a week/been standing in the basket since four}.", {
        "Go up yourself|You saw your whole farm. It's so small. You could see where you'd been standing, all those years, worn right in.|calm+18 learn+6 did:UPTHERE",
        "Send @|@ came back by train. \"It's round,\" said @. @'s been no use to anybody since, and very happy.|a+9 town+3 calm+3 did:UPTHERE",
        "Send the sheep|She knew what to do.|calm+4 near+2 did:UPTHERE" } },
    { "CREWG1","Your workers have a ghost","Bunkhouse",WHENCREW,0,0,
        "It's {somebody who worked here before/a draft/after the bacon}. They've all moved their beds {to one end/outside/to one end, and then nailed them}. It folds things. They're the best-kept workers in the county, and none of them have slept.", {
        "Sleep in there|It tucked you in. You woke up and your boots were done.|morale+8 calm+7 did:BUNKGHOST",
        "Pay it, $1|You put it on the table. In the morning it was in a very neat pile, and the {roof/pump/plow} was fixed.|pay harvest+5 morale+4 did:BUNKGHOST",NULL } },
    { "CREWS1","They've written a play about you","Union",WHENCREW,0,0,
        "Your workers are putting it on in the barn. It's called \"{The Boss's Boots/More Beans/No, It's Not Raining}\". @ is playing you. @'s got {your walk/a pillow up the front/a ~n for a hat}. The whole town's bought seats.", {
        "Sit in the front|You laughed so hard you missed a bit, and they did it again. Then everybody went back to work, and so did you, and you noticed how you walk.|morale+10 town+6 calm+7 did:BOSSPLAY",
        "Go on as yourself|45m|They said you overdid it.|morale+7 town+5 calm+8 did:BOSSPLAY|They booed you, and cheered @, playing you.|morale+6 town+3 calm+2 did:BOSSPLAY",
        "Shut it down|They did it in ~o. It ran for a month.|morale-9 town-5 near+2 did:BOSSPLAY" } },
    { "WFLY1","~i isn't in the house","Running away to sea",WHENWIFE,0,0,
        "There's a note. It says she's gone to {look at something/win a bet/find out about a noise}, and there's ~f in the oven. The ~n's gone too, and your {good boots/ladder/other gun}. @ saw her go by at a run, laughing.", {
        "Follow the boots|55w|She was up on ~l. There's a fox with kits, and she'd been going every night. She moved over.|trust+2 calm+10 did:FOXHILL|You got lost. She found you, on her way home.|trust+1 calm+6 did:FOXHILL",
        "Eat the ~f and wait|She came in with leaves in her hair and wouldn't say. She was happy for nine days.|trust+1 calm+4",
        "Ask @ what's so funny|It was you. It was only the once, and you had a bucket on.|a+3 calm+3 trust+1" } },
    { "WVOTE1","~i is standing for something","vote",WHENWIFE,1848,1917,
        "On a {crate/wagon/~n}, at the pump. She wants the vote. @ is throwing {a cabbage/questions/a hat, at the man throwing cabbages}. There are nine women up there, and one of them's #'s {mother/aunt/sister}. She's seen you.", {
        "Get up there|You don't remember what you said. She does. She'll tell you any time you like.|trust+2 town-1 calm+6 a+2 did:CRATE >WVOTE2:3",
        "Catch the cabbages|You got eleven. It was cabbage till Friday. She called it a campaign.|trust+2 calm+5 harvest+1 did:CRATE >WVOTE2:3",
        "Look at the ground|It's got a lot of small stones in it. It was a long walk home.|trust-2 calm-6 did:CRATE >WVOTE2:3" } },
    { "WVOTE2","She's voted","Women Vote",WHENNEVER,0,0,
        "They don't let them. She went in and did it anyhow, {in your hat/in a mustache, it was yours/in her own name, out loud}. The sheriff's here. He's {sorry about it/got a very small warrant/brought his wife, who wants a word}. The fine's $2.", {
        "Pay it|She won't talk to you. She wanted to go to jail about it.|pay town+1 trust-1 did:SHEVOTED",
        "Let them take her|She had the whole cell block singing by six. They let her go because of the high part.|trust+2 town+5 calm+3 did:SHEVOTED",
        "Say it was you in the mustache|He looked at you for a long time. \"Well, it's better on her,\" he said.|town+3 trust+1 calm+7 did:SHEVOTED" } },
    { "JTEL1","~j has taken the clock apart","School",WHENKIDS,0,0,
        "It's all over the floor in rows. \"It was slow,\" said ~j. There are {more bits than there were/nine left over/a very small bird}. ~j has got the look @ gets around machinery. The {pump/mule/stove} has started following ~j with its eyes.", {
        "Give ~j the plow next|60d|It does two rows at once. Nobody knows how. It's a bit loud.|harvest+8 calm+3 did:TINKER >JTEL2:5|It's a very good chair.|harvest-2 calm+5 did:TINKER >JTEL2:5",
        "Say put it back|It runs backward now. You've gotten up earlier and earlier.|calm+2 harvest+1 did:TINKER",
        "Sit down in the bits|You got it going by midnight, the two of you. It's four minutes off. You both know why.|calm+10 did:TINKER >JTEL2:5" } },
    { "JTEL2","There's a wire to @'s house","Radio",WHENNEVER,1845,0,
        "~j put it up on the fence posts. It clicks. So far it's said \"{HELLO/COW OUT/WHAT IS FOR SUPPER}\". @ has {learned the clicks/stopped sleeping/hit it, twice}. There's one to ~o next, if somebody pays for the wire.", {
        "Pay for the wire, $4|The price of corn gets here before the corn does. You're the first to hear it, by one kitchen.|pay money+10 near+5 harvest+2 did:WIRE",
        "Click back|You said good night. There was a wait, and then it said good night.|calm+9 a+4 did:WIRE",NULL } },
    { "JFR1","~j's got a friend you can't see","Something in the corn",WHENKIDS,0,0,
        "It's called {Mister Tub/Nine/the Colonel}. It wants a place at the table, and it {doesn't like peas/has views on Lincoln/was here first}. The dog's sitting next to the chair, being petted. ~j's hands are both on the fork.", {
        "Pass it the peas|They're gone when you look again. \"It says sorry,\" said ~j. \"It was being polite.\"|calm+3 did:TUB >JFR2:9",
        "Ask it how the corn'll do|~j listened. \"It says dig the ditch on Thursday.\" You dug it. It rained Friday.|harvest+7 calm+2 did:TUB >JFR2:9",NULL } },
    { "JFR2","The chair's still there","Somebody's still here",WHENNEVER,0,0,
        "It's ~y years. ~j is far too old for it. ~j came in from the field, and pulled the chair out, not thinking, and then stood there looking at it. The new dog has gone and {sat by it/put his chin on it/brought it a stick}.", {
        "Set a place|Nobody said anything. It was a nice supper. The peas were gone.|calm+10 did:TUBCHAIR",
        "Push it back in|It was out again in the morning. It'd been wiped.|calm+4 did:TUBCHAIR",NULL } },
    { "TWGHOST1","A town that isn't there","The empty town",WHENTOWN,0,0,
        "A man came in for flour from {Paradise Flats/Little Hope/a place he won't say}. It burned in {1790/his father's time/a very bad year}. He paid in old money, and it was warm. @ sold it to him. # went after him with his change.", {
        "Go after #|55w|There was a street, and lamps, and # was dancing. You got hold of #'s coat. It was a field.|b+9 calm-3 near+1 did:FLATS >TWGHOST2:9|You met # coming back. # had a flower on, a kind you don't get.|b+3 calm+2 did:FLATS >TWGHOST2:9",
        "Look at the money|It's got somebody on it who was never president. It's still warm.|money+4 calm-1 did:FLATS",NULL } },
    { "TWGHOST2","# would like to go back","The empty town",WHENNEVER,0,0,
        "There's one night they do it, {the ninth/when it's foggy/the night it burned}. # has a clean shirt on, and is old. \"There was a girl,\" said #. \"She'd saved me a dance.\" You can hear the fiddle from here. @ can't hear a thing.", {
        "Walk # to the edge|# went on by #'s self. # looked thirty, from the back. There was a light and then there was a field.|calm+6 b+6 dies did:LASTDANCE",
        "Hold on to #'s sleeve|The fiddle stopped. You both sat down in the road. \"It was a very good dance,\" said #.|b+4 calm+2 did:LASTDANCE",
        "Dance with #|It was near enough. They kept time for you, over there.|b+9 calm+11 did:LASTDANCE" } },
    { "TWBRI1","Who gets the bridge","Bridge Out",WHENTOWN,0,0,
        "You built half and ~o built half, and they {don't meet/meet, but one's higher/meet in the wrong county}. It's been {a week/two mayors/a very long meeting}. @ stands at the end of ours. Somebody just like @ stands at the end of theirs.", {
        "Put a plank across|The plank's what everybody uses. They've put a rail on the plank. They've named the plank.|near+6 town+5 did:PLANK",
        "Jump it|50f|There was a cheer from both sides. Nobody else has ever done it, and there's a day for it.|town+6 near+5 calm+7 did:PLANK|There was a cheer from both sides, and then a splash, and then a bigger cheer.|town+5 near+6 calm+4 hurtyou+4 did:PLANK",NULL } },
    { "FORT1","A woman reads hands for a ~f","Fortune Teller",WHENANY,0,0,
        "She's got a tent, and {one eye/nine cats/a cold}. She told @ @ would {cross water/marry twice/find it under the stairs}, and @'s been {avoiding puddles/looking at #/tearing up the stairs} since. She took your hand, and turned it over, and turned it back.", {
        "Ask what she saw|\"You've got it upside down,\" she said. \"The best bit's still coming.\" She wouldn't take the ~f.|calm+12 a+2 did:HANDS >FORT2:7",
        "Read hers|60t|You said she missed somebody. She shut the tent early.|calm+4 learn+4 near+1 did:HANDS >FORT2:7|You said she'd go on a journey. \"I live in a wagon,\" she said.|calm+3 did:HANDS",NULL } },
    { "FORT2","It's come true","The money comes back",WHENNEVER,0,0,
        "All of it, and in order. @ crossed water, and there was {the ring/the letter/#}, under the stairs, ~y years later, right where she said. # says it's only because @ {looked/fell in/built more stairs}. The tent's back. She's older. She waves you in.", {
        "Go in|\"I make it all up,\" she said. \"I just say the thing they're hoping won't be stupid to hope.\" She held your hand anyway.|calm+14 learn+6 did:TENT",
        "Send # in|# came out and went straight across the road to @ and said a thing in @'s ear.|ab+40 b+4 did:TENT",NULL } },
    { "STAT1","Somebody ordered a cannon","Army Supply",WHENANY,1815,0,
        "It's on the green. It came with a {bill/ball/manual, in Dutch}. @ says it's for the {Fourth/look of the thing/town next door, just in case}. # has looked right down it and now has a very round {eye/idea/head}. It might be loaded. Nobody remembers.", {
        "Fire it and see|50g|It was loaded. There's a very neat hole through {nine sheds/the hill/the weather}.|town+6 near-3 calm+8 did:CANNON >STAT2:4|It wasn't. It had a family of owls in it. They're furious.|town+4 calm+4 did:CANNON >STAT2:4",
        "Plant flowers in it|It's the best flowers in the county. People still duck.|town+5 calm+3 did:CANNON >STAT2:4",NULL } },
    { "STAT2","They want the cannon back","quartermaster",WHENNEVER,0,0,
        "A captain's come with a {rope/form/very tired horse}. It was sent here by mistake, ~y years ago. Somewhere there's a fort that got {a bandstand/nine hundred hymnals/the owls}. @ is sitting on it. # has chained # to the wheel.", {
        "Give him the bandstand's bill|It turns out they like the bandstand. He stayed for the music. He forgot what he came for.|town+7 a+3 b+3 calm+3 did:BANDSTAND",
        "Give him @|@ outranks him now. It's a long story. We kept the cannon.|town+4 near+3 leaves did:BANDSTAND",NULL } },
    { "MEDSH1","It's the doctor's own remedy","Snake Oil",WHENDOCTOR,1885,0,
        "@ got a book from a man in ~o. It says @ should run {lightning/magnets/a goose} through people. # volunteered. # {glows/can taste blue/has let go of the ~n, finally}. The rest of them are lined up round the block.", {
        "Get in the line|55d|Your knee's stopped. Your other knee's started. You can hear the telegraph.|calm+6 cash+7 learn+3 did:LIGHTNING|All your hair went up. It's still up. Somebody said it suits you.|hurtyou+5 cash+6 town+4 calm+4 did:LIGHTNING",
        "Unplug it|\"Oh, thank God,\" said #, and lay down. \"I didn't want to be rude.\"|b+6 a-1 town+3 did:LIGHTNING",NULL } },
    { "PERF1","The perfect day","Long Warm Fall",WHENOLD,0,0,
        "@ says it was this day, ~y or sixty years ago, there was one perfect one. The {light/bread/wind} was just so. @ has got everybody out at five in the morning, standing where they were standing. # is being @'s {mother/horse/late wife}.", {
        "Do what @ says|You were a man called Pete, by a gate. At ten past six the light came over ~l, and nobody breathed, and @ said \"There.\"|a+10 town+5 calm+12 did:PETE",
        "Get the bread right|55c|It was the bread. It was the whole thing, it was only ever the bread.|a+11 town+4 calm+8 did:PETE|It wasn't right. \"She couldn't bake either,\" said @, very happy.|a+10 calm+8 did:PETE",NULL } },
    { "QUIL1","A quilt with a mistake in it","The heirloom",WHENANY,0,0,
        "Nine of them have been at it since the fall, and it's {finished/enormous/for #'s wedding}, and there's a square in the middle {upside down/with a word on it/that's somebody's shirt}. Nobody'll say whose square it was. @ is looking very hard at a needle.", {
        "Say it's the best square|Everybody agreed so fast that it was @'s, @ cried, and it's how you do them now.|a+8 town+5 calm+3 did:SQUARE",
        "Read the word|45t|It says \"SORRY\". # read it, too. # knew what it was for. It had been a long time.|ab+45 town+3 did:SQUARE|It's \"SOPPY\", or \"SAUSAGE\". It's nice stitching.|calm+4 a+3 did:SQUARE",NULL } },
    { "LAMP1","The lamplighter's late","Riders at night",WHENANY,1820,1905,
        "@ does the lamps. All {four/nine/of both} of them. Tonight there's one at the end that {was already lit/won't stay lit/isn't usually there}. # says count again. @ has counted again. It's come a bit closer.", {
        "Go with @ and put it out|50g|It was a man with a lamp, counting yours.|a+5 calm+6 near+2 did:EXTRALAMP|You put it out. There was one more behind you. You walked home in the middle of the road, quite fast.|a+5 calm-4 did:EXTRALAMP",
        "Light one back|They stood there, one each end. Then it went up and down, twice, like a hat. @ does that every night now.|a+6 calm+7 did:EXTRALAMP",NULL } }
};
/* End comma spacing override */

#endif
