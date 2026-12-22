#ifndef TALEBOOK5
#define TALEBOOK5

/* stories, see tales.c for how to read one */
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_step tale_book5[]={
    { "GER1","The sausage question","County Fair",WHENGERMAN,0,0,
        "@ makes them {long/short/in a circle}. # makes them the right way. It started at the ~a and it's now the only thing anybody talks about. There's a sign in the window of the store that says \"NEUTRAL\".", {
        "Eat one of each in public|60c|You closed your eyes. You said \"both\". They carried you round the room.|town+6 a+3 b+3 calm+4 did:SAUSAGE >GER2:3|You said it needed salt.|town-3 a-2 b-2",
        "Say long|Half the band stopped playing.|a+5 b-5 >GER2:2",
        "Say you had breakfast|Nobody has ever said that at the ~a before.|town-1" } },
    { "GER2","The Sausage Society","A club",WHENNEVER,0,0,
        "There's {a Society/two Societies/two Societies and a flag}. They've got a hall with a stage, a band and rules. Rule nine is \"@ does not get the microphone, whatever that is.\"", {
        "Join, $2|You get a hat with a feather. The feather has rules.|pay a+4 b+4 town+2 calm+6 did:SOCIETY >GER3:5",
        "Ask to borrow the hall|The town's got somewhere to dance now.|town+5 did:SOCIETY",
        "Read rule ten|It says \"see rule nine\".|calm+3" } },
    { "GER3","They want the sign down","Somebody's mad at you",WHENNEVER,0,0,
        "{Somebody new in town/A man from the state/The other half of the street} says the hall ought to talk English. It's been ~y years. @ is standing under the sign with a ladder and can't make up @'s mind.", {
        "Hold the ladder still|It says SOCIETY HALL now. The songs are the same. You can't translate a tuba.|a+3 town+2 did:SIGNDOWN",
        "Take the ladder home|The sign's still there. Somebody threw an egg at it, and somebody else washed it off, and it was the same boy.|a+6 town-1 did:SIGNUP",NULL } },
    { "GER4","Somebody stole the maypole","A town holiday",WHENGERMAN,0,0,
        "It's sixty feet long and it's gone. There's a note: \"{We have it. Bring ~k/It was easy/You looked away}.\" It's from ~o. @ says there are laws about this. There are. They're all about ~k.", {
        "Bring ~k, $4|That's the price. It's been the price for five hundred years. They helped carry it back.|pay town+5 near+12 calm+5 did:MAYPOLE",
        "Steal theirs|50f|Now there's two. @ hasn't stopped smiling.|town+6 near-4 did:MAYPOLE2|It's hard to be quiet with sixty feet of anything.|town+2 near+5 hurtyou+10 did:MAYPOLE",
        "Dance round nothing|It's harder than it looks.|calm+4" } },
    { "GER5","The Christmas tree","Christmas",WHENGERMAN,0,0,
        "@ has cut down a whole tree and put it {in the parlor/in the church/in #'s parlor, by mistake}, and put candles on it. Lit ones. # is standing by with a bucket and a very set face.", {
        "Hold the other bucket|It was the prettiest thing any of you had ever seen. You didn't blink once.|town+4 a+4 calm+8 did:TREE",
        "Go and cut one|There were nine by the weekend. There's a waiting list for buckets.|calm+9 town+2 did:TREE",
        "Say it's a tree|\"Yes,\" said @, and lit another one.|a+1" } },
    { "FRE1","The bread's wrong","Bake Sale",WHENFRENCH,0,0,
        "There's a new baker, and the bread's {soft/square/cheerful}. @ hasn't gotten out of bed. # has written to {the bishop/France/the bishop and France}. You have to understand it's about the bread, but it's about everything.", {
        "Taste it in front of everybody|60c|You put it down. You said nothing. It was the bravest thing they'd ever seen.|town+6 a+3 did:BREAD >FRE2:2|You had seconds.|town-3 calm+4",
        "Teach the baker, with @|At four in the morning, on the ninth day, something cracked the right way. @ wept on it.|a+7 b+3 town+4 learn+3 did:BREAD",
        "Eat ~f|It goes with everything except this.|calm+2" } },
    { "FRE2","The baker's in love","Supper for two",WHENNEVER,0,0,
        "The baker listened, and it's perfect now, and it's because of @. There's a loaf on @'s step every day. This morning's was {shaped like a heart/still warm/shaped like @}. # is watching from across the road and eating {an onion/nothing}.", {
        "Tell @ to look down|@ stepped on it. Then @ understood.|a+3 calm+4 sa-20 did:HEARTLOAF",
        "Tell # that bread's bread|# went in, came out with a cake, and walked across the road with it.|ab+35 b+4 did:HEARTLOAF",NULL } },
    { "FRE3","A very slow protest","Strike",WHENFRENCH,0,0,
        "Everybody's in the road with chairs. They're against {the new tax/the new bridge/something. It'll come to them}. @ has brought a table. # has brought the good glasses. Nobody's gotten to work since Monday.", {
        "Bring a cheese|It went on for nine more days. They won, too. Nobody remembers what.|a+3 b+3 town+5 calm+7 did:CHAIRS >FRE4:4",
        "Try to get your wagon through|45t|They let you by, and passed you a glass.|town+1 calm+3|You're part of it now. You're holding a sign.|calm+4 town+2 did:CHAIRS",
        "Read the sign|It says \"NO\". It's well made.|calm+2" } },
    { "FRE4","The ~a's gone on too long","Harvest Dance",WHENNEVER,0,0,
        "The road's never been the same since the chairs, ~y years ago. Now it's once a year, with {a fiddle/two fiddles/a fiddle, spoons and a man who only stamps}. @ hasn't sat down since eight. It's sunup.", {
        "One more|60m|It was four more.|calm+12 a+3 town+3 learn+8 did:SUNUP|Your feet have left you.|calm+10 hurtyou+5 did:SUNUP",
        "Hold their coats|There's something in every pocket, and it's all cheese.|calm+6",NULL } },
    { "IRI1","A wake","A funeral",WHENIRISH,0,0,
        "@'s uncle has died, and they've got him {on the good table/sitting up/by the fire, he always liked it there}. There's ~k, a fiddle, and a lady nobody knows who cries for a living. # says he looks well.", {
        "Tell a story about him|55t|You never met him. By the end they were holding on to each other laughing, and it was all true enough.|town+4 a+6 calm+7 did:WAKE >IRI2:1|It was the wrong uncle. They loved it.|a+3 calm+6 did:WAKE >IRI2:1",
        "Sit by him a while|Somebody should. He was good company.|a+4 calm+6 did:WAKE >IRI2:1",
        "Bring $1 of ~k|You were in good time. They'd got down to four barrels.|pay a+4 town+2 did:WAKE >IRI2:1" } },
    { "IRI2","He sat up","The other side",WHENNEVER,0,0,
        "About two in the morning, @'s uncle {sneezed/asked who was singing/reached for a cup}. The fiddler went through the window. \"{I was only resting/Is that my good coat?/Who's the lady?}\" he said.", {
        "Give him a chair|He asked to hear what everybody'd said about him, again, slowly.|a+6 town+4 calm+8 did:SATUP",
        "Join the fiddler|The window was already open by then.|calm-3 did:SATUP",NULL } },
    { "IRI3","A stone nobody will move","Fence Dispute",WHENIRISH,0,0,
        "There's a big stone in @'s field, with a thorn tree on it. @ plows round it. # says that's {a waste of good dirt/very wise/not what @ said last night}. They've asked you, because you've got a chain and you don't believe in anything.", {
        "Pull it out|50f|It came right out, and there was a tiny shoe under it. You put it back so fast.|calm-8 a-2 did:STONEOUT >IRI4:1|The chain broke, and the mule won't look at you.|harvest-2 calm-3 >IRI4:1",
        "Leave milk by it|It was gone in the morning, and your barn had been swept.|harvest+4 calm+5 did:MILKSTONE",
        "Plow round it|You took your hat off too. It's just manners.|harvest+1 a+2" } },
    { "IRI4","Everything's going wrong","Haunted Barn",WHENNEVER,0,0,
        "Since the business with the stone {the milk's blue/all your left socks are gone/the hens only lay on their backs}. @ won't say \"I told you\". @ has written it down and handed it to you.", {
        "Say sorry to the stone|It took a while to find the words. The milk was white by supper.|calm+6 harvest+4 a+3 did:SORRYSTONE",
        "Leave it a pair of shoes|60e|You sewed them yourself, very small. There was dancing in the field that night, and nobody in it.|calm+10 harvest+6 learn+9 did:SORRYSTONE|They were two left ones. Somebody small laughed.|calm+3 harvest+1 did:SORRYSTONE",NULL } },
    { "POL1","The Pope's nose","The family picture",WHENPOLISH,0,0,
        "@ has a picture in the front room that {cries/smells of roses/turns to look at #}. There's a line to see it. # knelt down in front of it and got up owning up to {the goose/two gooses/something nobody'd asked about}.", {
        "Stand in the line|You weren't going to say anything. Then you were.|calm+10 a+2 did:PICTURE >POL2:3",
        "Look behind it|50t|There's a leak in the roof. You looked at everybody, and you put it back straight.|calm+4 a+3 did:PICTURE >POL2:3|There's a letter behind it, from @'s mother. You gave it to @.|a+7 did:PICTURE",
        "Say it's a leak|It got very quiet, and it was not the picture they were looking at.|town-4 a-5" } },
    { "POL2","They fixed the roof","church roof",WHENNEVER,0,0,
        "@ got a new roof, and the picture stopped. People still come. \"It's happy now,\" said {an old lady/#/a very small boy}. It's been ~y years. @ knows you knew.", {
        "Say nothing|@ squeezed your arm so hard it left a mark. There were dumplings on your step for a month.|a+8 calm+8 did:HAPPYNOW",
        "Say it looks happy|It does, though. Look at it.|a+4 town+2 did:HAPPYNOW",NULL } },
    { "POL3","A three-day wedding","The wedding",WHENPOLISH,0,0,
        "It's day {two/two and a half/four}. Somebody's marrying somebody. @ is asleep in the {hay/soup/bass fiddle}. They've run out of everything but dumplings, and they're not close to running out of those.", {
        "Dance with the bride, $1|You pin it on her. She looked like a tree in fall.|pay town+4 calm+8 did:THREEDAY",
        "Eat until they stop bringing it|40f|They stopped bringing it. An old man stood up and saluted you.|town+6 calm+7 did:DUMPLINGS|They have never stopped bringing it.|hurtyou+8 calm+7 did:THREEDAY",
        "Wake @|\"Is it Monday?\" said @. It was.|a+2" } },
    { "POL4","The brass band","Singing Worker",WHENPOLISH,1850,0,
        "@ has started a brass band. They've got {nine horns and no drum/four drums and a goose/one song}. They play it for weddings, funerals and #'s birthday. They play it slower for funerals.", {
        "Learn the big horn|55m|People cross the road to hear it, and not the other way.|learn+8 a+5 town+3 calm+5 did:BRASS|Your cow lay down in the road.|a+3 calm+3 did:BRASS",
        "Buy them a second song, $2|You could hear the first one coming through it.|pay a+4 town+3 did:BRASS",
        "Hum along|You'll never not know it now.|calm+3" } },
    { "NOR1","The smell from @'s cellar","Her cooking",WHENNORDIC,0,0,
        "It's a fish. It's been {in lye/in the ground/in there} since fall. @ says it's ready. # has come from across the county for it, with a fork. The dogs have left town.", {
        "Eat it|50c|It's like eating a cold ghost. You asked for more. Nobody's ever done that. They stood up.|town+5 a+6 did:LYEFISH >NOR2:3|You ate it and you're alive. That's two things.|hurtyou+8 a+4 did:LYEFISH >NOR2:3",
        "Hide it in your hat|Everybody can tell which hat.|calm-2 a+1",
        "Say you're full|\"Yes,\" said @. \"That's what I'd say too.\"|a+1" } },
    { "NOR2","The quiet contest","Not speaking",WHENNEVER,0,0,
        "@ and # have been sitting on the step together since {noon/Tuesday/it was a different step}. Neither has said a word. They're having a wonderful time. You've just sat down, and there's a rule, and you don't know what it is.", {
        "Say nothing|60t|At sundown @ said \"well.\" You nodded. You've never been closer to anybody.|a+7 b+5 calm+15 did:QUIET|You said \"nice evening.\" They both looked at you, very kindly, and went in.|calm+3",
        "Nod|It was a bit much, but they let it go.|calm+7 a+2 did:QUIET",NULL } },
    { "NOR3","Skis","Snowed In",WHENNORDIC,0,0,
        "@ has tied two boards to @'s feet and gone off down {the hill/the church roof/the hill, and straight through #'s washing}. \"~g!\" said @, going by. It's the fastest anybody here has ever gone on purpose.", {
        "Get two boards|50f|You went from the top of the hill to the middle of the store.|calm+12 town+2 did:SKIS >NOR4:1|You went from the top of the hill to the middle of the hill, in pieces.|hurtyou+25 calm+5 did:SKIS",
        "Hold the finish line|It broke, and so did #'s fence.|calm+4 a+2 did:SKIS >NOR4:1",
        "Go back in|The stove's nice.|calm+3" } },
    { "NOR4","The mail got through","Letter",WHENNEVER,0,0,
        "Nothing's moved in nine days. The snow's up to the windows. @ went out the upstairs window on the boards with {the mail/medicine for ~o/#'s letter to #'s sister} and hasn't been seen since.", {
        "Go out after @|55f|You met @ coming back with {a letter for everybody/a cheese/the answer}. @ said \"why are you out in this?\"|a+8 calm+4 near+6 town+3 did:SNOWMAIL|You're both lost. You found each other. It's a start. You got in at dawn.|a+6 hurtyou+15 near+4 did:SNOWMAIL",
        "Keep a lamp in the window|@ came in on that lamp.|a+6 near+4 did:SNOWMAIL",NULL } },
    { "ENG1","A matter of the queue","Somebody's mad at you",WHENENGLISH,0,0,
        "@ went ahead of # at the store. It was {an accident/only by a foot/on purpose, and with a smile}. # said \"after you\" in such a way that the store's been empty since.", {
        "Go to the back and start over|Everybody did. The whole line. It took an hour, and it was beautiful.|town+5 ab+15 did:QUEUE",
        "Say \"sorry\" for nobody in particular|55t|Everybody said \"sorry\" back. It went round the room twice and out the door.|town+4 ab+20 calm+3 did:QUEUE|You said it too loud.|town-1 >ENG2:1",
        "Buy your nails|You held them very quietly.|" } },
    { "ENG2","Tea","knock at the door",WHENNEVER,0,0,
        "You've been asked to tea at #'s, with @. It's {four o'clock/ten past, and nobody's mentioned it/raining indoors a little, and nobody's mentioned that either}. There's a cucumber in it somehow.", {
        "Mention the rain|It was like a dam going. They told you everything, back to the grandparents.|a+4 b+4 ab+30 calm+5 did:TEA",
        "Hold your finger out|50t|You passed. You don't know what, but you passed.|b+5 calm+3 did:TEA|You put somebody's eye out, nearly.|hurtyou+4 b+1 did:TEA",NULL } },
    { "ENG3","The Society for Improving the Town","A club",WHENENGLISH,0,0,
        "@ has formed a committee. It has met {eleven times/about when to meet/to choose a chair, and it was a nice one}. It would like to improve {the drains/the drinking/you}.", {
        "Join|There's a sub-committee now, and it's you.|a+4 town+2 calm-4 did:COMMITTEE >ENG4:2",
        "Dig the drain while they talk|It was done by supper. They've thanked themselves, in writing.|town+6 hurtyou+5 did:COMMITTEE",
        "Send your regrets|They've been noted.|a-1" } },
    { "ENG4","The committee has a report","mayor",WHENNEVER,0,0,
        "It's {ninety pages/nine pages and a map/very critical of page four}. @ will now read it aloud. There are two doors, and # is standing by one with a hand on the knob.", {
        "Clap early|55t|Everybody clapped. @ was so moved that @ sat down. Nobody has ever been so loved.|town+8 a+2 did:REPORT|\"I haven't started,\" said @.|a-2 town+1 did:REPORT",
        "Listen|Page forty's actually very good.|a+6 town+1 calm-3 did:REPORT",
        "Go with #|There were thirty of you out there under the tree.|b+4 calm+5" } },
    { "NAT1","@ laughed at your corn","New Crop: Pumpkins",WHENNATIVE,0,0,
        "@'s {grandmother/uncle/nephew, who's nine} came and looked at your field. \"You plant it {in lines/by itself/like it's a punishment},\" said @. It goes with beans and squash, all in one hill. They hold each other up.", {
        "Let @ show you|It looks like a mess. It's twice the corn.|harvest+9 a+7 learn+0 did:HILLS >NAT2:2",
        "Try one row|You kept walking out there to look at that row.|harvest+4 a+3 did:HILLS >NAT2:2",
        "Say you like lines|\"I can see that,\" said @.|a-1" } },
    { "NAT2","@'s family wants you to come","Supper for two",WHENNEVER,0,0,
        "There's a feast at @'s. You're the only one there who {doesn't know when to stand/brought a pie/is burning, a little, on the neck}. An old woman says something, and everybody falls over laughing. @ won't tell you what.", {
        "Laugh too|She patted your face. You've got a name there now. @ won't tell you what that means either.|a+8 calm+12 did:NEWNAME",
        "Give her the pie|She ate it, looked at you, and sent you home with food for a week. You've been outdone.|a+6 calm+8 harvest+2 did:NEWNAME",
        "Ask @ until @ tells you|\"She says you've got a good heart and somebody should do something about the hat.\"|a+7 calm+8 did:NEWNAME" } },
    { "NAT3","A line on a map","Treaty",WHENNATIVE,1800,1880,
        "A man with a brass thing on legs is drawing a line through {the middle of @'s place/a graveyard/the creek, longways}. @'s family has been there since before there were lines. He says it's only a line.", {
        "Move his pegs at night|55f|He's been out there a month. He's starting to think it's him. He wrote \"swamp\" on it in the end, and went home.|a+9 did:PEGS >NAT4:4|He had a spare set.|a+4 did:LINE",
        "Go with @ to the land office|45t|You'd brought the treaty with you. It's a hard thing to read out loud to the people who wrote it. They left the line where it was.|a+9 town+1 did:PEGS >NAT4:4|They were very polite. The line stayed.|a+5 calm-8 did:LINE",
        "Stay out of it|There's a fence there now. @ doesn't come by anymore.|a-10 calm-6 did:LINE" } },
    { "NAT4","Still there","Christmas",WHENNEVER,0,0,
        "It's ~y years since the man with the pegs. The map still says \"swamp\". @'s kids are {swimming in the swamp/growing corn in it/selling tickets to somebody who's come to look for it}.", {
        "Ask to buy some swamp|\"Not for sale,\" said @, and gave you a squash the size of a dog.|a+5 harvest+3 calm+9 did:SWAMP",
        "Wave|They all waved, all the way back to the old woman.|a+4 calm+10 did:SWAMP",NULL } },
    { "MAY1","The mayor has an idea","mayor",WHENMAYOR,0,0,
        "@ is the mayor and wants {a flag/a bigger hill/a motto} for the town. It's going to a vote. So far for the flag there's a ~n, #'s face, and a plain one from people who'd like to go home.", {
        "Vote ~n|It's up there now. In a wind, it looks like it's running.|town+3 a+2 calm+3 did:FLAG >MAY2:3",
        "Vote #|# hasn't come out since.|b-3 calm+5 did:FACEFLAG >MAY2:3",
        "Vote plain|It won. It got muddy, and now it looks like a ~n.|town+1 did:FLAG" } },
    { "MAY2","Somebody's stolen the election","The money vote",WHENNEVER,0,0,
        "@'s up again. The box had {more votes than people/a ham in it/forty votes in #'s writing, and all for #}. Everybody's in the hall, and somebody's brought eggs.", {
        "Count again, out loud|55k|It took till midnight. @ won by one, and it was the ham.|town+5 a+3 did:HAMVOTE|You lost count at ninety, and everybody groaned.|town-1 calm-2 did:HAMVOTE",
        "Vote with your feet|Everybody for @ on this side, everybody for # on that. You could see it then. Nobody argued.|town+6 did:FEETVOTE",
        "Take an egg|They were good eggs. It'd have been a waste.|calm+2" } },
    { "MAY3","A road through somebody's kitchen","A road to the next",WHENMAYOR,0,0,
        "@ wants a straight road to ~o. It goes through {#'s kitchen/#'s kitchen and out by the stove/a hill, two ponds and #}. # says it can go round like everybody else does.", {
        "Bend the road|It's got a bend in it now. It's called #'s Elbow, and people come to see it.|b+7 town+2 near+3 did:ELBOW",
        "Move the kitchen|50w|Sixty people picked it up. # didn't stop cooking.|b+4 a+4 town+6 near+6 did:KITCHEN|They dropped it. It's a two-room kitchen now.|b-3 a+1 hurtb+20 did:KITCHEN",
        "Leave the road as it is|It's still mud, but it's old mud.|a-1" } },
    { "EDT1","The paper got it wrong","The newspaper came",WHENEDITOR,0,0,
        "@ printed that you {died/married a goat, it was meant to say \"bought\"/won something}. There've been flowers. There's a woman on your step in black, and you've never seen her before.", {
        "Ask her in|\"He was the love of my life,\" she said. You let her tell it. It was a lovely life.|calm+8 did:WRONGPAPER",
        "Go and see @|50t|@ printed that you were alive, on page one. It's a slow week.|a+2 town+3 did:WRONGPAPER|@ said it's cheaper to leave it.|a-2 did:WRONGPAPER",
        "Keep the flowers|They were good flowers.|calm+4 mood+3 did:WRONGPAPER" } },
    { "EDT2","@ has a story and nobody'll like it","The newspaper came",WHENEDITOR,0,0,
        "@ has found out {where the school money went/what's under the church/who really won the county fair}. It's #. @ has the type set, and is looking at the big handle on the press.", {
        "Pull it|The whole town knew by noon. # has gone to stay with a sister. The money came back in a sack.|a+7 b-8 town+3 sb+30 did:PRINTED >EDT3:2",
        "Go and ask # first|60t|# told it, all of it, and @ wrote it that way. It was worse, and it was better.|a+4 b+4 town+5 did:PRINTED2|# asked how much it'd cost to print something else.|b-2 >EDT3:1",
        "Say it can wait|@ let go of the handle.|a-4 b+2 did:NOTPRINTED" } },
    { "EDT3","Somebody broke the press","Tractor Trouble",WHENNEVER,0,0,
        "There's {a hammer in it/porridge in it/letters all over the road, and children eating them}. @ says it was #. # says it was a sad day for everybody, and has porridge on both sleeves.", {
        "Help pick up the letters|There was a paper on Friday, with no E's in it. It sold out.|a+7 town+4 cash+4 did:NOLETTERE",
        "Put in $8|It's a better press. It does pictures. It did #'s sleeves.|pay a+9 town+3 cash+3 did:NOLETTERE",
        "Read last week's again|It holds up.|" } },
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
        "@ the undertaker looked at you for a bit too long, and wrote something down. \"Just {in case/looking/keeping busy},\" said @. # had one made early and keeps {potatoes/bees/guests} in it.", {
        "Order one, $3|It's very comfortable. You've been out there with a book.|pay a+5 calm+6 did:COFFIN >UND2:3",
        "Measure @ back|@ had never been measured. @ went quite pale, and bought you a drink.|a+4 calm+4 >UND2:3",
        "Stand up very straight|\"Hm,\" said @, and rubbed a bit out.|calm-3" } },
    { "UND2","Too many, all at once","The Flu",WHENNEVER,0,0,
        "It's a bad winter. @ can't keep up. @ is {out of wood/asleep on one/apologizing to them}. # is digging and nobody asked #. The ground's like iron.", {
        "Dig|You dug next to # for four days. Neither of you said a thing. There was a thing said, though.|b+8 a+6 town+5 hurtyou+8 calm-4 did:DUG",
        "Give @ your lumber|You'll build the shed next year. Nobody'll ask where it went.|a+9 town+4 harvest-2 did:DUG",
        "Stay in with the door shut|It's what the doctor said.|calm-4" } },
    { "HIST1","They're still arguing about it","What people say",WHENHISTORY,0,0,
        "@ and # are at it again, over something in the town books. ~d \"That's not how it was,\" said @. \"{I was there/My mother was there/Nobody was there, that's how we know}.\"", {
        "Look it up|60t|It's right there in ink. @ wants to know who wrote it.|ab+15 town+2 >HIST2:2|The page has jam on it.|ab-10 >HIST2:2",
        "Say they're both right|They both turned on you. It's the closest they've been in years.|ab+25 calm-2",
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
        "Say let it go|@ looked grateful.|a+3" } },
    { "HIST4","A stranger's asking","Mysterious Stranger",WHENHISTORY,0,0,
        "There's a stranger at the store with {a notebook/a photograph/a gun, but it's a very old gun}, asking about one thing. ~d Everybody suddenly has somewhere to be. \"It was my {father/mother/brother},\" said the stranger.", {
        "Tell it all|The stranger listened, thanked you, and closed the notebook. \"I had it worse,\" said the stranger.|calm+8 town+1 did:TOLDALL",
        "Send the stranger to @|@ hadn't slept right in years. @ slept that night.|a+5 sa-30 did:TOLDALL",
        "Have somewhere to be|You and everybody else, behind the church.|calm-5" } },
    { "BRO1","Everything must go","A shop went broke",WHENDEED+DEEDBROKE,0,0,
        "@ is selling what's left of %. It's {string/a hundred left gloves/the shelves the things were on}. @ made a sign, and then sold the sign. # is buying it all for nothing, whistling.", {
        "Pay what it's worth, $4|# stopped whistling.|pay a+7 cash+4 b-1 did:MUSTGO >BRO2:2",
        "Bid against #|50k|It went up to something decent. You've got a hundred left gloves.|cash+5 a+4 b-2 did:MUSTGO >BRO2:2|You've got two hundred gloves, and they're all left.|money-4 cash+5 a+4 calm+2 did:MUSTGO",
        "Hold @'s hat|Somebody has to, at a time like that.|a+2 >BRO2:2" } },
    { "BRO2","@ is telling people it was the bank","Bank Panic",WHENNEVER,0,0,
        "It's been ~y years since the shop. @ tells everybody it was {the bank/the railroad/#}. Today @ told it to a man who turned out to work for {the bank/the railroad/#}.", {
        "Get between them|50f|You took it on the ear. They both said sorry to your ear.|a+4 hurtyou+8 ab+10 did:EAR|You took it on both.|a+3 hurtyou+18 did:EAR",
        "Say it was all of us|It went very quiet. It was, a bit. People went and bought things.|town+5 a+4 cash+3 calm+3 did:EAR",
        "Leave quietly|It went past your head and out the window.|" } },
    { "BRN1","Who lit it","Jury duty",WHENDEED+DEEDBURNED,0,0,
        "@'s place burned, and people have started saying it out loud. # was {seen/seen with a lamp/heard to say \"good\"}. There's nobody more helpful than # today, and that's what's bothering you.", {
        "Ask # straight|55t|\"I knocked the lamp,\" said #. \"I was only in there to {leave a pie/say sorry/steal a hat}.\" # told @ that night.|ab+20 b+2 did:WHOLIT|\"Good,\" said #. \"I mean, good question.\"|b-3 >BRN2:1",
        "Help build @ another|It's got a door on every side now. @ insisted.|a+7 town+3 fix did:FOURDOORS",
        "Say lamps fall over|They do.|calm-2 >BRN2:2" } },
    { "BRN2","It's in the ashes","Fire in town",WHENNEVER,0,0,
        "@ found something in the ashes: {a belt buckle with an initial/a tin box, with everything in it still good/a button that isn't @'s}. @ turned it over and over, and then looked straight across the street at #.", {
        "Stand next to #|\"It isn't mine,\" said #, and it wasn't. It was the ~n's.|b+6 ab+15 did:BUCKLE",
        "Walk @ home|@ threw it in the river. \"I'd rather not know,\" said @.|a+6 sa-15 did:BUCKLE",
        "Say what's that|# ran. It's hard to explain, after you've run.|ab-40 feud town+1 did:BUCKLE" } },
    { "JAI1","Letters from inside","Letter",WHENDEED+DEEDJAILED,0,0,
        "@ is in jail, and there've been letters. They're {to everybody/about the food/in rhyme}. # won't open them. # has them in a drawer, in order.", {
        "Open one for #|It just said \"How's the window? I never fixed the window.\"|ab+30 b+3 did:WINDOW >JAI2:3",
        "Fix #'s window|# stood there touching the frame. # opened them all that night.|b+6 ab+25 did:WINDOW",
        "Put it back in the drawer|It's a neat drawer.|calm-2" } },
    { "JAI2","@ is out","Home for good",WHENNEVER,0,0,
        "@ got off the wagon with {a paper bag/a new way of standing/a bird in a cage}. It's been ~y years. Nobody's come out, but you can see them behind the curtains.", {
        "Walk the whole street next to @|You talked about the weather the whole way. By the end there were four of you.|a+10 town-1 calm+8 cash+3 did:THESTREET",
        "Yell \"@'s back\"|Doors opened. First one, and then all of them.|a+7 town+2 did:THESTREET",
        "Move your own curtain|@ saw it move.|a-3 calm-4" } },
    { "MUS1","The mustache has rivals","What people say",WHENDEED+DEEDMUSTACHE,0,0,
        "@'s mustache won, and # has been {growing one in secret/using lard on it/seen behind the barn with a small comb}. # says a real one curls {up/down/twice}.", {
        "Lend # your comb|# is up to the ears with it. @ was seen measuring.|b+4 calm+3 did:MUSTWAR >MUS2:1",
        "Tell @|@ sleeps in a net now.|a+3 >MUS2:1",
        "Shave|You feel like you've resigned from something.|calm+2" } },
    { "MUS2","Somebody cut it off","Somebody's mad at you",WHENNEVER,0,0,
        "@ woke up with half a mustache. There's {a pair of scissors on the sill/hair on the ~n/a note that says \"HA\", in lard}. # has never looked so sorry, or stood so far away.", {
        "Cut the other half off|@ looked like a peeled egg. @ looked ten years younger. They're dancing with @ now.|a+5 calm+4 town+2 did:HALFMUST",
        "Say half's the fashion|50t|There were six halves in church on Sunday.|a+6 town+5 calm+5 did:HALFMUST|@ found a mirror.|a-3 ab-20 did:HALFMUST",
        "Laugh|You had to lie down in the road.|calm+9 a-4" } },
    { "FEA1","The holiday's getting bigger","A town holiday",WHENDEED+DEEDFEAST,0,0,
        "@'s holiday has {a parade/two parades, and they met/a queen, and it's the ~n} now. People come from ~o. Nobody remembers what it's for, except @, and @ keeps trying to say so into a tuba.", {
        "Pay for the tuba to stop, $1|@ said it, all of it, in the quiet. People had wet eyes. Then the tuba started again.|pay a+6 town+4 calm+4 did:HOLIDAY",
        "Be the back of the horse|60f|Nobody knew it was you. It's the best you've ever been at anything.|town+4 calm+9 did:HOLIDAY|You came apart in front of the church.|town+3 hurtyou+5 calm+5 did:HOLIDAY",
        "Watch|It went by twice. It'd got lost.|calm+5" } },
    { "SON1","They won't stop singing it","A song at the store",WHENDEED+DEEDSONG,0,0,
        "@'s song's everywhere. {The kids sing it wrong/The ~n sings it/It's at funerals}. # says the second verse is about #, and wants it taken out. The second verse is definitely about #.", {
        "Change a word|55m|It's about \"a man named Mum\" now. Everybody knows.|b+4 a+1 learn+8 did:VERSE2|It scans worse, and it's ruder.|b-3 calm+4 did:VERSE2",
        "Sing it louder|# joined in, at the end. It's catchy.|town+3 ab+10 calm+5 did:VERSE2",
        "Put wool in your ears|You can still feel it.|calm+3" } },
    { "SLA1","What to do with the head","A thing with a name",WHENDEED+DEEDSLAIN,0,0,
        "@ got the beast, and now there's a head, and it's {in the tavern/in the church, by mistake/winking}. The kids charge each other to touch it. @ hasn't been outside since. \"It {looked at me/said something/had a family},\" said @.", {
        "Bury it, with @|You both took your hats off. @ slept that night.|a+8 sa-30 calm+5 did:HEAD",
        "Buy @ a ~k, $1|\"To the beast,\" said @, and drank it slow.|pay a+5 sa-15 did:HEAD",
        "Touch it|It's warm. It shouldn't be warm.|calm-6 >SLA2:1" } },
    { "SLA2","It wasn't the only one","Where it lives",WHENNEVER,0,0,
        "There was {a bigger footprint by the pump/something breathing at the tavern window, looking in at the head/a howl, and it went on for an hour}. @ has started taking the head down. Quietly. Quickly.", {
        "Carry it back out there with @|50f|You put it down at ~l and walked backwards for a mile. In the morning it was gone, and so were they.|a+7 calm+9 did:GAVEBACK|Something walked with you the whole way, on the other side of the hedge.|a+6 calm-8 beast did:GAVEBACK",
        "Nail the window shut|It's a good window. It's a big sound, though.|beast calm-6",NULL } },
    { "CLU1","The club wants a building","A club",WHENDEED+DEEDCLUB,0,0,
        "@'s club has {outgrown the table/been asked to leave the church/broken the bench}. They want to build a hall. # says they'll be in there all night. That's the idea, says @.", {
        "Give them your old barn|It's got a sign on it. It says NO, and then smaller, KNOCK.|a+7 calm+3 did:HALL",
        "Build with them|60w|It's up. It's got a secret door and everybody knows where it is.|a+5 town+3 learn+2 did:HALL|It's up. It's got a secret lean.|a+4 did:HALL",
        "Say not next to me|They built it next to you.|a-2 calm-3 did:HALL" } },
    { "NCH1","The first day in the new church","church roof",WHENDEED+DEEDNEWCHURCH,0,0,
        "@ has a real steeple now, and today somebody has to {go up and hang the bell/ring it for the first time/tell @ that it's crooked}. Everybody's looking at their shoes. # pointed at you. # was looking at #'s shoes too, but # was pointing.", {
        "Go up|55w|You can see the whole of your own life from up there. You hung the bell, and hit it once.|calm+12 a+7 town+5 did:STEEPLE1|You're on the weathercock. It took four of them and a mattress.|hurtyou+15 a+4 town+4 did:STEEPLE1",
        "Hold the rope|It's the most important rope there is, they said. There were nine people on it.|a+4 town+2 did:STEEPLE1",
        "Look at your shoes|They could use a brush.|" } },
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
        "{There's a cough in the empty chair/The pipe's warm/The clock stops at the same minute every night} at the old place. @ has just moved in, and would like to know who has been {making the bed/moving the salt/laughing}.", {
        "Sit up with @|60t|About midnight you both said \"~g\" at once, to the chair. It creaked. It was a nice creak.|a+6 calm+8 did:CHAIRCREAK|You both ran. You met at the gate.|a+4 calm-4 did:CHAIRCREAK",
        "Say leave the salt where it was|It stopped. It was just the salt.|a+4 did:CHAIRCREAK",NULL } },
    { "FND1","What was in the mud","The heirloom",WHENDEED+DEEDFOUND,0,0,
        "@ found a thing by the river, and now # says it was #'s grandfather's. # {has a drawing of it/can say what's written on the bottom/cried before @ even took it out}. @ really likes it.", {
        "Look at the bottom|It says #'s name. All of it. @ handed it over without a word, and went and looked in the mud again.|ab+20 b+5 a+2 did:MUDFIND",
        "Say take turns|60t|It goes back and forth on Sundays. They have supper when it does.|ab+40 a+4 b+4 did:MUDFIND|They both looked at you like you'd asked them to cut it in half.|ab-10",
        "Go and look in the mud too|You found a boot, and it's a good one. It's #'s grandfather's.|b+3 calm+4" } }
};
/* End comma spacing override */

#endif
