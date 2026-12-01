# Pac-Man: Lights Out

CS 355 final project, written in C with ncurses. The power is out in the maze:
Pac-Man sees only a small circle around itself, and each power pellet is a flare
that lights the whole maze for 10 seconds.

**Status:** Done and fully playable. Each game picks one of two maze layouts at random.

## Build and run

In a Codespace the dependencies install automatically. Elsewhere (Ubuntu/Debian):

    sudo apt-get install -y build-essential libncurses-dev

Then:

    make
    ./pacman

Use a dark terminal theme and a terminal big enough for the 30 x 30 maze.

## Controls
- Arrow keys or WASD: move
- Q: quit

## Rules
- 30 x 30 maze, Pac-Man starts top left
- 150 Pac-Dots; eat them all to win
- 4 ghosts spawn randomly and move randomly; touching one loses the game
- 4 random power pellets let Pac-Man eat ghosts for 10 seconds

## Lights Out
- Only cells within 4 squares are drawn; seen walls stay dim
- Power pellets always glow
- Flares flicker in the last 2 seconds
- A danger meter fills as the nearest ghost approaches

## Files and owners

| Role | Files | Owner |
|---|---|---|
| World builder | `maze.c`, `maze.h` | Shania Pagan |
| Gameplay | `actors.c`, `actors.h` | Kiareliz Berrios |
| Engine and presentation | `main.c`, `ui.c`, `ui.h`, `Makefile` | Elhanan Sam |

`config.h` is shared. See [CONTRIBUTING.md](CONTRIBUTING.md).

## Who did what
- **Shania Pagan:** both maze layouts, dot and power pellet placement, requirements check, play-testing, README
- **Kiareliz Berrios:** ghosts, power pellets, win and loss rules, the Lights Out twist (darkness, danger meter, flare flicker)
- **Elhanan Sam:** repo setup, Makefile, game loop, screen drawing, PR reviews and merges
