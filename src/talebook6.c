#ifndef TALEBOOK6
#define TALEBOOK6

/* stories, see tales.c for how to read one */
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_step tale_book6[]={
    { "PET1","@'s ~n has a job","The dog",WHENANY,0,0,
        "@'s ~n {delivers the mail/minds the store on Mondays/leads the choir} now, and it's better at it than #, who used to have that job. # is out of work because of a ~n.", {
        "Give the ~n a penny for its work|It bit the penny to check.|calm+4 a+1 did:PETJOB >PET2:2",
        "Find # another job|55t|@ hired # to look after the ~n. It pays more than the old job.|b+6 cashb+3 did:PETJOB >PET2:3|\"I had a job,\" said #, and threw your hat in the creek.|b-3 did:PETJOB",
        "Say it's only a ~n|\"And you're a farmer,\" said @.|a-1" } },
    { "PET2","It wants a day off","Strike",WHENNEVER,0,0,
        "@'s ~n, the one with the job, lay down in the road this morning and won't work. There's mail everywhere. @ thinks it wants a day off. # is thrilled.", {
        "Lie down in the road with it|By noon there were eleven of you. It gets Sundays off now, and so does everybody.|calm+8 town+3 did:PETSUNDAY",
        "Offer it a carrot|It ate the carrot, and stayed where it was.|calm+2",NULL } },
    { "HOLE1","A hole with no bottom","Down the river",WHENANY,0,1900,
        "A perfectly round hole opened up in the ground by ~l. @ dropped a ~t in it, and nobody heard it land. People have started coming to throw things in.", {
        "Drop something bigger|You dropped a stove. Something said \"hey.\"|calm-2 did:THEHOLE >HOLE2:2",
        "Put up a fence so nobody falls in, $1|In the morning the fence was folded up neatly next to the hole.|pay town+2 did:THEHOLE >HOLE2:2",
        "Stay away from it|You'll always wonder, but you'll sleep.|calm+1" } },
    { "HOLE2","The hole gave everything back","The money comes back",WHENNEVER,0,0,
        "This morning, everything anybody ever threw down the hole was lined up on the grass, and cleaner than before. There was a note: \"No, thank you.\" So somebody lives down there.", {
        "Write back to say sorry|50t|The hole was gone by supper, and there were flowers there.|calm+8 town+3 did:HOLECLOSED|It wrote back that it likes ~f. Somebody leaves it some every Friday now.|calm+3 did:HOLEFOOD",
        "Take home a nice clean stove|It works better than it ever did. The hole closed up that night.|harvest+3 calm+3 did:HOLECLOSED",NULL } },
    { "SLEEP1","@ walks at night","Haunted Barn",WHENANY,0,0,
        "@ sleepwalks. In the last week @ has {milked #'s cow/been to church/painted somebody's door}, all fast asleep, and did a good job of it. People say not to wake a sleepwalker.", {
        "Walk along, so nothing happens|@ held your hand the whole way, and called you Mother.|a+6 calm+5 did:SLEEPWALK >SLEEP2:2",
        "Leave out a list of your chores|They were all done by morning. Then @ found out.|harvest+4 a-1 did:SLEEPWALK >SLEEP2:2",
        "Wake @ up|@ was standing in the road in a nightshirt with a paint brush, and very upset.|a+2 sa+5" } },
    { "SLEEP2","@ said something, asleep","Somebody's secret",WHENNEVER,0,0,
        "@ talked while sleepwalking last night, with eleven people listening. @ said: \"{I love #/I broke the church bell/My money's hidden in the pump}.\" Now everybody knows but @.", {
        "Tell @ what was said|@ sat down for a while, and then went and had a long talk with #.|a+4 ab+30 sa+5 did:SAIDASLEEP",
        "Go and look in the pump|There was some money in there. Eleven people had the same idea, and you were first.|money+5 calm+2 did:SAIDASLEEP",
        "Don't say anything|Nobody's telling. @ keeps asking why everybody's smiling.|" } },
    { "HAIR1","The barber's had some ~k","The snake oil",WHENANY,0,0,
        "@ the barber drank too much last night, and then cut #'s hair. It's {only half cut/in three layers/shaved in the shape of a ~n}. # hasn't seen a mirror yet, and wants to know how it looks.", {
        "Tell # the truth|# put on a hat, and hasn't taken it off since.|b+3 ab-10 did:HAIRCUT",
        "Say it looks great|55t|# believed you, and walked around so proudly that nine more people asked for the same one.|b+5 ab+15 town+2 near+2 did:HAIRCUT >HAIR2:2|Then # found a mirror.|b-2 ab-15 did:HAIRCUT",
        "Get the same haircut|Now nobody can laugh at #. They laugh at both of you.|b+7 a+3 calm+3 did:HAIRCUT >HAIR2:2" } },
    { "HAIR2","A man's come about the haircut","Traveling Salesman",WHENNEVER,0,0,
        "That awful haircut @ gave # is in fashion now, and a man from the city wants to pay @ to teach it. But @ did it drunk, and can't remember how.", {
        "Buy @ a few drinks, $1|After the third one it all came back. The man took notes, and paid.|pay a+4 cash+10 cashb+5 did:THELOOK",
        "Tell him it's a secret|It is a secret. Not even @ knows it. He paid something just for that.|cash+5 town+1 did:THELOOK",NULL } },
    { "WAGER1","A bet","Card Game",WHENPALS,0,0,
        "@ bet # that @ can {eat a whole wheel of cheese/go to ~o walking on both hands/not talk for a month}. If @ does it, # has to give up a cow. @ is close, and # is getting nervous.", {
        "Cheer for @|@ did it! # handed over the cow, and cried a bit.|a+3 ab+10 cash+2 did:WAGER >WAGER2:3",
        "Help # by getting in @'s way|50t|It worked. @ lost, and knows it was you.|a-3 b+4 cashb+2 did:WAGERLOST|@ looked at you, and kept going, faster.|a+1 cash+2 did:WAGER >WAGER2:3",
        "Hold the cow and watch|It's a good cow.|calm+4" } },
    { "WAGER2","# wants it back","Lost Cow",WHENNEVER,0,0,
        "@ and # kept betting, double or nothing, for ~y years. On paper, # owes @ {ninety-six cows/three barns and the moon/the whole farm, twice}. They can't stop, and it's making them both miserable.", {
        "Burn the paper|Nobody owes anybody anything now. They looked like two people who'd just put down a piano.|ab+40 a+2 b+2 calm+4 did:BETPAPER",
        "Join the bet|50k|You won, so you own the moon now. You've got it in writing.|calm+8 money+4 did:MOONBET|You owe # a cow, and @ a piece of the moon.|money-6 calm+3 did:MOONBET",NULL } },
    { "TOOTH1","@ has a tooth","The snake oil",WHENTEMPER,0,0,
        "@ has a terrible toothache, and has been throwing chairs out the window about it. There's no dentist closer than ~o.", {
        "Pull the tooth yourself|50d|It came right out. @ hugged you off the ground.|a+8 sa-30 learn+5 did:TOOTH|You pulled the wrong one. @ threw you out the window after the chairs.|a-3 hurt+20 sa+10 >TOOTH2:1",
        "Tie it to the ~n with a string|The ~n ran, and the tooth went with it. So did @, for the first mile.|a+2 calm+4 sa-20 did:TOOTH",
        "Stay out of the way|Another chair just went by.|" } },
    { "TOOTH2","Nobody's going near @","Somebody's mad at you",WHENNEVER,0,0,
        "You pulled the wrong tooth, and @ still has the bad one. @ has locked the door and is breaking the furniture. Somebody has to go in there. You all drew straws, and yours is the short one.", {
        "Go in with ~k|You drank it together until nothing hurt. Then you pulled the right one.|a+9 sa-30 calm+2 learn+5 did:TOOTH",
        "Send ~r in first|You heard praying, then a thud, then singing. The tooth's out.|a+1 sa-20 did:TOOTH",
        "Say you never saw a short straw|You ate it, so there's no proof. People saw you chewing.|calm+2 town-1" } },
    { "GOSS1","You heard it at the pump","What people say",WHENANY,0,0,
        "There's a rumor about #. @ says # {has a wooden bottom/used to be married to a duke/can't read}. It isn't true, and everybody at the pump is repeating it.", {
        "Ask # if it's true|\"I wish,\" said #.|b+4 calm+3 >GOSS2:1",
        "Tell it again, with more in it|55t|By Friday, # had been to the moon. # likes it that way.|b+2 town+2 did:TALLTALE >GOSS2:2|It came back around, and now it's about you.|town-1 calm-2 did:TALLTALE",
        "Don't repeat it|It got around without you.|calm+1" } },
    { "GOSS2","# is telling it now","Harvest Dance",WHENNEVER,0,0,
        "# got tired of the rumor, and now tells it on stage, as a story, with {costumes/a map/@ playing the duke}. People come from ~o to hear it. None of it's true, and it's very good.", {
        "Yell \"it's all true!\"|You've never seen anybody look at you so gratefully.|b+6 town+2 calm+4 did:TELLSIT",
        "Write it down, $1|It sold. # signs them, and # signs them with an X, and that's part of the story too.|pay money+9 cashb+8 b+5 did:TELLSIT",
        "Ask who's playing the duke|@ bowed.|a+3 calm+3" } },
    { "BIRTH1","It's coming now","Baby",WHENANY,0,0,
        "A woman's having a baby on the floor of the store, right now. The doctor's in ~o. @ has fainted. # is boiling {water/eggs/a shirt}. Everybody's looking at you, because you've helped cows do it.", {
        "Deliver the baby|55d|It's a girl, and she's loud. They named her after your cow. You didn't have the heart to say so.|town+8 calm+10 learn+5 did:STOREBABY >BIRTH2:9|She did it all herself while you were washing your hands. It's a girl. She says you were a big help.|town+4 calm+5 did:STOREBABY >BIRTH2:9",
        "Hold her hand|It's still a bit flat, your hand.|town+4 calm+4 hurtyou+3 did:STOREBABY >BIRTH2:9",
        "Go for the doctor|By the time you got back, there was a baby, and cake.|town+1" } },
    { "BIRTH2","The girl with the cow's name","knock at the door",WHENNEVER,0,0,
        "The girl who was born on the store floor is ~y now, and came to your gate. \"They named me after your cow,\" she said. \"Can I meet her?\"", {
        "Show her the cow's granddaughter|It licked her. \"Yes,\" she said, \"that makes sense.\"|calm+14 town+2 did:COWNAME",
        "Give her a calf|She walked it home on a ribbon, and named it after you.|harvest-1 calm+12 town+3 did:COWNAME",NULL } },
    { "BOOK1","The library","School",WHENTEACHER,0,0,
        "@ started a library, with nine books in it. # borrowed one months ago and hasn't brought it back. @ is very disappointed, and asked you to do something.", {
        "Go and get it back|50t|# is still reading it, one word at a time, with a finger. You sat down and did the last chapter together.|b+7 a+5 did:LIBRARY >BOOK2:3|# is using it to hold up the stove. You left it there.|a-1 b+1",
        "Give it a book, $1|There are ten. Six are the same one.|pay a+4 town+2 did:LIBRARY",
        "Say you'll whisper in there|You're very good at it.|a+1" } },
    { "BOOK2","# wrote one","The newspaper came",WHENNEVER,0,0,
        "# learned to read ~y years ago with one finger. # has written a book. It's called \"{My Stove/What I Think of @/Nine Books, and What Was Wrong with Them}\". It's six pages. @ has read it forty times and won't let anybody take it out.", {
        "Ask for the next one|It's eight pages. You're in it. You come out of it quite well.|b+7 a+3 calm+8 did:SIXPAGES",
        "Put it on the shelf yourself|There's ten, now, and one of them's from here.|b+5 a+4 town+4 did:SIXPAGES",NULL } },
    { "SNOW1","Snowed in at the store","Snowed In",WHENSHOP,0,0,
        "A blizzard came down so fast that eleven of you are stuck in % for the night. There's one stove, and @ only has beans. # snores. People are already getting on each other's nerves.", {
        "Play cards for boots|50k|You won everybody's boots. You gave them back, one at a time, for songs.|town+5 calm+8 learn+7 did:SNOWSTORE|You lost your boots. You walked home in two buckets.|calm+3 hurtyou+8 town+2 did:SNOWSTORE",
        "Start by telling them a secret|60t|Everybody told one after that. By morning you were all friends, and nobody will ever say what was said.|town+6 a+3 b+3 did:SNOWSECRET|Nobody else told one. It was very quiet.|town-1 calm+4 did:SNOWSECRET",
        "Go to sleep on the flour sacks|You woke up white all over, and @ screamed.|calm+5" } },
    { "TWIG1","The old tree","In the woods",WHENANY,0,0,
        "They want to cut down the big old oak to make the road straight. @ climbed up it on Wednesday, and won't come down until they stop.", {
        "Send up supper in a basket|Then other people did too. There's a line for the basket now.|a+7 town+3 did:OAK >TWIG2:1",
        "Climb up too|55w|There were nine of you up there by dark. You can see ~o.|a+8 calm+9 town+3 did:OAK >TWIG2:1|You fell on #, who was coming up behind you.|hurtyou+18 b+1 a+3 did:OAK >TWIG2:1",
        "Say it's only a tree|Everybody took a step away from you.|town-2" } },
    { "TWIG2","They've brought the big saw","In the woods",WHENNEVER,0,0,
        "The man who's supposed to cut the oak down is here, with a saw that needs two people. Nobody will hold the other end. @ is up in the tree, throwing acorns at him.", {
        "Take the other end, and saw badly|You pulled whenever he pulled. After an hour he worked it out, laughed, and went home. The tree stays.|a+8 town+4 calm+4 did:OAKSTANDS",
        "Say the road could go around it|60t|It does now, and there's a bench.|a+7 town+5 did:OAKSTANDS|He said the paper says straight. It took him four days. The tree's gone.|a+2 calm-8 did:OAKFELL >TWIG3:3",
        "Go home and shut the window|You heard it fall from your kitchen.|a-6 calm-8 did:OAKFELL >TWIG3:3" } },
    { "TWIG3","There's one coming up","Haunted Barn",WHENNEVER,0,0,
        "They cut down the big oak ~y years ago. This morning @ took you out there and moved some grass. There's a new one coming up, as long as your finger. @ put a tiny fence around it.", {
        "Bring it water|You take turns with @. Neither of you will ever sit under it, and that's all right.|a+7 calm+14 did:ACORN",
        "Keep it a secret|Nine people come out there at night with a cup of water, and each one thinks nobody else knows.|a+4 calm+10 did:ACORN",NULL } },
    { "FIDDLE1","A fiddle nobody can play","The heirloom",WHENSHOP,0,0,
        "There's an old fiddle in the window of %. Anybody who picks it up can play it, even if they never learned, and can't stop. # played for two days. @ wants to get rid of it.", {
        "Buy it, $3|It plays by itself in your barn at night, very softly. The cows give more milk.|pay harvest+4 a+3 calm+3 did:FIDDLE >FIDDLE2:3",
        "Play it|55m|You played till morning, beautifully, and you don't know how.|calm+12 learn+8 did:FIDDLE >FIDDLE2:2|You couldn't let go. They had to pull it off you on the second day.|hurtyou+15 calm-4 learn+8 did:FIDDLE >FIDDLE2:2",
        "Leave it alone|You were tapping your foot. You were halfway to ~o, tapping your foot.|calm-1" } },
    { "FIDDLE2","Whose fiddle it is","Mysterious Stranger",WHENNEVER,0,0,
        "{A very thin man/A lady with no shadow/A boy in a very old coat} knocked on your door after dark. \"That's my fiddle,\" the stranger said. \"I've been looking for it for ~y years.\"", {
        "Hand it over|The stranger played one last tune in your yard, so well that the frogs stopped to listen. Then there was nobody there.|calm+14 b+3 did:FIDDLEGONE",
        "Ask to hear it played first|50t|You and # heard the whole song, right to the end. Nobody else has ever heard the end.|calm+16 b+5 song did:FIDDLEGONE|You fell asleep listening, and woke up on the step. It was spring.|harvest-3 calm+4 did:FIDDLEGONE",NULL } },
    { "COW1","# says that's #'s cow","Lost Cow",WHENFARM,0,0,
        "There's a cow in your field. You're sure it's yours. # is sure it's #'s. @ came along to be the judge.", {
        "Let the cow decide|50f|It walked to you, and @ said that's that. # went home mad.|town+2 a+1 did:COWCOURT >COW2:2|It walked over to @, so nobody's sure now, and # took it home.|a+2 harvest-1 did:COWCOURT >COW2:2",
        "Let # have it|It really was yours. # brought it back on Thursday, very sorry.|b+5 calm+4 did:COWCOURT",
        "Say it's a bull|They both bent down to look, and you ran home with the cow.|harvest+1 b-3" } },
    { "COW2","There are two of them","Baby",WHENNEVER,0,0,
        "The cow you and # fought over had a calf. Now you're fighting over the calf. There's a lawyer, and @ brought a judge's hammer. # looks tired of it, to be honest.", {
        "Give # the calf|# named it Sorry. It's a lovely calf.|b+7 calm+6 town+2 did:SORRYCALF",
        "Share it, and name it Half|It lives with you on odd days and with # on even ones.|b+4 a+2 harvest+1 calm+3 did:SORRYCALF",
        "Let the lawyers decide|They said you each get half a calf, and sent a bill. You both kept the calf whole.|money-2 town+1" } },
    { "POT1","The biggest one ever","New Crop: Pumpkins",WHENFARM,0,0,
        "There's a pumpkin behind your barn, and it won't stop growing. It's {as big as a cow/pushing the barn over/big enough that kids play inside}. @ says somebody in ~o has a bigger one.", {
        "Feed it milk every night|50f|It took nine horses to get it to the fair, and it won.|money+13 town+4 near-2 did:PUMPKIN >POT2:1|It blew up in the night, like a cannon. They found seeds in the church.|harvest+2 calm+5 town+3 did:PUMPKINBANG",
        "Sing to it|It grew toward you, a bit.|calm+7 harvest+1 did:PUMPKIN >POT2:1",
        "Eat it|It's all you've eaten for a hundred days.|harvest+3 calm-2" } },
    { "POT2","What to do with it","Down the river",WHENNEVER,0,0,
        "The fair's over, and you've still got a pumpkin as big as a wagon. # says to hollow it out and float down the river in it. A crowd's already waiting at the water.", {
        "Get in and paddle|50f|You went eleven miles. People stood on the banks and took off their hats.|calm+15 town+7 b+4 did:PUMPKINBOAT|You went eleven feet. It was still the best thing anybody's seen all year.|calm+7 town+5 hurtyou+5 did:PUMPKINBOAT",
        "Put # in it|# floated off waving, and walked home the next day.|b+4 town+3 did:PUMPKINBOAT",
        "Make ~p out of it|There was some for everybody, twice.|town+4 calm+3" } },
    { "LETT1","A letter, forty years late","Letter",WHENOLD,0,0,
        "They took up the floor at the post office, and found a letter to @ under it. It got lost there forty years ago. It's from {somebody named Rose/a sweetheart who went west}, and @ is scared to open it.", {
        "Read it to @|\"I'll wait at the bridge on Sunday,\" it said. \"Marry me?\" @ never came, because @ never got it. \"I thought they'd changed their mind,\" said @.|a+8 calm+3 did:LATELETTER >LETT2:1",
        "Let @ read it alone|@'s lamp was on all night. It asked @ to come to the bridge on a Sunday, forty years ago, and get married.|a+4 did:LATELETTER >LETT2:1",
        "Say it's only an old letter|\"Yes,\" said @.|a-1" } },
    { "LETT2","It's Sunday","Supper for two",WHENNEVER,0,0,
        "The lost letter asked @ to come to the bridge on Sunday. That was forty years ago. Today's Sunday, and @ is going anyway. \"It's silly,\" said @. \"Nobody's going to be there.\"", {
        "Walk @ there|There was somebody standing on the bridge. \"You're late,\" they said.|a+12 calm+16 town+3 did:THEBRIDGE",
        "Run ahead and look first|There was somebody there. You ran back and couldn't get the words out, so you pointed. @ started running.|a+10 calm+16 hurt+10 did:THEBRIDGE",
        "Wish @ luck|@ came home after dark, whistling. That's all anybody knows.|a+5 calm+8 did:THEBRIDGE" } },
    { "CAR1","@ bought a car","The car",WHENRICH,1903,0,
        "@ bought a car, the first one in town. It goes {nine miles an hour/when it feels like it/very well, but backward}. @ wants to take you for a ride. # just had one, and is kissing the ground.", {
        "Get in|50s|You went fourteen miles an hour, downhill. You couldn't stop smiling for a week.|a+5 calm+10 learn+1 did:MOTORCAR >CAR2:2|You drove through the wall of #'s kitchen.|hurtyou+18 a+3 b-1 did:MOTORCAR >CAR2:1",
        "Race it with the ~n|The ~n won. It wasn't close. It didn't even know it was racing.|calm+8 town+3 a-1 did:CARRACE",
        "Offer to push it|It goes a lot better downhill.|a+2 calm+2" } },
    { "CAR2","The first ticket","Speed Trap",WHENNEVER,0,0,
        "~s stopped @ for driving too fast. It's the only car in town, and nobody has any way to tell how fast it was going. @ is asking for proof, and you were there.", {
        "Say you were walking beside it|That was true. ~s tore up the ticket.|a+5 town+1 did:TICKET",
        "Pay the ticket for @, $1|@ framed it. It's the first one in the county.|pay a+4 town+2 did:TICKET",
        "Hide in the bush with ~s|It's nice back there. ~s has sandwiches.|calm+5" } },
    { "PHONE1","The line's shared","The telephone",WHENSHOP,1895,0,
        "There's a telephone now, with nine houses on one wire, so everybody can hear everybody. You picked it up, and @ was telling somebody in ~o what's wrong with you.", {
        "Say \"I can hear you, you know\"|It got very quiet. Then you heard nine people hang up. @ sent a pie.|calm+4 town+2 did:PARTYLINE >PHONE2:1",
        "Say there's gold under your ~t|55t|You weren't talking to anybody. But in the morning there were forty people digging, and none of them would say why.|calm+10 town+1 did:PARTYLINE >PHONE2:1|You started laughing, so nobody believed it.|calm+4",
        "Hang up|You can still hear them. It's a small town.|" } },
    { "PHONE2","It rang in the middle of the night","The telephone",WHENNEVER,0,0,
        "It's two in the morning, and every telephone on the wire's ringing. It's #. \"I'm sick,\" said #. \"I didn't know who to call, so I called everybody.\"", {
        "Keep # talking till help comes|You talked about the weather. Nine other people were listening the whole time, and nobody hung up. # is fine now.|b+9 town+5 calm+6 did:NINEBREATHING",
        "Run over there|You got there in your nightshirt, and so did eight others. # is fine now.|b+8 town+5 hurtyou+3 did:NINEBREATHING",NULL } },
    { "MOVIE1","They're making a picture here","Picture Show",WHENANY,1912,0,
        "A man's making a moving picture in town, and needs somebody to be {the sheriff/the bad guy/the dead body}. He keeps looking at @, and says it's the perfect face.", {
        "Tell @ to do it|@ died nine times, and it got better every time. It showed in ~o, and people fainted.|a+4 cash+8 town+3 did:MOVIESTAR >MOVIE2:2",
        "Ask if you can be in it too|45t|You can see your elbow near the end. You've been to see it six times.|calm+9 town+2 did:MOVIESTAR|He said \"hold the horse\".|calm+3 did:MOVIESTAR",
        "Walk through the back of a scene|They left it in. People ask who that was.|calm+5 town+1" } },
    { "MOVIE2","@ is famous","Circus",WHENNEVER,0,0,
        "The moving picture came out, and @ is famous. Now @ wears sunglasses indoors and won't talk to old friends. # says @ still has a rake that belongs to #.", {
        "Make @ give the rake back|@ looked at it for a long time. \"I used to rake,\" said @. Then @ raked #'s whole yard, and was just @ again.|a+6 ab+20 sa-20 did:THERAKE",
        "Ask @ to sign a picture|It says \"To my friend, me.\" You could get $2 for it.|money+2 a+2 calm+2",NULL } }
};
/* End comma spacing override */

#endif
