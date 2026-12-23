#ifndef TALEBOOK10
#define TALEBOOK10

/* stories, see tales.c for how to read one */
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_step tale_book10[]={
    { "RVB1","@ wants to jump the river","Bridge Out",WHENRIVER,0,0,
        "@ built a ramp out of {church pews/a barn door/somebody's porch} and wants to go over ~e on {a horse/a very fast cow/a wheelbarrow}. # is selling tickets, and also bandages.", {
        "Help fix the ramp|50w|Up, over, and into #'s wash. Everybody saw it, and everybody saw more than they paid for.|town+4 a+5 did:RIVERJUMP|The ramp held. The river didn't move. @ came down in the middle.|hurt+30 a-2 did:RIVERWET >RVB2:2",
        "Buy a ticket $2|It was over in a second. You've thought about it for {a week/a month/years}.|pay calm+5 cashb+2 did:RIVERJUMP",
        "Hide the ramp|@ jumped anyway, off the roof.|a-4 hurt+20 did:RIVERWET >RVB2:3" } },
    { "RVB2","@ is building a bigger ramp","Bridge Out",WHENNEVER,0,0,
        "It took ~y years. It's got {wheels/a staircase/a flag}. @ won't say how high it goes, and birds are living on it. # is out of tickets.", {
        "Tell @ you're scared for them|@ sat down on the ramp and said, \"Me too.\" You ate {a pie/an onion/the tickets} up there. It's a nice view.|a+6 calm+6 did:RAMPVIEW",
        "Light the fuse|60s|There was a fuse? There was. @ landed in ~o and has friends there now.|near+6 a+4 did:RAMPFLY|The ramp flew. @ stayed.|a+2 calm+3 did:RAMPVIEW",NULL } },
    { "FRY1","The raft belongs to @ and so does the rope","Bridge Out",WHENRIVER,0,0,
        "@ runs a raft across ~e and charges {a penny/an egg/one secret} a trip. # says it's # that found the rope. They're both holding it, and the raft's in the middle with {a cow/the preacher/a wedding} on it.", {
        "Cut the rope|The raft went to ~o. They've written. They like it.|a-4 b-4 near+3 did:RAFTGONE",
        "Pull|45f|You got everybody in. They made you captain. There's a hat.|town+5 a+3 b+3 money+3 did:RAFTCAPTAIN|You're in the river now too. It's a nice group.|calm+3 a+2",
        "Tell them to each own one end|It works as long as nobody asks who owns the middle.|ab+25 did:RAFTEND >FRY2:3" } },
    { "FRY2","Somebody asked who owns the middle","Fence Dispute",WHENNEVER,0,0,
        "There's {a goat/a man with a stove/a small school} living in the middle of the raft, and it's been paying rent to {nobody/the river/both of them}. @ and # want it settled. They've sawed most of the way through already.", {
        "Buy the middle $3|You own six feet of raft. It's the best six feet you've ever had.|pay town+3 calm+4 did:RAFTMID",
        "Hand them a hammer|They nailed it back together and then to each other's pants.|ab+30 did:RAFTMID",
        "Let them saw|Now there's a left raft and a right raft, and they go in circles.|ab-30 feud did:RAFTHALF" } },
    { "WHL1","The wheel's stopped","The hat mill",WHENMILLER,0,0,
        "There's something in the works at the mill. @ {hears it breathing/has offered it bread/thinks it's a relative}. No flour until it comes out, and # has a wedding cake to make.", {
        "Reach in|50g|It was {a catfish/a boot with a foot-shaped fish in it/a very wet dog}. It lives with @ now.|a+6 shop+10 did:WHEELFISH|It reached back. You have nine fingers and a bandage that looks like ten.|hurtyou+20 a+3 did:WHEELBITE",
        "Play it a song|40m|It came out to listen. It was a beaver. It clapped.|a+5 calm+4 shop+8 did:WHEELFISH|It went further in.|shop-5",
        "Tell # there won't be any cake|# made one out of {potatoes/hay/buttons}. Everybody had seconds, to be nice.|b+3 shop-4" } },
    { "WHL2","@ grinds everything now","The hat mill",WHENMILLER,0,0,
        "@ found out you can put anything in a mill. So far it's {acorns/chairs/a piano}. The bread's been getting {louder/harder/browner}. # broke a tooth on a sharp.", {
        "Eat a loaf and say it's fine|You're regular now, in a way you weren't.|a+5 calm-3 >WHL3:2",
        "Tell @ it has to be wheat|\"All of it?\" said @. Business is up.|shop+12 a+2 did:JUSTWHEAT",
        "Bring your old fence|You got four sacks of fence back. The pigs love it.|harvest+2 a+4 did:FENCEFLOUR" } },
    { "WHL3","The doctor's asking about the bread","Health Scare",WHENNEVER,0,0,
        "# went to three houses this week and it was the bread at every one. @'s mill is on trial, and they've put {the stone/a loaf/the whole wheel} on the witness stand.", {
        "Speak for @|45t|You said nobody's ever died of too much chair. They let it go.|a+8 town+3 did:BREADTRIAL|You took a bite to prove it. They heard it in the back row.|town-3 shop-10 did:BREADTRIAL",
        "Speak for the stomachs|@ paid everybody in flour. Real flour. It took all winter.|a-4 b+4 shop-8 town+4 did:BREADTRIAL",NULL } },
    { "RVF1","It's bigger than the boat","Fishing Day",WHENRIVER,0,0,
        "There's something in ~e that {ate a duck/tows the raft/knows your name}. @ has been in the boat since Tuesday with {a rope/a ham on a hook/a fiddle} and won't come in until it's caught. # brings lunch and rows away fast.", {
        "Get in the boat|45g|It took you both to ~o and back. You let it go. It waved, with something.|a+7 near+3 calm+5 did:OURFISH|It got the ham, the hook and the boat. @ says it was worth the ham.|a+4 money-2 did:FISHBOAT >RVF2:4",
        "Tell @ it's a log|It's a log. It's a log that ate a duck.|a-3 >RVF2:3",
        "Feed it|It comes when you ring the dinner bell. So does @.|calm+4 a+2 did:OURFISH" } },
    { "RVF2","It's in the paper as a citizen","Fishing Day",WHENNEVER,0,0,
        "~y years on, and the thing in ~e has a name, a birthday and {a vote/a pew/a tab at the store}. @ takes care of the tab. A man from {the circus/a college/the soup factory} is here to buy it. # already shook his hand.", {
        "Tell him where it is|He went to look at it. It looked at him. Now there's an opening at {the circus/the college/the soup factory}.|town+4 a+5 did:FISHVOTE",
        "Buy it first $5|You own a fish you've never been in the same room as.|pay a+8 town+3 did:FISHVOTE",
        "Hold him to #'s handshake|The fish wouldn't go in the wagon. The wagon went in with the fish.|b-4 a-3 did:FISHWAGON" } },
    { "DIP1","The whole church is in the river","By the pond",WHENRIVER,0,0,
        "~r wants to do {everybody/all the husbands/the ones who fell asleep} in ~e this Sunday. @ can't swim and won't say so. # can swim and won't stop saying so.", {
        "Stand next to @|You held @ by the belt. Nobody saw. Something in the water said thank you.|a+9 calm+4 did:HELDBELT",
        "Teach @ to swim|45f|@ went across, and then back, and then to ~o.|a+7 learn+0 did:SWIMMER|@ sank politely.|a-2 hurt+20",
        "Ask if it can be done with a cup|There was a vote. That's how you get two churches. Not this time. It was close.|town-3 calm+3" } },
    { "RICE1","It'll hold","River Frozen",WHENRIVER,0,0,
        "~e froze. @ drove {a wagon/a piano/nine cows} out on it to show #, and now the ice is making {a noise like a door/a noise like a cello/no noise at all}. @ is standing very still and smiling.", {
        "Lie down and crawl out with a rope|55f|You got @, and most of the rest. You're friends with the ice now.|a+9 town+4 did:ICEOUT|You got @. The river got the rest. It hits the bridge on its way by.|a+6 bridge-20 did:ICELOST",
        "Yell advice|\"Get lighter!\" you yelled. @ threw a boot. It worked.|a+3 did:ICEOUT",
        "Bet # on it|You won $3. You don't feel good about how.|money+3 a-5 did:ICELOST" } },
    { "HGH1","@ is moving out to ~w","Moving in",WHENHIGH,0,0,
        "@ says there are too many people down here and is moving out to ~w with {a tent/one chair/a door}. # is helping carry, in order to be sure.", {
        "Carry the chair|You sat in it at the top. Nobody said a word for an hour. You see it.|a+6 calm+9 did:MOVEDUP >HGH2:3",
        "Tell @ you'd miss them|@ put the door down. It turned out that was all.|a+9 did:STAYEDDOWN",
        "Ask for the house|@ handed you the key. # looked at you all the way home.|money+4 b-4 did:MOVEDUP >HGH2:2" } },
    { "HGH2","There's a line to see @","The new preacher",WHENNEVER,0,0,
        "People heard somebody wise lives out at ~w. @ isn't wise. @ is {tired/out of soup/hiding}. But they come anyway, with {hams/questions/a sick cow}, and # is running the line.", {
        "Ask @ a real question|@ said, \"I don't know.\" You've never heard anybody say it so well.|calm+12 a+5 did:WISEONE",
        "Spread it around that @ bites|It got longer. Now it's people who like that.|a-2 town+2 cashb+5 did:WISEONE",
        "Bring soup|@ came home with you to get more. The line's still there. Nobody's told it.|a+9 did:CAMEDOWN" } },
    { "HGH3","@ wants a straight road","Railroad",WHENHIGH,0,0,
        "The street goes around ~w. @ has {a map/a ruler/a barrel of powder} and says it doesn't have to. # lives on the other side and likes it there.", {
        "Light it|45s|There's a hole now. It doesn't go all the way through. Bats like it.|town+3 a+4 did:BATHOLE|There's a hole in the street now, and ~w is fine.|town-6 a-2 did:BOOMROAD",
        "Help move the ruler|Drawn from over here, the road IS straight. @ looked at it for a while and went home happy.|a+6 b+5 did:STRAIGHT",
        "Go around with a cake|# was glad somebody came the long way.|b+8 calm+4" } },
    { "LED1","@ is mad at the spoon","Health Scare",WHENLEAD,0,0,
        "@ used to be the nicest person on the street. Now @ yells at {spoons/the sun/bread} and holds the wall when {walking/sitting/singing}. There's a blue line on @'s gums. # says it's the moon.", {
        "Look at @'s well|50d|There's a gray seam right across the bottom. You bring @ your water now, two pails a day.|a+10 lead-30 did:GRAYSEAM|It's wet and it's a well. You're no doctor.|a+2 >LED2:3",
        "Bring @ a new spoon|@ cried and hugged it, and then you, and then yelled at it.|a+4 >LED2:2",
        "Ask the moon|It's on #'s side.|b+2 >LED2:2" } },
    { "LED2","@ can't hold the pen","Health Scare",WHENNEVER,0,0,
        "@'s hands hang down like {gloves/fish/wet socks} now. @ laughs about it once a day. The cow that drinks from the same well {walks backward/fell over a flower/bites the fence}. # finally looked at the cow, and then at the well.", {
        "Fill the well in, tonight|@ was furious, for a month. Then @ picked up a pen.|a+8 lead-35 did:WELLFILLED",
        "Get @ to the hot springs $5|The water there smells terrible and it's the best thing @ ever drank.|pay a+9 lead-45 calm+4 did:HOTWATER",
        "Let # do it|# dug a new one, alone, in the dark, and hit # in the foot.|ab+45 lead-25 cashb-2 did:WELLFILLED" } },
    { "LED3","#'s kids are slow at school","School",WHENLEAD,0,0,
        "The teacher drew a map of who can't sit still and who can't add, and it goes {right down one street/around one pump/up #'s stairs}. @ drinks from the same pump, and @ has put {both boots on one foot/salt on the dog/the cat in the mail}.", {
        "Take the handle off the pump|Everybody yelled. By spring they'd stopped, and by summer they'd noticed.|town-2 calm+4 lead-25 leadb-25 did:PUMPHANDLE",
        "Show the map to ~m|55t|~m looked at it for a long time, and had grown up on that street.|town+7 lead-20 leadb-20 did:PUMPHANDLE|~m says it's a very nice map.|town-1",
        "Say kids are just like that|They weren't.|calm-6" } },
    { "SWT1","@'s cider is the sweetest","Bootlegger",WHENLEAD,0,0,
        "@ keeps cider in {a gray barrel/an old bullet pot/grandma's shiny jug}, and it comes out sweet with nothing in it. # has a mug every night and has stopped knowing {what day it is/the dog/which way's up}.", {
        "Trade @ for a wood one $2|The cider's sour now. # knows the dog again.|pay b+7 leadb-30 a+3 did:WOODBARREL",
        "Have a mug|It really is sweet. Your belly hurts and you're mad at a chair.|a+4 calm-4 >SWT2:2",
        "Put it in a pie|Everybody asked for the recipe, slowly.|town+2 lead+10 leadb+10 >SWT2:2" } },
    { "SWT2","First prize","County Fair",WHENNEVER,0,0,
        "@'s cider won the fair. Three judges had to be {helped home/told their names/turned around}. A company wants to {put it in bottles/buy the barrel/sell it to babies}. # is the only one saying no, very slowly.", {
        "Say no with #|You boiled a cup dry in front of everybody. There was a little gray button left.|town+8 b+6 a-2 lead-20 leadb-20 did:GRAYBUTTON",
        "Take a share|You made $6. ~o buys it by the barrel. ~o's gotten strange.|money+6 near-10 calm-5 did:SWEETCIDER",
        "Switch the barrel at night|60t|Nobody ever found out why it stopped winning.|calm+5 lead-20 leadb-20 did:WOODBARREL|@ caught you with a barrel on your back. It took a while to explain, and then @ got quiet.|a+6 lead-20 did:WOODBARREL" } },
    { "BFL1","Whose fault is the bridge","Bridge Out",WHENDEED+DEEDBRIDGEFELL,0,0,
        "Nine people stood on the bank and pointed. Most of them pointed at #, who {built it/painted it/leaned on it once}. @ was the last one off and says it {sighed/said something/was already tired}.", {
        "Point at the river|It was the river. Everybody knew that. It just doesn't have a door to knock on.|b+7 town+3 did:RIVERSFAULT",
        "Point at #|# left the hammer on your porch, and it isn't a gift.|b-8 town+2 >BFL2:2",
        "Get everybody a hammer|55w|It was up by Sunday. Nobody remembers pointing.|bridge+1 town+7 ab+20 did:HAMMERS|It was up by Sunday and down by Monday, but it was a nice Sunday.|town+3 did:HAMMERS" } },
    { "BFL2","# is building one alone","Bridge Out",WHENNEVER,0,0,
        "Every night, after work, by lamp. It's {beautiful/half done/upside down}. # hasn't said a word to anybody in ~y years except {\"nail\"/\"board\"/\"no\"}. @ goes and holds the lamp.", {
        "Hold the other end of the board|# looked at you for a while and then said \"nail.\"|b+9 bridge+1 calm+6 did:LONEBRIDGE",
        "Name it after #|It's the only one in the state with \"SORRY\" carved in the railing.|b+7 town+4 bridge+1 did:LONEBRIDGE",NULL } },
    { "BSW1","@ and the goose","Chicken Thief",WHENDEED+DEEDBRIDGESWAM,0,0,
        "@ went in with the bridge and came out with a goose. They haven't been apart since. The goose {sleeps in the bed/goes to church/hates #}. @ says it was the goose that did the swimming.", {
        "Ask the goose what happened|It told you. It took all day. You believe it.|a+6 calm+5 did:GOOSEHERO",
        "Give the goose a medal|There was a band. The goose bit the band.|town+5 a+5 did:GOOSEHERO >BSW2:4",
        "Ask what's for Christmas|@ hasn't had you over since, and the goose knows your road.|a-7 >BSW2:2" } },
    { "BSW2","The goose is sick","A funeral",WHENNEVER,0,0,
        "It's ~y years old in goose years, and that's a lot. @ hasn't left the {barn/chair/river bank}. Everybody it ever bit came by, and that's everybody. # brought corn.", {
        "Sit up with them|It bit you once, gently, near morning. There's a stone by the river now, and it's bigger than the mayor's.|a+10 calm+4 did:GOOSESTONE",
        "Get the doctor $2|He said, \"I treat people.\" @ looked at him. He treated it. It bit him and got better.|pay a+9 town+3 did:GOOSEWELL",NULL } },
    { "BUP1","The first toll","Tax Collector",WHENDEED+DEEDBRIDGEUP,0,0,
        "The new bridge has {a chair/a gate/a small house} on it this morning, and @ in it, asking for a penny. Nobody told @ to. # has crossed eleven times to argue about it and owes eleven cents.", {
        "Pay the penny|@ wrote your name in a book. It's the only name in the book.|a+4 calm+2 >BUP2:3",
        "Swim|You saved a penny. The trousers were $2.|money-2 a+2 calm+4",
        "Tell @ it belongs to everybody|\"Then everybody owes me,\" said @, and thought about it, and went home.|town+4 a-2 did:NOTOLL" } },
    { "BUP2","@ lives on the bridge now","Moving in",WHENNEVER,0,0,
        "There's {a stove/a garden/a bed and a fern} on it. @ knows who crosses, when, and {with whom/how fast/carrying what}. # crosses at night with a hat down low, and @ writes that down too.", {
        "Ask to see the book|45t|It's the best thing you've ever read. There's a chapter about you.|calm+8 a+3 did:BRIDGEBOOK|@ wrote down that you asked.|a-2 did:BRIDGEBOOK",
        "Warn #|# goes around by the ford now, in the hat, up to the neck.|b+7 a-3",
        "Bring @ curtains|It's a home now. You have to knock to cross.|a+8 did:BRIDGEHOUSE" } },
    { "FLD1","It isn't @'s piano","Flood",WHENDEED+DEEDFLOOD,0,0,
        "When ~e went back down there was a piano in @'s kitchen, and it isn't @'s. It's {playing by itself/full of fish/signed by somebody in Ohio}. # wants to know where #'s {stove/porch/left wall} went, and has started looking at pianos.", {
        "Send it back up the river|You rowed it eleven miles. A woman on a porch said, \"Put it anywhere.\"|a+4 town+3 calm+4 did:PIANOHOME",
        "Learn to play it|45m|You and @ know one song. It's the only one with fish in it.|a+7 calm+6 did:FISHPIANO|The fish complained.|a+2 did:FISHPIANO",
        "Trade it to # for the wall|Everybody has the wrong thing now, and nobody's mad.|ab+30 did:PIANOWALL" } },
    { "FLD2","The mark on the wall","Flood",WHENDEED+DEEDFLOOD,0,0,
        "@ painted a line on the {church/store/tavern} to show how high the water came. # says it was higher. They've been painting lines over each other's lines, and there's a line on the {steeple/moon/preacher} now.", {
        "Ask somebody who was in it|It was a cat. The cat pointed.|calm+5 ab+15 did:HIGHWATER",
        "Paint one yourself|Yours is the one they show visitors. It's a foot off the ground and shaped like a duck.|town+4 did:HIGHWATER",
        "Say it doesn't matter|They both turned around, with brushes.|a-3 b-3 ab+25" } },
    { "LDF1","Nobody'll drink with @","Health Scare",WHENDEED+DEEDLEADFOUND,0,0,
        "@ found the lead and told everybody to shut the wells. Now {the well digger/the pump man/half the street} wants @ gone, and somebody put {a duck/a note/a bucket of the water} on @'s step. # used to run the pump and is out of work.", {
        "Drink what's in @'s cup, in public|You both lived. People came around, a cup at a time.|a+10 town+5 did:STOODBY",
        "Get # work digging the new ones|# has dug eleven and hasn't hit anything gray. # apologized to @, down a hole, where it echoes.|b+8 ab+35 town+4 did:NEWWELLS",
        "Stay out of it|You heard the glass break from the porch.|calm-6 a-4 >LDF2:4" } },
    { "LDF2","They want to give @ a statue","What people say",WHENNEVER,0,0,
        "It took ~y years and {nine funerals/a man from the capital/one kid who could finally add}. The town would like to say sorry to @ with a statue. It's made of lead. # paid for it and doesn't see the problem.", {
        "Tell them|There was a long quiet, and then somebody laughed, and it was @.|town+5 a+8 b-2 did:LEADSTATUE",
        "Paint it so nobody can tell|@ can tell. @ waves at it.|a+3 b+4 did:LEADSTATUE",
        "Ask for a new pump instead|It has @'s name on it, and everybody touches it twice a day.|a+10 town+6 did:PUMPNAME" } },
    { "PIP1","There's somebody in @'s pipes","Somebody's still here",WHENDEED+DEEDPIPES,0,0,
        "@ has had a faucet for a month and it {talks/sings hymns/argues} at night. It sounds like #. # lives next door, and has a faucet too, and has been having a private talk with it.", {
        "Listen|You know what # thinks of everybody now. It's mostly nice. It's not nice about your hat.|calm+4 b+3 did:PIPETALK",
        "Talk back|50t|\"This is your conscience,\" you said. # has fixed the fence, paid the store and quit cards.|town+5 b+4 did:PIPETALK|# knew it was you. # has known your voice for years.|b+4 a+2",
        "Tell # about the pipe|# turned gray. They have supper together now, so nothing has to go by pipe.|ab+40 did:PIPESUPPER" } },
    { "DRN1","The frogs want it back","The swamp",WHENDEED+DEEDDRAINED,0,0,
        "@ dug the ditch, and now there are frogs in {@'s bed/the church/the soup}. They sit in rows facing @. # built a house where the swamp was, and it's {going down/humming/got a step missing every morning}.", {
        "Dig them a pond|They moved in that night. One of them stayed at @'s. It has its own chair.|a+5 town+4 calm+4 did:FROGPOND",
        "Jack up #'s house|50w|It's level. It's level with the roof next door, but it's level.|b+8 did:SINKHOUSE|You found the last three steps. They were fine down there.|b+3 did:SINKHOUSE",
        "Have a frog supper|Everybody came. The ones in rows watched.|town+4 calm-3 a+2" } },
    { "LVE1","There's a hole in the wall","Flood",WHENDEED+DEEDLEVEE,0,0,
        "It's the size of {a thumb/a cat/a head}, and @ has {a thumb/a cat/a head} in it. @'s been there since supper, and can't go anywhere, and would like {some soup/to be told a story/# not to hear about this}.", {
        "Take a turn|You did the night. It's peaceful. You can hear the river thinking about it.|a+8 calm+6 did:HOLEWATCH",
        "Fill it properly|60f|Dirt, straw, one hat. @ got the thumb back and shook your hand with it.|a+6 town+4 did:HOLEWATCH|The hole's bigger. You've both got an arm in now.|a+5 calm-2 did:HOLEWATCH",
        "Go get #|# laughed until # had to sit down, and sat on the hole. It's holding.|b+3 a-3 ab-10 did:HOLESAT" } },
    { "SPR1","@ sells the bad water","Snake Oil",WHENANY,0,0,
        "The water at @'s smells like {eggs/a wet dog's opinion/an argument}. @ painted \"HEALTH\" on the well and charges {a dime/a hat/by the smell}. # has been in the tub since {Monday/Easter/before you came}.", {
        "Get in|60d|Your back stopped hurting. Everything else started smelling.|calm+9 a+4 cash+5 did:SMELLYBATH|You came out orange.|calm+3 cash+3 a+3 did:SMELLYBATH",
        "Write them a sign|\"IT CAN'T HURT, PROBABLY.\" People came from three counties.|a+6 cash+9 near+4 did:SMELLYBATH",
        "Pull the plug|# is smaller than people remembered.|a-5 b+2" } },
    { "NCK1","Everybody's wearing scarves","General Store",WHENANY,0,0,
        "It's July. @ has one on, and # has one on, and under them their necks are {round/very round/arguing}. The doctor says there's something missing in the water, and that people by the sea don't get it, and {to eat a fish/to move to the sea/nobody knows}.", {
        "Send away for sea salt $2|It came in a barrel with a crab in it. By spring the scarves were off.|pay a+5 b+5 town+5 did:SEASALT",
        "Wear one too|Now it's what everybody's wearing in ~o, too.|a+4 b+4 near+3 did:SCARVES",
        "Keep the crab|There was no crab. Then one day there was.|calm+5" } }
};
/* End comma spacing override */

#endif
