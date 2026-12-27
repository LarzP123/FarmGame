# Farm Game

**It's 1800. You're 18, you have about $50 and one farm. You have until 1922.**

Grow corn, get married, buy a flamingo, lose it all at poker and leave the farm to your son. Meanwhile the whole country
goes on without you, and it comes out different every time.

### [Download it here](https://github.com/LarzP123/FarmGame/releases/latest)

It's free, it's one small file and there's nothing to install. It runs on Windows and Linux.

![Four men at Warren's Tavern, with buttons to play poker or buy everybody cider](sampleimages/tavern.png)

## History doesn't go the way you remember

![A map of North America from 1800 to 1921, with borders moving, a war with Mexico and a civil war](sampleimages/map.gif)

That's one game. Mexico and the Civil War show up, and Quebec ends up its own country. In your game the South might leave
peacefully, France might keep Louisiana, or Texas might stay on its own. Wars, tariffs and new states change what your corn
sells for.

## What's in it

| | |
| --- | --- |
| ![Rows of houses, shops and churches along a river](sampleimages/town.png) | ![A family tree full of people born in the 1500s and 1600s](sampleimages/familytree.png) |
| **A town that doesn't need you.** Everybody has a job, a house, friends and grudges. Shops go broke and stay for sale. Bridges fall down. | **A family tree back to the 1390s.** Real genes, 335 inherited traits, and too many cousins who got married. Raoul up there is blue. It runs in the family. |
| ![A chart of corn supply and demand over a grid of goods](sampleimages/supplydemand.png) | ![The Town Yell, with a headline about a wolf](sampleimages/newspaper.png) |
| **An economy that's way too much.** 32 goods and machines with real supply and demand, plus banks, stocks, futures, crashes and tariffs. | **A newspaper about all of it.** Everything in it really happened in your game. How it sounds depends on who the editor likes. |
| ![Six animals for sale, including an elephant and a polar bear](sampleimages/animals.png) | ![The farmhouse, with the harvest, family, workers and crop prices](sampleimages/farmhouse.png) |
| **Animals you shouldn't buy.** Cows and pigs too, if you're boring. | **And a farm.** Watch your soil, hire workers, pick your crops and hope it rains. |

There are also hundreds of random events, weddings, funerals, feuds, outlaws, a mine, dust storms, and a very small chance
of inventing a car that runs on propane.

Don't feel like farming? Pick **Just Watch** and see 122 years go by on their own. Every game also saves a spreadsheet of
every year, so you can graph it.

## How to play

1. Download `farmgame.exe` from [the newest release](https://github.com/LarzP123/FarmGame/releases/latest) and open it. On
   Linux, get `farmgame_linux` and run `chmod +x farmgame_linux` first.
2. Pick **New Game**. **How to Play** on the main menu explains the rest.
3. Press F11 for full screen.

You can also play it in Spanish, French, German, Pig Latin or Pirate. Event stories are only in English, Pig Latin and Pirate.

## How it's made

It's about 54,000 lines of C90 with some assembly. There's no game engine and no C standard library. Every letter, face and
tree is drawn by code in this repo. This is a bad way to make a game, but it's fun.

To build it on Windows, follow [CONTRIBUTING.md](CONTRIBUTING.md). On Linux, get `gcc`, `nasm`, `libx11-dev` and
`libxext-dev`, then run:

```bash
nasm -f elf64 -DLINUX src/utilslinux.asm -o utilslinux.obj
gcc -std=c90 -Wall src/startgame.c utilslinux.obj -lX11 -lXext -o farmgame_linux
```

Want every last detail? [The old README](https://github.com/LarzP123/FarmGame/blob/v0.31/README.md) explains how everything
worked as of v0.31.

Please make issues and pull requests. That'd be neat.

```mermaid
%%{init: {'flowchart': {'curve': 'step'}}}%%
flowchart TD

subgraph group_starting_a_life["Starting a life"]
  direction TB
  node_game_setup["Game setup<br/>[startgame.c]"]
  node_county_simulation["County simulation<br/>[county.c]"]
  node_town_simulation["Town simulation<br/>[town.c]"]
  node_town_residents["Town residents<br/>[people.c]"]
  node_county_politics["County politics<br/>[politics.c]"]
end

subgraph group_playing_the_farm["Playing the farm"]
  direction TB
  node_game_tabs["Game tabs<br/>[tabs.c]"]
  node_farmhouse["Farmhouse<br/>[farmhouse.c]"]
  node_labor["Labor<br/>[labor.c]"]
  node_town_map["Town map<br/>[map.c]"]
  node_visits["Visits<br/>[visits.c]"]
  node_town_screens["Town screens<br/>[townscreens.c]"]
  node_family_screens["Family screens<br/>[familyscreens.c]"]
end

subgraph group_living_economy["Living economy"]
  direction TB
  node_supply_and_demand["Supply and demand<br/>[economy.c]"]
  node_trade["Trade<br/>[trade.c]"]
  node_world_events["World events<br/>[events.c]"]
end

subgraph group_remembering_the_story["Remembering the story"]
  direction TB
  node_life_tales["Life tales<br/>[tales.c]"]
  node_saved_game["Saved game<br/>[save.c]"]
  node_terminal_window["Terminal window<br/>[window.c]"]
  node_terminal_graphics["Terminal graphics<br/>[gfx.c]"]
end

%% Invisible links to stack the subgraphs top-to-bottom
group_starting_a_life ~~~ group_playing_the_farm ~~~ group_living_economy ~~~ group_remembering_the_story

node_player(("Player"))

node_player -->|"starts a life"| node_game_setup
node_game_setup -->|"initializes county"| node_county_simulation
node_game_setup -.->|"creates town"| node_town_simulation
node_game_setup -->|"opens play"| node_game_tabs
node_game_tabs -->|"manages farm"| node_farmhouse
node_game_tabs -->|"assigns labor"| node_labor
node_game_tabs -->|"shows map"| node_town_map
node_farmhouse -->|"consumes goods"| node_supply_and_demand
node_farmhouse -->|"calculates work"| node_labor
node_town_screens -->|"presents town"| node_town_simulation
node_town_screens -->|"presents family"| node_family_screens
node_visits -->|"visits residents"| node_town_simulation
node_trade -->|"trades goods"| node_supply_and_demand
node_trade -->|"records tales"| node_life_tales
node_world_events -->|"reports events"| node_game_tabs
node_saved_game -->|"restores history"| node_trade
node_saved_game -->|"restores town"| node_town_simulation
node_saved_game -->|"displays game"| node_terminal_window
node_terminal_graphics -->|"draws terminal graphics"| node_terminal_window
node_town_simulation -->|"updates residents"| node_town_residents
node_town_simulation -->|"governs county"| node_county_politics

click node_game_setup "https://github.com/larzp123/farmgame/blob/master/src/startgame.c"
click node_county_simulation "https://github.com/larzp123/farmgame/blob/master/src/county.c"
click node_town_simulation "https://github.com/larzp123/farmgame/blob/master/src/town.c"
click node_town_residents "https://github.com/larzp123/farmgame/blob/master/src/people.c"
click node_county_politics "https://github.com/larzp123/farmgame/blob/master/src/politics.c"
click node_game_tabs "https://github.com/larzp123/farmgame/blob/master/src/tabs.c"
click node_farmhouse "https://github.com/larzp123/farmgame/blob/master/src/farmhouse.c"
click node_labor "https://github.com/larzp123/farmgame/blob/master/src/labor.c"
click node_town_map "https://github.com/larzp123/farmgame/blob/master/src/map.c"
click node_visits "https://github.com/larzp123/farmgame/blob/master/src/visits.c"
click node_town_screens "https://github.com/larzp123/farmgame/blob/master/src/townscreens.c"
click node_family_screens "https://github.com/larzp123/farmgame/blob/master/src/familyscreens.c"
click node_supply_and_demand "https://github.com/larzp123/farmgame/blob/master/src/economy.c"
click node_trade "https://github.com/larzp123/farmgame/blob/master/src/trade.c"
click node_world_events "https://github.com/larzp123/farmgame/blob/master/src/events.c"
click node_life_tales "https://github.com/larzp123/farmgame/blob/master/src/tales.c"
click node_saved_game "https://github.com/larzp123/farmgame/blob/master/src/save.c"
click node_terminal_window "https://github.com/larzp123/farmgame/blob/master/src/window.c"
click node_terminal_graphics "https://github.com/larzp123/farmgame/blob/master/src/gfx.c"

classDef toneNeutral fill:#f8fafc,stroke:#334155,stroke-width:1.5px,color:#0f172a
classDef toneBlue fill:#dbeafe,stroke:#2563eb,stroke-width:1.5px,color:#172554
classDef toneAmber fill:#fef3c7,stroke:#d97706,stroke-width:1.5px,color:#78350f
classDef toneMint fill:#dcfce7,stroke:#16a34a,stroke-width:1.5px,color:#14532d
classDef toneRose fill:#ffe4e6,stroke:#e11d48,stroke-width:1.5px,color:#881337
classDef toneIndigo fill:#e0e7ff,stroke:#4f46e5,stroke-width:1.5px,color:#312e81
classDef toneTeal fill:#ccfbf1,stroke:#0f766e,stroke-width:1.5px,color:#134e4a
class node_game_setup,node_county_simulation,node_town_simulation,node_town_residents,node_county_politics toneBlue
class node_game_tabs,node_farmhouse,node_labor,node_town_map,node_visits,node_town_screens,node_family_screens toneAmber
class node_supply_and_demand,node_trade,node_world_events toneMint
class node_life_tales,node_saved_game,node_terminal_window,node_terminal_graphics toneRose
class node_player toneIndigo
```
