#ifndef SOULYEAR
#define SOULYEAR

/*
A year inside everybody's head. They meet, like or can't stand each other, get good at things, get hurt, want things, tell
stories about each other, steal, go on trial (sometimes for what somebody else did), start clubs and walk out of them, and
once in a while somebody locks the barn and makes something with a name. It starts 50 years before you came, so the town
has a past already. Everything gets written down as a deed, and only the loud ones go in the town's book.
*/

int stache_of(const struct person* p,int year);
void standing_add(int change);

/* Begin comma spacing override so lots of rows fit on a line */
const char* nature_names[NATURES]={ "Brave","Greedy","Kind","Proud","Curious","Honest","Hot-headed","Religious" };
const char* nature_low[NATURES]={ "Hides from geese.","Would give you both shoes.","Would sell you a wet match.","Apologizes to furniture.","Has never asked a question.","Lies about the weather.","Has never raised their voice.","Sleeps through church." };
const char* nature_high[NATURES]={ "Would arm-wrestle a storm.","Counts your money too.","Feeds every cat there is.","Walks like there's a parade.","Took the clock apart. Twice.","Corrects the preacher.","Has fought a door.","Prays for the crops by name." };
const char* skill_names[SKILLS]={ "Farming","Smithing","Woodwork","Cooking","Shooting","Doctoring","Talking","Cards","Music","Sewing" };
const char* need_names[NEEDS]={ "Company","Church","A drink","Good work","Quiet","Family" };
#define WISHES 10
const char* wish_names[WISHES]={ "get married","have five kids","be the best at something","make something people remember","be rich","be the mayor","run a club","have one real friend","see the last of an animal with a name","live to be 80" };
#define WOUNDKINDS 9
const char* wound_names[WOUNDKINDS]={ "","a lost finger","a broken leg","a bad back","a burned hand","a bite","a missing ear","cracked ribs","a wooden leg" };
const int wound_stays[WOUNDKINDS]={ 0,1,0,1,0,0,1,0,1 };
#define MEMWED 1
#define MEMKID 2
#define MEMBURIED 3
#define MEMROBBED 4
#define MEMJAIL 5
#define MEMWRONG 6
#define MEMBEAST 7
#define MEMHURT 8
#define MEMMADE 9
#define MEMFRIEND 10
#define MEMLOVE 11
#define MEMSAVED 12
#define MEMWISH 13
#define MEMGIFT 14
#define MEMFELLOUT 15
#define MEMTALK 16
#define MEMTAUGHT 17
#define MEMFIRE 18
#define MEMTRIP 19
#define MEMKINDS 20
const char* memory_text[MEMKINDS]={ "","Thinks about the day they married @.","Remembers the night @ was born.","Misses @.","Knows @ stole from them.","Went to jail over @.",
    "Went to jail for something they never did.","Dreams about teeth.","Still feels the day they got hurt.","Made something with a name.","Is glad @ came to town.","Loved @ and never said so.",
    "Would be dead without @.","Got what they always wanted.","Smiles about something @ did for them.","Hasn't forgiven @.","Heard what people say about them.","Learned a trade from @.","Still smells smoke.","Went somewhere in a wagon with @." };
#define ADJECTIVES 30
const char* thing_words[ADJECTIVES]={ "Weeping","Patient","Crooked","Last","Midnight","Holy","Stubborn","Golden","Whispering","Hungry","Eternal","Lonesome","Forgiving","Thundering","Humble","Forbidden","Merciful","Second","Dreaming","Jealous",
    "Honest","Terrible","Blessed","Wandering","Silent","Burning","Ancient","Grateful","Unfinished","Laughing" };
const char* thing_nouns[THINGKINDS]={ "Shovel","Skillet","Quilt","Fiddle","Chair","Rifle","Almanac","Rug" };
const int thing_skill[THINGKINDS]={ SKILLSMITH,SKILLCOOK,SKILLSEW,SKILLMUSIC,SKILLWOOD,SKILLSHOOT,SKILLTALK,SKILLSHOOT };
void add_wild(char* text,int kind);
void add_dig(char* text,int kind);
void add_plot(char* text,int x);
void add_paper(char* text,int x);
int pack_sect(int n);
void add_idea(char* text,int kind);
void add_book(char* text,int n);
void add_coined(char* text,int n);
void add_site(char* text,int kind);
void add_gang(char* text,int n);
void add_ore(char* text,int x);
void add_pet(char* text,int x);
void add_order(char* text,int x);
int order_needs(int stuff);
int orders_fine();
void gang_drop(int rec);
int sites_fine();
int gang_fine();
int mine_fine();
int pets_fine();
int night_fine();
void maybe_coin(int kind,int rec);
int idea_help(int kind);
int idea_share(int kind);
void ideas_start(int year);
void ideas_pack(int i,int year);
void yard_start();
void debts_of_gone(int i,int died);
int ideas_fine();
int yard_fine();
int debts_fine();
int lingo_fine();
void new_crime(int kind,int who,int victim,int thing);
#define OWEFOOD 2
int pick_resident(int year,int men,int never);
void add_near(char* text,int name);
void add_sect_name(char* text,int x);
void add_feast_name(char* text,int x);
int sect_gives(int i,int need);
void couples_year(int year);
int feasts_kept();
int beliefs_fine();
int fights_fine();
int mind_fine();
int ghosts_fine();
int schemes_fine();
void ghost_maybe(int i);
void mind_start();
const char* quality_names[6]={ "Plain","Good","Fine","Beautiful","Perfect","Legendary" };
#define BEASTKINDS 9
#define BEASTNAMES 20
#define LAIRS 11
const char* beast_kinds[BEASTKINDS]={ "bear","wolf","catfish","wild boar","bull","goose","mountain lion","rattlesnake","badger" };
const int beast_bite[BEASTKINDS]={ 9,6,2,6,7,3,8,5,3 };
const char* beast_names[BEASTNAMES]={ "Old Hookjaw","Three Toes","The Deacon","Mother Thunder","Mister Biscuit","Half an Ear","The Tax Man","Sweet Agnes","Judge Whiskers","The Widow","Black Tuesday","Old Reliable","Crooked Pete","The Governor","Lady Regret","Nine Lives","Uncle Gravy","The Orphan","Big Apology","Smoke" };
const char* lair_names[LAIRS]={ "the old mill","the north woods","the deep bend in the river","the empty mine","Snake Hill","the swamp","the burned church","the sinkhole","the cane field","the covered bridge","the hole under your barn" };
#define CLUBKINDS 12
const char* club_names[CLUBKINDS]={ "Order of the Loud Goose","Sons of the Broken Wagon","Pickle League","Society for Knowing Better","Brotherhood of the Spoon","Friday Checkers Club","Anti-Whistling League","Philosophers' Porch","Three Tuba Band","Order of the Second Breakfast","Weather Guessers","Secret Society" };
#define CRIMEKINDS 6
const char* crime_names[CRIMEKINDS]={ "Chicken theft","Burglary","Burned haystack","Cheating at cards","Murder","Soap in a pie" };
const int crime_years[CRIMEKINDS]={ 1,2,2,1,0,1 };
#define CRIMEOPEN 0
#define CRIMETRIAL 1
#define CRIMEJAIL 2
#define CRIMELETGO 3
#define CRIMECOLD 4
#define CRIMETOLD 5
const char* crime_states[6]={ "Nobody was caught","Waiting for a jury","Found guilty","Found not guilty","Never solved","Confessed" };
#define RUMORKINDS 8
const char* rumor_names[RUMORKINDS]={ "waters the milk","buried money in the orchard","can't read","talks to a scarecrow","has another family in Ohio","is related to a king","never paid for that hat","saw a ghost and owes it money" };
const int rumor_bite[RUMORKINDS]={ -9,-2,-3,2,-14,5,-6,3 };

#define XNOTHING 0
#define XTHING 1
#define XBEAST 2
#define XSKILL 3
#define XWOUND 4
#define XCLUB 5
#define XWISH 6
#define XRUMOR 7
#define XLAIR 8
#define XWILD 9
#define XDIG 10
#define XPLOT 11
#define XPAPER 40
#define XNUMBER 12
#define XNEAR 13
#define XSECT 14
#define XFEAST 15
#define XSTREET 16
#define XPIPES 17
#define XIDEA 18
#define XBOOK 19
#define XWORD 20
#define XSITE 21
#define XGANG 22
#define XORE 23
#define XPET 24
#define XORDER 25
struct deed_info { const char* text;int what;int loud;unsigned int color; }; /* loud is how often the town's book gets it, in percent */
#define DEEDMADE 0
#define DEEDNOTHING 1
#define DEEDSOLD 2
#define DEEDLEFT 3
#define DEEDLOST 4
#define DEEDFOUND 5
#define DEEDSTOLE 6
#define DEEDTHEFT 7
#define DEEDFIRE 8
#define DEEDCHEAT 9
#define DEEDKILLED 10
#define DEEDSOAP 11
#define DEEDJAILED 12
#define DEEDWRONGED 13
#define DEEDFREED 14
#define DEEDLETGO 15
#define DEEDTOLD 16
#define DEEDRAID 17
#define DEEDBITE 18
#define DEEDEATEN 19
#define DEEDSLAIN 20
#define DEEDCAME 21
#define DEEDHURT 22
#define DEEDCLUB 23
#define DEEDSPLIT 24
#define DEEDCLUBEND 25
#define DEEDMASTER 26
#define DEEDROOF 27
#define DEEDCHAIRS 28
#define DEEDBARREL 29
#define DEEDFISH 30
#define DEEDWISH 31
#define DEEDRUMOR 32
#define DEEDSAVED 33
#define DEEDFELLOUT 34
#define DEEDLOVE 35
#define DEEDMUSTACHE 36
#define DEEDTAUGHT 37
#define DEEDWED 38
#define DEEDGAVE 39
#define DEEDJOINED 40
#define DEEDGONE 41
#define DEEDLASTONE 42
#define DEEDPRAIRIE 43
#define DEEDHOPPERS 44
#define DEEDPIGEONS 45
#define DEEDDUG 46
#define DEEDDOOR 47
#define DEEDCAVEIN 48
#define DEEDWELL 49
#define DEEDWELLHOLE 50
#define DEEDGREATFIRE 51
#define DEEDBUILT 52
#define DEEDOPENED 53
#define DEEDBROKE 54
#define DEEDFELLIN 55
#define DEEDBURNED 56
#define DEEDBURNEDFEW 57
#define DEEDCAMEFROM 58
#define DEEDWENTTO 59
#define DEEDRAN 60
#define DEEDCHURCH 61
#define DEEDSCHISM 62
#define DEEDCHURCHEND 63
#define DEEDREVIVAL 64
#define DEEDCONVERT 65
#define DEEDSONG 66
#define DEEDFEAST 67
#define DEEDFEASTEND 68
#define DEEDFOUGHT 69
#define DEEDHEIR 70
#define DEEDTRIP 71
#define DEEDDREAM 72
#define DEEDGHOST 73
#define DEEDREST 74
#define DEEDFADED 75
#define DEEDSCHEME 76              /* one for every kind of plan in schemes.c that worked */
#define DEEDCAUGHT 82              /* and one for every kind that didn't */
#define DEEDBOUGHT 88
#define DEEDTORN 89
#define DEEDREDONE 90
#define DEEDSTEEPLE 91
#define DEEDDIVORCE 92
#define DEEDAPART 93
#define DEEDPAPER 94
#define DEEDTALE 95
#define DEEDFOUNDED 96
#define DEEDLEFTYOU 97
#define DEEDNEWCHURCH 98
#define DEEDBRIDGEFELL 99
#define DEEDBRIDGESWAM 100
#define DEEDBRIDGETOOK 101
#define DEEDBRIDGEUP 102
#define DEEDFLOOD 103
#define DEEDLEADFOUND 104
#define DEEDLEADDIED 105
#define DEEDPIPES 106
#define DEEDDRAINED 107
#define DEEDLEVEE 108
#define DEEDIDEA 109
#define DEEDIDEACAME 110
#define DEEDIDEAAGAIN 111
#define DEEDIDEALOST 112
#define DEEDBOOK 113
#define DEEDHUNGRY 114
#define DEEDFEDTHEM 115
#define DEEDFAMINE 116
#define DEEDWINTER 117
#define DEEDDRYTOWN 118
#define DEEDCANTPAY 119
#define DEEDTOOKHOUSE 120
#define DEEDPANIC 121
#define DEEDWORD 122
#define DEEDLEGOFF 123
#define DEEDSITESTART 124
#define DEEDSITEDONE 125
#define DEEDSITETOOK 126
#define DEEDSITEQUIT 127
#define DEEDSITEGONE 128
#define DEEDSITEFELL 129
#define DEEDGANGCAUGHT 130
#define DEEDWAGONROBBED 131
#define DEEDHOUSEROBBED 132
#define DEEDBANKROBBED 133
#define DEEDSHOTSHERIFF 134
#define DEEDGANGOVER 135
#define DEEDMINEOPEN 136
#define DEEDMINESHUT 137
#define DEEDMINEEMPTY 138
#define DEEDMINEFELL 139
#define DEEDMINEGAS 140
#define DEEDSTRIKE 141
#define DEEDSTRIKEWON 142
#define DEEDSINKHOLE 143
#define DEEDKNOCKING 144
#define DEEDPETMOVED 145
#define DEEDDOGSAVED 146
#define DEEDPETDIED 147
#define DEEDCATHOUSE 148
#define DEEDPALE 149
#define DEEDBLAMED 150
#define DEEDFOUNDOUT 151
#define DEEDLEFTNIGHT 152
#define DEEDORDER 153
#define DEEDORDEROVER 154
#define DEEDORDERJAIL 155
#define DEEDKINDS 156
const struct deed_info deed_table[DEEDKINDS]={
    { "@ locked the barn for nine days and came out with %.",XTHING,100,GOLD },
    { "@ locked the barn for nine days and came out with nothing. Nobody asked.",XNOTHING,60,GRAY },
    { "@ sold % to #.",XTHING,10,WHITE },
    { "@ left % to #.",XTHING,35,WHITE },
    { "@ dropped % in the river.",XTHING,60,GRAY },
    { "@ found % in the mud by the river.",XTHING,80,GOLD },
    { "@ stole % from #.",XTHING,0,RED },
    { "@ stole #'s chickens, and the ladder to get them.",XNOTHING,0,RED },
    { "@ burned #'s haystack.",XNOTHING,0,RED },
    { "@ cheated # at cards with a fifth ace.",XNOTHING,0,ORANGE },
    { "@ killed # behind the mill.",XNOTHING,0,RED },
    { "@ put soap in #'s pie at the fair.",XNOTHING,0,ORANGE },
    { "@ went to jail for what happened to #.",XNOTHING,70,ORANGE },
    { "@ went to jail for what happened to #. It wasn't @.",XNOTHING,0,RED },
    { "@ got out of jail and walked home the long way.",XNOTHING,25,GRAY },
    { "The jury let @ go. # threw a hat.",XNOTHING,60,GRAY },
    { "@ couldn't sleep, and told the preacher what really happened to #.",XNOTHING,100,CYAN },
    { "% broke into @'s barn and ate everything but the door.",XBEAST,45,ORANGE },
    { "% got @. The doctor used all the thread.",XBEAST,90,RED },
    { "% ate @. They found the hat.",XBEAST,100,RED },
    { "@ got %. It took five men to carry.",XBEAST,100,GOLD },
    { "People saw % by the river, and then they saw it again closer.",XBEAST,70,YELLOW },
    { "@ has % now.",XWOUND,15,ORANGE },
    { "@ started the %. # was the only other member.",XCLUB,70,CYAN },
    { "@ walked out over a chair and started the %.",XCLUB,80,ORANGE },
    { "The % is over. @ kept the flag.",XCLUB,50,GRAY },
    { "Nobody in the county is better at % than @.",XSKILL,45,GREEN },
    { "@ sat on the church roof for two days and then came down.",XNOTHING,70,ORANGE },
    { "@ threw every chair out of the tavern window.",XNOTHING,70,ORANGE },
    { "@ bought a whole barrel and rolled it home.",XNOTHING,50,ORANGE },
    { "@ stood in the river and preached to the fish.",XNOTHING,70,ORANGE },
    { "@ always wanted to %. It finally happened.",XWISH,20,GREEN },
    { "Somebody says @ %.",XRUMOR,30,YELLOW },
    { "@ pulled # out of the river.",XNOTHING,70,GREEN },
    { "@ and # used to be friends. Then there was the thing with the ladder.",XNOTHING,40,ORANGE },
    { "@ loved #, and # married somebody else.",XNOTHING,0,MAGENTA },
    { "@ won the mustache contest. They used a ruler.",XNOTHING,100,GOLD },
    { "@ taught # everything about %.",XSKILL,15,GREEN },
    { "@ married #.",XNOTHING,0,GOLD },
    { "@ gave % to #.",XTHING,60,GREEN },
    { "@ joined the %.",XCLUB,0,CYAN },
    { "Nobody has seen % in years.",XBEAST,40,GRAY },
    { "@ saw % out by the river. Nobody ever saw another one.",XWILD,100,GRAY },
    { "The prairie burned for nine days. Forty rabbits moved in with @.",XNOTHING,90,ORANGE },
    { "Grasshoppers ate the corn, the fence and @'s hat.",XNOTHING,80,ORANGE },
    { "The pigeons flew over for two days, and @ lit a lamp at noon.",XNOTHING,60,CYAN },
    { "@ dug up % under the barn.",XTHING,100,GOLD },
    { "@ opened a door under the ground. Nobody in town believes a word of it.",XNOTHING,100,MAGENTA },
    { "@ dug a hole and wore it.",XNOTHING,60,ORANGE },
    { "@ dug a well and found % instead.",XDIG,60,CYAN },
    { "@ dug a well and fell in somebody's cave.",XNOTHING,70,ORANGE },
    { "The Great Fire. % buildings burned, and it started with a cigar or a cat.",XNUMBER,100,RED },
    { "@ opened %. There was cake.",XPLOT,55,CYAN },
    { "@ opened % again.",XPLOT,45,GREEN },
    { "@ went broke. There's a FOR SALE sign on % and a sad dog under it.",XPLOT,70,ORANGE },
    { "@'s house fell in. Slowly, over supper.",XNOTHING,50,ORANGE },
    { "@'s place burned down. Everybody saw it and nobody saw how.",XNOTHING,60,ORANGE },
    { "The fire at @'s place took the neighbors' too.",XNOTHING,80,RED },
    { "@ came here from %.",XNEAR,0,WHITE },
    { "@ moved to %.",XNEAR,0,GRAY },
    { "@ ran off to % the night before the trial.",XNEAR,90,ORANGE },
    { "@ stood on a barrel and started %.",XSECT,90,GOLD },
    { "@ walked out on #'s sermon and started %.",XSECT,100,ORANGE },
    { "Nobody came to % on Sunday, so that was that.",XSECT,70,GRAY },
    { "@ preached for eleven hours at %, and people cried and bought soap.",XSECT,45,GOLD },
    { "@ joined %.",XSECT,0,GOLD },
    { "@ wrote a song about #. It has eleven verses.",XNOTHING,40,CYAN },
    { "The town keeps % now, because of @.",XFEAST,90,MAGENTA },
    { "Nobody came to % this year. The drum's for sale.",XFEAST,60,GRAY },
    { "@ beat # in a fight by the pump. People still act it out.",XNOTHING,40,ORANGE },
    { "@ died, and the kids took over the feud with #.",XNOTHING,60,ORANGE },
    { "@ took a wagon to % and back.",XNEAR,30,CYAN },
    { "@ did the one thing they always wanted to do.",XNOTHING,60,GOLD },
    { "@ died, and came back as a ghost.",XNOTHING,90,CYAN },
    { "@'s ghost finally left, and the house got warm.",XNOTHING,80,GREEN },
    { "@ got bored of haunting and left. The chairs are back.",XNOTHING,50,GRAY },
    { "@ paid # for favors. It cost less than a horse.",XNOTHING,70,ORANGE },
    { "@ stole something out of #'s house.",XNOTHING,70,ORANGE },
    { "@ told everybody #'s shop had mice until it closed.",XNOTHING,70,ORANGE },
    { "# is in jail for something @ did.",XNOTHING,70,ORANGE },
    { "@ sold # nine acres of lake.",XNOTHING,70,ORANGE },
    { "@ is in #'s will now. # doesn't remember writing it.",XNOTHING,70,ORANGE },
    { "Everybody knows @ was paying #. They found it in a boot.",XNOTHING,90,GOLD },
    { "@ got caught halfway out of #'s window.",XNOTHING,90,GOLD },
    { "The mice in #'s shop were from @. They had little ribbons on.",XNOTHING,90,GOLD },
    { "The silver in #'s barn had @'s name on it.",XNOTHING,90,GOLD },
    { "# read the map, and @ is in jail.",XNOTHING,90,GOLD },
    { "# isn't that sick, and knows what @ is doing.",XNOTHING,90,GOLD },
    { "@ took the sign down. It's % now.",XPLOT,75,GREEN },
    { "Nobody ever bought %. They took it apart for the boards.",XPLOT,60,GRAY },
    { "@ fixed up the house. The whole street came to say the old door was better.",XNOTHING,40,CYAN },
    { "There's a real building for % now. Before that it was a barn with a hat on.",XSECT,70,GOLD },
    { "@ and # got divorced. The judge gave the goose to nobody.",XNOTHING,80,ORANGE },
    { "@ and # can't get divorced in their church, so there's a line down the middle of the house.",XNOTHING,70,ORANGE },
    { "@ changed the name of the paper to %.",XPAPER,60,CYAN },
    { "@ was in a story.",XNOTHING,60,GOLD },
    { "@ got tired of walking to the next town on Sundays and started %.",XSECT,90,GOLD },
    { "@ got divorced. The clock went too.",XNOTHING,60,ORANGE },
    { "They put up a real steeple on %. You can see it from the next town, and that was the point.",XSECT,75,GOLD },
    { "The % bridge fell in the river. @ had just gotten off it and is still shaking.",XSTREET,100,ORANGE },
    { "The % bridge fell in with @ on it. @ swam out holding a goose.",XSTREET,100,ORANGE },
    { "The % bridge fell in and took @ with it.",XSTREET,100,RED },
    { "There's a bridge on % now. @ was the first one across, on a dare.",XSTREET,70,CYAN },
    { "The river came into @'s house and stayed for supper. % buildings got wet.",XNUMBER,90,ORANGE },
    { "@ boiled the well water down to nothing, and there was lead in the pan. They shut the bad wells.",XNOTHING,100,GOLD },
    { "@ got tired, and then cross, and then blue around the gums, and died. It was the lead.",XNOTHING,60,GRAY },
    { "@ turned the first faucet in town. Everybody clapped. It's %.",XPIPES,100,CYAN },
    { "@ dug a ditch, and the swamp left. The frogs are in the church.",XNOTHING,100,GREEN },
    { "Everybody helped put up a wall by the river, and @ stood on it and yelled at the water.",XNOTHING,90,GREEN },
    { "@ worked out something new: %. Nobody believed it.",XIDEA,75,CYAN },
    { "@ came back from the next town over talking about %.",XIDEA,45,CYAN },
    { "@ worked out % all over again. Somebody used to know that.",XIDEA,60,CYAN },
    { "The last one in town who knew about % is gone, and nobody wrote it down.",XIDEA,80,GRAY },
    { "@ wrote a book. It's called \"%.\"",XBOOK,70,GOLD },
    { "There was nothing left at @'s house by February, and then they ate the belt.",XNOTHING,50,ORANGE },
    { "@ came over to #'s with a pot of something and didn't say why.",XNOTHING,40,GREEN },
    { "The hungry winter. % houses ran out, and the church gave away the candles to eat.",XNUMBER,95,RED },
    { "It was so cold that @'s words froze and nobody heard them until April.",XNOTHING,85,CYAN },
    { "The tavern ran out. @ looked into the last barrel for an hour.",XNOTHING,60,ORANGE },
    { "@ couldn't pay #. It was $%, and a lot of standing in the door.",XNUMBER,35,ORANGE },
    { "@ took #'s house for what they owed. They left the stove on.",XNOTHING,75,RED },
    { "Everybody wanted their money back on the same day. % people didn't have it.",XNUMBER,100,RED },
    { "Half the town says \"to %\" now. @'s family wishes they wouldn't.",XWORD,80,MAGENTA },
    { "@ took off #'s leg with a saw from the barn. # is fine, and the saw's back in the barn.",XNOTHING,60,ORANGE },
    { "@ wants to build %, and drew it on the store wall.",XSITE,60,CYAN },
    { "@ finished %. Everybody stood in front of it with their hats off, and it started to rain.",XSITE,95,GOLD },
    { "@ picked up the hammer where # left it. % isn't going to finish itself.",XSITE,50,CYAN },
    { "They took down what there was of %, and used it for fences.",XSITE,70,GRAY },
    { "% is gone, and @ keeps walking around where it was.",XSITE,85,RED },
    { "@ fell off %, onto somebody's lunch.",XSITE,45,ORANGE },
    { "# caught @ robbing people with a mask on. @ was with % the whole time.",XGANG,90,GOLD },
    { "% stopped the wagon at the bend and took everything but the driver's socks.",XGANG,60,ORANGE },
    { "% came in through @'s kitchen and wiped their feet first.",XGANG,55,ORANGE },
    { "% robbed the bank before lunch. They asked for small bills.",XGANG,90,RED },
    { "% shot #, and then somebody left soup on the step.",XGANG,80,RED },
    { "Nobody's seen % for a year. A few people in town have nice new boots.",XGANG,65,GRAY },
    { "@ hit something hard with a shovel. It was %, and now there's a mine.",XORE,90,GOLD },
    { "Nobody wanted the mine after @. There's still % in it.",XORE,60,GRAY },
    { "@ sent somebody down for the last of the %. They came up with a spoon.",XORE,75,ORANGE },
    { "The roof came down in @'s mine. % were under it.",XNUMBER,85,RED },
    { "The bird stopped singing. @ said it was probably just tired.",XNOTHING,80,RED },
    { "@ put down the shovel and sat on it, and so did everybody. They told # about the roof.",XNOTHING,80,ORANGE },
    { "@ bought boards for the roof, and everybody went back down for the %.",XORE,70,GREEN },
    { "@'s house went into the ground on a Wednesday. You can hear the clock.",XNOTHING,95,RED },
    { "% rows down, @ heard knocking from the other side. They put the boards back.",XNUMBER,85,MAGENTA },
    { "% walked across town and moved in with @. Nobody asked @.",XPET,30,WHITE },
    { "% pulled @ out of the creek by the pants.",XPET,65,GREEN },
    { "% died, very old. @ said it was only an animal, and went to stand in the barn.",XPET,40,GRAY },
    { "There are % cats at @'s now. @ says there's one, and that it's quick.",XNUMBER,50,WHITE },
    { "@ woke up pale, with two little holes in the neck, and slept with the lamp on.",XNOTHING,50,MAGENTA },
    { "The town decided it was @ who bites people. It wasn't.",XNOTHING,85,RED },
    { "The town went to @'s door with garlic. There was only a coat, still warm.",XNOTHING,100,MAGENTA },
    { "@ moved away, looking exactly like the day they came. They'd be % by now.",XNUMBER,90,MAGENTA },
    { "@ put up a sign. From now on, %.",XORDER,65,CYAN },
    { "They took down the sign that said %. @ kept the nails.",XORDER,35,GRAY },
    { "@ went to jail for not listening. The sign says %.",XORDER,60,ORANGE }
};
/* End comma spacing override */

/* ─── names and stories ─────────────────────────────────────────── */

void add_record(char* text,int rec) {
    const struct record *r;
    if (rec==RECYOU) { text_add(text,"You");return; }
    if (rec<=0||rec>=RECORDS||!world.rec[rec].used) { text_add(text,"somebody");return; }
    r=&world.rec[rec];
    text_add(text,person_first(&r->person,r->name));text_add(text," ");text_add(text,surnames[r->family]);
}
void add_thing(char* text,int n) {
    if (n<0||n>=RELICS) { text_add(text,"something");return; }
    text_add(text,"The ");text_add(text,thing_words[world.thing[n].word]);text_add(text," ");text_add(text,thing_nouns[world.thing[n].kind]);
}
void add_beast(char* text,int n) {
    if (n<0||n>=BEASTS) { text_add(text,"something");return; }
    text_add(text,beast_names[world.beast[n].name]);text_add(text," the ");text_add(text,beast_kinds[world.beast[n].kind]);
}
/* what the last number of a deed is depends on the deed. Things and animals get packed with how they were called then, since
their spot can go to another one later */
int pack_thing(int n) { return world.thing[n].kind*100+world.thing[n].word; }
int pack_beast(int n) { return world.beast[n].kind*100+world.beast[n].name; }
void add_what(char* text,int what,int x) {
    int hi=x/100,lo=x%100;
    if (x<0) { return; }
    switch (what) {
        case XTHING: { if (hi<THINGKINDS&&lo<ADJECTIVES) { text_add(text,"the ");text_add(text,thing_words[lo]);text_add(text," ");text_add(text,thing_nouns[hi]); } break; }
        case XBEAST: { if (hi<BEASTKINDS&&lo<BEASTNAMES) { text_add(text,beast_names[lo]);text_add(text," the ");text_add(text,beast_kinds[hi]); } break; }
        case XSKILL: { if (x<SKILLS) { text_add(text,skill_names[x]); } break; }
        case XWOUND: { if (x<WOUNDKINDS) { text_add(text,wound_names[x]); } break; }
        case XCLUB: { if (x<CLUBKINDS) { text_add(text,club_names[x]); } break; }
        case XWISH: { if (x<WISHES) { text_add(text,wish_names[x]); } break; }
        case XRUMOR: { if (x<RUMORKINDS) { text_add(text,rumor_names[x]); } break; }
        case XSECT: { add_sect_name(text,x);break; }
        case XFEAST: { add_feast_name(text,x);break; }
        case XPLOT: { add_plot(text,x);break; }
        case XPAPER: { add_paper(text,x);break; }
        case XNUMBER: { text_add_int(text,x);break; }
        case XNEAR: { add_near(text,x);break; }
        case XSTREET: { const char* street[BRIDGES]={ "Top Street","Second Street","Main Street","Fourth Street","Bottom Street" };if (x<BRIDGES) { text_add(text,street[x]); } break; }
        case XPIPES: { text_add(text,x==1?"lead pipe the whole way":x==2?"iron pipe the whole way":"hollow logs, and it tastes like it");break; }
        case XORDER: { add_order(text,x);break; }
        case XSITE: { add_site(text,x);break; }
        case XGANG: { add_gang(text,x);break; }
        case XORE: { add_ore(text,x);break; }
        case XPET: { add_pet(text,x);break; }
        case XIDEA: { int from=(int)my_strlen(text);add_idea(text,x);if (text[from]>='A'&&text[from]<='Z') { text[from]=(char)(text[from]+32); } break; }
        case XBOOK: { if (x<BOOKS) { add_book(text,x); } break; }
        case XWORD: { if (x<WORDS) { add_coined(text,x); } break; }
        case XWILD: { add_wild(text,x);break; }
        case XDIG: { add_dig(text,x);break; }
        case XLAIR: { if (x<LAIRS) { text_add(text,lair_names[x]); } break; }
    }
}
/* "@" is the first person, "#" the second and "%" whatever else it's about. After a number it's only a percent */
/* names like "the Aunt Boys" get a big letter when a sentence starts with them */
const char* you_word(char* text,const char* story,int big);
void big_letters(char* text,int from) {
    int n;
    for (n=from;text[n];n++) {
        if (text[n]>='a'&&text[n]<='z'&&(n==0||(n>1&&text[n-1]==' '&&text[n-2]=='.'))) { text[n]=(char)(text[n]-32); }
    }
}
void world_story(char* text,const char* story,int a,int b,int what,int x) {
    char last=' ';
    const char* start=story;
    int from=(int)my_strlen(text);
    for (;*story;last=*story++) {
        if ((*story=='@'&&a==RECYOU)||(*story=='#'&&b==RECYOU)) { story=you_word(text,story,story==start); }
        else if (*story=='@') { add_record(text,a); }
        else if (*story=='#') { add_record(text,b); }
        else if (*story=='%'&&(last<'0'||last>'9')) { add_what(text,what,x); }
        else { text_add_char(text,*story); }
    }
    big_letters(text,from);
}
#include "talelines.c"
int in_range(int n,int size);
/* what a deed says. The ones from the talebooks have their words over there */
const char* deed_words(int kind,int x) { return kind==DEEDTALE?tale_lines[in_range(x,TALELINES)?x:0].text:deed_table[kind].text; }
void tale_hook(int kind,int a,int b,int thing);
int tales_fine();
void deed_text(char* text,const struct deed* d) {
    if (d->kind<0||d->kind>=DEEDKINDS) { return; }
    world_story(text,deed_words(d->kind,d->thing),d->a,d->b,deed_table[d->kind].what,d->thing);
}
/* the nth deed ever, or NULL when nobody remembers that far back */
struct deed* deed_at(int n) { return n<0||n>=world.deeds||n<world.deeds-DEEDS?NULL:&world.deed[n%DEEDS]; }
#define LOUDEST 4 /* lines in the town's book every year */
void deed_add(int kind,int a,int b,int x) {
    struct deed *d=&world.deed[world.deeds%DEEDS];
    char text[300];
    d->year=world.now;d->kind=kind;d->a=a;d->b=b;d->thing=x;world.deeds++;tale_hook(kind,a,b,x);maybe_coin(kind,a);
    if (deed_table[kind].loud==0||(world.loud>=LOUDEST&&deed_table[kind].loud<90)||rand_range(1,100)>deed_table[kind].loud) { return; }
    world.loud++;text[0]='\0';deed_text(text,d);town_log(world.now,deed_table[kind].color,text);
}

/* ─── who's who ─────────────────────────────────────────────────── */

int rec_of(int i) { return i==TOWNYOU?RECYOU:i<0?RECNONE:world.soul[i].rec; }
int spot_of(int rec) { int n;for (n=0;n<TOWNSPOTS&&rec>RECYOU;n++) { if (town.who[n].used&&world.soul[n].rec==rec) { return n; } } return NOBODY; }
void feel_add(int a,int b,int change) { if (a>=0&&b>=0&&a!=b) { world.feel[a][b]=(signed char)keep_between(world.feel[a][b]+change,-100,100); } }
void soul_memory(int i,int kind,int about,int weight) {
    struct soul *s;
    int n,at=0;
    if (i<0||!town.who[i].used||resident_age(i,world.now)<5) { return; }
    s=&world.soul[i];
    for (n=1;n<MEMORIES;n++) { if (abs_val(s->weight[n])<abs_val(s->weight[at])) { at=n; } }
    if (abs_val(s->weight[at])>abs_val(weight)) { return; }
    s->memory[at]=kind;s->about[at]=about;s->when[at]=world.now;s->weight[at]=weight;
}

/* the oldest one nobody tells stories about makes room */
int free_record() {
    int n,k,best=0;
    for (n=RECYOU+1;n<RECORDS;n++) { if (!world.rec[n].used) { return n; } }
    for (n=RECYOU+1;n<RECORDS;n++) { if (world.rec[n].fate!=FATEHERE&&(!best||world.rec[n].gone<world.rec[best].gone)) { best=n; } }
    for (n=0;n<RECORDS;n++) {
        struct record *r=&world.rec[n];
        if (r->father==best) { r->father=0; }
        if (r->mother==best) { r->mother=0; }
        if (r->spouse==best) { r->spouse=0; }
    }
    for (n=0;n<DEEDS;n++) { if (world.deed[n].a==best) { world.deed[n].a=0; } if (world.deed[n].b==best) { world.deed[n].b=0; } }
    for (n=0;n<RELICS;n++) { if (world.thing[n].maker==best) { world.thing[n].maker=0; } if (world.thing[n].owner==best) { world.thing[n].owner=0; } }
    for (n=0;n<BEASTS;n++) { if (world.beast[n].killer==best) { world.beast[n].killer=0; } }
    for (n=0;n<PLOTS;n++) { if (world.plot[n].owner==best) { world.plot[n].owner=0; } if (world.plot[n].ran==best) { world.plot[n].ran=0; } }
    for (n=0;n<SECTS;n++) { if (world.sect[n].founder==best) { world.sect[n].founder=0; } if (world.sect[n].preacher==best) { world.sect[n].preacher=0; } }
    for (n=0;n<SONGS;n++) { if (world.song[n].a==best) { world.song[n].a=0; } if (world.song[n].b==best) { world.song[n].b=0; } if (world.song[n].writer==best) { world.song[n].writer=0; } }
    for (n=0;n<FEASTS;n++) { if (world.feast[n].a==best) { world.feast[n].a=0; } if (world.feast[n].b==best) { world.feast[n].b=0; } }
    for (n=0;n<IDEAS;n++) { if (world.idea[n].first==best) { world.idea[n].first=0; } }
    for (n=0;n<BOOKS;n++) { struct book *b=&world.book[n];if (b->writer==best) { b->writer=0; } if (b->a==best) { b->a=0; } if (b->b==best) { b->b=0; } }
    for (n=0;n<DEBTS;n++) { if (world.debt[n].who==best||world.debt[n].to==best) { mem_set(&world.debt[n],0,sizeof(struct debt)); } }
    for (n=0;n<WORKSITES;n++) { if (world.site[n].boss==best) { world.site[n].boss=0; } if (world.site[n].who==best) { world.site[n].who=0; } }
    gang_drop(best);if (world.mine.owner==best) { world.mine.owner=0; }
    for (n=0;n<PETS;n++) { if (world.pet[n].owner==best) { world.pet[n].owner=0; } }
    if (world.decree.by==best) { world.decree.by=0; }
    if (world.night.rec==best) { world.night.rec=0; } if (world.night.blamed==best) { world.night.blamed=0; } for (n=0;n<4;n++) { if (world.night.guess[n]==best) { world.night.guess[n]=0; } }
    for (n=0;n<WORDS;n++) { if (world.word[n].rec==best) { world.word[n].rec=0; } }
    for (n=0;n<GHOSTS;n++) { if (world.ghost[n].used&&(world.ghost[n].rec==best||world.ghost[n].about==best)) { mem_set(&world.ghost[n],0,sizeof(struct ghost)); } }
    for (n=0;n<SCHEMES;n++) { if (world.scheme[n].boss==best||world.scheme[n].target==best||world.scheme[n].helper==best) { mem_set(&world.scheme[n],0,sizeof(struct scheme)); } }
    for (n=0;n<TALES;n++) { struct tale *t=&world.tale[n];if (t->a==best||t->b==best) { mem_set(t,0,sizeof(*t)); } if (t->from_a==best) { t->from_a=0; } if (t->from_b==best) { t->from_b=0; } }
    for (n=0;n<PAPERYEARS;n++) {
        int k;
        if (world.issue[n].editor==best) { world.issue[n].editor=0; }
        for (k=0;k<PAPERLEADS;k++) { if (world.issue[n].a[k]==best) { world.issue[n].a[k]=0; } if (world.issue[n].b[k]==best) { world.issue[n].b[k]=0; } }
    }
    for (n=0;n<FIGHTLOG;n++) { if (world.fight[n].a==best) { world.fight[n].a=0; } if (world.fight[n].b==best) { world.fight[n].b=0; } }
    for (n=0;n<CLUBS;n++) { if (world.club[n].founder==best) { world.club[n].founder=0; } if (world.club[n].leader==best) { world.club[n].leader=0; } }
    for (n=0;n<CRIMES;n++) { if (world.crime[n].who==best||world.crime[n].victim==best||world.crime[n].suspect==best) { mem_set(&world.crime[n],0,sizeof(struct crime)); } }
    for (n=0;n<RUMORS;n++) { if (world.rumor[n].about==best||world.rumor[n].from==best) { mem_set(&world.rumor[n],0,sizeof(struct rumor)); } }
    for (n=0;n<TOWNSPOTS;n++) {
        for (k=0;k<MEMORIES;k++) { if (world.soul[n].about[k]==best) { world.soul[n].about[k]=0; } }
        if (world.soul[n].love==best) { world.soul[n].love=0; }
    }
    mem_set(&world.rec[best],0,sizeof(struct record));
    return best;
}
void soul_clear(int i) {
    int n;
    mem_set(&world.soul[i],0,sizeof(struct soul));
    for (n=0;n<TOWNSPOTS;n++) { world.feel[i][n]=world.feel[n][i]=0; }
}
void soul_start(int i,int year) {
    struct soul *s=&world.soul[i];
    struct record *r;
    int n;
    soul_clear(i);world.now=year;
    s->rec=free_record();r=&world.rec[s->rec];
    r->used=1;r->name=town.who[i].name;r->family=town.who[i].family;r->person=town.who[i].person;
    for (n=0;n<NATURES;n++) { s->nature[n]=(rand_range(0,100)+rand_range(0,100))/2; }
    s->nature[NATURETEMPER]=keep_between(s->nature[NATURETEMPER]/2+hidden_sum(&r->person,HIDTEMPER)*12,0,100);
    for (n=0;n<NEEDS;n++) { s->need[n]=rand_range(40,80); }
    for (n=0;n<SKILLS;n++) { s->skill[n]=year-r->person.born<14?0:smaller(rand_range(0,9),rand_range(0,9)); }
    s->stress=rand_range(5,40);s->likes=rand_range(0,GOODCOUNT-1);s->hates=(s->likes+rand_range(1,GOODCOUNT-1))%GOODCOUNT;
    s->wish=rand_range(0,WISHES-1);s->pantry=rand_range(4,12);
    if (year-r->person.born>=14) { ideas_pack(i,year); }
}
/* kids are a mix of their parents, plus something nobody can explain */
void soul_inherit(int i) {
    const struct resident *kid=&town.who[i];
    struct soul *s=&world.soul[i];
    int n;
    if (kid->father<0||kid->mother<0) { return; }
    for (n=0;n<NATURES;n++) {
        if (n==NATURETEMPER) { continue; }
        s->nature[n]=keep_between((world.soul[kid->father].nature[n]+world.soul[kid->mother].nature[n])/2+rand_range(-24,24),0,100);
    }
    world.rec[s->rec].father=rec_of(kid->father);world.rec[s->rec].mother=rec_of(kid->mother);world.rec[s->rec].person=kid->person;
    world.feel[i][kid->father]=(signed char)rand_range(20,80);world.feel[i][kid->mother]=(signed char)rand_range(30,90);
    world.feel[kid->father][i]=(signed char)rand_range(40,95);world.feel[kid->mother][i]=(signed char)rand_range(50,95);
    soul_memory(kid->father,MEMKID,s->rec,40);soul_memory(kid->mother,MEMKID,s->rec,50);
}
void soul_undo(int i) { mem_set(&world.rec[world.soul[i].rec],0,sizeof(struct record));soul_clear(i); }
void soul_married(int a,int b,int year) {
    int n;
    if (year<=0) { return; }
    world.now=year;
    world.rec[rec_of(a)].spouse=rec_of(b);world.rec[rec_of(b)].spouse=rec_of(a);
    world.rec[rec_of(b)].family=town.who[b].family;
    world.feel[a][b]=(signed char)bigger(world.feel[a][b],rand_range(35,85));world.feel[b][a]=(signed char)bigger(world.feel[b][a],rand_range(35,85));
    deed_add(DEEDWED,rec_of(a),rec_of(b),-1);
    soul_memory(a,MEMWED,rec_of(b),45);soul_memory(b,MEMWED,rec_of(a),45);
    world.soul[a].love=world.soul[b].love=0;
    for (n=0;n<TOWNSPOTS;n++) {
        int who=town.who[n].used?world.soul[n].love:0;
        if (!who||(who!=rec_of(a)&&who!=rec_of(b))) { continue; }
        deed_add(DEEDLOVE,rec_of(n),who,-1);soul_memory(n,MEMLOVE,who,-60);world.soul[n].love=0;
        feel_add(n,who==rec_of(a)?b:a,-35);
    }
}

/* whoever they liked best gets their things. If they liked nobody, the river does */
void things_from(int i) {
    int n,k,heir,rec=rec_of(i);
    for (n=0;n<RELICS;n++) {
        struct thing *t=&world.thing[n];
        if (!t->used||t->owner!=rec) { continue; }
        heir=town.who[i].spouse;
        for (k=0;k<TOWNSPOTS&&heir==NOBODY;k++) { if (town.who[k].used&&k!=i&&(town.who[k].father==i||town.who[k].mother==i)) { heir=k; } }
        for (k=0;k<TOWNSPOTS&&heir==NOBODY;k++) { if (town.who[k].used&&k!=i&&world.feel[i][k]>=50) { heir=k; } }
        if (heir!=NOBODY&&heir!=i) { deed_add(DEEDLEFT,rec,rec_of(heir),pack_thing(n));t->owner=rec_of(heir); }
        else { deed_add(DEEDLOST,rec,0,pack_thing(n));t->owner=0; }
    }
}
void soul_gone(int i) {
    struct soul *s=&world.soul[i];
    struct record *r=&world.rec[s->rec];
    int n,best=0;
    if (!s->rec||!r->used) { return; }
    for (n=1;n<SKILLS;n++) { if (s->skill[n]>s->skill[best]) { best=n; } }
    debts_of_gone(i,world.fate==FATEDEAD);
    r->fate=world.fate==FATEHERE?FATELEFT:world.fate;r->gone=world.now;r->job=town.who[i].job;r->skill=best*100+s->skill[best];r->person=town.who[i].person;
    if (r->fate==FATEDEAD) {
        ghost_maybe(i);things_from(i);
        /* a good feud doesn't end just because somebody did */
        if (town.who[i].foe!=NOBODY&&rand_range(1,100)<=45) {
            int foe=town.who[i].foe;
            for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&(town.who[n].father==i||town.who[n].mother==i)&&resident_age(n,world.now)>=14&&town.who[n].foe==NOBODY&&town.who[n].spouse!=foe&&town.who[n].pal!=foe) { break; } }
            if (n<TOWNSPOTS) { town.who[n].foe=foe;town.who[foe].foe=n;feel_add(n,foe,-50);feel_add(foe,n,-30);deed_add(DEEDHEIR,s->rec,rec_of(foe),-1); }
        }
        for (n=0;n<TOWNSPOTS;n++) { if (n!=i&&town.who[n].used&&world.feel[n][i]>=45) { soul_memory(n,MEMBURIED,s->rec,-world.feel[n][i]*2/3); } }
    } else { for (n=0;n<RELICS;n++) { if (world.thing[n].used&&world.thing[n].owner==s->rec) { mem_set(&world.thing[n],0,sizeof(struct thing)); } } } /* it went with them */
    for (n=0;n<CLUBS;n++) { if (world.club[n].used&&world.club[n].leader==s->rec) { world.club[n].leader=0; } }
    for (n=0;n<RUMORS;n++) {
        world.rumor[n].heard[i/22]&=~(1<<(i%22));
        if (world.rumor[n].about==s->rec) { mem_set(&world.rumor[n],0,sizeof(struct rumor)); }
    }
    for (n=0;n<CRIMES;n++) { if (world.crime[n].used&&world.crime[n].suspect==s->rec&&world.crime[n].state==CRIMETRIAL) { world.crime[n].state=CRIMECOLD; } }
    world.fate=FATELEFT;
    soul_clear(i);
}
void wild_start();
void dig_start();
int wild_fine();
int dig_fine();
void near_start(int year);
int near_fine();
int plots_fine();
int land_fine();
int plot_open(int kind);
int home_plot(int i);
void plot_arson(int victim);
int near_move(int people);
void world_start(int year) {
    mem_set(&world,0,sizeof(world));
    world.now=year;world.fate=FATELEFT;world.rec[RECYOU].used=1;
    wild_start();dig_start();near_start(year);mind_start();ideas_start(year);yard_start();
}

/* every number that points at something has to point at something */
int in_range(int n,int most) { return n>=0&&n<most; }
int world_fine() {
    int n,k;
    if (!world.rec[RECYOU].used) { return 0; }
    for (n=0;n<TOWNSPOTS;n++) {
        const struct soul *s=&world.soul[n];
        if (!in_range(s->rec,RECORDS)||(town.who[n].used!=0)!=(s->rec!=0)||!in_range(s->likes,GOODCOUNT)||!in_range(s->hates,GOODCOUNT)||!in_range(s->wish,WISHES)||!in_range(s->club,CLUBS+1)||!in_range(s->love,RECORDS)) { return 0; }
        for (k=0;k<NATURES;k++) { if (!in_range(s->nature[k],101)) { return 0; } }
        for (k=0;k<SKILLS;k++) { if (!in_range(s->skill[k],SKILLMOST+1)) { return 0; } }
        for (k=0;k<NEEDS;k++) { if (!in_range(s->need[k],101)) { return 0; } }
        for (k=0;k<WOUNDS;k++) { if (!in_range(s->wound[k],WOUNDKINDS)) { return 0; } }
        for (k=0;k<MEMORIES;k++) { if (!in_range(s->memory[k],MEMKINDS)||!in_range(s->about[k],RECORDS)) { return 0; } }
    }
    for (n=0;n<RECORDS;n++) {
        const struct record *r=&world.rec[n];
        if (!in_range(r->name,TOWNNAMES)||!in_range(r->family,SURNAMES)||!in_range(r->job,WORKCOUNT)||!in_range(r->father,RECORDS)||!in_range(r->mother,RECORDS)||!in_range(r->spouse,RECORDS)||!in_range(r->fate,4)||!in_range(r->skill,SKILLS*100)||
            !in_range(r->person.origin,FAMILIES)||!in_range(r->person.mark,MARKS)||!in_range(r->person.style,256)) { return 0; }
    }
    for (n=0;n<RELICS;n++) { const struct thing *t=&world.thing[n];if (!in_range(t->kind,THINGKINDS)||!in_range(t->word,ADJECTIVES)||!in_range(t->maker,RECORDS)||!in_range(t->owner,RECORDS)||!in_range(t->quality,6)) { return 0; } }
    for (n=0;n<BEASTS;n++) { const struct beast *b=&world.beast[n];if (!in_range(b->kind,BEASTKINDS)||!in_range(b->name,BEASTNAMES)||!in_range(b->lair,LAIRS)||!in_range(b->killer,RECORDS)) { return 0; } }
    for (n=0;n<CRIMES;n++) { const struct crime *c=&world.crime[n];if (!in_range(c->kind,CRIMEKINDS)||!in_range(c->who,RECORDS)||!in_range(c->victim,RECORDS)||!in_range(c->suspect,RECORDS)||!in_range(c->state,6)) { return 0; } }
    for (n=0;n<RUMORS;n++) { const struct rumor *q=&world.rumor[n];if (!in_range(q->kind,RUMORKINDS)||!in_range(q->about,RECORDS)||!in_range(q->from,RECORDS)) { return 0; } }
    for (n=0;n<CLUBS;n++) { const struct club *c=&world.club[n];if (!in_range(c->name,CLUBKINDS)||!in_range(c->leader,RECORDS)||!in_range(c->founder,RECORDS)) { return 0; } }
    for (n=0;n<DEEDS;n++) { if (!in_range(world.deed[n].kind,DEEDKINDS)||!in_range(world.deed[n].a,RECORDS)||!in_range(world.deed[n].b,RECORDS)) { return 0; } }
    return wild_fine()&&dig_fine()&&near_fine()&&plots_fine()&&land_fine()&&beliefs_fine()&&fights_fine()&&mind_fine()&&ghosts_fine()&&schemes_fine()&&tales_fine()&&ideas_fine()&&yard_fine()&&debts_fine()&&lingo_fine()&&sites_fine()&&gang_fine()&&mine_fine()&&pets_fine()&&night_fine()&&orders_fine();
}

/* ─── one person's year ─────────────────────────────────────────── */

int job_skill(int job) {
    switch (job) {
        case WORKSMITH: { return SKILLSMITH; }
        case WORKCARPENTER: case WORKUNDERTAKER: { return SKILLWOOD; }
        case WORKHUNTER: case WORKSHERIFF: { return SKILLSHOOT; }
        case WORKDOCTOR: { return SKILLDOCTOR; }
        case WORKGAMBLER: { return SKILLCARDS; }
        case WORKBARKEEP: case WORKSTORE: case WORKBANKER: case WORKPREACHER: case WORKJUDGE: case WORKTEACHER: case WORKEDITOR: { return SKILLTALK; }
        case WORKHOME: { return SKILLCOOK; }
    }
    return SKILLFARM;
}
int best_skill(int i) { int n,best=0;for (n=1;n<SKILLS;n++) { if (world.soul[i].skill[n]>world.soul[i].skill[best]) { best=n; } } return best; }
/* the best one in town, or NOBODY */
int best_at(int skill) {
    int n,best=NOBODY;
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&!world.soul[n].jail&&resident_age(n,world.now)>=16&&(best==NOBODY||world.soul[n].skill[skill]>world.soul[best].skill[skill])) { best=n; } }
    return best;
}
void learn(int i,int skill,int odds) {
    struct soul *s=&world.soul[i];
    odds=odds*(100-town.who[i].person.dull*11)/100;if (town.who[i].person.lead>=50) { odds/=2; }
    if (s->skill[skill]>=SKILLMOST||rand_range(1,100)>odds*(SKILLMOST+2-s->skill[skill])/SKILLMOST) { return; }
    s->skill[skill]++;
    if (s->skill[skill]==SKILLMASTER&&best_at(skill)==i) { deed_add(DEEDMASTER,s->rec,0,skill); }
}
void hurt_person(int i,int kind,int how_bad) {
    struct soul *s=&world.soul[i];
    int n,at=0;
    for (n=0;n<WOUNDS;n++) { if (s->hurt[n]<s->hurt[at]) { at=n; } }
    s->wound[at]=kind;s->hurt[at]=how_bad;
    if (!s->rot&&(kind==1||kind==2||kind==4||kind==5)&&rand_range(1,100)<=14) { s->rot=rand_range(30,60); }
    deed_add(DEEDHURT,s->rec,0,kind);soul_memory(i,MEMHURT,0,-how_bad/2);
}
int pain(int i) { int n,sum=0;for (n=0;n<WOUNDS;n++) { sum+=world.soul[i].hurt[n]; } return smaller(sum,100); }
int family_here(int i) {
    int n,count=town.who[i].spouse!=NOBODY?2:0;
    for (n=0;n<TOWNSPOTS;n++) { count+=town.who[n].used&&(town.who[n].father==i||town.who[n].mother==i||town.who[i].father==n||town.who[i].mother==n); }
    return count;
}
int kids_of(int rec) { int n,count=0;for (n=0;n<RECORDS;n++) { count+=world.rec[n].used&&(world.rec[n].father==rec||world.rec[n].mother==rec); } return count; }

int wish_came_true(int i) {
    const struct soul *s=&world.soul[i];
    int n;
    switch (s->wish) {
        case 0: { return town.who[i].spouse!=NOBODY; }
        case 1: { return kids_of(s->rec)>=5; }
        case 2: { return s->skill[best_skill(i)]>=SKILLMASTER&&best_at(best_skill(i))==i; }
        case 3: { for (n=0;n<RELICS;n++) { if (world.thing[n].used&&world.thing[n].maker==s->rec) { return 1; } } return 0; }
        case 4: { return town.who[i].money>=80; }
        case 5: { return town.mayor==i; }
        case 6: { return s->club&&world.club[s->club-1].leader==s->rec; }
        case 7: { return town.who[i].pal!=NOBODY; }
        case 8: { for (n=0;n<BEASTS;n++) { if (world.beast[n].used&&world.beast[n].gone==world.now&&world.beast[n].killer) { return 1; } } return 0; }
    }
    return resident_age(i,world.now)>=80;
}

/* when it gets to be too much. What they do goes by who they are */
void breaks_down(int i) {
    struct soul *s=&world.soul[i];
    int kind=s->nature[NATUREFAITH]>=60?DEEDFISH:s->nature[NATURETEMPER]>=60?DEEDCHAIRS:s->need[NEEDDRINK]<40?DEEDBARREL:DEEDROOF,n;
    deed_add(kind,s->rec,0,-1);s->stress-=50;
    if (kind==DEEDBARREL) { town.who[i].money=bigger(town.who[i].money-8,0);s->need[NEEDDRINK]=100; }
    if (kind==DEEDFISH) { s->need[NEEDCHURCH]=100; }
    if (kind==DEEDCHAIRS) { for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&rand_range(1,3)==1) { feel_add(n,i,-8); } } }
    if (kind==DEEDROOF) { s->need[NEEDQUIET]=100;if (rand_range(1,5)==1) { hurt_person(i,2,60); } }
}

void soul_one_year(int i) {
    struct soul *s=&world.soul[i];
    const struct resident *r=&town.who[i];
    int n,age=resident_age(i,world.now),sum=0,grief=0,doctor=best_at(SKILLDOCTOR),fill[NEEDS],family;
    if (s->jail&&s->jail<=world.now) { s->jail=0;deed_add(DEEDFREED,s->rec,0,-1); }
    if (age<6) { return; }
    family=family_here(i);
    fill[NEEDCOMPANY]=12+(r->pal!=NOBODY)*14+(s->club!=0)*12;
    fill[NEEDCHURCH]=(r->job==WORKPREACHER?40:law_on(LAWSUNDAY)?24:19)-s->nature[NATUREFAITH]/7+4;
    fill[NEEDDRINK]=age<18?20:r->job==WORKBARKEEP?35:law_on(LAWSUNDAY)?16:21;
    fill[NEEDWORK]=13+s->skill[job_skill(r->job)];
    fill[NEEDQUIET]=24-family*2-(r->job==WORKBARKEEP||r->job==WORKTEACHER)*6;
    fill[NEEDFAMILY]=6+family*5+(r->spouse!=NOBODY?world.feel[i][r->spouse]/8:0);
    for (n=0;n<NEEDS;n++) { fill[n]+=sect_gives(i,n); }
    fill[NEEDCOMPANY]+=smaller(feasts_kept(),3);
    if (world.now>world.near[0].since+1) {
        if (!plot_open(3)||world.bell) { fill[NEEDCHURCH]-=2; }
        if (!plot_open(10)) { fill[NEEDDRINK]-=7; }
        if (home_plot(i)<0) { fill[NEEDQUIET]-=6; }
        if (!plot_open(5)) { doctor=NOBODY; }
    }
    for (n=0;n<NEEDS;n++) { s->need[n]=keep_between(s->need[n]-20+(s->jail?4:fill[n])+rand_range(-8,8),0,100);sum+=s->need[n]; }
    for (n=0;n<MEMORIES;n++) { grief-=s->weight[n];s->weight[n]=s->weight[n]*5/6; }
    for (n=0;n<WOUNDS;n++) {
        if (!s->wound[n]) { continue; }
        s->hurt[n]=bigger(s->hurt[n]-25-(doctor==NOBODY?0:world.soul[doctor].skill[SKILLDOCTOR]),wound_stays[s->wound[n]]?5:0);
        if (!s->hurt[n]) { s->wound[n]=0; }
    }
    /* cuts go bad unless whoever sews them up washed first */
    if (s->rot) {
        s->rot+=rand_range(-24,30)-(doctor==NOBODY?0:world.soul[doctor].skill[SKILLDOCTOR]*(world.soul[doctor].ideas&1?2:1)/2)-(world.now>=1870?8:0);s->stress=smaller(s->stress+6,100);
        if (s->rot<=0) { s->rot=0; }
        else if (s->rot>=70) {
            if (doctor!=NOBODY&&doctor!=i&&rand_range(1,100)<=55+world.soul[doctor].skill[SKILLDOCTOR]*2) { s->rot=0;for (n=0;n<WOUNDS;n++) { s->wound[n]=s->hurt[n]=0; } s->wound[0]=8;s->hurt[0]=70;deed_add(DEEDLEGOFF,rec_of(doctor),s->rec,-1);feel_add(i,doctor,-10); }
            else { resident_dies(i,world.now," died of a scratch that went bad.");return; }
        }
    }
    s->stress=keep_between((s->stress*2+75-sum/NEEDS+grief/3+pain(i)/3+(s->jail?25:0)-(s->nature[NATUREBRAVE]-50)/8+rand_range(-12,12))/3+s->stress/12,0,100);
    if (age<14) { return; }
    learn(i,job_skill(r->job),34);learn(i,rand_range(0,SKILLS-1),14);
    if (r->person.female) { learn(i,rand_range(0,1)?SKILLSEW:SKILLCOOK,20); }
    if (age>=70&&rand_range(1,4)==1&&!(s->ideas>>12&1)) { n=rand_range(0,SKILLS-1);s->skill[n]=bigger(s->skill[n]-1,0); }
    if (rand_range(1,1000)<=24-idea_help(11)/12) { hurt_person(i,rand_range(1,WOUNDKINDS-1),rand_range(40,90)); }
    if (!s->wish_year&&age>=18&&wish_came_true(i)) { s->wish_year=world.now;deed_add(DEEDWISH,s->rec,0,s->wish);soul_memory(i,MEMWISH,0,70); }
    if (s->stress>=82&&!s->jail) { breaks_down(i); }
}

/* ─── each other ────────────────────────────────────────────────── */

/* 0 is the same person twice */
int unlike(int a,int b) { int n,sum=0;for (n=0;n<NATURES;n++) { sum+=abs_val(world.soul[a].nature[n]-world.soul[b].nature[n]); } return sum/NATURES; }
void two_meet(int a,int b) {
    const struct soul *s=&world.soul[a],*q=&world.soul[b];
    int change=25-unlike(a,b),luck=rand_range(-12,12);
    if (s->faith&&q->faith) { change+=s->faith==q->faith?2:-3; }
    if (s->likes==q->likes) { change+=5; }
    if (s->likes==q->hates||s->hates==q->likes) { change-=6; }
    feel_add(a,b,change+luck+(q->nature[NATUREKIND]-50)/12-(q->nature[NATUREPROUD]-50)/14);
    feel_add(b,a,change+luck+(s->nature[NATUREKIND]-50)/12-(s->nature[NATUREPROUD]-50)/14);
}
void everybody_meets() {
    int n,k,i,a,b;
    for (n=0;n<TOWNSPOTS;n++) {
        if (!town.who[n].used||resident_age(n,world.now)<6||world.soul[n].jail) { continue; }
        for (k=0;k<4;k++) {
            i=pick_resident(world.now,0,n);
            if (i!=NOBODY&&!world.soul[i].jail) { two_meet(n,i); }
        }
        i=town.who[n].spouse;if (i!=NOBODY) { two_meet(n,i);feel_add(n,i,3); }
        if (town.who[n].foe!=NOBODY) { world.feel[n][town.who[n].foe]=(signed char)smaller(world.feel[n][town.who[n].foe],-45); }
        if (town.who[n].pal!=NOBODY) { world.feel[n][town.who[n].pal]=(signed char)bigger(world.feel[n][town.who[n].pal],45); }
    }
    for (a=0;a<TOWNSPOTS;a++) {
        for (b=0;b<TOWNSPOTS;b++) {
            if (world.feel[a][b]&&rand_range(1,12)==1) { world.feel[a][b]=(signed char)(world.feel[a][b]*9/10); }
            if (b<=a||!town.who[a].used||!town.who[b].used||resident_age(a,world.now)<16||resident_age(b,world.now)<16) { continue; }
            n=world.feel[a][b]+world.feel[b][a];
            if (n<=-150&&rand_range(1,3)==1) {
                if (town.who[a].pal==b) { town.who[a].pal=town.who[b].pal=NOBODY;deed_add(DEEDFELLOUT,rec_of(a),rec_of(b),-1);soul_memory(a,MEMFELLOUT,rec_of(b),-35);soul_memory(b,MEMFELLOUT,rec_of(a),-35); }
                else if (!close_kin(a,b)) { start_feud(a,b,world.now); }
            }
            if (n>=150&&town.who[a].pal==NOBODY&&town.who[b].pal==NOBODY&&town.who[a].foe!=b&&town.who[a].spouse!=b) {
                town.who[a].pal=b;town.who[b].pal=a;soul_memory(a,MEMFRIEND,rec_of(b),30);soul_memory(b,MEMFRIEND,rec_of(a),30);
            }
        }
    }
    /* somebody they never say anything to */
    for (a=0;a<TOWNSPOTS;a++) {
        if (!town.who[a].used||resident_age(a,world.now)<18||town.who[a].spouse!=NOBODY||world.soul[a].love) { continue; }
        b=pick_resident(world.now,town.who[a].person.female?1:2,a);
        if (b==NOBODY||town.who[b].spouse!=NOBODY||close_kin(a,b)||world.feel[a][b]<15||abs_val(resident_age(a,world.now)-resident_age(b,world.now))>14) { continue; }
        world.soul[a].love=rec_of(b);
    }
    a=pick_resident(world.now,0,NOBODY);b=pick_resident(world.now,0,a);
    if (b!=NOBODY&&rand_range(1,100)<=8) { deed_add(DEEDSAVED,rec_of(a),rec_of(b),-1);soul_memory(b,MEMSAVED,rec_of(a),70);feel_add(b,a,70);feel_add(a,b,20); }
    /* the old ones teach the young ones */
    a=pick_resident(world.now,0,NOBODY);
    if (a!=NOBODY&&world.soul[a].skill[best_skill(a)]>=11) {
        b=pick_resident(world.now,0,a);n=best_skill(a);
        if (b!=NOBODY&&resident_age(b,world.now)<35&&world.soul[b].skill[n]<8&&world.feel[a][b]>0) { world.soul[b].skill[n]+=4;feel_add(b,a,25);soul_memory(b,MEMTAUGHT,rec_of(a),25);deed_add(DEEDTAUGHT,rec_of(a),rec_of(b),n); }
    }
}

/* ─── things with names ─────────────────────────────────────────── */

int thing_worth(int quality) { return 5+quality*quality*5; }
int new_thing(int kind,int maker,int owner,int skill) {
    int n,at=0,tries,k;
    struct thing *t;
    for (n=0;n<RELICS;n++) {
        if (!world.thing[n].used) { at=n;break; }
        if (world.thing[at].owner==RECYOU||(world.thing[n].owner!=RECYOU&&world.thing[n].quality<world.thing[at].quality)) { at=n; }
    }
    t=&world.thing[at];mem_set(t,0,sizeof(*t));
    for (tries=0;tries<30;tries++) {
        t->word=rand_range(0,ADJECTIVES-1);
        for (k=0,n=0;n<RELICS;n++) { k+=world.thing[n].used&&n!=at&&world.thing[n].kind==kind&&world.thing[n].word==t->word; }
        if (!k) { break; }
    }
    t->used=1;t->kind=kind;t->maker=maker;t->owner=owner;t->year=world.now;
    t->quality=keep_between(skill/5+rand_range(-1,2),1,5);t->worth=thing_worth(t->quality);
    t->shows=t->quality>=2&&world.deeds>0?rand_range(bigger(world.deeds-DEEDS/2,0),world.deeds-1):-1;
    return at;
}
/* somebody gets an idea and locks the barn */
int make_thing(int i) {
    int kind,best=0,n;
    for (kind=1;kind<THINGKINDS-1;kind++) { if (world.soul[i].skill[thing_skill[kind]]>world.soul[i].skill[thing_skill[best]]||(world.soul[i].skill[thing_skill[kind]]==world.soul[i].skill[thing_skill[best]]&&rand_range(0,1))) { best=kind; } }
    n=new_thing(best,rec_of(i),rec_of(i),world.soul[i].skill[thing_skill[best]]+4);
    deed_add(DEEDMADE,rec_of(i),0,pack_thing(n));soul_memory(i,MEMMADE,0,60);
    world.soul[i].need[NEEDWORK]=100;world.soul[i].stress=bigger(world.soul[i].stress-30,0);
    return n;
}
void things_year() {
    int n,i,owner;
    if (rand_range(1,100)<=9) {
        i=pick_resident(world.now,0,NOBODY);
        if (i!=NOBODY&&!world.soul[i].jail) {
            if (rand_range(1,100)<=40+world.soul[i].nature[NATUREWONDER]/2) { make_thing(i); }
            else { deed_add(DEEDNOTHING,rec_of(i),0,-1);world.soul[i].stress=smaller(world.soul[i].stress+30,100); }
        }
    }
    for (n=0;n<RELICS;n++) {
        struct thing *t=&world.thing[n];
        if (!t->used||t->owner==RECYOU) { continue; }
        if (!t->owner) {
            if (rand_range(1,100)<=5) { i=pick_resident(world.now,0,NOBODY);t->owner=rec_of(i);deed_add(DEEDFOUND,t->owner,0,pack_thing(n)); }
            continue;
        }
        owner=spot_of(t->owner);
        if (owner==NOBODY) { t->owner=0;continue; }
        if (rand_range(1,100)<=(town.who[owner].money<8?25:2)) {
            i=pick_resident(world.now,0,owner);
            if (i!=NOBODY&&town.who[i].money>=t->worth&&town.who[i].foe!=owner) { town.who[i].money-=t->worth;town.who[owner].money+=t->worth;deed_add(DEEDSOLD,t->owner,rec_of(i),pack_thing(n));t->owner=rec_of(i); }
        }
    }
}

/* ─── animals with names ────────────────────────────────────────── */

void beast_dies(int n,int killer,int i) {
    struct beast *b=&world.beast[n];
    b->gone=world.now;b->killer=killer;
    deed_add(DEEDSLAIN,killer,0,pack_beast(n));
    if (i!=NOBODY) { learn(i,SKILLSHOOT,100);new_thing(THINGRUG,killer,killer,8+b->kills*3); }
}
int beast_here() { int n,list[BEASTS],count=0;for (n=0;n<BEASTS;n++) { if (world.beast[n].used&&!world.beast[n].gone) { list[count++]=n; } } return count?list[rand_range(0,count-1)]:-1; }
int beast_ready(int kind);
int beast_hunger(int kind);
/* lair is where, or -1 for anywhere but under your barn */
int new_beast(int year,int lair) {
    int n,at=0,tries;
    struct beast *b;
    for (n=0;n<BEASTS;n++) {
        if (!world.beast[n].used) { at=n;break; }
        if (!world.beast[at].gone||(world.beast[n].gone&&world.beast[n].gone<world.beast[at].gone)) { at=n; }
    }
    b=&world.beast[at];mem_set(b,0,sizeof(*b));
    for (tries=0;tries<8;tries++) { b->kind=rand_range(0,BEASTKINDS-1);if (beast_ready(b->kind)) { break; } }
    b->used=1;b->name=rand_range(0,BEASTNAMES-1);b->lair=lair<0?rand_range(0,LAIRS-2):lair;b->came=year;b->size=rand_range(1,5);
    deed_add(DEEDCAME,0,0,pack_beast(at));
    return at;
}
void beasts_year() {
    int n,i,alive=0;
    struct beast *b;
    for (n=0;n<BEASTS;n++) { alive+=world.beast[n].used&&!world.beast[n].gone; }
    if (alive<3&&rand_range(1,100)<=13) { new_beast(world.now,-1); }
    for (n=0;n<BEASTS;n++) {
        b=&world.beast[n];
        if (!b->used||b->gone) { continue; }
        if (world.now-b->came>rand_range(8,40)) { b->gone=world.now;deed_add(DEEDGONE,0,0,pack_beast(n));continue; }
        if (rand_range(1,100)<=34+beast_hunger(b->kind)-idea_help(6)/6) {
            i=pick_resident(world.now,0,NOBODY);if (i==NOBODY) { continue; }
            b->raids++;
            if (rand_range(1,100)>beast_bite[b->kind]*2) { deed_add(DEEDRAID,rec_of(i),0,pack_beast(n));town.who[i].money=bigger(town.who[i].money-4,0); }
            else if (rand_range(1,100)>beast_bite[b->kind]) { deed_add(DEEDBITE,rec_of(i),0,pack_beast(n));hurt_person(i,5,80);soul_memory(i,MEMBEAST,0,-60); }
            else { b->kills++;deed_add(DEEDEATEN,rec_of(i),0,pack_beast(n));resident_dies(i,world.now," met something in the woods."); }
        }
        i=rand_range(0,1)?best_at(SKILLSHOOT):pick_resident(world.now,0,NOBODY);
        if (i!=NOBODY&&world.soul[i].nature[NATUREBRAVE]+b->kills*20+b->raids*3>=60&&rand_range(1,100)<=2+world.soul[i].skill[SKILLSHOOT]) { beast_dies(n,rec_of(i),i); }
    }
}

/* ─── crime ─────────────────────────────────────────────────────── */

int town_opinion(int i) { int n,sum=0,count=0;for (n=0;n<TOWNSPOTS;n++) { if (n!=i&&town.who[n].used) { sum+=world.feel[n][i];count++; } } return sum/bigger(count,1); }
int sheriff_spot() { int n;for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&town.who[n].job==WORKSHERIFF) { return n; } } return NOBODY; }
/* puts it on the list, and the sheriff goes to look */
void new_crime(int kind,int who,int victim,int thing) {
    int n,at=0,sheriff=sheriff_spot(),clever,tries,i,suspect=NOBODY;
    struct crime *c;
    for (n=0;n<CRIMES;n++) {
        if (!world.crime[n].used) { at=n;break; }
        if (world.crime[n].year<world.crime[at].year) { at=n; }
    }
    c=&world.crime[at];mem_set(c,0,sizeof(*c));
    c->used=1;c->year=world.now;c->kind=kind;c->who=rec_of(who);c->victim=rec_of(victim);c->thing=thing;c->seen=smaller(rand_range(0,3),rand_range(0,2));
    clever=sheriff==NOBODY||sheriff==who?0:30+world.soul[sheriff].nature[NATUREWONDER]/4+world.soul[sheriff].nature[NATUREHONEST]/8;
    if (rand_range(1,100)<=clever+c->seen*20) { suspect=who; }
    else if (sheriff!=NOBODY&&rand_range(1,100)<=45) {
        for (tries=0;tries<6;tries++) {
            i=pick_resident(world.now,1,victim);
            if (i!=NOBODY&&i!=who&&i!=sheriff&&!world.soul[i].jail&&(suspect==NOBODY||town_opinion(i)<town_opinion(suspect))) { suspect=i; }
        }
    }
    if (suspect!=NOBODY) { c->suspect=rec_of(suspect);c->state=CRIMETRIAL; }
}
void trial_ends(struct crime* c,int guilty) {
    int i=spot_of(c->suspect),v=spot_of(c->victim);
    if (i==NOBODY) { c->state=CRIMECOLD;return; }
    if (!guilty) { c->state=CRIMELETGO;deed_add(DEEDLETGO,c->suspect,c->victim,-1);feel_add(v,i,-20);return; }
    c->state=CRIMEJAIL;
    deed_add(c->suspect==c->who?DEEDJAILED:DEEDWRONGED,c->suspect,c->victim,-1);
    soul_memory(i,c->suspect==c->who?MEMJAIL:MEMWRONG,c->victim,-60);feel_add(i,sheriff_spot(),-50);
    if (c->kind==4) { world.fate=FATEPRISON;town_tell(world.now,RED,"@ went to the state prison for good.",i,NOBODY);resident_gone(i); }
    else { world.soul[i].jail=world.now+crime_years[c->kind]; }
}
void crime_year() {
    int n,i,v,bad,k,thing=-1,kind;
    struct soul *s;
    for (n=0;n<CRIMES;n++) {
        struct crime *c=&world.crime[n];
        if (!c->used||c->year>=world.now) { continue; }
        if (c->state==CRIMETRIAL) {
            i=spot_of(c->suspect);
            /* some of them don't wait for it */
            if (i!=NOBODY&&town.who[i].spouse==NOBODY&&i!=town.mayor&&rand_range(1,100)<=(c->suspect==c->who?22:9)) {
                k=near_move(1);
                if (k>0) { world.rec[c->suspect].went=k+1;c->state=CRIMECOLD;deed_add(DEEDRAN,c->suspect,0,world.near[k].name);resident_gone(i);continue; }
            }
            trial_ends(c,i!=NOBODY&&rand_range(1,100)<=58+c->seen*8-town_opinion(i)); }
        if (c->state==CRIMEOPEN&&world.now-c->year>=3) { c->state=CRIMECOLD; }
        i=spot_of(c->who);
        if (i!=NOBODY&&c->kind!=4&&(c->state==CRIMECOLD||(c->state==CRIMEJAIL&&c->suspect!=c->who))&&world.now-c->year<12&&rand_range(1,1000)<=(world.soul[i].nature[NATUREFAITH]+world.soul[i].nature[NATUREHONEST])/4) {
            c->state=CRIMETOLD;deed_add(DEEDTOLD,c->who,c->victim,-1);world.soul[i].stress=bigger(world.soul[i].stress-25,0);
            v=spot_of(c->suspect);if (v!=NOBODY&&v!=i) { world.soul[v].jail=0;feel_add(v,i,-60); }
        }
    }
    for (n=0;n<TOWNSPOTS;n++) {
        s=&world.soul[n];
        if (!town.who[n].used||s->jail||resident_age(n,world.now)<15||resident_age(n,world.now)>75) { continue; }
        bad=s->nature[NATUREGREED]-s->nature[NATUREHONEST]+(100-s->nature[NATUREKIND])/3+(town.who[n].money<6?25:0)+s->stress/4;
        if (bad<48||rand_range(1,1000)>(law_on(LAWWATCH)?bad/4:bad/2)) { continue; }
        v=town.who[n].foe!=NOBODY&&rand_range(0,1)?town.who[n].foe:pick_resident(world.now,0,n);
        if (v==NOBODY||v==town.who[n].spouse||close_kin(n,v)) { continue; }
        kind=world.feel[n][v]<=-50?(rand_range(1,100)<=(s->nature[NATURETEMPER]>=60&&s->stress>=50?14:3)?4:rand_range(0,1)?2:5):s->skill[SKILLCARDS]>=7?3:0;
        if (kind==4&&resident_age(v,world.now)<18) { kind=2; }
        if (kind==0) { for (k=0;k<RELICS;k++) { if (world.thing[k].used&&world.thing[k].owner==rec_of(v)) { kind=1;thing=k; } } }
        new_crime(kind,n,v,kind==1?pack_thing(thing):-1);
        switch (kind) {
            case 0: { deed_add(DEEDTHEFT,s->rec,rec_of(v),-1);break; }
            case 1: { deed_add(DEEDSTOLE,s->rec,rec_of(v),pack_thing(thing));world.thing[thing].owner=s->rec;break; }
            case 2: { deed_add(DEEDFIRE,s->rec,rec_of(v),-1);plot_arson(v);break; }
            case 3: { deed_add(DEEDCHEAT,s->rec,rec_of(v),-1);break; }
            case 4: { deed_add(DEEDKILLED,s->rec,rec_of(v),-1);town_tell(world.now,RED,"Somebody killed @ behind the mill.",v,NOBODY);resident_dies(v,world.now," is buried on the hill.");break; }
            default: { deed_add(DEEDSOAP,s->rec,rec_of(v),-1); }
        }
        if (kind==4) { continue; }
        k=smaller(town.who[v].money,6);town.who[v].money-=k;if (kind!=2&&kind!=5) { town.who[n].money+=k; }
        for (k=0;k<CRIMES;k++) { if (world.crime[k].used&&world.crime[k].year==world.now&&world.crime[k].who==s->rec&&world.crime[k].suspect==s->rec) { feel_add(v,n,-60);soul_memory(v,MEMROBBED,s->rec,-35); } }
    }
}

/* ─── talk ──────────────────────────────────────────────────────── */

int rumor_heard(const struct rumor* r,int i) { return (r->heard[i/22]>>(i%22))&1; }
int rumor_count(const struct rumor* r) { int n,count=0;for (n=0;n<TOWNSPOTS;n++) { count+=town.who[n].used&&rumor_heard(r,n); } return count; }
void rumors_year() {
    int n,i,k,at,about;
    struct rumor *r;
    if (rand_range(1,100)<=38) {
        for (at=0,n=0;n<RUMORS;n++) { if (!world.rumor[n].used) { at=n;break; } if (world.rumor[n].year<world.rumor[at].year) { at=n; } }
        i=pick_resident(world.now,0,NOBODY);about=pick_resident(world.now,0,i);
        for (k=0;k<4&&about!=NOBODY&&world.feel[i][about]>-10;k++) { about=pick_resident(world.now,0,i); } /* it's mostly about somebody they don't like */
        if (i!=NOBODY&&about!=NOBODY) {
            r=&world.rumor[at];mem_set(r,0,sizeof(*r));
            r->used=1;r->year=world.now;r->kind=rand_range(0,RUMORKINDS-1);r->about=rec_of(about);r->from=rec_of(i);r->truth=rand_range(1,100)<=20+world.soul[i].nature[NATUREHONEST]/2;
            r->heard[i/22]|=1<<(i%22);
            deed_add(DEEDRUMOR,r->about,0,r->kind);
        }
    }
    for (n=0;n<RUMORS;n++) {
        r=&world.rumor[n];
        if (!r->used) { continue; }
        about=spot_of(r->about);
        if (world.now-r->year>4||about==NOBODY) { mem_set(r,0,sizeof(*r));continue; }
        for (i=0;i<TOWNSPOTS;i++) {
            if (!town.who[i].used||!rumor_heard(r,i)) { continue; }
            k=pick_resident(world.now,0,i);
            if (k==NOBODY||rumor_heard(r,k)||rand_range(1,100)>35+world.soul[i].skill[SKILLTALK]*3) { continue; }
            if (k==about) { soul_memory(about,MEMTALK,0,rumor_bite[r->kind]*2);feel_add(about,spot_of(r->from),-15); }
            else { r->heard[k/22]|=1<<(k%22);feel_add(k,about,rumor_bite[r->kind]); }
        }
    }
}

/* ─── clubs ─────────────────────────────────────────────────────── */

int club_members(int n) { int i,count=0;for (i=0;i<TOWNSPOTS;i++) { count+=town.who[i].used&&world.soul[i].club==n+1; } return count+(world.your_club==n+1); }
int new_club(int leader,int second,int after) {
    int n,at=-1,name,tries,k;
    for (n=0;n<CLUBS;n++) { if (!world.club[n].used) { at=n;break; } if (world.club[n].gone&&(at<0||world.club[n].gone<world.club[at].gone)) { at=n; } }
    if (at<0) { return -1; }
    for (tries=0;tries<30;tries++) {
        name=rand_range(0,CLUBKINDS-1);
        for (k=0,n=0;n<CLUBS;n++) { k+=world.club[n].used&&!world.club[n].gone&&world.club[n].name==name; }
        if (!k) { break; }
    }
    mem_set(&world.club[at],0,sizeof(struct club));
    world.club[at].used=1;world.club[at].name=name;world.club[at].leader=world.club[at].founder=rec_of(leader);world.club[at].year=world.now;world.club[at].after=after+1;
    world.soul[leader].club=at+1;if (second!=NOBODY) { world.soul[second].club=at+1; }
    deed_add(after>=0?DEEDSPLIT:DEEDCLUB,rec_of(leader),rec_of(second),name);
    return at;
}
void clubs_year() {
    int n,i,k,lead,best;
    if (rand_range(1,100)<=16) {
        i=pick_resident(world.now,0,NOBODY);k=pick_resident(world.now,0,i);
        if (k!=NOBODY&&!world.soul[i].club&&!world.soul[k].club&&world.feel[i][k]>=0) { new_club(i,k,-1); }
    }
    for (n=0;n<CLUBS;n++) {
        struct club *c=&world.club[n];
        if (!c->used||c->gone) { continue; }
        lead=spot_of(c->leader);
        if (lead==NOBODY||world.soul[lead].club!=n+1) {
            for (best=NOBODY,i=0;i<TOWNSPOTS;i++) { if (town.who[i].used&&world.soul[i].club==n+1&&(best==NOBODY||world.soul[i].skill[SKILLTALK]>world.soul[best].skill[SKILLTALK])) { best=i; } }
            lead=best;c->leader=rec_of(best);
        }
        if (club_members(n)<2) {
            c->gone=world.now;deed_add(DEEDCLUBEND,c->leader,0,c->name);if (world.your_club==n+1) { world.your_club=0; }
            for (i=0;i<TOWNSPOTS;i++) { if (world.soul[i].club==n+1) { world.soul[i].club=0; } }
            continue;
        }
        if (lead==NOBODY) { continue; }
        i=pick_resident(world.now,0,lead);
        if (i==NOBODY) { continue; }
        if (!world.soul[i].club&&world.feel[i][lead]>=10) { world.soul[i].club=n+1;deed_add(DEEDJOINED,rec_of(i),0,c->name); }
        else if (world.soul[i].club==n+1&&world.feel[i][lead]<=-25) {
            /* they don't leave quietly */
            world.soul[i].club=0;
            for (k=0,best=NOBODY;k<TOWNSPOTS;k++) { if (town.who[k].used&&k!=lead&&world.soul[k].club==n+1&&world.feel[k][i]>=20) { best=k; } }
            if (best!=NOBODY) { new_club(i,best,n); }
        }
    }
}

void mustache_contest() {
    int n,list[TOWNSPOTS],count=0,i;
    if (world.now<1850||world.now%5) { return; }
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used&&!world.soul[n].jail&&stache_of(&town.who[n].person,world.now)) { list[count++]=n; } }
    world.contest=0;
    if (!watching&&farmer_age(world.now)>=20&&stache_of(&life.self,world.now)&&rand_range(0,count)==0) {
        world.contest=world.now;deed_add(DEEDMUSTACHE,RECYOU,0,-1);standing_add(8);life.self.mood=smaller(100,life.self.mood+20);return;
    }
    if (!count) { return; }
    i=list[rand_range(0,count-1)];deed_add(DEEDMUSTACHE,rec_of(i),0,-1);
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used) { feel_add(n,i,4); } }
}

#include "wilds.c"
#include "digging.c"
#include "nearby.c"
#include "plots.c"
void lead_found(int who);
void pipes_laid(int kind,int year);
#include "land.c"
#include "beliefs.c"
#include "fights.c"
#include "paper.c"
#include "ghosts.c"
#include "schemes.c"
#include "ideas.c"
#include "yard.c"
#include "owes.c"
#include "lingo.c"
#include "works.c"
#include "outlaws.c"
#include "minetown.c"
#include "pets.c"
#include "night.c"
#include "orders.c"

void add_near(char* text,int name) { if (in_range(name,NEARNAMES)) { text_add(text,near_title(name)); } }
void add_wild(char* text,int kind) { const char* one[WILDS]={ "grass","a tree","a rabbit","a deer","a buffalo","a beaver","a wild pigeon","a mouse","a fish","a wolf","a fox","a bear","an owl","a bee","a grasshopper","a crow" };if (in_range(kind,WILDS)) { text_add(text,one[kind]); } }
void add_dig(char* text,int kind) { text_add(text,kind==DIGLEAD?"lead":kind==DIGSALT?"salt":kind==DIGBONES?"the leg of something huge":kind==DIGARROWS?"a hundred arrowheads":"a rock"); }

void moved_to(int i,int place) { world.rec[world.soul[i].rec].went=place+1;deed_add(DEEDWENTTO,world.soul[i].rec,0,world.near[place].name); }
void moved_from(int i,int place) { world.rec[world.soul[i].rec].from=place+1;deed_add(DEEDCAMEFROM,world.soul[i].rec,0,world.near[place].name); }

void souls_year(int year) {
    int n;
    world.now=year;world.loud=0;world.fate=FATELEFT;paper_press(year-1);
    for (n=0;n<TOWNSPOTS;n++) { if (town.who[n].used) { soul_one_year(n); } }
    everybody_meets();
    things_year();beasts_year();crime_year();rumors_year();clubs_year();mustache_contest();
    wild_year(year);dig_town(year);near_year(year);sects_year(year);plots_year(year);town_ground_year(year);couples_year(year);
    songs_year();feasts_year();fights_year();paper_year(year);ghosts_year();schemes_year(year);
    ideas_year(year);yard_year(year);debts_year(year);lingo_year(year);
    sites_year(year);outlaws_year(year);mine_year(year);pets_year(year);night_year(year);orders_year(year);
}

#endif
