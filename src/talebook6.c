#ifndef TALEBOOK6
#define TALEBOOK6

/* stories, see tales.c for how to read one */
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_step tale_book6[]={
    { "PET1","@'s ~n has a job","The dog",WHENANY,0,0,
        "@'s ~n {delivers the mail/minds the store on Mondays/leads the choir}. It's {better at it than #/never been late/on wages}. # used to have that job.", {
        "Tip it, a penny|It bit the penny to check.|calm+4 a+1 did:PETJOB >PET2:2",
        "Find # another job|55t|# minds the ~n now. It's a step up.|b+6 cashb+3 did:PETJOB >PET2:3|# threw your hat in the creek.|b-3 did:PETJOB",
        "Say it's a ~n|\"And you're a farmer,\" said @.|a-1" } },
    { "PET2","It wants a day off","Strike",WHENNEVER,0,0,
        "The ~n from @'s place lay down in the road at eight this morning. There's {a line behind it/mail everywhere/no singing}. @ says it's thinking. # is thrilled.", {
        "Lie down next to it|By noon there were eleven of you. It got Sundays.|calm+8 town+3 did:PETSUNDAY",
        "Offer it a carrot|It took the carrot, and stayed.|calm+2",NULL } },
    { "HOLE1","There's a hole","Down the river",WHENANY,0,1900,
        "A hole opened up by ~l. It's {perfectly round/warm/exactly as wide as #}. @ dropped a ~t in it and nobody heard it land.", {
        "Drop something bigger|You dropped a stove. Something said \"hey.\"|calm-2 did:THEHOLE >HOLE2:2",
        "Put a fence round it, $1|The fence was gone in the morning. It'd been folded.|pay town+2 did:THEHOLE >HOLE2:2",
        "Don't look in it|You'll always wonder, which is better than knowing.|calm+1" } },
    { "HOLE2","It's giving things back","The money comes back",WHENNEVER,0,0,
        "This morning everything anybody ever dropped down it was lined up on the grass: {the ~t, polished/the stove, lit/some things nobody dropped}. There's a note: \"~g. No thank you.\"", {
        "Write back|50t|\"Sorry,\" you wrote. The hole was gone by supper. There's a daisy.|calm+8 town+3 did:HOLECLOSED|\"What do you want?\" you wrote. It wants ~f. It gets it on Fridays now.|calm+3 did:HOLEFOOD",
        "Take the stove home|It's a better stove than it was. You don't ask.|harvest+3 calm+3 did:HOLECLOSED",NULL } },
    { "SLEEP1","@ walks at night","Haunted Barn",WHENANY,0,0,
        "@ walks in @'s sleep. So far @ has {milked #'s cow/been to church/painted a door}. It's a good job, the door. Nobody wants to wake @ up before the fence is done.", {
        "Walk along|@ held your hand the whole way, and called you Mother.|a+6 calm+5 did:SLEEPWALK >SLEEP2:2",
        "Leave a list|It was all done by morning, and there was a second list, for you.|harvest+4 a-1 did:SLEEPWALK >SLEEP2:2",
        "Wake @|@ wanted to know why everybody was standing there with brushes.|a+2 sa+5" } },
    { "SLEEP2","@ said something, asleep","Somebody's secret",WHENNEVER,0,0,
        "Last night, asleep, in front of eleven people, @ said: \"{I love #/It was me who shot the church bell/The money's in the pump}.\" @ doesn't know. Everybody's being strange, and @ has noticed.", {
        "Tell @|@ sat down on the ground, and got up, and went and dealt with it.|a+4 ab+30 sa+5 did:SAIDASLEEP",
        "Look in the pump|There's money in the pump. Not much. Eleven people had the same idea.|money+5 calm+2 did:SAIDASLEEP",
        "Look at the sky|Everybody's looking at the sky. It's a nice sky.|" } },
    { "HAIR1","The barber's had some ~k","The snake oil",WHENANY,0,0,
        "@ gave #{ a haircut/ half a haircut/ somebody else's haircut} after a long night. # hasn't looked in a mirror yet. Everybody else has had a good look.", {
        "Tell #|# put a hat on, and it's been two years.|b+3 ab-10 did:HAIRCUT",
        "Say it suits #|55t|By Sunday there were nine of them. In ~o they think it's a uniform.|b+5 ab+15 town+2 near+2 did:HAIRCUT >HAIR2:2|\"What suits me?\" said #.|b-2 ab-15 did:HAIRCUT",
        "Go and get one too|It's the kindest and ugliest thing you've ever done.|b+7 a+3 calm+3 did:HAIRCUT >HAIR2:2" } },
    { "HAIR2","A man's come about the haircut","Traveling Salesman",WHENNEVER,0,0,
        "A man in very thin shoes has come from the city about \"the look\". He wants {to draw #/a school for it/@, and he'll pay}. @ can't remember how it was done, sober.", {
        "Buy @ a ~k, $1|Just the one. Then two. Then: \"Ah,\" said @, and reached for the scissors.|pay a+4 cash+10 cashb+5 did:THELOOK",
        "Tell him it's a secret|He offered double. It is a secret. Nobody knows it.|cash+5 town+1 did:THELOOK",NULL } },
    { "WAGER1","A bet","Card Game",WHENPALS,0,0,
        "@ bet # that @ can {eat a whole wheel of cheese/walk to ~o on @'s hands/not talk for a month}. It's for {a cow/#'s hat/honor, and a cow}. It's the third day and # is getting nervous.", {
        "Cheer|@ did it. # paid up, and cried a bit. The cow didn't seem to mind.|a+3 ab+10 cash+2 did:WAGER >WAGER2:3",
        "Slow @ down|50t|You asked @ a question at just the wrong time.|a-3 b+4 cashb+2 did:WAGERLOST|@ looked at you, and kept going, faster.|a+1 cash+2 did:WAGER >WAGER2:3",
        "Hold the cow|It's a good cow.|calm+4" } },
    { "WAGER2","# wants it back","Lost Cow",WHENNEVER,0,0,
        "# has bet @ the {barn/other cow/moon} against the first cow. It's double or nothing, and it's been ~y years of double or nothing. By your count, @ owns {ninety-six cows/#/all of the moon but a bit} on paper.", {
        "Burn the paper|They went very quiet, and then they looked like two people who'd put down a piano.|ab+40 a+2 b+2 calm+4 did:BETPAPER",
        "Bet on it|50k|The moon's yours. You've got it in writing.|calm+8 money+4 did:MOONBET|You owe # a cow, and @ a piece of the moon.|money-6 calm+3 did:MOONBET",NULL } },
    { "TOOTH1","@ has a tooth","The snake oil",WHENTEMPER,0,0,
        "@ has had a bad tooth since {Sunday/the spring/#'s fudge}. @ has thrown {a chair/a smaller chair/#} out a window. There's nobody who pulls teeth between here and ~o.", {
        "Pull it|50d|It came right out. @ hugged you off the ground, and has it on a string.|a+8 sa-30 learn+5 did:TOOTH|It was the wrong one. You've still got the pliers. @ has still got the tooth.|a-3 hurt+20 sa+10 >TOOTH2:1",
        "Tie it to the ~n|The ~n wasn't told. They've both been gone since noon.|a+2 calm+4 sa-20 did:TOOTH",
        "Stand back|There's another chair coming.|" } },
    { "TOOTH2","Nobody's going near @","Somebody's mad at you",WHENNEVER,0,0,
        "@ is in the house with the tooth, and the furniture's {all on the lawn/going by at some speed/very small pieces}. Somebody has to go in. They've drawn straws, and yours was {short/shorter/not a straw at all}.", {
        "Go in with ~k|You drank it together until there wasn't a tooth. \"What tooth?\" said @. You had it out in a second.|a+9 sa-30 calm+2 learn+5 did:TOOTH",
        "Send ~r|You could hear praying. Then a thud. Then singing.|a+1 sa-20 did:TOOTH",
        "Eat your straw|There's no rule about that.|calm+2 town-1" } },
    { "GOSS1","You heard it at the pump","What people say",WHENANY,0,0,
        "@ says that # {has a wooden bottom/was married to a duke/can't read, and it's been years}. @ got it from the ~n's owner. By the time it's gone round, it'll be about you.", {
        "Ask #|\"I wish,\" said #.|b+4 calm+3 >GOSS2:1",
        "Pass it along, better|55t|By Friday, # had been to the moon. # quite likes it.|b+2 town+2 did:TALLTALE >GOSS2:2|It came back round. You've got a wooden bottom now.|town-1 calm-2 did:TALLTALE",
        "Let it stop with you|It went round the other way.|calm+1" } },
    { "GOSS2","# is telling it now","Harvest Dance",WHENNEVER,0,0,
        "# has started telling it. At the store, with {arms/a map/@ playing the duke}. There's people come from ~o to hear it, and it's a good story, and there's not a word of truth in it but #'s name.", {
        "Shout \"it's true\"|You've never seen anybody look at you so gratefully.|b+6 town+2 calm+4 did:TELLSIT",
        "Write it down, $1|It sold. # signs them, and # signs them with an X, and that's part of the story too.|pay money+9 cashb+8 b+5 did:TELLSIT",
        "Ask for the duke|@ bowed.|a+3 calm+3" } },
    { "BIRTH1","It's coming now","Baby",WHENANY,0,0,
        "There's a woman on the store floor and it's {early/twins/raining}, and the doctor's in ~o. @ has gone gray. # has boiled {water/some eggs/a shirt}. Everybody looks at whoever has cows.", {
        "Roll your sleeves up|55d|It's a girl, and she's furious. They've named her after your cow. You didn't have the heart.|town+8 calm+10 learn+5 did:STOREBABY >BIRTH2:9|She did it herself while you were washing. She says you were a great help.|town+4 calm+5 did:STOREBABY >BIRTH2:9",
        "Hold her hand|It's still a bit flat, your hand.|town+4 calm+4 hurtyou+3 did:STOREBABY >BIRTH2:9",
        "Go for the doctor|You got back in time for the cake.|town+1" } },
    { "BIRTH2","The girl with the cow's name","knock at the door",WHENNEVER,0,0,
        "She's about {nine/this tall/all elbows}. \"You're the one with the cow,\" she said. It's been ~y years. She's got a drawing of {you/the cow/you and the cow, and you're smaller}. She'd like to meet it.", {
        "Show her the cow's granddaughter|They looked at each other for a long time. It licked her. She said \"yes, that's fair.\"|calm+14 town+2 did:COWNAME",
        "Give her a calf|She walked it home on a ribbon. She named it after you.|harvest-1 calm+12 town+3 did:COWNAME",NULL } },
    { "BOOK1","The library","School",WHENTEACHER,0,0,
        "There's a library now. It's {nine books/nine books, and five are the same one/a shelf, really}. # has had one out since {spring/it opened/before it opened}. @ is not angry. @ is only disappointed, very near you.", {
        "Go and get it back|50t|# hadn't finished. # reads with one finger. You sat, and you did the last chapter together.|b+7 a+5 did:LIBRARY >BOOK2:3|# is using it to hold up the stove. It's the only thing holding up the stove.|a-1 b+1",
        "Give it a book, $1|There are ten. Six are the same one.|pay a+4 town+2 did:LIBRARY",
        "Whisper|You're very good at it.|a+1" } },
    { "BOOK2","# wrote one","The newspaper came",WHENNEVER,0,0,
        "# learned to read ~y years ago with one finger. # has written a book. It's called \"{My Stove/What I Think of @/Nine Books, and What Was Wrong with Them}\". It's six pages. @ has read it forty times and won't let anybody take it out.", {
        "Ask for the next one|It's eight pages. You're in it. You come out of it quite well.|b+7 a+3 calm+8 did:SIXPAGES",
        "Put it on the shelf yourself|There's ten, now, and one of them's from here.|b+5 a+4 town+4 did:SIXPAGES",NULL } },
    { "SNOW1","Snowed in at the store","Snowed In",WHENSHOP,0,0,
        "It came down so fast nobody got home. There's eleven of you in % for {two nights/as long as it takes/one stove}. @ has {beans/a lot of beans/opinions}. # snores. It's going to be cards or it's going to be murder.", {
        "Cards|50k|You won everybody's boots. You gave them back, one at a time, for songs.|town+5 calm+8 learn+7 did:SNOWSTORE|You lost your boots. It's a long way home in a bucket.|calm+3 hurtyou+8 town+2 did:SNOWSTORE",
        "Tell them all a secret|60t|Everybody told one after. When it thawed nobody could look at each other, and then everybody was laughing.|town+6 a+3 b+3 did:SNOWSECRET|It was a bigger one than they had in mind.|town-1 calm+4 did:SNOWSECRET",
        "Sleep on the flour|You woke up gray. @ thought you'd passed on.|calm+5" } },
    { "TWIG1","The old tree","In the woods",WHENANY,0,0,
        "They want to cut down the big oak. It's {in the way of the road/dropping things on #/four hundred years old}. @ has climbed it and says @ isn't coming down. That was Wednesday.", {
        "Send up supper|@ let down a basket. There's a line for the basket.|a+7 town+3 did:OAK >TWIG2:1",
        "Climb up too|55w|There's room for two. There's room for nine. You can see ~o.|a+8 calm+9 town+3 did:OAK >TWIG2:1|You met # coming up as you were going down.|hurtyou+18 b+1 a+3 did:OAK >TWIG2:1",
        "Say trees are trees|Everybody took a step away from you.|town-2" } },
    { "TWIG2","They've brought the big saw","In the woods",WHENNEVER,0,0,
        "There's a man at the bottom with a two-man saw and nobody on the other end. \"{Somebody take the other end/I've got a paper/I don't like it any better than you do},\" he said. @ is throwing acorns, one at a time, and @ doesn't miss.", {
        "Take the other end|You pulled when he pulled. You can't cut a thing with a saw that way. It took him an hour to work it out, and then he laughed.|a+8 town+4 calm+4 did:OAKSTANDS",
        "Say the road could bend|60t|It does. Everybody slows down there now. There's a bench.|a+7 town+5 did:OAKSTANDS|He looked at his paper. It says straight. It took four days.|a+2 calm-8 did:OAKFELL >TWIG3:3",
        "Go home and shut the window|You can hear a tree fall from anywhere.|a-6 calm-8 did:OAKFELL >TWIG3:3" } },
    { "TWIG3","There's one coming up","Haunted Barn",WHENNEVER,0,0,
        "It's been ~y years since the oak came down. @ took you out there this morning and moved some grass aside. It's {as long as a finger/got four leaves/leaning a bit}. @ has put a very small fence round it.", {
        "Bring it water|You take turns. You'll never sit under it, either of you. That's all right.|a+7 calm+14 did:ACORN",
        "Tell nobody|There are nine people who come out there at night with a cup, and none of them's told anybody.|a+4 calm+10 did:ACORN",NULL } },
    { "FIDDLE1","A fiddle nobody can play","The heirloom",WHENSHOP,0,0,
        "There's a fiddle in the window of %. Everybody who picks it up plays {the same tune/a tune they don't know/until they fall over}. @ wants it gone. # hasn't slept since # tried it.", {
        "Buy it, $3|You put it in the barn. It plays by itself, softly. The cows have never given so much.|pay harvest+4 a+3 calm+3 did:FIDDLE >FIDDLE2:3",
        "Play it|55m|You played till morning, and you were somebody else, and he'd had a lovely life.|calm+12 learn+8 did:FIDDLE >FIDDLE2:2|It played you.|hurtyou+15 calm-4 learn+8 did:FIDDLE >FIDDLE2:2",
        "Keep walking|You were tapping your foot. You were halfway to ~o, tapping your foot.|calm-1" } },
    { "FIDDLE2","Whose fiddle it is","Mysterious Stranger",WHENNEVER,0,0,
        "There was a knock after dark. It's {a very thin man/a lady with no shadow/a boy of about nine, in a very old coat}. \"I heard my tune,\" the voice said. \"I've been following it for ~y years.\" # is behind you and holding your sleeve.", {
        "Hand it over|There was one more tune, in the yard, in the dark. It was so good the frogs quit. Then it was just the yard.|calm+14 b+3 did:FIDDLEGONE",
        "Ask to hear it first|50t|They played it for you and for #, all of it, right to the end. It's got an end. You'd never heard the end.|calm+16 b+5 song did:FIDDLEGONE|\"It's not a thing you hear first,\" the voice said. You woke up on the step, and it was spring.|harvest-3 calm+4 did:FIDDLEGONE",NULL } },
    { "COW1","# says that's #'s cow","Lost Cow",WHENFARM,0,0,
        "There's a cow in your field and it's {yours/yours, you'd have sworn/looking back and forth}. # says it's #'s, and that it's called {Margaret/Colonel/#, after #}. @ is there to see fair play.", {
        "Let the cow decide|50f|It walked to you. It walked past you. It walked to the gate and back to you. It counts.|town+2 a+1 did:COWCOURT >COW2:2|It walked to @.|a+2 harvest-1 did:COWCOURT >COW2:2",
        "Give it to #|It was yours. # brought it back Thursday, very red.|b+5 calm+4 did:COWCOURT",
        "Say it's a bull|Everybody bent down and looked. By the time they'd got up again you were indoors with the cow.|harvest+1 b-3" } },
    { "COW2","There are two of them","Baby",WHENNEVER,0,0,
        "The cow's had a calf. So whose is the calf? There's {a lawyer/a lawyer for the calf/a crowd, and a man selling nuts}. @ has brought a gavel. # looks tired of it, to be honest.", {
        "Give # the calf|# named it Sorry. It's a lovely calf.|b+7 calm+6 town+2 did:SORRYCALF",
        "Name it Half|It lives at yours on odd days.|b+4 a+2 harvest+1 calm+3 did:SORRYCALF",
        "Let the lawyers have it|They split it. The money, that is. The calf's fine, and you've got $1 less and so's everybody.|money-2 town+1" } },
    { "POT1","The biggest one ever","New Crop: Pumpkins",WHENFARM,0,0,
        "There's a pumpkin behind your barn and it won't stop. It's {as big as a cow/moving the barn/got a door in it now, for the kids}. @ says somebody in ~o has one that's bigger. @ says it kindly.", {
        "Feed it milk every night|50f|You could hear it. It took nine horses to get it to the fair, and it had to have its own tent.|money+13 town+4 near-2 did:PUMPKIN >POT2:1|It went off in the night like a cannon. There's seeds in the church.|harvest+2 calm+5 town+3 did:PUMPKINBANG",
        "Sing to it|It grew toward you, a bit.|calm+7 harvest+1 did:PUMPKIN >POT2:1",
        "Eat it|You've had pumpkin for a hundred and nine days.|harvest+3 calm-2" } },
    { "POT2","What to do with it","Down the river",WHENNEVER,0,0,
        "It's {going soft/too big to eat/still growing} and the fair's over. # thinks it'd make a boat. @ thinks # shouldn't have anything to do with boats. There's already a crowd down at the landing.", {
        "Get in, with a paddle|50f|You went eleven miles. People stood on the banks and took off their hats. Nobody'll ever do anything like it again.|calm+15 town+7 b+4 did:PUMPKINBOAT|You went eleven feet. It was a very good eleven feet.|calm+7 town+5 hurtyou+5 did:PUMPKINBOAT",
        "Send #|# waved. # is still waving, some people say, somewhere down past ~o.|b+4 town+3 did:PUMPKINBOAT",
        "Make ~p|There was some for everybody, twice.|town+4 calm+3" } },
    { "LETT1","A letter, forty years late","Letter",WHENOLD,0,0,
        "They took up the floor at the post office and there was a letter under it. It's to @. It's from {somebody named Rose/a boy who went west/#'s own mother}. @ has put it on the table and is walking round it.", {
        "Read it to @|\"I'll wait at the bridge on Sunday,\" it said. @ laughed, and then didn't. \"I thought they'd changed their mind,\" said @.|a+8 calm+3 did:LATELETTER >LETT2:1",
        "Leave @ with it|The lamp was on all night.|a+4 did:LATELETTER >LETT2:1",
        "Say it's only a letter|\"Yes,\" said @.|a-1" } },
    { "LETT2","It's Sunday","Supper for two",WHENNEVER,0,0,
        "@ has {a clean collar/new laces/the letter, folded very small} and is going to the bridge. It's silly, said @. It's forty years. There's nobody going to be standing on a bridge.", {
        "Walk @ there|There was somebody standing on the bridge. \"You're late,\" they said.|a+12 calm+16 town+3 did:THEBRIDGE",
        "Go ahead and look|You ran back. You couldn't say it. You just pointed. @ started to run, and @ hasn't run in years.|a+10 calm+16 hurt+10 did:THEBRIDGE",
        "Wish @ luck|@ came home after dark, whistling. That's all anybody knows.|a+5 calm+8 did:THEBRIDGE" } },
    { "CAR1","@ bought a car","The car",WHENRICH,1903,0,
        "@ bought a car. It's {red/loud/in the creek}. It goes {nine miles an hour/when it likes/backwards, very well}. @ would like to give you a ride. # just got back from one and is kissing the ground.", {
        "Get in|50s|You did fourteen miles an hour downhill. You could feel your whole face.|a+5 calm+10 learn+1 did:MOTORCAR >CAR2:2|You're in #'s kitchen, both of you, and the car. # had just got up off the ground.|hurtyou+18 a+3 b-1 did:MOTORCAR >CAR2:1",
        "Race it with the ~n|The ~n won. It wasn't close. It didn't even know it was racing.|calm+8 town+3 a-1 did:CARRACE",
        "Offer @ a horse to pull it|It goes a lot better.|a+1 harvest+1" } },
    { "CAR2","The first ticket","Speed Trap",WHENNEVER,0,0,
        "~s has {bought a whistle/hidden behind a very small bush/stopped the only car in town for being the only car in town}. @ is standing by the road with {a ticket/two tickets/one shoe}. \"How fast was I going?\" said @. ~s doesn't know. Nobody does.", {
        "Say you were on foot next to it|Which was true. ~s ate the ticket.|a+5 town+1 did:TICKET",
        "Pay it, $1|It's framed. It's the first one in the county, and there was a picture taken.|pay a+4 town+2 did:TICKET",
        "Hide behind the bush too|It's nice back there. ~s has sandwiches.|calm+5" } },
    { "PHONE1","The line's shared","The telephone",WHENSHOP,1895,0,
        "There's a telephone in % now, and nine houses on one wire. Everybody listens to everybody. You can hear them {breathe/chew/correct each other}. @ just told ~o what's wrong with you, and you were on.", {
        "Say \"I'm on, you know\"|There was a long silence, and nine clicks.|calm+4 town+2 did:PARTYLINE >PHONE2:1",
        "Make something up|55t|You said \"it's buried under the ~t.\" There's forty people digging, and none of them'll say why.|calm+10 town+1 did:PARTYLINE >PHONE2:1|You laughed.|calm+4",
        "Hang up|You can still hear them. It's a small town.|" } },
    { "PHONE2","It rang in the middle of the night","The telephone",WHENNEVER,0,0,
        "It's two in the morning, and it's everybody's ring at once. It's #, and # is {whispering/not making sense/asking if anybody's there}. \"I'm not well,\" said #. \"I didn't know who to ring, so I rang everybody.\"", {
        "Talk until somebody gets there|You talked about the weather, and there were nine other people breathing, and none of them hung up.|b+9 town+5 calm+6 did:NINEBREATHING",
        "Run|You got there in your nightshirt. So did eight others. # was sitting up by then. \"Well,\" said #, \"look at you all.\"|b+8 town+5 hurtyou+3 did:NINEBREATHING",NULL } },
    { "MOVIE1","They're making a picture here","Picture Show",WHENANY,1912,0,
        "A man with {a megaphone/a scarf/two megaphones} is making a moving picture in town. He needs a {sheriff/villain/body}. He's looking at @. He's walking around @. He says it's the face.", {
        "Tell @ to do it|@ died nine times, and it got better every time. It showed in ~o, and people fainted.|a+4 cash+8 town+3 did:MOVIESTAR >MOVIE2:2",
        "Say you're a face too|45t|You can see your elbow, near the end. You've been to see it six times.|calm+9 town+2 did:MOVIESTAR|He said \"Hm. Hold the horse.\"|calm+3 did:MOVIESTAR",
        "Walk through the back of it|It's in the picture. People ask who it was.|calm+5 town+1" } },
    { "MOVIE2","@ is famous","Circus",WHENNEVER,0,0,
        "There are {letters/girls at the gate/girls and boys at the gate, and one goat}. @ has started talking about @ like somebody else. # says @ still owes # a rake.", {
        "Ask @ for the rake|@ looked at it a long time. \"I used to rake,\" said @. @ raked the whole yard, and slept, and was just @ again.|a+6 ab+20 sa-20 did:THERAKE",
        "Get one signed|It says \"To my friend, me.\" You could get $2 for it.|money+2 a+2 calm+2",NULL } }
};
/* End comma spacing override */

#endif
