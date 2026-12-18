# Demo Farm Game
This is a terminal-based farm game for Windows machines written in C90.

The main gameplay loop features choosing crops.

Possible additions may be purchasing/selling of farms or random encounters

Ideally all gameplay should be doable and user friendly within the terminal

![Sample Image of Menu to Buy/Sell Farms](sampleimages/BuyFarm.PNG)

![Sample Image of Menu to Choose Crop to Plant on a Farm](sampleimages/ChooseCrop.PNG)

# Crops and Minerals

Every farm has 5 minerals: N, K, Mo, P and C. Every crop adds 10% of one mineral and uses up 10% of another,
and you can't plant a crop if its farm is out of what it uses up.

| Crop     | Adds | Uses Up | Sells For About |
|----------|------|---------|-----------------|
| Corn     | C    | N       | $50             |
| Beans    | N    | P       | $30             |
| Squash   | K    | C       | $35             |
| Potatoes | P    | K       | $45             |

The four of them go in a circle, so if you rotate Beans, Corn, Squash, Potatoes a farm can go forever.
Corn pays the best but eats Nitrogen, and only Beans put it back.

- Crops grow better in rich soil. If a farm has 10% of what a crop uses up the harvest is 90%. At 40% or more it's 120%
- If nothing will grow, let the farm rest for a year. It makes nothing, but its 2 lowest minerals go up 10%
- C holds the dirt together. In a drought a planted farm with under 50% C loses 10% of a mineral to the wind, and in a flood
  it loses 10% of its N. Resting farms are covered in grass and don't lose anything (see Weather)
- Minerals can't go over 100%
- New crops from random events fit in too. Wheat and Cotton eat Nitrogen, Peanuts make it, and Tobacco wears out the K
- Every farm you own makes the next one cost $10 more, and every farm costs $1 more a year to run for every other farm you have
- You can have up to 26 farms, one for every letter

# How the Economy Works

Crop prices are set by supply and demand across the whole county, so if you watch the market you can see what's coming.
Everything for it is in `src/county.c`.

- The town is about a thousand people you'll never meet, split up by job: Farmhands, Dairy Maids, Fishermen, Lumberjacks,
Coal Miners, Iron Miners, Shepherds, a bunch of workshops, Shopkeepers, Rich People and Drifters. Poor, middle and rich people
want different things. Everybody eats first, buys everyday things like Clothes and Coal next, and fun things like Whiskey,
Pie and Cigars with whatever's left. Rich people doing well buy a lot more of the fun things.
- There are 27 goods. The crops, Milk, Fish, Timber, Coal, Iron and Wool get grown or dug up, and workshops make the rest
out of them: Millers grind Wheat into Flour, Bakers make Bread out of Flour, Moonshiners turn Corn into Whiskey, Pie Ladies
need Pumpkins and Flour, Seamstresses use Wool or Cotton (whichever is cheaper), Steelworkers make Steel out of Iron and Coal,
Blacksmiths use Iron or Steel, Cigar Rollers need Tobacco and so on. From 1864 the Bessemer process makes Steel take a lot
less Iron and Coal.
A workshop only opens once the town grows what it needs, so planting a new crop can start a whole new business.
- Every year the town tries prices until demand about matches supply. Your farms count in the supply,
so if you plant everything as Corn you'll crash the Corn price yourself. Workshops buy crops too, so crops are worth more
when what they make sells well.
- Some things have inelastic demand and get bought whatever they cost (Coal, Tobacco) and some they only buy when they're cheap (Cigars, Peanut
Brittle, Pumpkins). Demand for food all together is very inelastic since people have to eat, so a bad harvest sends prices way up.
- Merchants from back east ship things in when they get way too pricey next to prices back east, and buy up gluts, so prices don't get stuck.
Prices never go under 1/5 or over 3x the base price, and crops normally sell for about 1/4 more than their base price.
- Now and then one company buys out everybody making something, like The Coal Company or The Whiskey Ring. A monopoly makes
less on purpose so it sells for more, until merchants ship enough in or the governor busts it up. Every game picks which
jobs have a company that could take them over (about 3 in 4 of them), which of 3 names it has, and how it runs things:
some hold back as much as they can and make everybody mad, some only hold back a little and stay out of trouble, and some
have the governor in their pocket so they last a lot longer.
- Everything made gets sold, and every job's pay goes up or down with it. People slowly switch from jobs that pay worse than
average to ones that pay better. More farmhands means more rival farms, so cheap crops thin out the rivals over time.
- After every harvest about half of the rival farmers switch to whatever paid best. They always chase last year's price, so if everybody piles into Squash, Squash crashes the next year.
- If food gets expensive or people go hungry, they move away. Cheap food makes the town grow. The weather changes how much everybody harvests.

## Money and the Bank

The town has real money, and every cent of it is counted. Everything for it is in `src/bank.c`, and the Bank screens are in `src/bankscreen.c`.

- Every job has its own cash, in their pockets or in the bank. Everybody spends about what they expect to make, plus some of
what they have over what they like to keep on hand. Poor people keep about 3 months of pay, rich people more, and
scared people keep more than that. How many times a dollar gets spent in a year is the velocity of money.
- The price level comes from MV = PQ: the money times the velocity, over how much the town makes. Every good's normal
price goes with it, and then every good goes above or below normal with its own supply and demand. More money than
there is to buy and prices go up: inflation. Less, and they fall.
- Merchants come from back east, and prices back east go about like they did in the 1800s: way up in the War of 1812 and
the Civil War, and mostly down the rest of the time. When prices in town are higher than back east, people buy from back
east and money leaves town. When they're lower, money comes in. Your crops sell at the town's prices, and so does your
farm upkeep.
- Every game has a different bank, like the Golden Sheaf Savings or the Mutual Haystack Bank. A Steady one lends out 80% of
its deposits, a Careful one 68% and a Bold one 88%. When one fails, a new one with a new name opens and takes over its loans.
- The bank takes deposits and lends them out. The interest rate is wherever what everybody wants to borrow meets what
the bank will lend. People borrow more when their job pays well and when the rate is low next to how fast prices are going
up. A new loan is brand new money, and paying one back makes it go away. Rich people put what they don't need into
the workshops and shops, and those build and hire with it.
- When loans go bad the bank loses its own money, and if that runs out it fails. People lose about a third of what they had
in it, you too, and everybody gets scared and hoards, so prices fall and more loans go bad. The Panics of 1819, 1837, 1857,
1873 and 1893 start with a run on the bank.
- Pay doesn't come down as fast as prices, so when prices come in lower than everybody expected, businesses let people go,
and when they come in higher they hire. That's the Phillips curve. Prices going up while more people drift is stagflation.
- Money comes in kinds. M0 is all the coins, in pockets and in the bank's vault. M1 is coins in pockets and checking,
what people can pay with right now. M2 adds savings, and M3 adds certificates, which rich and middle people lock up for
a year, more when rates are high. A loan puts new money in checking without any new coins, so there's more money than coins.
- The bank pays you interest on your money. If you owe it money it charges you 2% more than everybody else pays, but the
law won't let it go over 12%. When you spend money you don't have, the bank lends it to you only as far as it has room.
- If you owe the bank more than 80% of what your land would sell for, it forecloses: it sells your newest farm, and the
next one, until you owe less than that. It always leaves you one farm, and writes off what that one can't cover.
- The Bank button in Town and the Bank tab have MV = PQ drawn as two boxes with the same area (the money times how many
times it got spent, and prices times how much got bought), M0 to M3 and velocity every year, the
Phillips curve with a dot for every year, the loan supply and demand curves at 12 interest rates with every past year
under them, prices in town and back east, and a ledger of where every cent came from and went this year.

Every year goes Events, Report, Town, Plant, and the bar across the top of the window shows which part you're on.
Under it, every screen has tabs. The first tab is the screen the game is waiting on, and the others let you look around
without losing your place:

- This Year: what every farm made, what it all cost, the news and the headlines. While the year's events are happening it shows last year.
- Farms: every farm on one line with what it made, what it's growing next, its minerals and what's built on it.
- Market: the same graphs as the Year Report.
- History: everything you did, newest first. Farms bought and sold, what got planted, what you bought at the General Store,
what you picked when something happened, and how every harvest went. It's saved with the game.

Click the first tab to go back. The tabs are only in the window, the terminal asks the same questions it always did.

- The Year Report starts on This Year: what every farm made, what it all cost, and any news that didn't need an answer.
It also has graphs of crop prices, supply vs demand, what the rivals are planting next year, the town's population,
your money, and the food price index. The graphs are drawn in the GUI and also printed as text graphs in the terminal.
Graphs over years have a dotted line every 5 or 10 years.
Goods lists everything bought and sold in town with its price, how much got made and wanted and what merchants shipped.
Jobs lists every job with how many people do it, their pay, how well they ate and who came and went. Curves plots any
good's real demand and supply curves: after the harvest the town works out demand and supply
at 12 different prices, and draws a dot at each one. It also shows every price the town tried that year on the
way to the real one, and where the price ended up the last 12 years.
- In Town you can buy or sell as many farms as you can afford, go to the General Store, or save.
- When planting, every crop shows about what it would make on that farm next year, read off the town's demand curve, counting what the rivals plan to plant
and how many of your own farms are already growing it. Plant for Me plants the best crop on that farm and every farm after it.

## How Machines Get Made

The machines in the Tools and Machines aisle get made in town, so what they cost goes with what Iron, Steel, Timber and Coal
cost here. Everything for it is in `src/makers.c`.

- Every machine has a list of what's in it. A Steel Plow is 16 bushels of Steel and 19 of Timber, a Steam Tractor is
39 Steel, 54 Iron and 23 Coal, and so on. Its price is the materials, plus the work, plus the maker's profit. The work is
mostly pay, so it goes with prices in town.
- There are three makers. One builds with cheap stuff like Bog iron and Green pine, one with regular stuff like Pig iron
and Seasoned ash, and one with the best: Swedish iron, Crucible steel and Seasoned oak. Cheap materials cost 70% of regular
ones and the best cost 145%.
- Every game picks who the makers are, out of 4 names for each grade (like Cut-Rate Clem's, Two-Bit Tobias & Co., Honest
Abner's, Mabel Tidwell & Sons, Phineas & Daughters or Silverbrook Forge), and how each one does business:
  - Plain: does things the way everybody does.
  - Greedy: takes 12% more on top.
  - Stubborn: hardly ever changes its materials.
  - Shifty: switches to cheap iron as soon as it gets a little pricey, and its cheap machines break in batches more often.
  - Proud: switches less, wins a lot more ribbons, and loses more reputation when your machine from it breaks.
  - Easygoing: takes 4% less and doesn't lose as much reputation.
- When you buy a machine you pick the maker, and every maker shows what each material costs at its grade and what's in the price.
- Machines break. One made of cheap stuff breaks about 15% of years, regular about 6% and the best about 2%. When yours
breaks you lose what it did and have to buy another one.
- The rival farms buy machines every year too, more from makers with a good reputation and a low price. Every maker's
reputation goes toward how often its machines break, and a good reputation lets it take a bigger profit.
- Makers switch materials. When Iron and Steel get pricey the regular maker might start using cheap iron, and when the cheap
one's reputation hits rock bottom it swears off it for a while. Batches of cheap machines break all at once, and the best ones
win ribbons at the county fair.
- What you pay goes to the Iron Miners, Steelworkers, Lumberjacks and Coal Miners for the materials, and to the
Blacksmiths for the rest. Who Makes the Machines in the Tools aisle has every maker's reputation over the years.

## The Exchange

The Bank screen has an Exchange button, for buying shares in companies and selling crops ahead of the harvest.

- **Companies:** the bank in town, the railroad, the 3 machine makers, and later a steel company (1856), an oil company (1859)
  and a motor car company. The steel and oil companies get a different name every game.
- **Dividends:** every company pays out of what it really made that year.
  - The bank pays out of what it paid its owners, and those dollars come out of the rich people in town.
  - The railroad pays out of its markup, and more once it reaches town.
  - The makers pay out of their profit and reputation.
  - Steel does better in a war in Europe, oil with the price of gasoline and the number of cars, and motor cars once the
    roads are paved.
- **Share prices:** a share is worth its usual dividend over the bank rate of the last few years, plus a bit for the risk,
  and more for a company that's still growing.
  - What people pay swings with their mood. A few good years make them pay more and more, until the bubble pops.
  - A bank panic knocks every share down. A bank that fails takes its own shares to $0.
  - When every share is way up at once, the whole exchange can crash and every share falls by half. A crash scares people,
    and the next year the bank in town can have a run on it.
- **Buying and selling:** shares go 10 at a time and the broker in town takes 2%. You can own up to half of the bank. The
  Shares view has every price, dividend and what yours are worth, and Share Prices graphs every company every year.
- **Futures** (from 1848, when the Board of Trade opens): sell a load of a crop now for next year's harvest at what the
  Grain Exchange guesses it'll sell for.
  - At the harvest you get the difference if the price went down, and pay it if it went up.
  - You can sell one load ahead for every farm you have.
  - The Grain Exchange reads about El Nino and La Nina in the papers, but only the Almanac knows next year's weather.
- Your shares count toward your net worth. Dividends and futures that made money show in the Year Report as "Shares and
  futures", and futures that lost money show as a cost.

# The Nation

Every game your farm starts somewhere new out in the Midwest: Ohio, Indiana, Illinois, Michigan, Wisconsin, Minnesota, Iowa,
Kansas, Nebraska or the Dakotas. The first news of the game tells you where. Where it is matters (`src/home.c`):
- Your harvest goes with the rain in your part of the country, the Northwest or the Plains. Out on the Plains the dust
  storms are your own dirt blowing away.
- The farther out you are, the more it costs to ship a harvest back east, and the later the road, the steamboats and the
  railroad get there. Only Ohio, Indiana and Illinois dig a canal to the lakes.
- Out past the Mississippi it's France's land in 1800, and nobody collects federal taxes until the US owns it.
- Your state comes in about when it really did, and always free. It never leaves the Union. The gold * on the map is your farm.

The country around your farm changes every year. Everything for it is in `src/politics.c`, and the Nation
screens are in `src/nationscreen.c`. What really happened is the likeliest way it goes, but every game rolls its own dice,
so it usually stays close to history without being the same every time.

- The map has a square for every state there is by 1912, and one for South California, which stays part of California
unless Congress cuts it off. Each one has an owner (the US, France, Spain, Mexico, Britain, the
Oregon Country, the Texas Republic, the Confederate States and a few more) and, if it's American, it's Native land, a
Territory or a State. Territories organize and join a few years earlier or later than they really did, and a state can come
in free or with slavery.
- On the screen the map has the real shape of the country, drawn like the graphs: points joined by straight lines, and
the shapes filled in. It's one piece of green land on the sea, with the Great Lakes, Canada (in three parts that can have
different owners: Ontario and the West, Quebec, and the Maritimes) and Mexico. A thin black line
shows up only where one country meets another, so new lines appear when part of the country breaks off. A dashed line
shows where the states end, Native land is darker green, slave land has stripes, and the fighting has a red line around
it. The lines between the states are off to start; 8-State Lines on the Nation screen shows or hides them, and the
provinces of Canada and the states of Mexico too, whoever has them. The weather map colors those with the rain of the
part of the US next door. The Oregon
Country says "Claimed by Britain and the US", since it was never a country of its own.
- 35 kinds of wars can happen, each in its own years with its own odds: the Barbary pirates, the War of 1812, the Mexican War,
the Civil War, wars along the frontier where American Indian nations fight for their land, the Philippine War, a border war
with Mexico, and some that never happened, like a war with Britain over Oregon, a second war with Mexico or an invasion of
Canada while Britain is busy in Europe. Each one can go either way. In about 3 out of 4 games there's a
War of 1812, and it can end with Britain keeping Michigan, giving up Oregon or, once in a long while, with the US keeping
Canada.
- The borders come out a little different every game, and each one hangs on the politics around it. Most of them you'd
only notice with State Lines on:
  - The Upper Peninsula goes to Michigan if Michigan lost Toledo to Ohio, and otherwise often to Wisconsin.
  - Dakota comes in as one state or two. A Congress run by the North wants two, for two more free-state Senators, and the
    South would rather have one.
  - Which states join the Confederacy: the Deep South almost always, the upper South mostly once the war starts, and the
    border states now and then. More go when tension and the tariff are high, when the North won the last election, and
    when their neighbors already left, and a border state can still go over while the South is winning.
  - West Virginia breaks off while the Union army holds it, or votes to stay if the South leaves in peace. Virginia's
    Eastern Shore, across the bay, can end up in Maryland.
  - Texas goes to the Rio Grande, unless the Mexican War ends in a draw and Mexico holds Texas south of the Nueces River.
    Winning the war takes the whole Southwest, or just California and the trail to it if the North runs Congress. The
    border runs along the Gila River until the US buys the desert south of it for a railroad, which the South pushes for.
    Now and then the US takes Baja California too, and it goes in with California.
  - In the Compromise of 1850 Texas can give New Mexico everything west of the Pecos River, and sometimes the Panhandle too,
    for the US paying off its debts. The North pushes for it.
  - When California comes in, a Congress run by the South can cut it in two at 36 30', the old Missouri Compromise line.
    South California is a territory of its own that can vote on slavery, and later a state.
  - Utah comes out a perfect rectangle if it keeps its northeast corner, which really went to Wyoming. Congress gives it
    to Wyoming for sure if the Mormons gave it trouble.
  - Very rarely the Mormon settlers around the Great Salt Lake start their own country, Deseret: if Mexico still has Utah,
    if the Army loses the Utah War, or if the Union is losing the Civil War. It takes Nevada with it, about half the time
    Arizona all the way down to Mexico, and once in a while South California out to the sea at San Diego. It can join the
    US decades later.
  - Quebec can win its rebellion in 1837, and then Britain might sell the rest of Canada to the US. Winning the War of 1812
    or an invasion of Canada now and then means the US keeps it, sometimes all but Quebec, and Quebec can even leave the
    US later.
- Tension between the North and the South goes from 0 to 100. Slave states and free states coming in unevenly, new land in
the West, a high tariff and elections push it up, and compromises like the Missouri Compromise bring it down. When it gets
too high the South may leave the Union. Most of the time that's a Civil War the Union wins in 2 to 6 years, but sometimes
the Union lets the South go, a last-minute deal brings it back, fewer states leave, or once in a while New England leaves
instead. If the South wins the Presidency over and over, people up north start talking about a Slave Power, and the North
might leave on its own, peacefully or with a war. Your state always stays, since your farm is there.
- Congress also votes on slavery itself. Bringing enslaved people in from abroad gets banned, and slavery can end by a law,
by the Civil War, or later in a Confederacy that got away.
- The 1900s: a big war in Europe starts in most games, usually around 1914. Europe buys American food while it fights, so
crops sell for a quarter more back east and prices go up. The US might join it as the World War, with war bonds, the draft
and army contracts, or once in a while go after Britain in Canada instead. When it's over, Europe grows its own food again and crops sell for a fifth less for 3 years: the farm
crash. Congress can also pass an income tax (the farm tax gets cut in half, and you pay 2% of what you make over $100 at
1800 prices), set up the Federal Reserve (a run can't sink a bank that's still good for its money), pass Prohibition
(people buy a lot less Whiskey, so the moonshiners need less Corn) and let women vote. Each one comes around its real year
but not always on it. The tariff gets voted on again in 1909, 1913 and 1921. Very rarely Quebec breaks away from Canada
and puts a tiny tariff on American wheat.
- How often things go which way, from 3000 runs of just the country from 1800 to 1921: a war in Europe 69%, the US in the
World War 39%, an invasion of Canada 5%, Quebec breaking away 7%, a Civil War 70%, the South leaving in peace 12%, a
last-minute deal 12%, the North leaving 4% (with a war about half the time), Prohibition 58% and the income tax 88%.
The borders: the Upper Peninsula in Wisconsin 24%, one Dakota 36%, West Virginia 60%, the Eastern Shore in Maryland 8%,
Maryland, Kentucky or Missouri joining the South about 20% each, Mexico keeping Arizona and New Mexico 6%, two Californias
12%, Texas without the land west of the Pecos 7% (and without the Panhandle too 2%), Baja California in the US 7%, a
square Utah 17%, Deseret 3% (down to Mexico 1%), and the US with Canada 7% (all of it 2%).
- What it does to your farm:
  - Prices back east go up in a war and take years to come back down. The 1800 baseline in `src/bank.c` has no wars in it.
  - The armies buy food and farm hands leave to fight, so food sells for more and farms cost more to run.
  - Every farm pays a federal tax. The country splits what it spends over all its states, so more states means less for each
    farm, and wars and the debt they leave make it more.
  - The tariff is how much pricier things from back east have to get before merchants ship them in.
  - The embargo makes crops sell for less back east, and a blockade of the South makes Cotton and Tobacco pricey.
  - Wars ask you things: buy war bonds and get a third more back after the war, pay for a substitute when a farm hand gets
    drafted (or let him go and be a hand short until the war's over), sell to the army for 2 years, or sell to smugglers
    during the embargo.
- Pick 8-Nation in town, or the Nation tab, for the map, a graph of tension with free and slave states, every war so far
and how it came out, a graph of the tariff, war prices and taxes, and the Weather map and Rain graph (see Weather).
- Old saves get the country the way it really went up to the year they were saved in.

# Weather

Every year each of the 8 parts of the country gets its own rain, and the Pacific swings between El Nino and La Nina every
3 to 7 years. The numbers are in `src/weather.c`.

- **Next year is decided at the harvest,** so the Almanac can tell you about it, El Nino and La Nina included. More rain is a
  better harvest here, up to a point: a flood is a bad year too. On average the harvest is the same as it always was.
- **El Nino** (the Pacific is warm) makes the South, the West and the Plains wetter, and the Northwest a little better.
- **La Nina** (the Pacific is cold) dries out the Plains and the South, and the Plains get it worst. Droughts on the Plains
  last, since dry ground makes the next year drier too.
- **Prices back east:** a dry Plains year makes Wheat and Corn sell for more back east, and a wet one makes them cheap.
  An odd year in the Deep South does the same to Cotton.
- **The Plains get plowed up** as they fill with farms, and a lot faster when Wheat sells high, like in a war in Europe.
- **Dust storms:** plowed-up Plains plus two dry years in a row, and the dirt blows away for 3 to 6 years. While they last:
  - Wheat sells for a lot more back east.
  - Families blown off the Plains come to town looking for work, so hands are cheaper.
  - Now and then a black blizzard of dirt rolls over your county. On the Plains it hits a lot harder.
  It's rare: about 1 game in 11, almost always after a war in Europe.
- **Events:** the old Drought, Flood and Perfect Rain only happen in a year the rain goes that way.
- **Where to see it:** under 8-Nation in town, or the Nation tab.
  - **Weather** is the same map colored by this year's rain, with each area's number on it and the country lines on top.
  - **Rain** graphs the rain here and on the Plains every year, with the El Nino and La Nina years along the bottom and dust
    storm years along the top.
- **Old saves** start out with normal weather and the Plains plowed as far as they're settled.

# Workers

Every farm needs hands, and where your farm is everyone who works has to be paid. Slavery is against the law here. The numbers are in
`src/workers.c`, what happens every year is in `src/labor.c`, and the Workers screens are in `src/laborscreen.c`.

- Every farm needs 4 hands. A Mechanical Reaper and a Steam Tractor each do one hand's work on every farm.
- The going wage starts at $2.50 a hand a year, so 4 hands cost what running a farm always did. After that it follows how
well the town's farmhands are getting by. When fewer of them are around, the rival farms shrink, crops sell for more, and the
hands who are left want more.
- You pick what you pay, from 70% to 130% of the going wage. Pay less and the crew gets fed up. Pay more and they work harder,
stay, and are easy to find. Morale goes from 0 to 100. When it's low the hands threaten to walk off: give them a raise, pay a
bonus, talk them round, or say no and watch some of them go.
- Farms that are short-handed grow less. When hands are leaving town for gold, free land or the railroad, or there's a big war,
they're harder to find.
- You're a different farmer every game: Kindly, Stern, Thrifty, Jolly, Stubborn or Pious, and it changes how the hands feel
about you.
- Your kids eat and need clothes from the day they're born. They help a little from 8 and work like a full hand from 16.
Every kid has a name and a personality (Hard-working, Lazy, Clever, Restless, Homebody, Strong, Bookish, Mischievous or
Charming), and most grow up and leave: to the mill, out west, to sea, to the circus. Some send money home. School takes young
kids out of the fields part of the year, but the ones who go help the farms more when they grow up, and a bookish one might
go to college. Your state makes school the law around 1877.
- 16 kinds of events with your crew: the railroad hiring them away, a hand kicked by a mule, harvest dances, hands asleep in
the hayloft, a bunkhouse, Sundays off, newcomers from Europe, weddings, a steam threshing crew, a labor union, barn raisings,
a chicken thief, a singing hand, a rival farmer offering more, heat waves and a fishing trip.
- Hands come to town and leave it every year, and the Crew screen shows why:
  - Newcomers from Europe come in waves: after the wars with Napoleon, in the 1830s, after the potato famine and 1848, after
    the Civil War and in the 1880s.
  - Poor families keep moving north from the slave states, because it's hard to earn a living where planters use the unpaid
    work of enslaved people. Fewer come once Congress bans bringing enslaved people in from abroad, since slavery spreads
    more slowly after that.
  - People escaping slavery come through on their way to Canada. You can help them north, offer them paid work, or stay out
    of it. After the Fugitive Slave Act, helping them can get you fined and most go all the way to Canada. If the South
    leaves the country, nobody here has to send anyone back, so more stay.
  - Once slavery ends, some of the people freed come north looking for work.
  - Soldiers come home after a big war looking for work.
  - Free land out west, the Homestead Act, gold and the railroads pull hands away, so wages go up.
- The events about slavery are told plainly. There's no way to own anyone, and nothing pays you for turning anyone in.
- Pick 9-Workers in town, or the Workers tab, for your crew, your family and a graph of wages. In town you can change what you
pay and switch more kids and school on and off. Old saves start with no kids, so they cost what they did.

# Shipping

Every harvest has to get somewhere. The routes and teams are in `src/freight.c`, what happens every year is in
`src/shipping.c`, and the Shipping screens are in `src/shipscreen.c`.

- There are 5 ways to get a harvest to the city, and they show up on different years every game, close to when they really did:
  - Wagon road: all the way back east over the mountains. Slow and dear, but always there. The National Road gets to the
    county around 1828-1838 (later farther out) and makes it a quarter cheaper. Paved roads for motor wagons come around 1911-1921 and make it
    another quarter cheaper.
  - Flatboat: down your river and the Mississippi to New Orleans. Cheap, but it spoils on the way and a lot can go wrong.
    Nobody builds them a few years after the railroad comes.
  - Steamboat: from around 1815-1820, later farther out. Faster and safer than a flatboat, and it gets cheaper every year.
  - Canal: Ohio, Indiana or Illinois votes to dig one, and it opens a few years later. It only goes as far as the lakes until New York has its Erie
    Canal. Years after the railroad comes, the railroad might buy it and shut it down.
  - Railroad: around 1848-1858 in Ohio, and up to 20 years later out in the Dakotas, with its own goofy name every game. Fastest and safest. It can charge 110% to 160% of what it
    costs to run. A second line starts a rate war, a trust puts rates back up, and the Grange, the Granger Laws and the
    Interstate Commerce law can bring them down. Refrigerator cars stop fruit and vegetables spoiling on the train.
- Every route burns something, and it costs more when that's pricey in town: wagons and canal mules eat corn, flatboats are
  built from timber, and steamboats and trains burn wood until the woods along the river are cut down, then coal.
- Your team hauls every harvest to the landing, or all the way east on the wagon road:
  - Horses ($8): quick, eat a lot of corn.
  - Oxen ($6): cheap to feed, a week slower.
  - Mules ($10): don't get sick or stolen as much.
  - Steam Wagon ($60): from around 1866-1874, burns coal instead of corn and gets 3% more efficient every year.
  - Motor Wagon ($90): from around 1892-1897, runs on gasoline and gets 8% more efficient every year. The price of gasoline
    moves around a lot from 1860 on. A machine starts out worse than horses, and the efficiency on the Team screen shows when it
    gets better.
- What a harvest brings when you ship it is the city's price, minus the freight, minus what spoils on the way. Tomatoes and
  squash spoil fast. Each extra harvest of the same crop you ship in a year gets 4% less in the city, the same way planting
  more of a crop makes it sell for less in town. Every crop goes the best way, or you can make everything go one way, or sell
  it all in town. Your harvests still count in the town's supply either way.
- The merchants ship things in once they cost 180% of the price back east, and buy things up once they cost under 60% of it,
  more the cheaper they get. As freight gets cheaper the gap closes: prices in town stay closer to the city's, both for what
  you grow and for what you buy.
- So for what people in town eat, shipping it yourself only pays a little (about 1% to 8% in a test of 600 years of play),
  and mostly in the flatboat days or a glut. Wheat pays about 11%. Hardly anybody in town wants cotton or tobacco, so here
  they sell for half the city's price or less and shipping them almost always pays, though less as the railroad comes.
- 28 kinds of events: horse thieves, broken wheels, plank roads, bridges out, blizzards, low water, the river freezing,
  canal breaks, rate hikes, the Grange, trains hitting cows, sparks setting the fields on fire, spooked horses, breakdowns,
  coal strikes, sick horses, motor wagon salesmen, flat tires and speed traps. On the way: snags, river pirates, a glut in New Orleans, boiler explosions, steamboat races,
  muddy towpaths, train wrecks, tipped wagons and crooked commission merchants. Spain might close New Orleans before 1810,
  a war can shut the Mississippi, and the Great Epizootic can give every horse in the country the flu in the early 1870s.
- When the railroad comes it wants to go across one of your farms, and new people and farmers pour into town. The Workers'
  railroad jobs come when this game's railroad is being built.
- Pick 10-Shipping in town, or the Shipping tab, for the routes, what every crop brings, a graph of freight costs and your
  team. In town you can pick how you ship and buy a new team. Old saves get the routes on the years they really came.

# Random Events

Every year something might happen. There are 110 events in `src/events.c` and some of them ask you to make a choice. The
Farm Hands Strike is off now, since the Workers have their own, and so are the Erie Canal and Railroad Comes to Town, since
they're in Shipping now. The Railroad Survey only happens while the railroad is being built.

- Money: bandits, rich uncles, card games with strangers, snake oil salesmen, barn fires, bake sales
- Weather: droughts, floods, hail, tornados, locusts, early frost. A drought or blight on a farm makes its harvest worth $0
- The rain: rainmakers with cannons, heat waves, praying for rain, mud season, late planting, a long warm fall, grasshoppers
off the dry Plains, clover and windbreaks that hold the dirt down, dry farming, and the Weather Bureau's flags. During dust
storms: black blizzards, brown snow and families whose farms blew away. They only happen when the weather goes their way
- Land: land booms and busts change what farms cost. Strike oil and somebody might buy the farm
- New crops: Wheat, Tomatoes, Cotton, Peanuts, Pumpkins and Tobacco can show up in the county (up to 8 crops)
- Market: fads, health scares, army contracts, cheap imports that crash a crop to $0
- The 1900s: mail-order catalogs, the party line, picture shows, the county agent, tractor shows, barnstormers, bootleggers
during Prohibition, the Chautauqua tent, tin can tourists, the radio and the county corn show
- History: some things happen on their real year, like the Year Without Summer (1816), the Gold Rush (1849), the bank
panics and the flu of 1918. The Homestead Act comes once Congress passes it, which usually means once the South
has left. The wars are in The Nation

Events that last more than a year show up as "Ongoing:" in the Year Report.
Some last until you do something about them. If Boll Weevils move in nobody can plant that crop until Pesticide shows up,
and a farm with a Dry Creek won't grow anything until you buy it an Aqueduct.

# The General Store

Pick 4-General Store on the buy/sell farms menu. There are 28 things in `src/items.c`, and every game is different.
Each thing only has a chance of showing up, it shows up in a random year after it was invented, and prices change a little.

- Tools and Machines: Seed Drill, Mule, Steel Plow, Mechanical Reaper, Steam Tractor, Telegraph. They make every harvest bigger.
The machines get made in town, see How Machines Get Made
- Soil and Bugs: Nitrogen Fertilizer and Potash keep minerals up, a Compost Heap fixes your lowest mineral, Pesticide lets you
plant through bugs, and the Farmers Almanac tells you next year's weather
- Farm Buildings: Aqueducts stop droughts, Windmills, Greenhouses, Silos, and Oil Derricks for farms that struck oil
- Mills and Kitchens: a Grist Mill, Cotton Gin, Canning Jars and more make one crop sell for more. They only show up once that crop is around
- Odds and Ends: a Guard Dog, Barbed Wire, a Lightning Rod and a Scarecrow each stop some bad events

Traveling salesmen sometimes come by with a deal on something the store doesn't have. To add a new one, add a row to the
`events` table in `src/events.c` with a name, an icon letter, a color, how likely it is, the years it can happen in, and a function
that makes it happen.

# Saving

The game saves itself at the start of every year to `farmgame_autosave.csv`. Pick 5-Save Game on the buy/sell farms menu to copy
that into one of 3 slots, or 6-Quit to Menu to stop playing. Load Game on the main menu lists every save with its year, money and
farms. Saves are from the start of a year, so you play that year over again after loading.

A save is one `.csv` (`farmgame_save1.csv` and so on). On top it has every year so far, one row a year, the same as
`farmgame_data.csv`, so you can open it in a spreadsheet and graph it. Under the rows is the game itself, one thing per line,
and each of those lines starts with `#` (the year, every farm, crop, market year, item, effect and History line, everybody in
the county, the bank, the machine makers, the country, your workers and kids, and shipping). Graph the rows above the first `#`
line; tools like pandas skip them with `comment='#'`. Loading reads the `#` lines and puts the rows back in
`farmgame_data.csv`. Saves from an older Farm Game (a `.txt` with a `_data.csv` next to it) still load. Everything the game prints in the terminal also goes into `farmgame_log.txt`, and every save gets a copy of the log.
Loading a game prints the whole log back out so you can scroll up and see everything that happened.

# Languages

Pick Settings on the main menu to change the language. The game remembers it in `farmgame_settings.txt`.

- English, Espanol, Francais and Deutsch: the menus, buttons, prompts, How to Play, the market, the store, saving and the end of the
game are translated. Event stories and news are still in English for now
- Igpay Atinlay and Pirate: every word of the whole game gets changed, events and all

Everything printed goes through `say()` and everything drawn goes through `tr()` in `src/language.c`. To translate more of the
game, add a row to the `phrases` table with the English and the 3 translations. The font only has ASCII, so leave the accents off.

# Design Notes

### Most of this is bad for big projects, but is fun to do here

- Linked lists are a cool way to store data. Unlike an array, no data in the list is inherently linked to it's index and the list more easily has data inserted or popped in the middle.

- C90 is cool. I like newing variables at the top of functions.

- Pointers are cool. Passing pointers to a function avoids copying large amounts of data and lets me easily modify lots of values without returning tons of variables in the function output

- Write code so if your logic is slightly off there will be a stack overflow, infinite loop, or you'll write into another variable's memory. Debugging those problems is cool and memory is neat.

- Use .C files and not .h files for new code. .h files are often used like an interface to re-state what's in the .C file and be accessed by other files. This
makes things more complicated and duplicative than just putting all of my code in .C files and not having function interfaces at all.

- Use Code::Blocks as the IDE

- Don't use libraries, including the C standard library. Instead of using someone else's code, we could be cool and rewrite it ourselves.
We can interface with Windows System Binaries ourselves.

# Playing

The releases on GitHub should contain pre-compiled .exe files that work on modern 64-bit Windows machines. You should simply be able to download the exe and run it,
without requiring any other dependent files that do not come with Windows.

Every time something gets merged into master, `.github/workflows/release.yml` builds the game and makes a new release (v0.6, v0.7, ...) that lists
the pull requests that went into it. Every release has:

- `farmgame.exe`: Windows
- `farmgame_linux`: Linux. Run `chmod +x farmgame_linux` first
- `farmgame.bat`: one file that works on both. On Linux, run `chmod +x farmgame.bat` and then `./farmgame.bat`

If you don't know how to download the file from the releases page, you can also run this in PowerShell on your computer to get+run the latest version

```powershell
$release = Invoke-RestMethod "https://api.github.com/repos/LarzP123/FarmGame/releases/latest"
$asset = $release.assets | Where-Object { $_.name -like "*.exe" } | Select-Object -First 1
$outPath = Join-Path -Path ([Environment]::GetFolderPath("Desktop")) -ChildPath $asset.name

Invoke-WebRequest $asset.browser_download_url -OutFile $outPath

Start-Process "cmd.exe" -ArgumentList "/c `"$outPath`""
```

The game starts at the main menu. Pick New Game, then how you want to play. Every game runs from 1800 to 1922.
Every game starts about the same, with around $50 and one farm with a little of every mineral. How to Play explains everything.
The town was there before you were. It runs on its own from 1780 to 1799, with the weather, harvests, prices and people
moving in and out, and the first thing you see is Before You Came: its crop prices, food prices and population from those
years. The Market's graphs go back to 1780 too. Your Money starts in 1800, since that's when you got there.
When the game is over you get a rank from Flat Broke all the way up to Emperor of Agriculture, based on your money and farms.

## Just Watch and the data file

Pick Just Watch instead of Play and the farm runs itself. It plants the best crops, buys another farm when it has plenty of
money and a good year behind it, and says no to every event. The Year Report still stops every year so you can look at the
graphs. Hit Enter (or Continue) for the next year, type `end` (or click Skip to End) to play straight to the end, or type
`menu` to go back to the main menu.

Every game, played or watched, writes `farmgame_data.csv` next to the game with one row a year. It has about 330 columns:
- your money, net worth, farms and debt;
- the town's people and rival farms;
- the bank: rates, inflation, the price level, M0 to M3, velocity and loans;
- the country: tension, free and slave states, territories, wars, war prices, the tariff and taxes;
- your workers: the going wage, what you pay, morale, hands hired, how much your family works, and the town's farmhands;
- shipping: what a harvest costs every way at 1800 prices (0 when it wasn't running), how you ship (0 the best way, 1 sell
  in town, 2 to 6 always by wagon road, flatboat, steamboat, canal or railroad), your team (0 Horses, 1
  Oxen, 2 Mules, 3 Steam Wagon, 4 Motor Wagon), the percents the merchants ship in over and out under, and what you shipped
  and lost on the way;
- every crop's price, supply, demand and farms;
- every good's price and how much was made, wanted and shipped in;
- every job's people, pay and wealth;
- every machine maker's reputation, materials and profit. The makers are different every game, so they're Maker 1 (the one
that usually uses cheap stuff), Maker 2 (regular) and Maker 3 (the best);
- the weather: El Nino (above 0 is El Nino, under 0 La Nina, 10 or more either way counts), the rain in all 8 parts of the
country in percent of a usual year, how much of the Plains is plowed up, and 1 in a dust storm year;
- the exchange: every company's share price and dividend in $ a share and how many shares you have (by what the company is,
since the names change every game), what your shares are worth, the loads you've sold ahead, and 1 in a crash year.

Money is in dollars, prices are $ a load like the Goods table, amounts are bushels and rates are percents. Every save is this
same file with the game added at the bottom (see Saving), and loading a game brings its rows back. A save from an older
Farm Game gets its rows moved under today's columns, with blanks for the ones it didn't have. The code is in
`src/datafile.c`.

# Contributing

Please make issues and pull requests. That'd be neat.
