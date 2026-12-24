# Demo Farm Game
This is a terminal-based farm game for Windows machines written in C90.

After each harvest, the Farmhouse shows what you earned, your costs, and how the weather and crew affected the season.
Compare crop prices with last year's prices and the estimated income on your first field. The green pick is the
highest estimated return among crops you can plant. Weather, rivals and events can change the actual harvest.

Start at 18 on one farm with no employees. After harvest you have four turns, from fall through summer.
Spend one outing each season. Advance using the lower right button and plant at the end of summer.
Autosaves and manual save slots replay the year from its start.

- **Town** has something on every season, like a dance, a picnic or skating. That's where you meet someone. It also has:
  - The town hall. The mayor makes the rules, and some of them are about cats.
  - About 35 people with their own families, jobs, friends and feuds, and a book of everything they did.
  - Who lives here: a chart of where the town's families are from since 1750.
  - Your barn. Hold crops back to sell later, and pick which plants to save seeds from.
  - Land prices, a mortgage and crop insurance.
- **Tavern** costs the posted fee and 8 work points on entry. Play poker, arm wrestle or drink with the men in town, or ask
  Henry about local opportunities.
- **Population**, **Your Money** and **Food Prices** in the Year Report break down who works where, what you're worth and
  which crops are pushing food prices. **Farms** compares what every crop would pay on every farm.
- **Crop Land** in the Year Report shows a pie of what's planted in your town and around the country.
- Traits, hair, beards, figures and illnesses run in the family through genes. Who you marry matters.
- The people in town have names, faces and clothes from where their families came from, and the mix shifts as the area does.
  Clothes and hats go with the year too, and every year more families dress like everybody else.
- Everybody has two copies of every gene and passes on one. Some traits take both copies and some add up from a few genes.
  Some of them never show on any page.
- There are 335 things that run in families: how your thumb bends, what cilantro tastes like, gout, and so on. About half are
  on real lists of inherited conditions, and most of the rest are known to have something to do with genes. How common each
  one is and what it does to somebody's work is made up for the game. Hit Genes on anybody's page to see theirs, and hover over one to
  see what it does and how it gets passed on. Things that really come from many genes only have one here.
- Twins, the shape of a face, and who hardly ever catches cholera, the ague, the flu or consumption are in there too. A mother's
  body can fight a baby whose blood isn't like hers. In some families it fights harder.
- Every face is a little different, and a few people have an eye patch, a rash, one big eyebrow or something else.
- Every event has its own little picture.
- On the supply and demand curves, dotted lines show supply without the tariff and with free shipping. The bar on the right
  is what shipping and the tariff add to the price back east.
- Hit Tariff over the icons to see who really pays it. The colors show what goes to makers here, what buyers and merchants
  pay the government, and what's wasted. If your town doesn't get any from back east, it shows the whole country.
- In a war your sons might get called up, and soldiers might come by for supplies.
- **You & family** lets you propose at 3 bond, check a bride price, talk about children or have supper together.
  Output declines with age. When the farmer dies, choose a living son to inherit. A caretaker works until a young
  heir turns 18. Without a son the campaign ends.
  It opens a family tree. Click anybody on it. Cousins come through town now and then, and you can hire one who's in town
  and wants the job. Write them a letter to get them to visit.
- **Workers** lets you post a flier, meet applicants, visit someone or set wages. Ask around in town for a referral.
- **Animals** has 3 pens, the pantry and every price on one screen. Animals grow for 7 seasons and most of them eat.
  The butcher pays a little less for every 10 portions you sell in the same season. An ice saw slows spoilage and lets
  you fish in winter.
- **Market** costs 4 work points. The smith sells tools, the postmaster knows who wants work, and there's fertilizer.
- **Income & costs** lists every reason your money went up or down this year. **This Year** shows the same thing any time.
- When you pick something in an event, a screen says what happened and what's different on the farm now.
- **More** has a Futures Market for selling goods ahead of time or betting on their price, and for buying shares.
- In Nation, **Supply & demand** shows who makes and who uses every good, what it costs around the country, and the trade
  with Cuba, Canada, Mexico and Europe. The tariff, an embargo or a war changes what crosses the border.
- While it's still Indian land around the farm, Ojibwe or Lakota visitors might stop by. You need a translator, or luck.
- **More** opens Nation, weather and other reports. In History select a line marked > to read the original event.
- **Just Watch** follows the world and markets without managing a household.
During an event, the same tab shows the full roster and highlights the person involved. Press Esc to return.
Use **Pay & school** for employment reports, family plans and schooling.
You can still buy land and equipment before you plant. Watch the next harvest to see how those decisions played out.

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

- A crop needs one unit of its mineral. Surplus minerals do not raise its yield. Soil moisture affects each crop differently.
- If nothing will grow, let the farm rest for a year. It makes nothing, but its 2 lowest minerals go up 10%
- C holds the dirt together. In a drought a planted farm with under 50% C loses 10% of a mineral to the wind, and in a flood
  it loses 10% of its N. Resting farms are covered in grass and don't lose anything (see Weather)
- Minerals can't go over 100%
- New crops from random events fit in too. Wheat and Cotton eat Nitrogen, Peanuts make it, and Tobacco wears out the K
- Every farm you own makes the next one cost $10 more, and every farm costs $1 more a year to run for every other farm you have
- You can own up to seven farms

# How the Economy Works

Crop prices are set by supply and demand across the whole county, so if you watch the market you can see what's coming.
Everything for it is in `src/county.c`.

- The town is about a thousand people you'll never meet, split up by job: Farm workers, Dairy Maids, Fishermen, Lumberjacks,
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

The town has real money, and every cent of it is counted. Everything for it is in `src/county.c`, and the Bank screens are in `src/tabs.c`.

- Every job has its own cash, in their pockets or in the bank. Everybody spends about what they expect to make, plus some of
what they have above their cash reserve. Poor people keep about 3 months of pay, rich people more, and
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
- More > Economy has 21 charts on two pages, in `src/tabs.c`. `src/county.c` writes the numbers down every year:
  - Real Wages: what it costs to get by, what people make, and what that pay really buys.
  - Lorenz Curve: the Lorenz curve and the Gini number, for pay and for savings.
  - Laffer Curve: what the country's tariff would bring in at every rate.
  - Yield Curve: what a loan costs by how many years it's for. When short ones cost more than 10 year ones it's
    inverted. Then the bank lends 15% less the next year, and people often lose their jobs. Mortgages go by the 10 year rate.
  - AD-AS Model: supply and demand for everything in town at once, this year and last year.
  - IS-LM Model: the IS and LM curves, which cross at the interest rate and how much the town buys.
  - Solow Growth Model: how much of every 10 years came from more workers, more machines or better ways, and the Solow model.
  - Cobweb Model: now and then farmers all plant one crop because it was pricey last year, and its price goes up and down in
    circles for about 7 years. It's only one crop at a time, so the rest stay about where they were.
  - Monetary Standard: what a dollar is made of. The country votes on gold only, gold and silver, or paper, and it moves every
    price in the game (`src/politics.c`). Silver above 16 to 1 pushes gold out, and paper loses value every year.
  - Balance of Trade: what the country sells and buys, gold going over the ocean, what a pound costs, and the tax six other
    countries put on American crops when the tariff makes them mad.
  - More Curves is the second page: the Engel curve, the Kuznets curve, Okun's law, the Beveridge curve, the production
    possibilities frontier, indifference curves, isoquants, monopoly pricing, the Keynesian cross, the J-curve and the
    Malthusian trap. Every dot is a year or a job in this town.
- Town > Land & loans shows what land goes for next to what the crops on it say it's worth. When land only goes up because
  it went up, people borrow to buy it, and when that ends the bank loses the loans (`src/visits.c`).
- More > Bank & Exchange shows MV = PQ drawn as two boxes with the same area (the money times how many
times it got spent, and prices times how much got bought), M0 to M3 and velocity every year, the
Phillips curve with a dot for every year, the loan supply and demand curves at 12 interest rates with every past year
under them, prices in town and back east, and a ledger of where every cent came from and went this year.

The bar across the top tracks Harvest, Farmhouse and Plant. Events that need an answer show the last known prices
and your household while the harvest is in progress. The full Year Report is under More.
Under it, every screen has tabs. The first tab is the screen the game is waiting on, and the others let you look around
without losing your place:

- This Year: what every farm made, what it all cost, the news and the headlines. While the year's events are happening it shows last year.
- Farms: every farm on one line with what it made, what it's growing next, its minerals and what's built on it.
- Market: the same graphs as the Year Report.
- History: everything you did, newest first. Farms bought and sold, what got planted, what you bought at the General Store,
what you picked when something happened, and how every harvest went. It's saved with the game.

Click Back or press Esc to return from a tab. More opens a dropdown. Click outside it, click More again or press Esc
to close it. From the Farmhouse its entries open the full menus. During a task they show read-only reports.
In the terminal, type 8 at the Farmhouse to open More, then 1 to go back.

Plant crops lets you choose a crop or rest each farm. Esc undoes your previous pick, then returns to the Farmhouse.
The last pick or Plant for Me commits the season. The final harvest offers Finish game to see your rank.

- The Year Report starts on This Year: what every farm made, what it all cost, and any news that didn't need an answer.
It also has graphs of crop prices, supply vs demand, what the rivals are planting next year, the town's population,
your money, and the food price index. The graphs are drawn in the GUI and also printed as text graphs in the terminal.
Graphs over years have a dotted line every 5 or 10 years.
Goods lists everything bought and sold in town with its price, how much got made and wanted and what merchants shipped.
Jobs lists every job with how many people do it, their pay, how well they ate and who came and went. Curves plots any
good's real demand and supply curves: after the harvest the town works out demand and supply
at 12 different prices, and draws a dot at each one. It also shows every price the town tried that year on the
way to the real one, and where the price ended up the last 12 years.
- At the Farmhouse you can buy or sell land, go to the General Store, or save.
- When planting, every crop shows about what it would make on that farm next year, read off the town's demand curve, counting what the rivals plan to plant
and how many of your own farms are already growing it. Plant for Me plants the best crop on that farm and every farm after it.

## How Machines Get Made

The machines in the Tools and Machines aisle get made in town, so what they cost goes with what Iron, Steel, Timber and Coal
cost here. Everything for it is in `src/economy.c`.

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
Kansas, Nebraska or the Dakotas. One game in ten starts up in Canada instead,
in Ontario, Manitoba or Saskatchewan, with Canada's taxes, wars and laws. The first news of the game tells you where. Where it is
matters (`src/economy.c`):
- Money goes by whose land you're on: francs in Louisiana while France or Louisiana has it, pounds in British Canada and
  dollars everywhere else (`home_coin` in `src/politics.c`). Text always says $, and `coin_text` in `src/gfx.c` changes it.
- Your harvest goes with the rain in your part of the country, the Northwest or the Plains. Out on the Plains the dust
  storms are your own dirt blowing away.
- The farther out you are, the more it costs to ship a harvest back east, and the later the road, the steamboats and the
  railroad get there. Only Ohio, Indiana, Illinois and Ontario dig a canal to the lakes.
- Out past the Mississippi it's France's land in 1800, and nobody collects federal taxes until the US owns it.
- Your state comes in about when it really did, and always free. It never leaves the Union. The gold * on the map is your farm.

The country around your farm changes every year. Everything for it is in `src/politics.c`, and the Nation
screens are in `src/map.c`. What really happened is the likeliest way it goes, but every game rolls its own dice,
so it usually stays close to history without being the same every time.

- The map has a square for every state there is by 1912, and one for South California, which stays part of California
unless Congress cuts it off. Each one has an owner (the US, France, Spain, Mexico, Britain, the
Oregon Country, the Texas Republic, the Confederate States and a few more) and, if it's American, it's Indian land, a
Territory or a State. Territories organize and join a few years earlier or later than they really did, and a state can come
in free or with slavery.
- On the screen the map has the real shape of the country, drawn like the graphs: points joined by straight lines, and
the shapes filled in. It's one piece of green land on the sea, with the Great Lakes, Canada (in three parts that can have
different owners: Ontario and the West, Quebec, and the Maritimes) and Mexico. A thin black line
shows up only where one country meets another, so new lines appear when part of the country breaks off. A dashed line
shows where the states end, Indian land is darker green, slave land has stripes, and the fighting has a red line around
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
    US later. Britain may also recognize an independent Canada in 1867 or accept a peaceful Quebec
    referendum in 1875. The referendum leaves the rest of British Canada outside the purchase negotiations.
  - Britain can trade the entire northern Oregon claim for Columbia River trading rights. The northern
    limit at 54 degrees 40 minutes is near the top edge of the map.
  - France can keep Louisiana, sell the entire territory, sell only the interior or recognize a new republic.
    A large republic faces a US decision in 1825. A treaty leaves it intact. A US victory in the Louisiana
    War leaves the republic with New Orleans and the delta.
  - In 1848 a rebellion can establish New Africa in Mississippi and Alabama if both still allow slavery.
    The new republic abolishes slavery. During the Civil War, the Pacific Republic can form and hold
    a single vote after the fighting ends to decide whether to rejoin the Union.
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
but not always on it. The tariff gets voted on again in 1909, 1913 and 1921. An independent Quebec
puts a tiny tariff on American wheat.
- In 22,000 seeded country simulations through 1921 with cotton held at 100%, the North seceded in 5.03%
of runs and remained independent in 4.82%. The Pacific Republic formed in 12.31% and survived in 6.12%.
The US held all Canada in 4.10% and Canada except Quebec in 8.16%. New Africa formed in 2.09%.
- What it does to your farm:
  - Prices back east go up in a war and take years to come back down. The 1800 baseline in `src/county.c` has no wars in it.
  - The armies buy food and farm workers leave to fight, so food sells for more and farms cost more to run.
  - Every farm pays a federal tax. The country splits what it spends over all its states, so more states means less for each
    farm, and wars and the debt they leave make it more.
  - The tariff is how much pricier things from back east have to get before merchants ship them in.
  - The embargo makes crops sell for less back east, and a blockade of the South makes Cotton and Tobacco pricey.
  - Wars ask you things: buy war bonds and get a third more back after the war, pay for a substitute when a farm worker gets
    drafted (or let him go and be a worker short until the war's over), sell to the army for 2 years, or sell to smugglers
    during the embargo.
- Pick More > Nation & weather for the map, a graph of tension with free and slave states, every war so far
and how it came out, a graph of the tariff, war prices and taxes, and the Weather map and Rain graph (see Weather).

# Weather

Every year each of the 8 parts of the country gets its own rain, and the Pacific swings between El Nino and La Nina every
3 to 7 years. The numbers are in `src/economy.c`.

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
  - Families blown off the Plains come to town looking for work, so workers are cheaper.
  - Now and then a black blizzard of dirt rolls over your county. On the Plains it hits a lot harder.
  It's rare: about 1 game in 11, almost always after a war in Europe.
- **Events:** the old Drought, Flood and Perfect Rain only happen in a year the rain goes that way.
- Open More > Nation & weather to see the weather and rain maps.
  - **Weather** is the same map colored by this year's rain, with each area's number on it and the country lines on top.
  - **Rain** graphs the rain here and on the Plains every year, with the El Nino and La Nina years along the bottom and dust
    storm years along the top.

# The Family

- **You & family > Family book** has everybody you were ever related to: who they married, what they do, who they can't
  stand, their secrets and what they left behind. `src/labor.c` runs all of them every year, `src/familyscreens.c` draws it.
- Your family is German 80% of the time, and French, English, Polish or Irish 5% each (`family_start` in `src/people.c`).
- About one game in 25, your parents were already related, so the family tree closes into a circle and you probably
  got two bad copies of something (`circle_start` in `src/people.c`). Family book > Roots draws it.
- People dress like they did when most of their life was going on, so anybody from the 1700s has a cocked hat, a wig or a
  lace cap, and a name like Obadiah or Kunigunde (`old_clothes` in `src/farmhouse.c`, `old_names` in `src/people.c`).
- Everybody in town has something going on inside (`src/people.c` and `src/town.c`): 8 things they're like, 10 skills, 6 needs,
  stress, wounds, memories, one thing they want out of life and an opinion of every other person. They fall out, steal, go to
  jail for things somebody else did, start clubs and lock the barn to make things with names. It starts in 1750, and
  Town > Legends has everybody who ever lived there. Some of it ends up on your porch (`src/visits.c`).
- The woods run on their own from 1750 (`src/town.c`): 16 kinds of plants and animals, and they eat each other. People plow and hunt,
  and most games the buffalo, the wolves and the pigeons are gone by 1900. What's left changes your harvest, your fishing and which
  animals get a name. Town > Woods & river.
- You can dig under the barn (`src/town.c`). There's water, coal, old bones, bad air and holes with something in them, and the
  roof comes down if you don't use timber. A dry cellar keeps crops from rotting and a hole full of water is a well.
- There are up to 7 other towns in the county (`src/town.c`). They grow, flood, find lead, steal bells, fight over the county seat
  and sometimes everybody leaves. People who come to your town are from one of them. Land is worth more by a real road and the
  county seat. Town > The county.
- Every building in town belongs to somebody (`src/town.c`). Houses get passed down, shops go broke, and fire goes from wood to
  wood but mostly stops at brick. Town > The streets.
- People start churches with three rules, and walk out over one of them (`src/town.c`). Songs and holidays are about things that
  really happened in that game. Fights are written down hit by hit (`src/town.c`). It's all in Town > Legends.
- You have insides too (`src/visits.c`): 10 skills, 6 needs, stress and one thing you always wanted. Your kid starts with half of
  what you knew. Town > You, inside.
- Town > Go somewhere takes a wagon and up to three friends to another town, an empty one, or wherever an animal with a name lives
  (`src/visits.c`). Whoever's best at something tries it, and they can really get hurt.
- Town > The paper prints what really happened each year (`src/town.c`), but the editor is somebody in town and it shows.
  It's called something else when the town talks something else, and every old one is on the shelf.
- Some people die with something unfinished and stay in the house (`src/town.c`). Greedy people make plans that take years, and the
  town slowly finds out (`src/town.c`). Town > The graveyard and Town > Secrets.
- Buildings look like the town did the year they went up (`src/town.c`): French posts, German timber, Polish log
  houses, bark lodges, and a catalog bungalow for everybody by 1920. So do the churches, the shop signs, the flags and what's on this
  season. Shops have a name and an owner, and a broke one has a FOR SALE sign on it until somebody buys it.
- Churches are Catholic, Lutheran, Anglican, Presbyterian, Baptist or made up here (`src/town.c`). If your wife is done with you, the
  judge can end it, unless your church says there's no such thing (`src/visits.c`).
- The town sits on real ground (`src/town.c`): usually a river with bridges that wear out and once in a while fall in, and now and then a
  hill, a mountain, a lake or a swamp. Wells have whatever is under them in the water, and lead makes people tired, cross and slow.
- The town makes 16 things out of each other in the yard (`src/town.c`): trees into boards, hides into shoes, grain into flour and whiskey. Every house has a pantry, and then it's winter.
- What people know (`src/town.c`) goes from friend to friend, gets written down in books and gets forgotten. Some of it isn't true, and that changes every game.
- People owe each other money (`src/town.c`). When one can't pay, the next one might not either.
- What people do turns into words (`src/town.c`).
- `src/town.c` also has the rest: the town builds big things, digs a mine, keeps too many cats, gets robbed by people it knows, and once in a while somebody in it doesn't get older. The mayor puts up signs about it.
- Stories go on for years (`src/tales.c`). Every step is a row, with real people and shops in it,
  and what you pick decides which one comes back later. The town has them without you too, starting in 1750.
- Kids can get a feud from their parents.
- Every family goes back to the 1390s, and everybody in it had real parents and real genes. Hit "All the way back" on
  any family tree to scroll around in it, follow a gene back to who it came from, or see how somebody's related to you.
- Click on anybody and look at their family tree (`src/familyscreens.c`). Your parents get old, and once in a while they move in or ask you for work (`src/farmhouse.c`).
- F11 fills the whole screen (`src/window.c`).
- Farm animals has your horses, and 28 kinds of animals that shouldn't be on a farm. Gypsies camp by the creek some years.
- Some men have a mustache worth looking at, by year and where they're from (`stache_of` in `src/farmhouse.c`).
- Once in a while you get to invent a car that runs on propane (`src/trade.c`).
- Weddings and funerals are places to go. Everybody there knows something. `src/farmhouse.c` has those and 48 kinds of
  family trouble, and what you pick can come back years later.
- Sickness goes from house to house, week by week (`src/visits.c`). Town > Sickness has the map, the curve, and how many
  people have to be safe from each one before it can't spread.
- Farm animals and seeds have two strands of genes, one from each parent, like people do.

# Workers

You cover two jobs across all your land. Each farm needs four jobs at first, so hiring a worker on the first farm
raises coverage from 50% to 75%. Your personality, equipment, bonds and events also affect the harvest.

- **Workers** lists up to 12 people. Children and hired workers share those places. Students, drafted workers and
  an expected baby keep their places. Children who have moved away still appear in the family report.
- You can recruit one regular worker at the Farmhouse each year when you have work to offer.
  Some events let you welcome a pair of workers. Seasonal help adds 6 work points for one harvest.
- Select a row to visit one person each year. Their favorite activity earns 2 bond. Planning crops together
  earns 1 bond and adds 3 work points next harvest. A worker or child who helps adds 1 work point at 3 bond
  and 2 at 5. Close workers turn down rival offers and close children are less likely to leave.
- Each profile keeps the last shared memory. History records earlier visits. The longest-serving active worker leads the crew.
  Ambitious leaders ask for raises more often, sociable leaders boost crew nights and steady leaders soften missed raises.
- The Mechanical Reaper becomes available in 1834 and the Steam Tractor in 1868. Each takes over one job per farm.
  With both machines, seven farms need 14 jobs, within reach of you and 12 full-time workers.
- The going wage starts at $2.50 per worker per year and follows the local economy. You choose 70% to 130% of
  that rate. Higher pay improves morale. Workers with low morale may threaten to quit.
- You're a different farmer every game: Kindly, Stern, Thrifty, Jolly, Stubborn or Pious, and it changes how the workers feel
about you.
- Choose **Pay & school** and then **School & work** for the family plan. Open a child in **Workers** to set an
  individual plan or switch back to the family plan. These decisions leave your yearly visit available.
  New families start with school from ages 6 through 13 and part-time help from 8. Switch to farm work at
  age 5, 8, 10, 12 or 14. Age 5 skips school and starts light chores. Everyone can work full-time from 16.
  Four years of school add a work bonus from age 13. Eight years add another point.
Every kid has a name and a personality (Hard-working, Lazy, Clever, Restless, Homebody, Strong, Bookish, Mischievous or
Charming), and most grow up and leave: to the mill, out west, to sea, to the circus. Some send money home. School takes young
kids out of the fields part of the year, but the ones who go help the farms more when they grow up, and a bookish one might
go to college. The school board sends a reminder in the late 1800s. Your choices stay in effect.
- Events involve people you know. A worker with dysentery may need a doctor or help with chores. A child with
  measles might need you at their bedside. How you respond affects your bonds, cash and harvest.
- Workers come to town and leave it every year, and the Crew screen shows why:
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
  - Free land out west, the Homestead Act, gold and the railroads pull workers away, so wages go up.
- The events about slavery are told plainly. There's no way to own anyone, and nothing pays you for turning anyone in.
- Pick **Pay & school** for family plans, schooling, wage changes and reports.

# Shipping

Every harvest has to get somewhere. The routes and teams are in `src/economy.c`, what happens every year is in
`src/trade.c`, and the Shipping screens are in `src/tabs.c`.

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
- Pick More > Shipping for the routes, what every crop brings, a graph of freight costs and your
  team. In town you can pick how you ship and buy a new team.

# Random Events

Every year something might happen. There are 110 events in `src/events.c` and some of them ask you to make a choice. The
Workers Strike is off now, since the Workers have their own, and so are the Erie Canal and Railroad Comes to Town, since
they're in Shipping now. The Railroad Survey only happens while the railroad is being built.

- Money: bandits, rich uncles, card games with strangers, snake oil salesmen, barn fires, bake sales
- Weather: droughts, floods, hail, tornados, locusts, early frost. A drought or blight on a farm makes its harvest worth $0
- The rain: rainmakers with cannons, heat waves, praying for rain, mud season, late planting, a long warm fall, grasshoppers
off the dry Plains, clover and windbreaks that hold the dirt down, dry farming, and the Weather Bureau's flags. During dust
storms: black blizzards, brown snow and families whose farms blew away. They only happen when the weather goes their way
- Land: land booms and busts change what farms cost. Strike oil and somebody might buy the farm
- New crops: Wheat, Tomatoes, Cotton, Peanuts and Pumpkins can show up in the county (up to 8 crops). Tobacco is there from the start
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

Pick 4-Equipment & supplies at the Farmhouse. There are 28 things in `src/economy.c`, and every game is different.
Most items arrive in a random year or may never show up. The reaper and tractor arrive on schedule. Prices vary.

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

The game saves itself at the start of every year to `farmgame_autosave.csv`. Pick 9-Save Game at the Farmhouse to copy
that into one of 3 slots, or 10-Quit to Menu to stop playing. Load Game on the main menu lists every save with its year, money and
farms. Saves are from the start of a year, so you play that year over again after loading.

A save is one `.csv` (`farmgame_save1.csv` and so on). On top it has every year so far, one row a year, the same as
`farmgame_data.csv`, so you can open it in a spreadsheet and graph it. Under the rows is the game itself, one thing per line,
and each of those lines starts with `#` (the year, every farm, crop, market year, item, effect and History line, everybody in
the county, the bank, the machine makers, the country, your workers and kids, and shipping). Graph the rows above the first `#`
line; tools like pandas skip them with `comment='#'`. Loading reads the `#` lines and puts the rows back in
`farmgame_data.csv`. Saves from a different version of Farm Game don't load. Everything the game prints in the terminal also goes into `farmgame_log.txt`, and every save gets a copy of the log.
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
moving in and out. Play starts with the first harvest. Just Watch opens Before You Came first.
The Market's graphs go back to 1780 in both modes. Your Money starts in 1800, since that's when you got there.
When the game is over you get a rank from Flat Broke all the way up to Emperor of Agriculture, based on your money and farms.

## Just Watch and the data file

The simulation pauses in the final year, including after Skip to End. Browse the reports and maps,
then click Finish at the bottom right. Repeated Next Year clicks and Enter cannot dismiss this screen.

Britain can join the Confederacy at the outbreak of the Civil War. The northern front lasts until
the Civil War ends. A surviving Confederacy can use British financing to acquire Cuba. If it holds
Texas, it can also take Tamaulipas and then Nuevo Leon and Coahuila in a second crisis.

Border treaties vary from campaign to campaign. Watch the Great Lakes, Oregon Country, Texas and Baja California.
Congress can decline to buy Louisiana, and the Union can recognize a separate Confederacy without a war.
The country map labels Cuba's government. The demographics map shows Mormon communities that can branch
off to Wisconsin or northern Mexico as the main party travels west.

Pick Just Watch to follow the world without running a farm. Click **Next Year** in the upper right or hold Enter
to advance with the current map, report or chart open. Esc returns to your report. Type `end` (or click Skip to End) to play straight to the end, or type
`menu` to go back to the main menu.

Each played campaign writes `farmgame_data.csv` next to the game with one row a year. It has about 330 columns:
- your money, net worth, farms and debt;
- the town's people and rival farms;
- the bank: rates, inflation, the price level, M0 to M3, velocity and loans;
- the country: tension, free and slave states, territories, wars, war prices, the tariff and taxes;
- your workers: the going wage, what you pay, morale, workers hired, how much your family works, and the town's farmhands;
- shipping: what a harvest costs every way with price changes taken out (0 when it wasn't running), how you ship (0 the best way, 1 sell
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
same file with the game added at the bottom (see Saving), and loading a game brings its rows back. The code is in
`src/save.c`.

# Where Everything Is

Every file includes the one above it, so `src/startgame.c` is the only one that gets compiled. `src/pack.c` is a small
program of its own that puts the Windows and the Linux game in one file. Inside a file, search for `═══` to jump from one part to
the next.

| File | What's in it |
| --- | --- |
| `src/window.c` | The letters, the colors and the window, on Windows and on Linux |
| `src/language.c` | Every translation |
| `src/gfx.c` | Farms, crops and the rest of what a game is made of, and drawing: shapes, letters, buttons, tabs and tips |
| `src/county.c` | The town as an economy: what everybody makes, buys and earns, prices, and the bank |
| `src/economy.c` | What the year added up to, your state, the weather, the barn, graphs, shipping routes, machines and goods |
| `src/people.c` | People: how they look and what they're like, their genes, who lives in town, and who works for you |
| `src/events.c` | Planting, and everything that can happen to a farm in a year |
| `src/politics.c` | The country: states, wars, tariffs, slavery and money |
| `src/labor.c` | Hiring, pay, your kids and the family book |
| `src/town.c` | What the town does every year: friends, crimes, buildings, digging, the woods and the other towns |
| `src/visits.c` | Everybody who comes to your door, and what they want |
| `src/tales.c` | Stories that go on for years |
| `src/trade.c` | Getting the harvest to market, the stock market and the store |
| `src/save.c` | The menus before and after a game, and saving it |
| `src/map.c` | The map of the country and everything drawn on it |
| `src/tabs.c` | The tabs: bank, stocks, workers, shipping, charts, farms and history |
| `src/farmhouse.c` | The farmhouse: portraits, the tavern, weddings and funerals, and you and your family |
| `src/familyscreens.c` | Family trees, the family book, animals and your friends |
| `src/townscreens.c` | Everything you can open in town |
| `src/startgame.c` | Where it starts, and how a year goes |

# Contributing

Please make issues and pull requests. That'd be neat.
