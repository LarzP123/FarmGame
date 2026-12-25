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
