#ifndef TALEBOOK10
#define TALEBOOK10

/* stories, see tales.c for how to read one */
/* Begin comma spacing override so lots of rows fit on a line */
const struct tale_step tale_book10[]={
    { "RVB1","@ wants to jump the river","Bridge Out",WHENRIVER,0,0,
        "@ built a ramp out of {church pews/a barn door/somebody's porch} and wants to go over ~e on {a horse/a very fast cow/a wheelbarrow}. # is selling tickets, and also bandages.", {
        "Help fix the ramp|50w|@ went up, over the river, and into #'s laundry. Everybody cheered.|town+4 a+5 did:RIVERJUMP|@ went up, and came down in the middle of the river.|hurt+30 a-2 did:RIVERWET >RVB2:2",
        "Buy a ticket $2|It was over in a second. You've thought about it for {a week/a month/years}.|pay calm+5 cashb+2 did:RIVERJUMP",
        "Hide the ramp|@ jumped anyway, off the roof.|a-4 hurt+20 did:RIVERWET >RVB2:3" } },
    { "RVB2","@ is building a bigger ramp","Bridge Out",WHENNEVER,0,0,
        "@ has spent ~y years building an even bigger ramp to jump the river. It's so tall that birds live on it. @ is standing at the bottom, looking up, and doesn't look well.", {
        "Say you're scared for @|\"Me too,\" said @. You both climbed up and had lunch there instead. It's a nice view.|a+6 calm+6 did:RAMPVIEW",
        "Say go for it|60s|@ flew over the river, over the trees, and landed in ~o.|near+6 a+4 did:RAMPFLY|The ramp fell over before @ got to the top. @ is fine.|a+2 calm+3 did:RAMPVIEW",NULL } },
    { "FRY1","Two owners, one ferry","Bridge Out",WHENRIVER,0,0,
        "There's a raft that takes people across ~e. @ built the raft, and # owns the rope. They're fighting over who gets the money, and the raft's stuck in the middle with {a cow/the preacher/a wedding} on it.", {
        "Cut the rope|It floated off to ~o, with everybody on it. They like it there.|a-4 b-4 near+3 did:RAFTGONE",
        "Pull it in yourself|45f|You got everybody to shore. They call you captain now.|town+5 a+3 b+3 money+3 did:RAFTCAPTAIN|You fell in. It's nice in there.|calm+3 a+2",
        "Say each of them owns one end|It works as long as nobody asks who owns the middle.|ab+25 did:RAFTEND >FRY2:3" } },
    { "FRY2","Somebody asked who owns the middle","Fence Dispute",WHENNEVER,0,0,
        "@ owns one end of the raft, and # owns the other. Now {a man with a stove/a goat/a small school} has moved into the middle, and they can't agree who gets the rent. They're sawing it in half.", {
        "Buy the middle $3|You own six feet of raft. It's the best six feet you've ever had.|pay town+3 calm+4 did:RAFTMID",
        "Make them nail it back together|They nailed it to each other's pants, too, and had to laugh.|ab+30 did:RAFTMID",
        "Let them saw it|Now there are two rafts, and they both go in circles.|ab-30 feud did:RAFTHALF" } },
    { "WHL1","The wheel's stopped","The hat mill",WHENMILLER,0,0,
        "The mill wheel's stuck. Something's alive down in there, and @ can hear it breathing. There's no flour until it comes out, and # needs a wedding cake.", {
        "Reach in|50g|You pulled out {a giant catfish/a very wet dog/a beaver}. It lives with @ now.|a+6 shop+10 did:WHEELFISH|It bit you.|hurtyou+20 a+3 did:WHEELBITE",
        "Play it a song|40m|It was a beaver. It came out to listen, and it clapped.|a+5 calm+4 shop+8 did:WHEELFISH|It went further in.|shop-5",
        "Tell # there won't be a cake|# made one out of potatoes. Everybody was very polite about it.|b+3 shop-4" } },
    { "WHL2","The strange flour","The hat mill",WHENMILLER,0,0,
        "@ found out the mill will grind anything, and it's cheaper than wheat. So far it's been {acorns/chairs/a piano}. Everybody's bread tastes strange, and # broke a tooth.", {
        "Eat some and say it's fine|You're regular now, in a way you weren't.|a+5 calm-3 >WHL3:2",
        "Tell @ it has to be wheat|\"All of it?\" said @. Business is up.|shop+12 a+2 did:JUSTWHEAT",
        "Bring your old fence to grind up|You got four sacks of fence flour back. The pigs love it.|harvest+2 a+4 did:FENCEFLOUR" } },
    { "WHL3","The doctor's asking about the bread","Health Scare",WHENNEVER,0,0,
        "People got sick from the bread, and # worked out it's because @ grinds up chairs in the mill. Now @ is on trial.", {
        "Speak up for @|45t|You said nobody ever died from eating chair. They let @ go.|a+8 town+3 did:BREADTRIAL|You ate some to prove it was safe. Everybody heard the crunch.|town-3 shop-10 did:BREADTRIAL",
        "Speak up for the sick people|@ had to give everybody real flour, all winter.|a-4 b+4 shop-8 town+4 did:BREADTRIAL",NULL } },
    { "RVF1","The monster in the river","Fishing Day",WHENRIVER,0,0,
        "There's something huge in ~e. It {ate a duck/pulls boats around}. @ has been out in a boat for days, trying to catch it with {a ham on a hook/a rope}, and won't come home.", {
        "Get in the boat with @|45g|You caught it. It pulled you both all the way to ~o and back, so you let it go. It waved.|a+7 near+3 calm+5 did:OURFISH|It got the ham, the hook and the boat.|a+4 money-2 did:FISHBOAT >RVF2:4",
        "Say it's only a log|\"Logs don't eat ducks,\" said @.|a-3 >RVF2:3",
        "Feed it|It comes when you ring the dinner bell. So does @.|calm+4 a+2 did:OURFISH" } },
    { "RVF2","Somebody wants to buy the river monster","Fishing Day",WHENNEVER,0,0,
        "People love the river monster now. It's got a name, a birthday, and a bill at the store that @ pays. A man from the circus wants to buy it, and # already shook his hand and said yes.", {
        "Show him where it lives|He looked at it, and it looked at him. He left without his hat.|town+4 a+5 did:FISHVOTE",
        "Buy it first, $5|You own a fish you've never been in the same room as.|pay a+8 town+3 did:FISHVOTE",
        "Say a deal's a deal|It wouldn't fit in the wagon, so it ate the wagon.|b-4 a-3 did:FISHWAGON" } },
    { "DIP1","The whole church is in the river","By the pond",WHENRIVER,0,0,
        "~r is baptizing people in the river on Sunday, all the way under. @ is supposed to go, and can't swim, and is too embarrassed to say so.", {
        "Stand next to @ and hold on|You held @ by the belt the whole time, and nobody noticed.|a+9 calm+4 did:HELDBELT",
        "Teach @ to swim|45f|@ learned in one afternoon, and swam all the way to ~o.|a+7 learn+0 did:SWIMMER|@ sank.|a-2 hurt+20",
        "Ask if a cup of water would do|They argued about it for hours, and nobody went in at all.|town-3 calm+3" } },
    { "RICE1","It'll hold","River Frozen",WHENRIVER,0,0,
        "~e froze over. @ drove {a wagon/a piano/nine cows} out on the ice to show # it was safe. Now it's cracking, and @ is standing very still.", {
        "Crawl out there with a rope|55f|You got @, and most of the rest. You're friends with the ice now.|a+9 town+4 did:ICEOUT|You got @. Everything else went through the ice, and hit the bridge.|a+6 bridge-20 did:ICELOST",
        "Yell at @ to throw things off|@ threw off everything heavy, and walked home.|a+3 did:ICEOUT",
        "Bet # that it breaks|You won $3. @ got out, wet, and heard about the bet.|money+3 a-5 did:ICELOST" } },
    { "HGH1","@ is moving out to ~w","Moving in",WHENHIGH,0,0,
        "@ says there are too many people in town, and is moving out to ~w to live alone. # is helping to carry things.", {
        "Help carry a chair up|You both sat up there for an hour, and didn't talk. You can see why @ likes it.|a+6 calm+9 did:MOVEDUP >HGH2:3",
        "Tell @ you'd miss them|@ put the bags down. Nobody had ever said that before. @ is staying.|a+9 did:STAYEDDOWN",
        "Ask if you can have @'s house|@ gave you the key. # didn't like that.|money+4 b-4 did:MOVEDUP >HGH2:2" } },
    { "HGH2","There's a line to see @","The new preacher",WHENNEVER,0,0,
        "@ moved out to ~w to be alone, and now people think @ is a wise old hermit. There's a line to ask @ questions. @ isn't wise, and just wants some quiet.", {
        "Ask @ something you really want to know|\"I don't know,\" said @. It was a relief to hear somebody say it.|calm+12 a+5 did:WISEONE",
        "Tell everybody that @ bites|The line got longer.|a-2 town+2 cashb+5 did:WISEONE",
        "Bring @ some soup|@ came home with you to get more, and stayed in town.|a+9 did:CAMEDOWN" } },
    { "HGH3","@ wants a straight road","Railroad",WHENHIGH,0,0,
        "The road goes around ~w. @ has a barrel of gunpowder, and wants to blow a hole through so it can go straight. # lives over there, and likes it the way it is.", {
        "Light the gunpowder|45s|There's a hole now, but it doesn't go all the way through. Bats live in it.|town+3 a+4 did:BATHOLE|It blew up the road instead.|town-6 a-2 did:BOOMROAD",
        "Turn @'s map a bit|If you hold it like that, the road's straight. @ went home happy.|a+6 b+5 did:STRAIGHT",
        "Bring # a cake|# was glad somebody came the long way.|b+8 calm+4" } },
    { "LED1","@ is mad at the spoon","Health Scare",WHENLEAD,0,0,
        "@ used to be the nicest person on the street. Now @ yells at everybody, {even spoons/even the sun}, and shakes, and has a blue line on the gums. It's lead, from the well water. Nobody knows that yet.", {
        "Go and look down @'s well|50d|There's a gray stripe of lead right across the bottom. You bring @ your water now, and @ is getting better.|a+10 lead-30 did:GRAYSEAM|It's a well, and it's wet. You didn't see anything wrong.|a+2 >LED2:3",
        "Bring @ a present|@ cried, hugged you, and then yelled at you.|a+4 >LED2:2",
        "Ask # what it is|# says it's the moon.|b+2 >LED2:2" } },
    { "LED2","@ can't hold the pen","Health Scare",WHENNEVER,0,0,
        "@ is worse. @'s hands hang down, and can't hold a pen. The cow that drinks from the same well {walks backward/keeps falling over}. # looked at the cow, and then at the well. It's the water.", {
        "Fill in the well|@ was furious for a month. Then @ picked up a pen.|a+8 lead-35 did:WELLFILLED",
        "Take @ to the hot springs, $5|The water there smells terrible and it's the best thing @ ever drank.|pay a+9 lead-45 calm+4 did:HOTWATER",
        "Help # dig @ a new well|# dug it all night, and hit # in the foot. @ is getting better.|ab+45 lead-25 cashb-2 did:WELLFILLED" } },
    { "LED3","#'s kids are slow at school","School",WHENLEAD,0,0,
        "The teacher noticed that all the kids who can't learn or sit still live on one street, and drink from one pump. #'s kids are on that street, and so is @. There's lead in the water.", {
        "Take the handle off the pump|Everybody was mad, because they had to walk farther. By summer the kids could add.|town-2 calm+4 lead-25 leadb-25 did:PUMPHANDLE",
        "Show ~m the teacher's map|55t|~m had grown up on that street, and closed the pump that day.|town+7 lead-20 leadb-20 did:PUMPHANDLE|~m says it's a very nice map.|town-1",
        "Say some kids are just like that|They weren't.|calm-6" } },
    { "SWT1","@'s cider is the sweetest","Bootlegger",WHENLEAD,0,0,
        "@'s cider is the sweetest in town, and nobody knows why. It's the barrel. It's made of lead, and lead tastes sweet, and it makes you sick. # drinks it every night, and can't remember what day it is.", {
        "Give @ a wooden barrel, $2|The cider's sour now, and # is getting better.|pay b+7 leadb-30 a+3 did:WOODBARREL",
        "Drink a mug|It's delicious. Your stomach hurts, and you're mad at a chair.|a+4 calm-4 >SWT2:2",
        "Bake it in a pie|Everybody at the bake sale felt terrible.|town+2 lead+10 leadb+10 >SWT2:2" } },
    { "SWT2","First prize","County Fair",WHENNEVER,0,0,
        "@'s cider won first prize at the fair, and three judges had to be helped home. A company wants to sell it all over the country. # is the only one who thinks something's wrong with it.", {
        "Prove that # is right|You boiled a cup of it dry in front of everybody, and there was a little gray button of lead left in it.|town+8 b+6 a-2 lead-20 leadb-20 did:GRAYBUTTON",
        "Ask for a share of the money|You got paid. ~o buys it by the barrel, and everybody in ~o has gotten strange.|money+6 near-10 calm-5 did:SWEETCIDER",
        "Swap the lead barrel at night|60t|Nobody ever found out why it stopped winning, or why they felt better.|calm+5 lead-20 leadb-20 did:WOODBARREL|@ caught you. You explained, and @ got very quiet, and thanked you.|a+6 lead-20 did:WOODBARREL" } },
    { "BFL1","Whose fault is the bridge","Bridge Out",WHENDEED+DEEDBRIDGEFELL,0,0,
        "The bridge fell down, and everybody wants somebody to blame. Most of them blame #, who {built it/painted it/leaned on it once}.", {
        "Say it was the river's fault|Everybody knew that, really.|b+7 town+3 did:RIVERSFAULT",
        "Blame #|# hasn't talked to anybody since.|b-8 town+2 >BFL2:2",
        "Get everybody a hammer|55w|It was up again by Sunday, and nobody remembers who they were mad at.|bridge+1 town+7 ab+20 did:HAMMERS|It was up by Sunday, and down again by Monday. It was a nice Sunday.|town+3 did:HAMMERS" } },
    { "BFL2","# is building one alone","Bridge Out",WHENNEVER,0,0,
        "Everybody blamed # when the bridge fell. So # has been building a new one, alone, every night, for ~y years, and won't talk to anybody. @ goes and holds the lamp.", {
        "Hold the other end of the board|# looked at you for a while, and then said \"nail\".|b+9 bridge+1 calm+6 did:LONEBRIDGE",
        "Name it after #|It's the only one in the state with \"SORRY\" carved in the railing.|b+7 town+4 bridge+1 did:LONEBRIDGE",NULL } },
    { "BSW1","@ and the goose","Chicken Thief",WHENDEED+DEEDBRIDGESWAM,0,0,
        "@ was on the bridge when it fell, and says a goose pulled @ out of the river. They haven't been apart since. The goose {sleeps in the bed/goes to church/hates #}.", {
        "Ask @ how it happened|@ told it all day, and the goose nodded at the right places. You believe it.|a+6 calm+5 did:GOOSEHERO",
        "Give the goose a medal|There was a band. The goose bit the band.|town+5 a+5 did:GOOSEHERO >BSW2:4",
        "Ask if it's for Christmas dinner|@ won't have you over anymore. The goose follows you home and hisses.|a-7 >BSW2:2" } },
    { "BSW2","The goose is sick","A funeral",WHENNEVER,0,0,
        "The goose that saved @'s life is old and sick. @ won't leave it. Everybody it ever bit came by to say goodbye, and that's everybody.", {
        "Sit up with them all night|It died near morning. There's a stone for it by the river now.|a+10 calm+4 did:GOOSESTONE",
        "Get the doctor $2|\"I treat people,\" said the doctor. @ looked at him, so he did it. It got better, and bit him.|pay a+9 town+3 did:GOOSEWELL",NULL } },
    { "BUP1","The first toll","Tax Collector",WHENDEED+DEEDBRIDGEUP,0,0,
        "There's a new bridge, and this morning @ is sitting on it in a chair, asking everybody for a penny to cross. Nobody told @ to do that. # has crossed eleven times to argue about it.", {
        "Pay the penny|@ wrote your name in a book. It's the only name in the book.|a+4 calm+2 >BUP2:3",
        "Swim across|You saved a penny, and ruined your pants.|money-2 a+2 calm+4",
        "Say the bridge belongs to everybody|@ thought about it, and went home.|town+4 a-2 did:NOTOLL" } },
    { "BUP2","@ lives on the bridge now","Moving in",WHENNEVER,0,0,
        "@ charged people a penny on the bridge for so long that @ lives on it now, with {a stove/a garden/a bed}. @ writes down who crosses, and when. # crosses at night, and doesn't want anybody to know.", {
        "Ask to read @'s book|45t|You've never read anything so good. There's a chapter about you.|calm+8 a+3 did:BRIDGEBOOK|@ wrote down that you asked.|a-2 did:BRIDGEBOOK",
        "Warn #|# wades across the river now, in a hat.|b+7 a-3",
        "Bring @ curtains|It's a real home now. You have to knock to cross.|a+8 did:BRIDGEHOUSE" } },
    { "FLD1","It isn't @'s piano","Flood",WHENDEED+DEEDFLOOD,0,0,
        "There was a flood, and when the water went down there was a piano in @'s kitchen. It isn't @'s. #'s stove floated away, and # thinks whoever has a piano should give it to #.", {
        "Find who it belongs to|You rowed it eleven miles up the river. A woman on a porch cried when she saw it.|a+4 town+3 calm+4 did:PIANOHOME",
        "Learn to play it|45m|You and @ know one song. It's the only one with fish in it.|a+7 calm+6 did:FISHPIANO|You're no good at it, and there's a fish in it.|a+2 did:FISHPIANO",
        "Give it to # for some firewood|@ has wood and # has a piano, and everybody's happy.|ab+30 did:PIANOWALL" } },
    { "FLD2","The mark on the wall","Flood",WHENDEED+DEEDFLOOD,0,0,
        "@ painted a line on the {church/store} to show how high the flood came. # says it was higher, and painted another one. They keep going, and now there's a line on the steeple.", {
        "Ask somebody who was in the water|It was an old man in a tree. He showed them, and they were both wrong.|calm+5 ab+15 did:HIGHWATER",
        "Paint one yourself|Yours is the one they show visitors. It's a foot off the ground and shaped like a duck.|town+4 did:HIGHWATER",
        "Say it doesn't matter|They both turned around, with brushes.|a-3 b-3 ab+25" } },
    { "LDF1","Nobody'll drink with @","Health Scare",WHENDEED+DEEDLEADFOUND,0,0,
        "@ found out there was lead in the water, and told everybody to close their wells. Now they're mad at @ for it. # ran the pump, and is out of work, and put {a dead duck/a bucket of the bad water} on @'s step.", {
        "Drink clean water with @, in public|Everybody saw you both get healthier, and they came around.|a+10 town+5 did:STOODBY",
        "Get # a job digging new wells|# has dug eleven, all clean, and said sorry to @.|b+8 ab+35 town+4 did:NEWWELLS",
        "Stay out of it|You heard the glass break from the porch.|calm-6 a-4 >LDF2:4" } },
    { "LDF2","They want to give @ a statue","What people say",WHENNEVER,0,0,
        "~y years ago @ warned everybody about lead in the water, and they were awful about it. Now they know @ was right. They want to say sorry with a statue of @. # had it made, out of lead.", {
        "Tell them it's made of lead|It got quiet, and then somebody laughed, and it was @.|town+5 a+8 b-2 did:LEADSTATUE",
        "Paint it so nobody can tell|@ can tell. @ waves at it.|a+3 b+4 did:LEADSTATUE",
        "Ask for a clean new pump instead|It has @'s name on it, and everybody touches it twice a day.|a+10 town+6 did:PUMPNAME" } },
    { "PIP1","There's somebody in @'s pipes","Somebody's still here",WHENDEED+DEEDPIPES,0,0,
        "@ just got a faucet, and at night there's a voice in it. It's #, next door, on the same pipe. # thinks nobody can hear, and tells the faucet everything.", {
        "Listen|You know what # thinks of everybody now. It's mostly nice.|calm+4 b+3 did:PIPETALK",
        "Talk back through the pipe|50t|\"This is your conscience,\" you said. # paid every bill and fixed the fence.|town+5 b+4 did:PIPETALK|# knew it was you right away.|b+4 a+2",
        "Tell # that people can hear|# went white. Now they just talk to each other, over supper.|ab+40 did:PIPESUPPER" } },
    { "DRN1","The frogs want it back","The swamp",WHENDEED+DEEDDRAINED,0,0,
        "@ dug a ditch to dry out the swamp, and all the frogs moved into town. They're in {@'s bed/the church/the soup}. # built a house where the swamp was, and it's sinking.", {
        "Dig them a pond|They moved in that night. One stayed at @'s, and has its own chair.|a+5 town+4 calm+4 did:FROGPOND",
        "Lift up #'s house|50w|It's level. It's level with the roof next door, but it's level.|b+8 did:SINKHOUSE|It sank again. It's a one-story house now.|b+3 did:SINKHOUSE",
        "Have a frog supper|Everybody came. The ones in rows watched.|town+4 calm-3 a+2" } },
    { "LVE1","There's a hole in the wall","Flood",WHENDEED+DEEDLEVEE,0,0,
        "There's a leak in the wall that holds the river back, and @ is plugging it with one arm. @ has been there since supper, can't let go, and would like some soup.", {
        "Take a turn holding it|You held it all night, and in the morning they fixed it.|a+8 calm+6 did:HOLEWATCH",
        "Fill it properly|60f|Dirt, straw and one hat. It held, and @ shook your hand.|a+6 town+4 did:HOLEWATCH|The hole got bigger. You've both got an arm in it now.|a+5 calm-2 did:HOLEWATCH",
        "Go get #|# laughed so hard that # fell down on the hole, and plugged it.|b+3 a-3 ab-10 did:HOLESAT" } },
    { "SPR1","@ sells the bad water","Snake Oil",WHENANY,0,0,
        "The water in @'s well stinks of {eggs/wet dog}. So @ painted \"HEALTH\" on a sign, and charges people to sit in it. # has been in there since Monday.", {
        "Get in|60d|Your back stopped hurting. You smell awful.|calm+9 a+4 cash+5 did:SMELLYBATH|You came out orange.|calm+3 cash+3 a+3 did:SMELLYBATH",
        "Write @ a better sign|\"CAN'T HURT, PROBABLY.\" People came from three counties.|a+6 cash+9 near+4 did:SMELLYBATH",
        "Pull the plug|# is mad at @, and @ is mad at you.|a-5 b+2" } },
    { "NCK1","Everybody's wearing scarves","General Store",WHENANY,0,0,
        "Everybody's wearing a scarf, and it's July. There's no iodine in the water here, so people's necks swell up, and @ and # don't want anybody to see. The doctor says people who live by the sea never get it.", {
        "Send away for sea salt, $2|That was it. By spring the scarves were off.|pay a+5 b+5 town+5 did:SEASALT",
        "Wear a scarf too|Now it's in fashion, and nobody has to be embarrassed.|a+4 b+4 near+3 did:SCARVES",
        "Say it's a nice scarf|\"Thank you,\" said @, and pulled it up higher.|calm+5" } }
};
/* End comma spacing override */

#endif
