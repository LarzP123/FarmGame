#ifndef TALEBOOK4
#define TALEBOOK4

/* stories, see tales.c for how to read one */
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_step tale_book4[]={
    { "CROW1","The crows have a king","Crows",WHENFARM,0,0,
        "There's one big crow that all the other crows listen to. It's {got a white feather/missing a foot/the size of a dog}. This morning it sat on your fence and looked at your corn, and then at you. It wants something.", {
        "Leave it a pile of corn|It ate that and left the rest of your corn alone. It left you a button.|harvest+3 calm+4 >CROW2:2",
        "Shoot near it, to scare it|45g|They all left, and moved to @'s field. @ isn't happy with you.|harvest+4 a-3 learn+4|You shot your own barn. The crows laughed, and stayed.|harvest-4 >CROW3:1",
        "Put up a scarecrow|It's wearing the scarecrow's hat.|harvest-1 >CROW3:1" } },
    { "CROW2","What the crow brings","The heirloom",WHENNEVER,0,0,
        "The crow you fed brings you presents now. So far it's left you {nine buttons, a key and a tooth/a ring/half a letter}. This morning it brought @'s good spoon.", {
        "Give @ the spoon|\"I've been blaming #,\" said @.|a+4 b+1 did:CROWSPOON >CROW4:3",
        "Try the key on things|50s|It opened a box in your own attic. You'd forgotten the box.|money+12 calm+6 did:CROWKEY|It opens nothing. Somewhere there's something.|calm+2 did:CROWKEY",
        "Say thank you|It nodded. You're nearly sure.|calm+6 >CROW4:3" } },
    { "CROW3","War with the crows","Crows",WHENNEVER,0,0,
        "They've eaten {the corn, the seed and the scarecrow/only the best ears/one row, exactly, all the way down}. They've started following you to the store. @ won't walk with you anymore.", {
        "Apologize|You felt like an idiot, out there with your hat off. In the morning they were gone.|calm+3 harvest+2 did:CROWPEACE",
        "Get @ and # and all the pots|60m|You never heard such a noise. Neither did they.|harvest+4 a+2 b+2 did:CROWWAR|They like music.|harvest-5",
        "Wear a different hat|They know your walk.|harvest-3" } },
    { "CROW4","The crow's old","A funeral",WHENNEVER,0,0,
        "The crow you fed all those years ago is old. It came and sat on your post all day, and it didn't bring anything. By evening there were hundreds of crows on the fence, all quiet.", {
        "Stay with it|You sat out there with it until dark. In the morning it was gone, and there were a hundred buttons on the ground.|calm+12 money+3 did:CROWFUNERAL",
        "Take your hat off|They all left at once. It sounded like clapping.|calm+8 did:CROWFUNERAL",NULL } },
    { "PIG1","Your pig can count","Pig Escape",WHENFARM,0,0,
        "@ was there. You said \"three\" and it {stamped three times/went and got three/looked tired}. @ says do it again. It did it again.", {
        "Take it to the fair|60t|It did sums for an hour and a half, and it corrected the judge.|money+12 town+2 did:PIGSUM >PIG2:2|It ate the numbers.|calm+4 did:PIGSUM",
        "Have it do your books|They're the best they've ever been. You owe @ $4.|harvest+3 a+1 >PIG3:2",
        "Say it's just scratching at flies|\"It's flies,\" you said. The pig looked at you for a long time.|calm+2 >PIG3:2" } },
    { "PIG2","A man with a contract","Circus",WHENNEVER,0,0,
        "A man in a {checked/very checked/fur} coat would like to buy the pig. He's got a car for it on the train, with a window. The pig's reading the contract.", {
        "Sell|It looked out the window until it couldn't see you. You bought a new wagon and you don't like it.|money+45 calm-8 did:PIGGONE >PIG4:4",
        "Say no|It moved into the kitchen.|calm+8 mood+4 did:PIGSTAYS",
        "Ask the pig|It sat down on the contract. That's a no.|calm+9 town+1 did:PIGSTAYS" } },
    { "PIG3","The pig's been doing some thinking","Pig Escape",WHENNEVER,0,0,
        "Your counting pig is smart, and now it's worked out {how to open the gate/what the wagon's for/what happens to pigs}. It's blocking the shed door, with all the other pigs lined up behind it.", {
        "Promise never to eat one|No more bacon, but they pull the plow now.|harvest+6 calm+4 did:PIGDEAL",
        "Put the pig in charge of the yard|@ asked who's in charge out here. Everybody looked at the pig.|harvest+3 a+1 did:PIGDEAL",
        "Open the gate|They went out in a line, in order of size.|harvest-3 calm+3 did:PIGWALK" } },
    { "PIG4","The pig came home","knock at the door",WHENNEVER,0,0,
        "You sold the pig that could count to a circus ~y years ago. This morning it was at your gate, with {a ribbon on/a bank book around its neck/a second, smaller pig}. It walked four hundred miles.", {
        "Open the gate|It went right to its old spot, and turned round three times. It counted them.|money+20 calm+14 did:PIGHOME",
        "Get everybody|They came with lanterns. @ gave a speech, and nobody minded.|town+4 calm+10 did:PIGHOME",NULL } },
    { "DRY1","The rain man","Drought",WHENDRY,0,0,
        "There's been no rain. A man's at your gate with {a cannon/a box of smoke/a very sad accordion} who says he can make it rain. It's $7 now, or $10 after.", {
        "Pay him now|55f|It rained! Only on your farm and @'s, and nowhere else.|pay harvest+12 a+3 did:RAINMAN >DRY2:1|He played until the dogs left. It didn't rain.|pay harvest-1 >DRY2:1",
        "Say you'll pay after it rains|He said no, and went to ask @.|a-1 >DRY2:1",
        "Do your own rain dance|You, @ and # danced around in a dry field. It didn't rain, but it was fun.|calm+7 a+2 b+2" } },
    { "DRY2","The creek's down to the bottom","Dry Creek",WHENNEVER,0,0,
        "There are things on the bottom nobody's seen in years: {a wagon, with a team/four hats and a piano/a church bell}. # and @ are both standing next to it saying \"mine\".", {
        "Dig for water at the bottom|50f|There's water under it. There's a lot of water under it.|harvest+9 town+4 did:CREEKBED|It goes on down.|a+2 >DRY3:1",
        "Ask who the things belong to|It was @'s grandmother's. She'd never said.|a+3 calm+3 did:CREEKBED",
        "Carry water|You and forty other people, in a line, with every pot there is. It kept one field going.|harvest+3 town+3 hurtyou+10" } },
    { "DRY3","The witch hazel stick","Dry Farming",WHENNEVER,0,0,
        "@ has a forked stick that points at water. It's pointed at {the church/#/your kitchen, twice}. @ says the stick's never been wrong, only early.", {
        "Dig where it says|50f|Forty feet, and then you heard it. You've never heard anything so nice.|harvest+10 a+5 did:STICKWELL|Forty feet of nothing. You have the deepest nothing around.|hurtyou+10 a-1 did:STICKHOLE",
        "Point it at yourself|It pointed straight down. You'd rather not know.|calm-2",
        "Let # dig|# found a different well, and it's got a door in it.|b+1 >WELL2:1" } },
    { "WET1","The river's in the yard","Flood",WHENWET,0,0,
        "It came up in the night. There's {a cow on the roof, not yours/@, going by on a door/a church pew with a hymn book still on it}. The bottom field's a lake now, with your fence around it.", {
        "Go out in the washtub|55f|You got @, # and a very wet ~n. You can't fit in a washtub now without somebody saying something.|a+8 b+8 town+4 did:WASHTUB >WET2:1|They had to come and get you with a bigger washtub.|hurtyou+15 town+1 a+2 did:WASHTUB",
        "Save the seed|You saved the seed.|harvest+7",
        "Sit on the roof and wait|You had a cow for company.|calm+6 harvest-3 >WET2:1" } },
    { "WET2","What the river left","Buried Treasure",WHENNEVER,0,0,
        "It went down again. It left {mud, a foot of it, black as a hat/a paddle wheel/a whole house, with the lamps in it} on your bottom field. @ says finders keepers. # says it isn't.", {
        "Plow it all in|Your whole field's covered in the best dirt in the county now.|harvest+11 did:RIVERMUD",
        "Look for who it belongs to|60t|They came for it with a wagon and a cake. They wrote every year after.|calm+8 near+6 did:RIVERHOUSE|Nobody ever came for it, so you sold it.|calm+3 money+8",
        "Let @ and # argue|They were so busy arguing that you sold it.|ab-10 money+5" } },
    { "CREW1","Your workers have stopped","Strike",WHENCREW,0,0,
        "They're all sitting on the fence. @'s with them. They want {Sundays/a different hat for the scarecrow, it's upsetting/meat that's from this year}. They've made a sign, and it's spelled right.", {
        "Give it to them|They were back in the field before you'd finished saying it.|harvest+4 morale+15 did:SITDOWN >CREW2:2",
        "Sit on the fence too|50t|You all sat there. Somebody started laughing. You split it down the middle.|morale+10 harvest+3 calm+4 did:SITDOWN|It was a long fence and nobody laughed.|morale-6 harvest-4",
        "Say the corn won't wait|It didn't.|morale-12 harvest-6 >CREW3:1" } },
    { "CREW2","The best worker you ever had","Singing Worker",WHENNEVER,0,0,
        "One of them can {plow in a perfect circle/talk to mules/do the work of three, and it's making the others sad}. @ is trying to hire that one away from you.", {
        "Match what @ offered, $6|The mules looked relieved.|pay harvest+8 morale+5",
        "Say goodbye right|Every fall there's a jar of something on your step.|a+3 harvest+2 calm+4 did:GOODWORKER",
        "Let @ have a go|@ sent them both back.|harvest+4 a-1" } },
    { "CREW3","Somebody left the gate open","Lost Cow",WHENNEVER,0,0,
        "All of it's out: {the cows/the cows, the hens and the good chair/everything with legs}. The workers are being very helpful in a slow way. It's halfway to ~o.", {
        "Say you were wrong|They got it all back by dark. They'd known where it was.|harvest+3 morale+18 town+1 did:GATEOPEN",
        "Run after it|50f|You got everything but one hen.|harvest-1 hurtyou+5 did:GATEOPEN|You got one hen.|harvest-6 did:GATEOPEN",NULL } },
    { "WAR1","A man with a drum","A wagon and a flag",WHENWAR,0,0,
        "There's a war on, and an army man with a drum is in front of the store, getting people to sign up. {Three boys/# and three boys} have already signed. @ is looking for a pen.", {
        "Hide @'s pen|@ couldn't sign, and was mad at you for a year. Then the list of the dead came.|a+7 did:PEN >WAR2:2",
        "Knit the soldiers some socks, $3|They sent back a letter about how good the socks were.|pay town+4 did:SOCKS >WAR2:2",
        "Clap for the drum|He was very good. Everybody's quiet now that he's gone.|town+2 >WAR2:2" } },
    { "WAR2","The list","letter from the war",WHENNEVER,0,0,
        "They put up a list by the pump of who died in the war. Everybody's standing back, and nobody wants to be the one to read it. # has somebody out there.", {
        "Go up and read it for them|You read it out. You said every name slowly. # sat down on the ground, laughing and crying. It wasn't there.|b+8 town+7 calm-6 did:THELIST >WAR3:3",
        "Stand with #|You read it together with your finger. It wasn't there.|b+9 calm-3 did:THELIST >WAR3:3",
        "Go home|You heard later.|calm-6" } },
    { "WAR3","What came home","Home from the war",WHENNEVER,0,0,
        "The soldiers are home from the war. They sit on the bench by the pump, and don't say much, and jump when a door slams. @ asked them if it was exciting.", {
        "Sit with them|After a while one of them said, \"Good socks.\" That was all. It was enough.|town+4 calm+4 a+1 did:BENCH",
        "Take @ aside and explain|@ never asked again. @ brings them ~p.|a+3 town+3 did:BENCH",NULL } },
    { "RICHY1","Everybody knows you've got money","Hat in hand",WHENYOURICH,0,0,
        "Everybody knows you've got money now, and there's a line at your gate. @ wants help with {a bad back/a boat/nothing special, but heard about the line}. # is behind @. A man from ~o says he's your brother.", {
        "Give everybody $1, $15|You're ruined for quiet mornings.|pay town+8 a+3 b+3 did:GATELINE >RICHY2:2",
        "Give them all a job instead|55t|They built you a road, a pond, and a statue. You're not sure who it's of.|town+5 harvest+5 did:GATELINE|They built the pond on top of the road.|town+3 harvest-2 did:GATELINE",
        "Sneak out the back|The man from ~o was waiting for you there.|town-2 >RICHY2:2" } },
    { "RICHY2","Your brother from ~o","The cousin from",WHENNEVER,0,0,
        "A man from ~o said he's your brother and moved in. He isn't your brother. But he's {fixed the pump/taught the ~n tricks/done the dishes every night since harvest}, and @ likes him.", {
        "Ask him who he is|60t|\"I had nobody,\" he said, \"and you've got a big table.\" You passed him the potatoes. He's staying.|calm+8 town+2 harvest+3 did:NOTBROTHER|He asked who you were. You talked till morning, and nobody got an answer.|calm+3",
        "Let him stay|You've got a brother now, and he's a hard worker.|harvest+5 calm+6 did:NOTBROTHER",
        "Give him $5 and send him home|He went, and wrote to say thank you.|pay near+3" } },
    { "POORY1","There's not much in the pantry","Hat in hand",WHENYOUPOOR,0,0,
        "There's {a turnip/half a turnip and a good story about the other half/a jar nobody'll open}. @ came by and looked at the shelf and then very hard at the ceiling.", {
        "Say you're fine|There was a sack on the step in the morning with no name on it. It had @'s name on it.|money+6 harvest+2 calm-3 did:SACK >POORY2:3",
        "Say you're not|@ went and got #, and # went and got everybody.|money+10 a+4 b+3 town-1 did:SACK >POORY2:3",
        "Open the jar|It was plums. They were from before you were born, and they were perfect.|calm+9 money+1" } },
    { "POORY2","You could pay @ back","The money comes back",WHENNEVER,0,0,
        "It's been ~y years since the sack on the step. @ has never said a word about it. This winter @'s own chimney isn't {smoking/smoking much/there}.", {
        "Leave a sack, $4|You left your name on it. You did that on purpose.|pay a+9 calm+10 did:SACKBACK",
        "Bring wood|@ let you carry it in. It's a kind of present, letting somebody.|a+6 calm+6 hurtyou+4 did:SACKBACK",
        "You're still poor|@ knows. You sat there in your coats together.|a+4 calm+4" } },
    { "STRESS1","You've been talking to the fence","Heat Wave",WHENSTRESS,0,0,
        "You've been worried and worn out for a while. @ heard you arguing with a fence, and the fence was winning. @ says there's a rock by the river where people go to yell.", {
        "Go and yell|You yelled until the birds left. When you turned round, there was a line.|calm+18 a+2 did:YELLROCK >STRESS2:2",
        "Work harder instead|You plowed until you couldn't see the mule. It didn't help the fence.|harvest+5 calm-6 hurtyou+10",
        "Take the week off|The world went on without you, and you felt much better.|calm+14 harvest-4" } },
    { "STRESS2","The yelling rock","A town holiday",WHENNEVER,0,0,
        "It's got {a bench/a sign-up sheet/a bench and a lemonade stand} now. ~m would like to know if it can be Tuesdays only. The people downriver have written in.", {
        "Hold a contest|# won. Nobody had ever heard # raise a voice before.|town+4 b+4 calm+6 did:YELLWON",
        "Keep it quiet|\"Keep the yelling quiet,\" said @.|calm+5 a+2",NULL } },
    { "LIKED1","They want to give you something","A town holiday",WHENLIKED,0,0,
        "There's going to be a {plaque/chair with your name on it/parade, it's four people and a drum}. @ is organizing it, and it's supposed to be a surprise. The drum's been practicing for a month outside your window.", {
        "Act surprised|45t|Somebody said it was the best thing they'd ever seen on a face.|town+5 calm+8 did:PARADE >LIKED2:3|You were surprised by how bad the drummer was, so it worked.|calm+5 did:PARADE",
        "Say give it to @ instead|@ fell off the platform.|a+9 town+4 hurt+20 did:PARADE",
        "Hide|They had it anyway, and carried your hat.|town+2 calm+3 did:HATPARADE" } },
    { "LIKED2","The statue","The bell is gone",WHENNEVER,0,0,
        "They've gone and made a statue of you. It's by ~l. It's {got your nose, all of it/of you as a younger, better person/mostly @, the model got tired}. Pigeons love it.", {
        "Give a speech|50t|You said \"well\" and stopped. They clapped for a minute.|town+4 calm+6 did:STATUE|You said a lot more than \"well\".|town+1 calm-2 did:STATUE",
        "Have them put a bench by it|People eat lunch with you now. You go and sit by yourself sometimes.|calm+9 town+3 did:STATUE",NULL } },
    { "HATED1","They've stopped saying good morning","What people say",WHENHATED,0,0,
        "Somebody painted {\"NO\"/a duck, and everybody else seems to know why/\"ASK HIM ABOUT IT\"} on your barn. @ looked at it, and then said, very fast, that it's nice paint.", {
        "Paint over it with everybody's names and something nice|It took a week. People came to check their spelling, and stayed.|town+9 calm+4 did:NAMEBARN >HATED2:2",
        "Ask @ what you did|@ had a list. Some of it was fair.|town+3 a+3 calm-4 >HATED2:2",
        "Leave it there|It is nice paint.|calm-3" } },
    { "HATED2","# is at the gate","Hat in hand",WHENNEVER,0,0,
        "\"It was me who painted it,\" said #. \"You {splashed me/never waved/bought the last ham, in the bad winter}. It's been a while. I should've said it to your face, but it's a big barn.\"", {
        "Say sorry|# waved from the bend, and it was a big one.|b+9 town+3 calm+7 did:BARNSORRY",
        "Hand # a brush|You did the other side together. It says \"YES\".|b+8 town+4 did:BARNSORRY",NULL } },
    { "OLDY1","Your knees have a feeling","The old man's pipe",WHENYOUROLD,0,0,
        "Your knees hurt when the weather's about to change, and they've been right nine times. Now people ask them things. @ wants to know if it'll rain on Saturday, for a wedding.", {
        "Say Saturday will be dry|65f|It was. The whole town plans around your knees now.|a+3 town+3 harvest+3 did:KNEES >OLDY2:1|It poured. The wedding tent blew all the way to ~o.|a-2 calm+3",
        "Charge a nickel to ask|You've made more off your knees this year than the oats.|money+7 >OLDY2:1",
        "Say your knees are resting|You sat down for a week, and it did them good.|calm+9 hurtyou-15" } },
    { "OLDY2","Tell them how it was","The family picture",WHENNEVER,0,0,
        "@ has brought {eleven children/the school/a man with a notebook} to hear how it was. They're all sitting down. They want to know about {the bear/before there was a road/if you ever met anybody}.", {
        "Tell them the truth|It took all afternoon. Nobody moved. When you got up, somebody had put a blanket on you.|calm+14 town+4 did:HOWITWAS",
        "Tell them about the bear|60t|There wasn't a bear. There's one now, and it's got a name, and it's going to outlive you.|calm+10 town+5 did:THEBEAR|A small one in front said \"which hand did it bite?\" and you'd changed hands.|calm+8 did:THEBEAR",NULL } },
    { "TOWN1","~o stole the pump","The county seat",WHENTOWN,0,0,
        "The pump handle's gone. Somebody saw {a wagon/a wagon, and it was laughing/@'s cousin, who moved to ~o}. You can't have a town without a pump. That's just people standing around.", {
        "Go get it tonight|50g|You got it back. You also got their weathervane, their bench and somebody's uncle.|town+6 near-12 did:PUMPRAID >TOWN2:2|They were waiting, with ~f. It was a trap, but it was a nice one.|town+1 near+6 calm+4 >TOWN2:2",
        "Write them a very polite letter|55t|They sent it back, with a cake. It was a good letter.|town+3 near+10 did:PUMPLETTER|They're using it as their second pump.|town-1 near-4 >TOWN2:2",
        "Buy a new handle, $3|It squeaks in a different note.|pay town+3" } },
    { "TOWN2","They've got @","The county seat",WHENNEVER,0,0,
        "~o has caught @, and won't give @ back until they get {their bench/their weathervane/a letter that says sorry}. @ sent a note: \"Take your time. The beds are good here.\"", {
        "Trade|You met in the middle of the road and swapped. Somebody brought a fiddle, and it turned into a party.|a+4 near+15 town+3 did:TRADEBACK >TOWN3:3",
        "Say they can have # too|They sent both of them back that same night.|a+2 b-2 near+3 calm+5 did:TRADEBACK",
        "Leave @ there a while|@ got fat.|a+1 near+4" } },
    { "TOWN3","The two-town picnic","The ball game",WHENNEVER,0,0,
        "It's every year now, on the line between. There's {a rope pull/a ball game nobody's ever finished/a pie table forty feet long}. It's 0 to 0 and it's been ~y years. @ says this is the year.", {
        "Pull|50f|Everybody fell over. It was the right way.|town+5 near+6 calm+7 did:ROPEWON|Everybody fell over.|town+2 near+10 calm+7 hurtyou+8 did:ROPELOST",
        "Cut the rope|It's the only time both towns have ever agreed about anything. They threw you in the creek.|near+20 town+3 calm+6 did:ROPECUT",
        "Mind the pies|You minded eleven of them.|calm+9" } },
    { "BOAT1","A boat came up the river with nobody on it","Down the river",WHENANY,0,0,
        "A boat came up the river and stopped here, and there's nobody on it. There's supper on the table, and the stove's still warm. @ says leave it alone. # is already wearing the captain's hat.", {
        "Go aboard|50f|There's a diary, and the last page says \"gone to see what the noise is.\" You found some money, too.|money+9 calm-3 >BOAT2:1|You heard something move. It was you. You came home.|calm+2 >BOAT2:1",
        "Tie it up|In the morning it was tied up on the other side.|calm-3 >BOAT2:1",
        "Push it off|It went back up the river by itself. Rivers don't go up.|calm-5 did:UPRIVER" } },
    { "BOAT2","The captain's hat","Somebody's still here",WHENNEVER,0,0,
        "# put on the hat from the empty boat, and now it won't come off. # says \"port\" and \"starboard\" about everything, and sleeps on the boat. @ is worried.", {
        "Pull the hat off #|50t|You asked the hat nicely, and it came right off. # is fine, and doesn't remember any of it.|b+7 calm+5 did:CAPTAINHAT|It won't move.|b+2 >BOAT3:2",
        "Let # sail away on it|The whole town waved.|b+4 >BOAT3:4",
        "Call # captain and go home|# saluted you. The boat rang its own bell.|b+3 calm-2 >BOAT3:2" } },
    { "BOAT3","The boat's back","The other side",WHENNEVER,0,0,
        "It's come round the bend with all the lamps lit. # is at the wheel, {fat and brown as a boot/not a day older/with nine people nobody knows}. It's been ~y years. \"~g!\" said #. \"Is there any ~p?\"", {
        "Get the ~p|# ate it standing up and told it all. You believed about half, and the other half's the good half.|b+9 calm+9 town+4 did:CAPTAINBACK",
        "Ask for a job|You did a week on the river. You've got a hat now.|money+10 calm+10 did:CAPTAINBACK",NULL } },
    { "BEAR1","There's something big in ~l","Where it lives",WHENFARM,0,0,
        "It's {taken two sheep and a door/left a footprint you can sit in/scratched its back on @'s house, and moved the house}. # wants to get everybody together. @ wants to move.", {
        "Go with #|45g|It looked at all of you, decided you weren't worth it, and went over the hill.|b+5 town+5 did:BIGTHING >BEAR2:4|It took #'s hat, and it took its time doing it.|hurtb+25 b+3 did:BIGTHING >BEAR2:2",
        "Leave a sheep out for it|It left the bones in a neat little pile, like a thank-you.|harvest-2 calm+4 >BEAR2:3",
        "Stay home with the lamp lit|Everybody's been buying lamps.|calm-3" } },
    { "BEAR2","It's got a little one","In the woods",WHENNEVER,0,0,
        "You came round the corner of the barn and there was a small one, eating {the soap/an apple, out of ~j's hand/your other hat}. The big one's by the fence. She isn't moving, and neither are you.", {
        "Back up, slow|60f|She nodded. Bears don't nod. She did, though.|calm+10 did:SHENODDED|You backed into the hen house. It's very hard to be scared of a man with a hen on him.|hurtyou+10 calm+4 did:SHENODDED",
        "Finish your work|You hoed that row very carefully, and so did she.|calm+6 harvest+2 did:SHENODDED",NULL } },
    { "SKY1","Lights in the field","Meteorite",WHENFARM,1880,0,
        "You and @ both saw lights over your field at two in the morning. Today your oats are lying flat, in the shape of {a circle/a circle and a square/@'s name, spelled wrong}. People have come to look.", {
        "Sell tickets to see it|# sells hats with a circle on them. You both made money.|money+11 b+1 harvest-2 did:CIRCLE >SKY2:2",
        "Sit up tonight|50g|You hid out there all night. It was # with a plank and a lamp, drawing circles. You promised not to tell.|calm-2 did:CIRCLE >SKY2:2|You slept right through it. In the morning your boots were on the roof.|calm-5 did:CIRCLE",
        "Cut the oats and forget it|Flat oats are still oats.|harvest+1" } },
    { "SKY2","They took the ~n","Somebody has a plan",WHENNEVER,0,0,
        "The lights came back over the field, and now @'s ~n is gone. There's a ring of warm grass, and a very small ladder going up into nothing. # says it was foxes.", {
        "Wait for it to come back|It was back in a week. It's fatter. It won't say.|a+3 calm+3 did:LADDER",
        "Climb the ladder|You went up four steps. You could see your whole farm, and it was tiny. Then you came down, and the ~n was standing there.|calm+12 did:LADDER",
        "Agree it was foxes|Everybody would rather it was foxes.|town+1" } },
    { "MACH1","A man left a box in your barn","The steel bottle",WHENFARM,1870,0,
        "A stranger left a box in your barn and said he'd be back for it on Thursday. He said not to {shake it/open it/listen to it}. That was six weeks ago. @ says open it.", {
        "Open it|50s|There's {a clock that runs backward/a machine that makes smaller boxes/a brass arm that waved at you} in it. You closed it again.|learn+1 calm+3 harvest+2 >MACH2:3|You couldn't get it open. When you came back later, it was open.|calm-6 >MACH2:3",
        "Shake it|It said \"ow.\"|calm-6 >MACH2:2",
        "Leave it be|You put a blanket on it. You don't know why.|calm+2 >MACH2:4" } },
    { "MACH2","He's back for the box","Mysterious Stranger",WHENNEVER,0,0,
        "The man who left the box in your barn came back for it, ~y years later. He hasn't gotten any older. \"Did you open it?\" he asked.", {
        "Say yes|\"Good,\" he said. \"It gets lonely.\" He paid you well, and one of the coins has next year's date on it.|money+26 calm-3 did:BOXMAN",
        "Say no|\"I can see that,\" he said. He tipped his hat, and the box got up and walked off after him.|money+10 calm+5 did:BOXMAN",NULL } }
};
/* End comma spacing override */

#endif
