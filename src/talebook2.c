#ifndef TALEBOOK2
#define TALEBOOK2

/* stories, see tales.c for how to read one */
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_step tale_book2[]={
    { "COURT1","@ has it bad","Supper for two",WHENSINGLES,0,0,
        "@ has walked past #'s house {nine times today/with flowers, then without flowers/backwards, once}. # has noticed. The whole street's noticed.", {
        "Push @ through the gate|@ said \"~g\" and then \"fence\" and then left.|a+2 ab+15 >COURT2:1",
        "Tell # to come out|\"I'm letting it go on a while,\" said #. \"It's nice.\"|b+2 ab+20 >COURT2:1",
        "Take @ fishing|@ caught nothing and said #'s name to a bucket.|a+3 calm+4 >COURT3:1" } },
    { "COURT2","What do you say to somebody","Letter",WHENNEVER,0,0,
        "@ wants to write # a letter and has got as far as {\"Dear\"/#'s name, nine ways/a drawing of a duck}. You can spell.", {
        "Write it for @|55t|# read it out loud to the whole store.|ab+40 a+4 >COURT4:1|You wrote \"udder\" where you meant \"other\". # kept it anyway.|ab+15 a+1 >COURT4:1",
        "Send the duck|# has it over the bed.|ab+35 a+3 did:DUCK >COURT4:1",
        "Tell @ to just talk|They talked about weather for two hours. Both say it was wonderful.|ab+25 >COURT4:1" } },
    { "COURT3","Somebody else is at the gate","The duel",WHENNEVER,0,0,
        "There's a {drummer/man who sells mirrors/very tall person} from ~o at #'s gate with better flowers. @ is behind a tree, and it's not a wide tree.", {
        "Tell @ about your own first love|@ felt a lot better after that, and went over there.|a+4 ab+20 >COURT4:1",
        "Send the stranger the wrong way home|60t|He walked into the river, and didn't come back. @ went over with flowers.|near-3 a+4 ab+20 >COURT4:1|He asked you in to hear a song.|ab-20 >COURT5:1",
        "Leave it alone|The stranger stayed for supper at #'s.|ab-10 >COURT5:1" } },
    { "COURT4","They want to get married","The wedding",WHENNEVER,0,0,
        "@ and # are getting married{, and the ~n's invited/ on the hottest day of the year/ in the barn, because of the bats in the church}. They'd like you to {hold the ring/say something/bring the ~f}.", {
        "Bring $4 of everything|There's a song about how much there was.|pay a+6 b+6 wed town+2 >COURT6:4",
        "Dance the ~a|50f|People got up on chairs to see it.|wed town+3 calm+8 >COURT6:4|You took out a table, two cousins and a bowl.|wed hurtyou+15 town+1 calm+5 >COURT6:4",
        "Cry a little|You weren't first and you weren't last.|wed a+2 b+2 calm+4 >COURT6:4" } },
    { "COURT5","# said no","Letter",WHENNEVER,0,0,
        "# said no to @. It was very kind and it took {two minutes/a whole afternoon, with cake/one word}. @ has started {building a boat/growing a mustache at it/chopping wood, and there's a lot of wood}.", {
        "Buy some wood, $3|@ sold you all of it. You'll be warm until you're old.|pay a+4 cash+4 sa-15 did:SAIDNO",
        "Sit with @|You didn't say anything for an hour. It was the right thing to say.|a+7 sa-20 did:SAIDNO >COURT7:4",
        "Tell @ there's others|\"I know,\" said @. \"I've met them.\"|sa+5 did:SAIDNO" } },
    { "COURT6","A few years in","Baby",WHENNEVER,0,0,
        "It's ~y years since the wedding. @ and # {finish each other's soup/fight about the window/still walk past each other's own gate, for fun}.", {
        "Bring them a ~t|They already have one. Now they each have one.|a+3 b+3 ab+20 did:STILL",
        "Ask how it is|\"Well,\" they said, at the same time, and then laughed so long you went home.|ab+20 calm+4 did:STILL",NULL } },
    { "COURT7","# changed #'s mind","knock at the door",WHENNEVER,0,0,
        "It's been ~y years since # said no. # came to see you. \"Is @ still {chopping/building that boat/around}?\" said #, looking at the wood.", {
        "Point|@ dropped the axe and it's still where it fell.|ab+60 wed did:CHANGEDMIND",
        "Say \"ask @\"|It took two weeks, and then one minute.|ab+50 wed did:CHANGEDMIND",NULL } },
    { "MARR1","@ and # aren't talking","Not speaking",WHENCOUPLE,0,0,
        "@ and # have been married a long time and haven't said a word since {the business with the gravy/Tuesday/#'s mother said what she said}. They pass notes. Sometimes the notes go through you.", {
        "Read the notes|They're mostly about gravy. The last one just says \"well?\"|ab+10 >MARR2:1",
        "Change one|55t|You wrote \"sorry\" on both. It worked for nearly a day before they compared.|ab+40 a+2 b+2 did:NOTES|They know each other's writing. They know yours now.|a-3 b-3 >MARR2:1",
        "Stop carrying their notes|They tied the notes to the ~n.|ab-10 >MARR2:1" } },
    { "MARR2","@ is sleeping in the barn","Haunted Barn",WHENNEVER,0,0,
        "@ has moved into the barn with {a lamp/a rug and a lamp/all the pictures}. # has started putting supper on the fence post. @ has started putting the plate back washed.", {
        "Tell # the barn's cold|It isn't. # went out there with a quilt and hasn't come back in.|ab+45 b+3 did:BARNLOVE",
        "Tell @ to go in|@ got as far as the step and sat there. # sat there too.|ab+30 a+3 did:BARNLOVE",
        "Leave it|The barn's getting nice. There's curtains.|>MARR3:1" } },
    { "MARR3","It isn't getting better","Not speaking",WHENNEVER,0,0,
        "@ has been sleeping in the barn a long time now, and it isn't getting better with #. There's a letter from {a lawyer/#'s mother}. @ asks what you'd do.", {
        "Tell @ to fight for it|50t|@ stood in the yard and said sorry, loud, with the whole road listening. # came out and took @ home.|ab+60 a+4 did:YARD|# shut the window. They've split up.|ab-20 part",
        "Tell @ it's over|They've split up. It's quieter now, and nobody likes it.|part a+2 sa+10",
        "Make @ some ~k and just listen|@ talked till dark, and went back to the barn.|a+1" } },
    { "KID1","@'s kid","Mischief",WHENPARENT,0,0,
        "# has {painted the ~n/sold @'s hat to @/been up a tree since breakfast with a list of demands}. @ says # is your problem because it's your {tree/~n/turn}.", {
        "Talk to #|\"I want to be {a pirate/a doctor/left alone},\" said #. It's hard to argue.|b+5 >KID2:4",
        "Laugh|You shouldn't have. There's three of them up there now.|b+4 a-2 calm+4 >KID2:4",
        "Get @|@ and # have the same look. You had to turn around.|a+2 >KID2:4" } },
    { "KID2","# wants to leave","Letter",WHENNEVER,0,0,
        "You remember #, from ~y years ago, with the tree. # is grown, or thinks so, and has {a bag/half a boat/a letter from ~o}. @ doesn't know yet. You're the one who's been told.", {
        "Give # $5 for the road|# looked back at the bend. They always do.|pay b+8 a-3 did:ROAD >KID3:5",
        "Tell @|There was a big noise and then a small one. # stayed.|a+4 b-6 did:STAYED",
        "Say sleep on it|# slept on it for a year.|b+3 did:STAYED" } },
    { "KID3","A letter from #","Letter",WHENNEVER,0,0,
        "\"~g,\" it says. \"I'm {a cook on a riverboat/not in jail anymore/married, twice}. Tell @ I still have the hat.\" There's money in it, for you, with a little drawing of a tree.", {
        "Read it to @|@ made you read it four times and then took it.|a+7 money+7 b+3 did:HATLETTER",
        "Write back|50t|You got one every month after that. @ comes over for them.|a+6 b+5 calm+6 did:HATLETTER|You wrote about the weather for a page. It meant the same thing.|b+2",NULL } },
    { "PREACH1","Sunday went long","The new preacher",WHENPREACHER,0,0,
        "@ has been preaching for {four hours/two days, with a break}, and nobody's allowed to leave. Half the church is asleep. You could end this.", {
        "Stay awake to the end|50t|You even asked a question at the end. Everybody hates you, but @ is thrilled.|a+6 town-1 >PREACH2:1|You fell asleep on the person next to you, and snored.|a-1 >PREACH2:1",
        "Drop a ~t on the floor|It sounded like a bell. Everybody stood up and went home.|town+4 a-3 did:LONGSUNDAY >PREACH2:2",
        "Go to sleep|You haven't slept so well in years.|calm+8" } },
    { "PREACH2","@ lost it","Hat in hand",WHENNEVER,0,0,
        "@ the preacher came to your house at night. \"I don't know if I believe {any of it/the part with the whale/that anybody's listening},\" said @, and sat down on your step.", {
        "Sit and listen|@ talked until it was light, and felt better.|a+8 sa-25 >PREACH3:2",
        "Say nobody believes the whale part|@ laughed so hard the chickens got up.|a+6 sa-15 did:WHALE",
        "Tell #|By noon it was all over town.|a-9 town-1 did:WHALETOLD >PREACH4:1" } },
    { "PREACH3","The short sermon","The new preacher",WHENNEVER,0,0,
        "@ got up on Sunday, looked at everybody, said \"{Be decent. That's it/I don't know either/Go home and fix your fences},\" and sat down. It's the best one there's ever been.", {
        "Shake @'s hand|You were ninth in line.|a+4 town+1 did:SHORTONE",
        "Go fix your fence|Everybody did. The whole county looks better.|harvest+3 town+2 did:SHORTONE",NULL } },
    { "PREACH4","The church voted","mayor",WHENNEVER,0,0,
        "@ told you a secret about not believing, and it got out. Now the church is deciding whether to keep @ as preacher. It's a tie. # decides, and is looking at you.", {
        "Nod yes|# nodded too. @ stays.|a+7 did:KEPT",
        "Shake your head no|# said no too. @ packed one bag and thanked everybody by name.|a-8 quitchurch did:VOTEDOUT",
        "Say the roof needs fixing first|They argued about the roof all day and forgot about @. @ stays.|did:KEPT" } },
    { "TWO1","Both bells","The bell is gone",WHENCHURCHES,0,0,
        "There are two churches and they both ring at {nine/nine, and then nine again/whenever the other one does}. @ has bought a bigger bell. # has bought {a bigger bell/a cannon, for holidays/earplugs, and a bigger bell}.", {
        "Tell them to take turns|50t|Nine and half past. It took a treaty.|ab+25 town+4 did:BELLS|They're taking turns yelling.|ab-15 >TWO2:1",
        "Pick the prettier one|Half the town's thrilled with you.|a+3 b-3 >TWO2:1",
        "Get up at eight|You heard birds. Nobody'd told you.|calm+5 >TWO2:2" } },
    { "TWO2","Somebody went to the wrong church","What people say",WHENNEVER,0,0,
        "~i's cousin sat down in #'s church by mistake and {liked it/knew all the songs/won the raffle}. @ says it's stealing. # says it was a very good raffle.", {
        "Have a picnic with both, $5|It turns out they both think their own potato salad's the best, and that's all it ever was.|pay ab+35 town+6 did:PICNIC >TWO3:4",
        "Suggest they debate|They picked a subject: everything. It's in the third day.|ab-10 town+2 calm-3 did:DEBATE >TWO3:3",
        "Ask about the raffle|It was a ~t.|b+2" } },
    { "TWO3","One roof for both","Barn Raising",WHENNEVER,0,0,
        "It snowed in @'s church, inside. # sent word that there's room. \"On the left,\" said the note. It's been ~y years since the bells.", {
        "Go and sit in the middle|Somebody has to. By spring there were a lot of people in the middle.|ab+40 town+5 did:ONEROOF",
        "Help fix @'s roof, $6|@ rang the bell at nine. # rang back, softer.|pay a+7 b+3 town+3 did:ONEROOF",NULL } },
    { "MIX1","A wedding with two churches","The wedding",WHENCHURCHES,0,1910,
        "{A girl from @'s church/A boy from @'s church/@'s own nephew} wants to marry somebody from #'s. Both mothers have taken to bed. Both preachers have taken to standing in the road.", {
        "Offer your barn|There were two preachers, two cakes and one ~n, which ate both cakes.|town+5 ab+10 a+2 b+2 did:MIXED >MIX2:6",
        "Tell them to run off|They left a note. It said \"~b.\"|town-2 a-3 b-3 did:RANOFF >MIX2:6",
        "Say you're busy that day|You don't know what day it is.|" } },
    { "MIX2","They've had a baby","Baby",WHENNEVER,0,0,
        "The couple from the two churches has a baby. @ wants to {pour water on it/dunk it/say a few words over it, about an hour's worth}. So does #. The baby has gone to sleep on #'s hat.", {
        "Do it twice|It'll never catch anything.|ab+30 town+3 did:TWICE",
        "Ask the baby|It sneezed. Both of them took it as a yes.|ab+20 calm+4 did:TWICE",NULL } },
    { "CONV1","The good chairs","The new preacher",WHENCHURCHES,1800,0,
        "There are two churches here. People have started leaving @'s church for #'s, because #'s has softer chairs. @ is hurt about it.", {
        "Help build better chairs, $4|People come early to sit in them.|pay a+6 town+2 did:CHAIRWAR >CONV2:3",
        "Say #'s has better singing|@ sang for you. That's the problem, all right.|a-1 >CONV2:2",
        "Go and try a chair at #'s|It really is a good chair.|a+1" } },
    { "CONV2","The Great Chair Business","The Oil Man Is Back",WHENNEVER,0,0,
        "@ and # have both been buying softer and softer chairs, so people will come to their church. Now it's so comfortable that everybody sleeps through both sermons.", {
        "Say so, out loud, in church|People laughed, and then they thought about it. Both churches went back to hard benches.|ab+20 town+2 did:HARDBENCH",
        "Enjoy it|You haven't slept this well in years.|calm+7",NULL } },
    { "OLD1","@ has a list","The old man's pipe",WHENOLD,0,0,
        "@ is {seventy-something/older than the road/not sure}, and has a list of things to do before dying. It says {see the ocean/hit #/eat a whole cake alone/find out what's in the well}. Two are crossed off already.", {
        "Help with one|60f|You won't say which. # is wearing a hat over it.|a+8 calm+5 did:LIST >OLD2:3|You got as far as the crossroads and had a very nice lunch.|a+6 did:LIST >OLD2:2",
        "Buy the cake, $1|@ shared it. \"Not the point,\" said @, \"but you looked hungry.\"|pay a+5 did:LIST >OLD2:3",
        "Ask what's crossed off|\"You,\" said @.|a+2 >OLD2:3" } },
    { "OLD2","There's one left on @'s list","The will",WHENNEVER,0,0,
        "@ has one thing left on the list, and won't do it. \"What do I do after?\" said @. It just says \"{Say it to #/Go home/Forgive my brother}.\"", {
        "Write two more on it|You got to eleven. @ is furious and looks ten years younger.|a+8 sa-30 did:LISTLONG",
        "Go along with @|You waited outside. It took a minute, and it took the whole life before it.|a+9 ab+40 did:LISTDONE >OLD3:2",
        "Leave it on there|It's good to have something.|a+3" } },
    { "OLD3","What @ left you","The will",WHENNEVER,0,0,
        "@ gave you a box and said not to open it until \"you'll know\". It's {ticking/warm/tied with a very good knot}.", {
        "Open it|It's the list. It's blank, except your name at the top.|calm+10 a+3 did:BLANKLIST",
        "Wait|You put it on the shelf. You look at it most days.|calm+6 did:BLANKLIST",NULL } },
    { "WIDOW1","# has been bringing @ soup","Her cooking",WHENSINGLES,0,0,
        "@ hasn't been the same lately. # has brought soup {every day for a month/in a bucket/and stays while it's eaten}. The soup's terrible. @ has gained ten pounds.", {
        "Tell # it's terrible|\"I know,\" said #. \"@ laughs at it.\"|b+3 ab+20 >WIDOW2:1",
        "Bring a better soup, $1|@ was polite about it and waited for the other one.|pay a+1 ab+10 >WIDOW2:1",
        "Try the soup|Oh no.|hurtyou+10 >WIDOW2:1" } },
    { "WIDOW2","The soup stopped","Snowed In",WHENNEVER,0,0,
        "No soup came this week. @ is at the window. # is at home, {in bed/writing down what went wrong with the soup/thinking @ was only being nice}.", {
        "Tell @ to make the soup|@ walked over there with it. It was worse.|ab+50 wed did:SOUP",
        "Tell # that @'s at the window|# ran. It's not easy, with soup.|ab+45 b+3 wed did:SOUP",
        "Have some quiet|You can smell your own kitchen again.|calm+3" } },
    { "TWINS1","# looks just like @","The family picture",WHENANY,0,0,
        "A traveler asked @ and # if they were {brothers/sisters/the same person}. They aren't related. They've never liked each other. They had to go and look in the horse trough, side by side.", {
        "Say you don't see it|You saw it. Everybody sees it now.|>TWINS2:2",
        "Look in the church book|60t|Same grandfather. He got around. He sold brushes.|ab+30 did:BRUSHES >TWINS2:3|The page is torn out, and it was torn a long time ago.|did:TORNPAGE >TWINS2:2",
        "Buy them the same hat, $1|You're the only one laughing, but you're laughing a lot.|pay calm+6 a-1 b-1" } },
    { "TWINS2","There's three of them now","Mysterious Stranger",WHENNEVER,0,0,
        "A stranger got off the {boat/wagon/train} with @'s nose and #'s ears. \"I'm looking for my family,\" said the stranger. \"I was told I'd know them.\"", {
        "Take the stranger to them|Nobody spoke. They all scratched the same ear.|ab+35 town+3 did:THREE",
        "Sell the stranger a brush|There was a noise in the crowd like a sob.|money+2 ab+20 did:THREE",NULL } },
    { "WIFE1","~i found a letter","A letter you",WHENWIFE,0,0,
        "It was in your {other coat/Bible/boot}. It's from before you were married. It starts \"My dearest ~n.\" You'd forgotten you were ever called that.", {
        "Tell her all of it|60t|She laughed until she had to hold the table. She calls you that now.|trust+1 calm+5|You said \"it was a long winter.\" It's been a long evening.|trust-1",
        "Say it's about a ~n|She read it again. It got worse.|trust-1 calm-5 >WIFE2:1",
        "Burn it together|It was a good fire. She poked it.|trust+1" } },
    { "WIFE2","There's a second letter","The poison pen",WHENNEVER,0,0,
        "She went looking and found {another/nine/one from last year, but it was from the seed company}. She's put them on the table in a row. @ is here for some reason, and is reading them.", {
        "Throw @ out|@ took one along.|a-5 trust+1 did:LETTERS",
        "Read them aloud, with voices|50t|By the fourth, she was doing the voices too.|trust+1 calm+8 did:LETTERS|You shouldn't have done the voice.|trust-1 mood-6",
        "Say you're sorry|It's a short one, but it was the right one.|trust+1" } },
    { "WIFE3","~i has a business","The hat mill",WHENWIFE,0,0,
        "~i has been selling {hats/eggs/advice} to @ out the back door. She's made more than the oats did. She'd like {a sign/a second door/you to stop calling it a hobby}.", {
        "Build her a sign, $4|It's bigger than the barn. She painted it herself.|pay trust+1 money+7 a+1 did:WIFESHOP >WIFE4:2",
        "Ask for a loan|She made you fill out a form.|money+9 mood+3 >WIFE4:2",
        "Call it a hobby|You've eaten outside since Tuesday.|trust-1 calm-5" } },
    { "WIFE4","She's got people working for her","The hat mill",WHENNEVER,0,0,
        "~i has {four girls/four girls and @/a telephone's worth of noise} in the back room. She came in at supper and gave you an envelope. \"Your wages,\" she said. \"For the sign.\"", {
        "Frame it|It's the best money you ever made.|trust+1 money+10 calm+6",
        "Spend it on her|She said you shouldn't have, and she counted it.|trust+1 mood+6",NULL } },
    { "MAD1","~i is at the window","Not speaking",WHENMADWIFE,0,0,
        "She's been packing and unpacking the same bag {since Sunday/for the noise of it/and it's never the same things}. @ saw her pricing wagons.", {
        "Ask her what's wrong|50t|She told you. It took till dark, and most of it was fair.|trust+2 calm-3|\"Nothing,\" she said. You know that nothing.|calm-6 >MAD2:1",
        "Buy her the good one, $12|You bought her the good one. She knows why, and she likes it anyway.|pay trust+2",
        "Oil the hinges|The door's quieter now. You're not sure that helped.|>MAD2:1" } },
    { "MAD2","The bag's by the door","Not speaking",WHENNEVER,0,0,
        "It's packed right this time. She's got {her mother's clock/the good spoons/her hat on}. \"Well?\" she said. \"Is there anything you'd like to say?\"", {
        "\"Stay.\" |45t|She put the clock back. It's been ten minutes fast ever since, and nobody touches it.|trust+3 calm+8|She waited to see if there was any more to it.|trust-1",
        "\"Then let's end it properly.\"|She put her hat down. \"Fine,\" she said. \"Properly.\"|divorce",
        "Say you'll carry the bag|You carried it up the road and she carried it back.|trust+1 calm-4" } },
    { "JKID1","~j has a question","School",WHENKIDS,0,0,
        "~j wants to know {where the sun goes/why @ has a wooden leg/if you were ever any fun}. It's four in the morning.", {
        "Answer it|50t|It was a good answer. ~j wrote it down and took it to school, where it was wrong.|calm+4 did:SUNGOES|You both sat there not knowing. It was nice.|calm+6",
        "Ask @ together|@ told ~j a story so long you all missed breakfast.|a+4 calm+4 >JKID2:2",
        "Say \"go to sleep\"|~j is still thinking. You can hear it.|" } },
    { "JKID2","~j wrote @'s story down","The newspaper came",WHENNEVER,0,0,
        "~j wrote the whole thing out and sent it to the paper, and it's in there. It's {better than what happened/mostly true/very hard on #}. @ carries it around.", {
        "Buy ten copies, $1|You gave one to a man on the road. He read it standing up.|pay town+3 a+5 calm+6 did:KIDWROTE",
        "Tell ~j you're proud|~j said \"I know\" and went red.|calm+7 did:KIDWROTE",NULL } },
    { "JKID3","~j brought something home","Puppies!",WHENKIDS,0,0,
        "It's a ~n. It's {in the bed/wearing your hat/not well}. ~j says it followed ~j home. It's tied to a rope, and the rope's tied to ~j.", {
        "Keep it|It's yours now. It knows it, too.|calm+7 mood+4 >JKID4:3",
        "Find out whose it is|It's @'s. @ says keep it, and said it fast.|a+3 calm+4 >JKID4:3",
        "Say no|You said no. It's under the table. Everybody's acting like it isn't.|calm+3 >JKID4:3" } },
    { "JKID4","The ~n saved somebody","The dog",WHENNEVER,0,0,
        "~j's ~n made a racket all night until you got up. It was {smoke in the barn/@, down in the well, very wet/a man with a sack at the hen house}.", {
        "Give it a whole ham|It slept on the table. Nobody said a word.|harvest+3 calm+8 a+5 did:GOODBEAST",
        "Tell the paper|It's got its picture on page one. It ate three copies.|town+3 a+4 did:GOODBEAST",NULL } },
    { "APART1","@ and # split up","Not speaking",WHENDEED+DEEDDIVORCE,0,0,
        "It's been a while since the judge split @ and #. They've still got one {cow/pew/good pot} between them, and the judge forgot to say who gets it.", {
        "Take it yourself|Neither of them could think of anything to say. They stood there together not saying it.|ab+20 money+3 >APART2:2",
        "Give it to #|# offered @ some on the way out.|ab+15 b+2 >APART2:2",
        "Suggest they share|They hand it over at the fence on Sundays. It takes longer each week.|ab+30 >APART2:2" } },
    { "APART2","They're dancing","Harvest Dance",WHENNEVER,0,0,
        "@ and # are divorced, and it's been ~y years, and they've just danced {four times/the whole ~a/without looking at each other at all}. Everybody's pretending to look at the band.", {
        "Pay the band to keep going, $1|They played until the horses went home alone.|pay ab+50 wed did:REMARRIED",
        "Look at the band|It's a good band.|ab+20",NULL } },
    { "LINE1","The line down the middle","Not speaking",WHENDEED+DEEDAPART,0,0,
        "@ and # can't be divorced, so there's a chalk line through the house. {The stove's on the line/The cat goes where it wants/The door's on @'s side, and # uses the window}.", {
        "Give them each a lamp, $2|They sit and read at the same time now. It's almost like company.|pay ab+15 a+2 b+2 >LINE2:3",
        "Rub a bit of it out|There's a gap in it by the stove. Nobody's drawn it back.|ab+25 >LINE2:3",
        "Step over it carefully|You felt like a country.|>LINE2:3" } },
    { "LINE2","The line's faded","Christmas",WHENNEVER,0,0,
        "It's been ~y years. You can hardly see the chalk. Last night @ was cold and # {threw a blanket over the line/said \"come here, then\"/moved the stove}.", {
        "Bring over a bucket and a rag|They did it together, on their knees, arguing about the corners.|ab+60 did:CHALK",
        "Don't say a thing|It'll go by itself.|ab+30 did:CHALK",NULL } }
};
/* End comma spacing override */

#endif
