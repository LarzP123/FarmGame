#ifndef TALEBOOK5
#define TALEBOOK5

/* stories, see tales.c for how to read one */
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_step tale_book5[]={
    { "GER1","The sausage question","County Fair",WHENGERMAN,0,0,
        "@ and # both make sausage, and both say theirs is the best. The whole town's picked a side. The store has a sign in the window that says \"NEUTRAL\". Now they want you to say it.", {
        "Eat one of each and pick, in public|60c|You closed your eyes, chewed, and said they're both the best. The whole room cheered.|town+6 a+3 b+3 calm+4 did:SAUSAGE >GER2:3|You said they both needed salt. Nobody's talking to you.|town-3 a-2 b-2",
        "Say @'s is better|@ hugged you. #'s side of the room stopped playing music.|a+5 b-5 >GER2:2",
        "Say you're not hungry|Nobody has ever said that at the ~a before.|town-1" } },
    { "GER2","The Sausage Society","A club",WHENNEVER,0,0,
        "@ and # made up, and started a sausage club. It has a hall, a band and a lot of rules. Rule nine says @ isn't allowed to give speeches.", {
        "Join, $2|You get a hat with a feather, and all the sausage you want.|pay a+4 b+4 town+2 calm+6 did:SOCIETY >GER3:5",
        "Ask if the town can use the hall|The town's got somewhere to dance now.|town+5 did:SOCIETY",
        "Read rule ten|It says \"see rule nine\".|calm+3" } },
    { "GER3","They want the sign down","Somebody's mad at you",WHENNEVER,0,0,
        "The sign on @'s sausage club is in German. Some people in town want it changed to English, and they're not being nice about it. @ is standing there with a ladder and can't decide.", {
        "Hold the ladder, and change it|It says SOCIETY HALL now. They still sing in German inside, and nobody minds that.|a+3 town+2 did:SIGNDOWN",
        "Take the ladder home, and leave it up|The sign's still there. Somebody threw an egg at it, and somebody else washed it off.|a+6 town-1 did:SIGNUP",NULL } },
    { "GER4","Somebody stole the maypole","A town holiday",WHENGERMAN,0,0,
        "The Germans in town put up a maypole every spring, sixty feet tall. ~o stole it in the night. It's an old game: whoever steals it gives it back for ~k.", {
        "Bring them ~k, $4|That's the right price, so they helped carry it home, and stayed for the party.|pay town+5 near+12 calm+5 did:MAYPOLE",
        "Steal theirs|50f|Now you've got two. @ hasn't stopped smiling.|town+6 near-4 did:MAYPOLE2|They heard you. It's hard to be quiet with a sixty-foot pole.|town+2 near+5 hurtyou+10 did:MAYPOLE",
        "Dance around the empty hole|It's harder than it looks.|calm+4" } },
    { "GER5","The Christmas tree","Christmas",WHENGERMAN,0,0,
        "@ cut down a whole tree, put it in the parlor for Christmas, and put lit candles on it. Nobody here has ever seen that. # is standing next to it with a bucket of water.", {
        "Hold a second bucket, and look|It was the prettiest thing any of you had ever seen. You didn't blink once.|town+4 a+4 calm+8 did:TREE",
        "Get a tree for your house too|Nine families had one by the weekend. The store's sold out of buckets.|calm+9 town+2 did:TREE",
        "Say it's just a tree|\"Yes,\" said @, and lit another one.|a+1" } },
    { "FRE1","The bread's wrong","Bake Sale",WHENFRENCH,0,0,
        "There's a new baker in town, and he makes the bread soft. French people don't want soft bread. @ is so upset that @ won't get out of bed, and # wrote to France about it.", {
        "Taste it in front of everybody|60c|You took one bite, put it down, and shook your head. They'd never been so proud of anybody.|town+6 a+3 did:BREAD >FRE2:2|You liked it, and had more. Nobody will look at you.|town-3 calm+4",
        "Teach the baker, with @|It took nine nights. Then one morning the crust cracked just right, and @ cried on it.|a+7 b+3 town+4 learn+3 did:BREAD",
        "Eat ~f|It goes with everything except this.|calm+2" } },
    { "FRE2","The baker's in love","Supper for two",WHENNEVER,0,0,
        "The baker's bread is perfect now, and it's all for @. Every day there's a fresh loaf on @'s step, and today it's shaped like a heart. @ hasn't noticed. # has, and likes @ too.", {
        "Tell @ to look at the bread|@ stepped on it first. Then @ understood, and went red.|a+3 calm+4 sa-20 did:HEARTLOAF",
        "Tell # to do something about it|# baked a cake, and walked across the road with it.|ab+35 b+4 did:HEARTLOAF",NULL } },
    { "FRE3","A very slow protest","Strike",WHENFRENCH,0,0,
        "Everybody's sitting in the road on chairs, to protest {the new tax/the new bridge/something, they forgot what}. Nobody can get past. @ brought a table, and # brought wine glasses. It's been days.", {
        "Join them, and bring cheese|It went on for nine more days, and they won.|a+3 b+3 town+5 calm+7 did:CHAIRS >FRE4:4",
        "Try to get your wagon through|45t|They moved over for you, and handed you a glass.|town+1 calm+3|You ended up holding a sign.|calm+4 town+2 did:CHAIRS",
        "Read the sign|It says \"NO\". It's well made.|calm+2" } },
    { "FRE4","The ~a's gone on too long","Harvest Dance",WHENNEVER,0,0,
        "Every year since the chairs, there's a party in the road. It's sunup, and they're still dancing. @ hasn't sat down since last night.", {
        "One more|60m|You danced four more after that.|calm+12 a+3 town+3 learn+8 did:SUNUP|Your feet gave out.|calm+10 hurtyou+5 did:SUNUP",
        "Hold everybody's coats|There's something in every pocket, and it's all cheese.|calm+6",NULL } },
    { "IRI1","A wake","A funeral",WHENIRISH,0,0,
        "@'s uncle has died, and they've got him {on the good table/sitting up/by the fire, he always liked it there}. There's ~k, a fiddle, and a lady nobody knows who cries for a living. # says he looks well.", {
        "Tell a story about him|55t|You never met him. By the end they were holding on to each other laughing, and it was all true enough.|town+4 a+6 calm+7 did:WAKE >IRI2:1|It was the wrong uncle. They loved it.|a+3 calm+6 did:WAKE >IRI2:1",
        "Sit by him a while|Somebody should. He was good company.|a+4 calm+6 did:WAKE >IRI2:1",
        "Bring $1 of ~k|They were down to their last four barrels.|pay a+4 town+2 did:WAKE >IRI2:1" } },
    { "IRI2","He sat up","The other side",WHENNEVER,0,0,
        "@'s uncle was dead, and everybody was at his wake, drinking and telling stories. At two in the morning he sat up and asked who was singing. He was only asleep. The fiddler jumped out the window.", {
        "Give him a chair and a drink|He wanted to hear everything they'd said about him, again, slowly.|a+6 town+4 calm+8 did:SATUP",
        "Jump out the window too|You weren't even the first one.|calm-3 did:SATUP",NULL } },
    { "IRI3","A stone nobody will move","Fence Dispute",WHENIRISH,0,0,
        "There's a big stone in the middle of @'s field, and @ plows around it. @ says fairies live under it, and it's bad luck to move it. # says that's silly, and a waste of dirt. You own a chain.", {
        "Pull the stone out|50f|It came right out, and there was a tiny shoe under it. You put it all back, fast.|calm-8 a-2 did:STONEOUT >IRI4:1|The chain broke, and the mule won't look at you.|harvest-2 calm-3 >IRI4:1",
        "Leave the fairies some milk|It was gone in the morning, and your barn had been swept.|harvest+4 calm+5 did:MILKSTONE",
        "Say to leave it alone|You took your hat off too. It's just manners.|harvest+1 a+2" } },
    { "IRI4","Everything's going wrong","Haunted Barn",WHENNEVER,0,0,
        "Ever since you moved the fairy stone in @'s field, you've had bad luck. {The milk's gone blue/All your left socks are gone/The hens lay eggs upside down}. @ told you so.", {
        "Say sorry to the stone|You felt silly, but the bad luck stopped by supper.|calm+6 harvest+4 a+3 did:SORRYSTONE",
        "Sew the fairies tiny shoes|60e|That night you heard music and dancing in the field, and there was nobody there. Your luck's never been better.|calm+10 harvest+6 learn+9 did:SORRYSTONE|You made two left ones. You heard somebody small laughing.|calm+3 harvest+1 did:SORRYSTONE",NULL } },
    { "POL1","The picture that cries","The family picture",WHENPOLISH,0,0,
        "@ has a holy picture at home, and there are tears running down it. People line up to pray to it. # knelt down in front of it, and confessed to stealing {a goose/two geese/something nobody had asked about}.", {
        "Get in the line|You weren't going to confess anything. Then you did, and you felt better.|calm+10 a+2 did:PICTURE >POL2:3",
        "Look behind it|50t|There's a leak in the roof behind it. You saw everybody's faces, and didn't say anything.|calm+4 a+3 did:PICTURE >POL2:3|There's an old letter behind it, from @'s mother. @ had never seen it, and read it to everybody.|a+7 did:PICTURE",
        "Say it's probably a leak|It got very quiet. Now they're all mad at you.|town-4 a-5" } },
    { "POL2","They fixed the roof","church roof",WHENNEVER,0,0,
        "People came for years to see @'s crying picture. Then @ fixed the roof, and it stopped. \"It's happy now,\" said an old lady. You and @ both know it was a leak.", {
        "Keep the secret|@ squeezed your arm so hard it left a mark. There were dumplings on your step for a month.|a+8 calm+8 did:HAPPYNOW",
        "Say it looks happy|It does, though. Look at it.|a+4 town+2 did:HAPPYNOW",NULL } },
    { "POL3","A three-day wedding","The wedding",WHENPOLISH,0,0,
        "It's day three of a Polish wedding, and nobody's allowed to leave while there's food. @ is asleep in the hay. All that's left is dumplings, and there are a lot of those.", {
        "Dance with the bride, $1|That's how it's done: you pin the money on her dress. She looked like a tree in the fall.|pay town+4 calm+8 did:THREEDAY",
        "Eat until the dumplings are gone|40f|You did it. Everybody can go home. An old man stood up and saluted you.|town+6 calm+7 did:DUMPLINGS|There are always more dumplings. You had to be carried.|hurtyou+8 calm+7 did:THREEDAY",
        "Wake @|\"Is it Monday?\" said @. It was.|a+2" } },
    { "POL4","The brass band","Singing Worker",WHENPOLISH,1850,0,
        "@ started a brass band, with nine horns and no drum. They only know one song. They play it at weddings, and slower at funerals.", {
        "Learn the big horn|55m|You're good at it. People cross the road to hear you.|learn+8 a+5 town+3 calm+5 did:BRASS|Your cow lay down in the road and wouldn't get up.|a+3 calm+3 did:BRASS",
        "Buy them a second song, $2|You could hear the first one coming through it.|pay a+4 town+3 did:BRASS",
        "Hum along|You'll never not know it now.|calm+3" } },
    { "NOR1","The smell from @'s cellar","Her cooking",WHENNORDIC,0,0,
        "@ makes fish the old way, soaked in lye since the fall. It shakes like jelly, and you can smell it from the road. @ is very proud of it, and is holding out a plate for you.", {
        "Eat it|50c|It was like eating a cold ghost. You asked for more, and the whole room stood up and clapped.|town+5 a+6 did:LYEFISH >NOR2:3|You got it down. Then you had to lie down.|hurtyou+8 a+4 did:LYEFISH >NOR2:3",
        "Hide it in your hat|Everybody could smell which hat.|calm-2 a+1",
        "Say you're full|\"Yes,\" said @. \"That's what I'd say too.\"|a+1" } },
    { "NOR2","The quiet step","Not speaking",WHENNEVER,0,0,
        "@ and # are sitting on a step, and they haven't said a word all day. That's how they like it. You sat down with them. You think you're not supposed to talk.", {
        "Sit there and don't talk|60t|At sundown @ said \"well\", and you nodded. It was the best day you've had in years.|a+7 b+5 calm+15 did:QUIET|You said \"nice evening\". They looked at you kindly, and went inside.|calm+3",
        "Nod|It was a bit much, but they let it go.|calm+7 a+2 did:QUIET",NULL } },
    { "NOR3","Skis","Snowed In",WHENNORDIC,0,0,
        "@ tied two boards to @'s feet and went down {the hill/the church roof/the hill, right through #'s washing}. It's called skiing, and nobody here has seen it before. \"~g!\" yelled @, going by.", {
        "Try it yourself|50f|You went from the top of the hill right into the store, standing up.|calm+12 town+2 did:SKIS >NOR4:1|You got halfway down the hill, and then you were in several places.|hurtyou+25 calm+5 did:SKIS",
        "Hold the finish line|@ went through it, and through #'s fence.|calm+4 a+2 did:SKIS >NOR4:1",
        "Go back in|The stove's nice.|calm+3" } },
    { "NOR4","The mail got through","Letter",WHENNEVER,0,0,
        "It's snowed for nine days, up to the windows, and nobody can get out. @ took {the mail/medicine for ~o} and skied off out of an upstairs window. That was yesterday.", {
        "Go out after @|55f|You met @ coming back with {a letter for everybody/a cheese/the answer}. @ said \"why are you out in this?\"|a+8 calm+4 near+6 town+3 did:SNOWMAIL|You're both lost. You found each other. It's a start. You got in at dawn.|a+6 hurtyou+15 near+4 did:SNOWMAIL",
        "Keep a lamp lit in the window|@ saw it from a mile off, and followed it home.|a+6 near+4 did:SNOWMAIL",NULL } },
    { "ENG1","Somebody cut the line","Somebody's mad at you",WHENENGLISH,0,0,
        "@ went ahead of # in the line at the store. # didn't yell. # just said \"after you\", so politely that everybody else left. English people take lines very seriously.", {
        "Tell everybody to line up again|The whole line started over, from the back. It took an hour, and everybody felt better.|town+5 ab+15 did:QUEUE",
        "Say sorry, just in case|55t|Then everybody said sorry to everybody, and it was fine.|town+4 ab+20 calm+3 did:QUEUE|You said it too loud, and made it worse.|town-1 >ENG2:1",
        "Buy your nails|You held them very quietly.|" } },
    { "ENG2","Tea","knock at the door",WHENNEVER,0,0,
        "You and @ are having tea at #'s house. It's raining indoors. There's a hole in the roof, right over the table, and everybody's too polite to say anything.", {
        "Say it's raining on the cake|Everybody was so relieved. They laughed, and talked for hours, and # got the roof fixed.|a+4 b+4 ab+30 calm+5 did:TEA",
        "Drink your tea politely|50t|You didn't say a word about it. # says you've got lovely manners.|b+5 calm+3 did:TEA|You didn't say anything, and slipped on the wet floor.|hurtyou+4 b+1 did:TEA",NULL } },
    { "ENG3","The Society for Improving the Town","A club",WHENENGLISH,0,0,
        "@ started a committee to make the town better. It's had eleven meetings, and all they've picked is who sits where. They'd like to fix the drain. They'd like you to join.", {
        "Join|You're in charge of the drain committee now. It has meetings.|a+4 town+2 calm-4 did:COMMITTEE >ENG4:2",
        "Just go and fix the drain|It took you till supper. They wrote a letter to thank themselves.|town+6 hurtyou+5 did:COMMITTEE",
        "Say no thank you|They've been noted.|a-1" } },
    { "ENG4","The committee has a report","mayor",WHENNEVER,0,0,
        "@'s committee wrote a report about the town. It's ninety pages long, and @ is going to read all of it out loud. # is already standing by the door.", {
        "Clap after page one|55t|Everybody else clapped too. @ thought it was over, bowed, and sat down, very happy.|town+8 a+2 did:REPORT|\"I haven't started yet,\" said @.|a-2 town+1 did:REPORT",
        "Listen to all of it|Page forty's actually very good.|a+6 town+1 calm-3 did:REPORT",
        "Sneak out with #|There were already thirty people out there.|b+4 calm+5" } },
    { "NAT1","A better way to plant corn","New Crop: Pumpkins",WHENNATIVE,0,0,
        "@ looked at your cornfield and laughed. @'s family plants corn, beans and squash together on one little hill. The beans climb the corn and feed the dirt, and the squash keeps the weeds down.", {
        "Let @ show you how|It looks like a mess. It's twice the corn.|harvest+9 a+7 learn+0 did:HILLS >NAT2:2",
        "Try it on one row|That row did better than all the others.|harvest+4 a+3 did:HILLS >NAT2:2",
        "Say you like straight lines|\"I can see that,\" said @.|a-1" } },
    { "NAT2","@'s family wants you to come","Supper for two",WHENNEVER,0,0,
        "@'s family invited you to a feast. You're {the only one who doesn't know when to stand up/a little sunburned/the only one who brought pie}. An old woman said something about you, and everybody's laughing.", {
        "Laugh along|She patted your face, and gave you a name in her language. @ won't tell you what it means.|a+8 calm+12 did:NEWNAME",
        "Give her the pie|She ate it, and sent you home with food for a week.|a+6 calm+8 harvest+2 did:NEWNAME",
        "Ask @ what she said|\"She says you've got a good heart and somebody should do something about the hat.\"|a+7 calm+8 did:NEWNAME" } },
    { "NAT3","A man is dividing up the land","Treaty",WHENNATIVE,1800,1880,
        "The government sent a man to measure the land for settlers, and he's putting a line right through {@'s house/a graveyard/the creek}. @'s family has lived there longer than there's been a government.", {
        "Move his markers at night|55f|He measured for a month, and never got the same number twice. In the end he wrote \"swamp\" on the map and went home. @'s family keeps the land.|a+9 did:PEGS >NAT4:4|He had a second set. The line stayed.|a+4 did:LINE",
        "Go to the land office with @|45t|You brought the treaty and read it out loud to the men who'd signed it. @'s family keeps the land.|a+9 town+1 did:PEGS >NAT4:4|They were very polite, and they didn't change anything.|a+5 calm-8 did:LINE",
        "Stay out of it|There's a fence there now, and @'s family had to move. @ doesn't come by anymore.|a-10 calm-6 did:LINE" } },
    { "NAT4","Still there","Christmas",WHENNEVER,0,0,
        "~y years ago a man from the government tried to take @'s land, and gave up and wrote \"swamp\" on his map. It still says that. @'s family is still there, with a cornfield in the \"swamp\".", {
        "Ask to buy a bit of swamp|\"Not for sale,\" said @, and gave you a squash the size of a dog.|a+5 harvest+3 calm+9 did:SWAMP",
        "Wave as you go by|They all waved, all the way back to the old woman.|a+4 calm+10 did:SWAMP",NULL } },
    { "MAY1","A flag for the town","mayor",WHENMAYOR,0,0,
        "@ is the mayor, and wants the town to have its own flag. There are three drawings: a ~n, #'s face, and a plain blue one. @ can't pick, and asked you.", {
        "Pick the ~n|It's up on the pole now. In the wind it looks like it's running.|town+3 a+2 calm+3 did:FLAG >MAY2:3",
        "Pick #'s face|# hasn't come out of the house since.|b-3 calm+5 did:FACEFLAG >MAY2:3",
        "Pick the plain one|It got muddy on the first day, and now it looks like a ~n.|town+1 did:FLAG" } },
    { "MAY2","The mayor's portrait","The money vote",WHENNEVER,0,0,
        "@ wants a big painting of the mayor for the town hall. # painted it, and the nose is enormous. @ says that's not what the nose looks like. It is, though.", {
        "Hold a ruler up to @'s nose|55k|It's exactly right. @ laughed, and hung it up.|town+5 a+3 did:HAMVOTE|You poked @ in the eye.|town-1 calm-2 did:HAMVOTE",
        "Tell # to paint everybody else in too|The whole town's in it now, and everybody's nose is big. It's the best thing in the hall.|town+6 did:FEETVOTE",
        "Say it's a good hat|@ does like the hat.|calm+2" } },
    { "MAY3","A road through somebody's kitchen","A road to the next",WHENMAYOR,0,0,
        "@ the mayor wants a straight road to ~o. A straight road goes right through #'s kitchen. # won't move.", {
        "Build the road around #'s kitchen|There's a bend in it now, called #'s Elbow.|b+7 town+2 near+3 did:ELBOW",
        "Pick up the kitchen and move it|50w|Sixty people carried it across the road. # never stopped cooking.|b+4 a+4 town+6 near+6 did:KITCHEN|They dropped it. # has two small kitchens now.|b-3 a+1 hurtb+20 did:KITCHEN",
        "Don't build it|It's still mud, but it's old mud.|a-1" } },
    { "EDT1","The paper got it wrong","The newspaper came",WHENEDITOR,0,0,
        "@'s newspaper got it wrong, and printed that you died. People have been bringing flowers. There's a woman in black on your step, crying, and you've never seen her before.", {
        "Ask her in|\"He was the love of my life,\" she said. You didn't have the heart to tell her. It sounded like a nice life.|calm+8 did:WRONGPAPER",
        "Go and make @ fix it|50t|@ printed \"NOT DEAD\" on the front page, with your name under it.|a+2 town+3 did:WRONGPAPER|@ said it's cheaper to leave it the way it is.|a-2 did:WRONGPAPER",
        "Keep the flowers|They were good flowers.|calm+4 mood+3 did:WRONGPAPER" } },
    { "EDT2","@ has a story and nobody'll like it","The newspaper came",WHENEDITOR,0,0,
        "@ runs the paper, and found out that # stole {the school money/the church roof money/the prize money from the fair}. The story's ready to print. @ asks you if it should run.", {
        "Say print it|The whole town read it by noon. # gave the money back and left town for a month.|a+7 b-8 town+3 sb+30 did:PRINTED >EDT3:2",
        "Ask # about it first|60t|# told you everything, and gave it back, and @ printed that too. People were kinder than you'd think.|a+4 b+4 town+5 did:PRINTED2|# asked how much it would cost not to print it.|b-2 >EDT3:1",
        "Say don't print it|@ put it in a drawer, and is disappointed in you.|a-4 b+2 did:NOTPRINTED" } },
    { "EDT3","Somebody broke the press","Tractor Trouble",WHENNEVER,0,0,
        "Somebody poured porridge into @'s printing press, after that story about #. # says it's a shame, and has porridge on both sleeves.", {
        "Help @ clean it up|There was a paper on Friday, but you couldn't find the letter E. It sold out.|a+7 town+4 cash+4 did:NOLETTERE",
        "Help pay for a new press, $8|It's a better one. It even prints pictures. The first one was of #'s sleeves.|pay a+9 town+3 cash+3 did:NOLETTERE",
        "Read last week's paper again|It holds up.|" } },
    { "TEA1","The school's cold","School",WHENTEACHER,0,0,
        "@ is teaching {forty kids/forty kids, one book/sixty kids and #, who never learned} in a room with one stove, and the stove's got {a hole/a bird in it/one more winter}. They've burned the maps.", {
        "Bring wood all winter|You know all the capitals now. You learned them through the wall.|a+6 town+3 hurtyou+3 did:SCHOOLWOOD >TEA2:6",
        "Buy maps, $4|There's still a country missing, but it's not one anybody goes to.|pay a+7 town+3 did:SCHOOLWOOD >TEA2:6",
        "Send a blanket|There's a kid in every corner of it.|a+3" } },
    { "TEA2","One of @'s","School",WHENNEVER,0,0,
        "It's been ~y years since that cold winter. A {doctor/judge/lady in a very good coat} got off at the crossroads and asked for @. \"I sat by the wall,\" she said. \"There was somebody out there every morning, saying the capitals wrong.\"", {
        "Say them again for her|You still get three of them wrong. She laughed and laughed, and then she had to sit down.|calm+14 a+5 town+3 did:CAPITALS",
        "Fetch @|@ said \"Ruth. You owe me a map.\"|a+7 calm+8 did:CAPITALS",NULL } },
    { "UND1","@ measured you","A funeral",WHENUNDERTAKER,0,0,
        "@ is the undertaker. @ looked you up and down, and wrote down a number. \"Just in case,\" said @. You think you were measured for a coffin.", {
        "Buy one early, $3|It's very comfortable. You read in it.|pay a+5 calm+6 did:COFFIN >UND2:3",
        "Measure @ back|@ had never been measured. @ went quite pale, and bought you a drink.|a+4 calm+4 >UND2:3",
        "Stand up straight and look healthy|\"Hm,\" said @, and rubbed a bit out.|calm-3" } },
    { "UND2","Too many, all at once","The Flu",WHENNEVER,0,0,
        "It's a bad winter. @ can't keep up. @ is {out of wood/asleep on one/apologizing to them}. # is digging and nobody asked #. The ground's like iron.", {
        "Dig|You dug next to # for four days. Neither of you said a thing. There was a thing said, though.|b+8 a+6 town+5 hurtyou+8 calm-4 did:DUG",
        "Give @ your lumber|You'll build the shed next year. Nobody'll ask where it went.|a+9 town+4 harvest-2 did:DUG",
        "Stay in with the door shut|It's what the doctor said.|calm-4" } },
    { "HIST1","They're still arguing about it","What people say",WHENHISTORY,0,0,
        "@ and # are at it again, over something in the town books. ~d \"That's not how it was,\" said @. \"{I was there/My mother was there/Nobody was there, that's how we know}.\"", {
        "Look it up|60t|It's right there in ink. @ wants to know who wrote it.|ab+15 town+2 >HIST2:2|The page has jam on it.|ab-10 >HIST2:2",
        "Say they're both right|Now they're both mad at you, and on the same side.|ab+25 calm-2",
        "Put it to music|50m|It's got nine verses now, and in the last one it's a bear.|song town+3 calm+5 learn+8 did:NINEVERSE|It doesn't rhyme with anything.|calm+2" } },
    { "HIST2","A play about it","Picture Show",WHENNEVER,0,0,
        "The school's doing it as a play. ~d @ is playing the {tree/lead, and a tree/horse, both ends}. # says it's an outrage, and has asked twice who's playing #.", {
        "Play the part nobody wants|60t|You were the storm. Three people got wet. They still talk about you as \"the storm\".|town+6 calm+6 a+3 did:PLAY|You forgot it, and said the Lord's Prayer. It fit.|town+4 calm+3 did:PLAY",
        "Tell # it's # who's in it|# learned everybody's lines. # said them all, at the same time.|b+6 calm+5 did:PLAY",
        "Clap at the end|It hadn't ended.|a+1 did:PLAY" } },
    { "HIST3","A plaque","The bell is gone",WHENHISTORY,0,0,
        "Somebody thinks there ought to be a plaque about it. ~d The {spelling/size/part where it says whose fault it was} is being discussed. @ would like it known that @'s family {was there/wasn't there/has always been sorry}.", {
        "Pay for it, $5|It's bronze. It's got one word wrong. It'll be wrong for a thousand years.|pay town+5 a+3 calm+3 did:PLAQUE",
        "Say plant a tree instead|You can't spell a tree wrong.|town+4 calm+5 did:TREEPLAQUE",
        "Say to forget about it|@ looked grateful.|a+3" } },
    { "HIST4","A stranger's asking","Mysterious Stranger",WHENHISTORY,0,0,
        "A stranger's at the store, asking about something that happened here a long time ago. ~d Nobody wants to talk about it. \"It was my {father/mother/brother},\" said the stranger.", {
        "Tell the stranger everything|The stranger listened, and thanked you. \"It's better to know,\" said the stranger.|calm+8 town+1 did:TOLDALL",
        "Send the stranger to @|@ was there when it happened, and finally told somebody. @ slept that night, for the first time in years.|a+5 sa-30 did:TOLDALL",
        "Say you don't know anything|So did everybody else. The stranger left.|calm-5" } },
    { "BRO1","Everything must go","A shop went broke",WHENDEED+DEEDBROKE,0,0,
        "@ is selling what's left of %. It's {string/a hundred left gloves/the shelves the things were on}. @ made a sign, and then sold the sign. # is buying it all for nothing, whistling.", {
        "Pay a fair price for something, $4|It was worth more than # was going to pay. @ won't forget it.|pay a+7 cash+4 b-1 did:MUSTGO >BRO2:2",
        "Bid against #|50k|It went up to something decent. You've got a hundred left gloves.|cash+5 a+4 b-2 did:MUSTGO >BRO2:2|You've got two hundred gloves, and they're all left.|money-4 cash+5 a+4 calm+2 did:MUSTGO",
        "Stay with @ while it's sold|Somebody has to, at a time like that.|a+2 >BRO2:2" } },
    { "BRO2","@ is telling people it was the bank","Bank Panic",WHENNEVER,0,0,
        "@'s shop went broke ~y years ago, and @ blames {the bank/the railroad/#}. Today @ said so to a man who works for them, and now they're about to fight.", {
        "Get between them|50f|@ hit you by mistake, and they were both so sorry that they stopped.|a+4 hurtyou+8 ab+10 did:EAR|They both hit you, on both ears.|a+3 hurtyou+18 did:EAR",
        "Say the whole town let the shop down|It got quiet, because it's true. People went and bought things from their neighbors that day.|town+5 a+4 cash+3 calm+3 did:EAR",
        "Stay out of it|It went past your head and out the window.|" } },
    { "BRN1","Who lit it","Jury duty",WHENDEED+DEEDBURNED,0,0,
        "@'s house burned down, and people think # did it. # was {seen there/seen with a lamp}, and has been very, very helpful ever since.", {
        "Ask # straight|55t|\"I knocked over the lamp,\" said #. \"I was only in there to leave a pie.\" # went and told @, and said sorry.|ab+20 b+2 did:WHOLIT|\"Good,\" said #. \"I mean, good question.\"|b-3 >BRN2:1",
        "Help build @ another|It's got a door on every side now. @ insisted.|a+7 town+3 fix did:FOURDOORS",
        "Say lamps fall over|They do.|calm-2 >BRN2:2" } },
    { "BRN2","It's in the ashes","Fire in town",WHENNEVER,0,0,
        "@ found something in the ashes of the house: {a belt buckle/a button/a pocket knife} that isn't @'s. @ is looking across the street at #.", {
        "Stand up for #|\"It isn't mine,\" said #, and proved it. @ said sorry.|b+6 ab+15 did:BUCKLE",
        "Walk @ home|On the way, @ threw it in the river. \"I'd rather not know,\" said @.|a+6 sa-15 did:BUCKLE",
        "Ask # whose it is|# ran. So now everybody knows.|ab-40 feud town+1 did:BUCKLE" } },
    { "JAI1","Letters from inside","Letter",WHENDEED+DEEDJAILED,0,0,
        "@ is in jail, and there've been letters. They're {to everybody/about the food/in rhyme}. # won't open them. # has them in a drawer, in order.", {
        "Open one for #|It just said \"How's the window? I never fixed the window.\"|ab+30 b+3 did:WINDOW >JAI2:3",
        "Fix #'s window|# stood there touching the frame. # opened them all that night.|b+6 ab+25 did:WINDOW",
        "Put it back in the drawer|It's a neat drawer.|calm-2" } },
    { "JAI2","@ is out","Home for good",WHENNEVER,0,0,
        "@ is out of jail, after ~y years, and just got off the wagon. Nobody's come out to say hello. They're all watching from behind their curtains.", {
        "Walk the whole street next to @|You talked about the weather the whole way. By the end there were four of you.|a+10 town-1 calm+8 cash+3 did:THESTREET",
        "Yell \"@'s back\"|Doors opened. First one, and then all of them.|a+7 town+2 did:THESTREET",
        "Watch from behind your curtain|@ saw the curtain move.|a-3 calm-4" } },
    { "MUS1","The mustache has rivals","What people say",WHENDEED+DEEDMUSTACHE,0,0,
        "@'s mustache won, and # has been {growing one in secret/using lard on it/seen behind the barn with a small comb}. # says a real one curls {up/down/twice}.", {
        "Lend # your comb|# is up to the ears with it. @ was seen measuring.|b+4 calm+3 did:MUSTWAR >MUS2:1",
        "Tell @|@ sleeps in a net now.|a+3 >MUS2:1",
        "Shave yours off|You feel like you've resigned from something.|calm+2" } },
    { "MUS2","Somebody cut it off","Somebody's mad at you",WHENNEVER,0,0,
        "@ woke up with half a mustache. There's {a pair of scissors on the sill/hair on the ~n/a note that says \"HA\", in lard}. # has never looked so sorry, or stood so far away.", {
        "Cut the other half off|@ looked like a peeled egg. @ looked ten years younger. They're dancing with @ now.|a+5 calm+4 town+2 did:HALFMUST",
        "Say half's the fashion|50t|There were six halves in church on Sunday.|a+6 town+5 calm+5 did:HALFMUST|@ found a mirror.|a-3 ab-20 did:HALFMUST",
        "Laugh|You had to lie down in the road.|calm+9 a-4" } },
    { "FEA1","The holiday's getting bigger","A town holiday",WHENDEED+DEEDFEAST,0,0,
        "@ started a town holiday, and it's gotten huge. There are {two parades/three bands/a queen, and she's a ~n}. Nobody remembers what it's for. @ keeps trying to give a speech about it, but the tuba's too loud.", {
        "Pay for the tuba to stop, $1|@ said it, all of it, in the quiet. People had wet eyes. Then the tuba started again.|pay a+6 town+4 calm+4 did:HOLIDAY",
        "Be the back end of the horse costume|60f|Nobody knew it was you. It's the best you've ever been at anything.|town+4 calm+9 did:HOLIDAY|You came apart in front of the church.|town+3 hurtyou+5 calm+5 did:HOLIDAY",
        "Watch|It went by twice. It'd got lost.|calm+5" } },
    { "SON1","They won't stop singing it","A song at the store",WHENDEED+DEEDSONG,0,0,
        "@'s song's everywhere. {The kids sing it wrong/The ~n sings it/It's at funerals}. # says the second verse is about #, and wants it taken out. The second verse is definitely about #.", {
        "Change a word|55m|It's about \"a man named Mum\" now. Everybody knows.|b+4 a+1 learn+8 did:VERSE2|It scans worse, and it's ruder.|b-3 calm+4 did:VERSE2",
        "Sing it louder|# joined in, at the end. It's catchy.|town+3 ab+10 calm+5 did:VERSE2",
        "Put wool in your ears|You can still feel it.|calm+3" } },
    { "SLA1","What to do with the head","A thing with a name",WHENDEED+DEEDSLAIN,0,0,
        "@ killed the beast that was scaring everybody, and its head's hanging in the tavern. People pay to touch it. But @ won't go outside anymore. \"It looked at me,\" said @, \"like a person.\"", {
        "Help @ bury the head|You both took your hats off. @ slept that night.|a+8 sa-30 calm+5 did:HEAD",
        "Buy @ a ~k, $1|\"To the beast,\" said @, and drank it slow.|pay a+5 sa-15 did:HEAD",
        "Touch it|It's warm. It shouldn't be warm.|calm-6 >SLA2:1" } },
    { "SLA2","It wasn't the only one","Where it lives",WHENNEVER,0,0,
        "@ killed a beast, and its head hangs in the tavern. Last night something big stood at the tavern window, looking in at the head. There's more than one of them, and they want it back.", {
        "Take the head back to the woods|50f|You left it at ~l. In the morning it was gone, and they never came back.|a+7 calm+9 did:GAVEBACK|You left it at ~l. Something walked home next to you in the dark, and it knows where you live now.|a+6 calm-8 beast did:GAVEBACK",
        "Nail the window shut|You can still hear it out there.|beast calm-6",NULL } },
    { "CLU1","The club wants a building","A club",WHENDEED+DEEDCLUB,0,0,
        "@'s club has {outgrown the table/been asked to leave the church/broken the bench}. They want to build a hall. # says they'll be in there all night. That's the idea, says @.", {
        "Give them your old barn|It's got a sign on it. It says NO, and then smaller, KNOCK.|a+7 calm+3 did:HALL",
        "Build with them|60w|It's up. It's got a secret door and everybody knows where it is.|a+5 town+3 learn+2 did:HALL|It's up. It's got a secret lean.|a+4 did:HALL",
        "Say you don't want it next to you|They built it next to you.|a-2 calm-3 did:HALL" } },
    { "NCH1","The first day in the new church","church roof",WHENDEED+DEEDNEWCHURCH,0,0,
        "@'s new church is finished, except that somebody has to climb the steeple and hang the bell. It's very high. Everybody's looking at their shoes. # pointed at you.", {
        "Go up|55w|You hung it, and rang it once. You could see everything from up there.|calm+12 a+7 town+5 did:STEEPLE1|You slipped, and got stuck on the weather vane. It took four people and a mattress to get you down.|hurtyou+15 a+4 town+4 did:STEEPLE1",
        "Hold the rope|It's the most important rope there is, they said. There were nine people on it.|a+4 town+2 did:STEEPLE1",
        "Look at your shoes|They need polish. Somebody else did it.|" } },
    { "BUY1","@'s first day","General Store",WHENDEED+DEEDBOUGHT,0,0,
        "@ just bought %, and it's opening day. @ has {a new apron/#'s apron/swept it nine times}. Nobody's come in. @ is standing very straight behind the counter, and # is across the street, counting how many.", {
        "Go in and make a noise about it|60t|\"WELL, LOOK AT THIS,\" you said. They heard you at the pump. There was a line by ten.|a+7 shop+8 town+2 did:FIRSTDAY >BUY2:3|You knocked over the only shelf. People came in to see.|a+3 shop+5 did:FIRSTDAY",
        "Buy the first thing, $2|@ won't spend it. It's nailed up over the door.|pay a+8 shop+5 did:FIRSTDAY >BUY2:3",
        "Go and stand with #|\"One,\" said #, when you crossed the road, \"less.\"|b+2 a-2" } },
    { "BUY2","The first money","The money comes back",WHENNEVER,0,0,
        "@ still has your coin nailed over the door of %, after ~y years. A man from ~o noticed it. It's {a very old one/one of eleven/spelled wrong}. He's offered a stupid amount of money for it.", {
        "Tell @ to take it|@ did, and built a second floor. There's a new nail up there with a note on it.|a+6 shop+20 cash+8 fix did:FIRSTCOIN",
        "Say nothing|@ said no before he'd finished. \"That's what holds the door up,\" said @.|a+9 calm+9 town+2 did:FIRSTCOIN",NULL } },
    { "GHO1","@ isn't gone all the way","Somebody's still here",WHENDEED+DEEDHEIR,0,0,
        "@ just moved into a dead relative's house, and it isn't empty. {There's a cough from the empty chair/The pipe's still warm/The clock stops at the same minute every night}. Something keeps moving the salt.", {
        "Sit up with @|60t|At midnight you both said \"~g\" to the empty chair. It creaked back. @ isn't scared anymore.|a+6 calm+8 did:CHAIRCREAK|You both ran. You met at the gate.|a+4 calm-4 did:CHAIRCREAK",
        "Say to put the salt back where it was|The ghost stopped. It just liked the salt there.|a+4 did:CHAIRCREAK",NULL } },
    { "FND1","What was in the mud","The heirloom",WHENDEED+DEEDFOUND,0,0,
        "@ found something nice in the river mud, and wants to keep it. # says it belonged to #'s grandfather, and can say what's written on the bottom.", {
        "Look at the bottom|It says #'s last name. @ gave it back, and said sorry.|ab+20 b+5 a+2 did:MUDFIND",
        "Say they should take turns with it|60t|They swap it every Sunday, and have supper together when they do.|ab+40 a+4 b+4 did:MUDFIND|They both looked at you like you'd asked them to cut it in half.|ab-10",
        "Go and dig in the mud too|You found a boot, and it's a good one. It's #'s grandfather's.|b+3 calm+4" } }
};
/* End comma spacing override */

#endif
