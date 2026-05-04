# Sonic-Style Platformer 🦔

A 2D side-scrolling platformer game built in C++ using the SFML library, inspired by the classic Sonic the Hedgehog games. Features multiple levels, enemies, collectibles, and a menu system.

## Gameplay

- Control a character across side-scrolling platformer levels
- Collect rings and avoid enemies (Motobug, Crabmeat, Beebot, Stinger, Bat)
- Navigate through Green Hill and Ice Cap themed levels
- Jump, run, and defeat enemies with projectiles
- Track your score and high scores across sessions

## Project Structure

```
24i0770_24i0852_B/
├── main.cpp          # Entry point
├── game.h            # Core game loop and logic
├── player.h          # Player class (movement, collision, sprites)
├── level.h           # Level rendering and tile management
├── enemies.h         # Enemy classes and AI
├── menu.h            # Main menu and settings screen
└── Data/             # All game assets
    ├── *.png / *.jpg # Sprites and backgrounds
    ├── *.ogg / *.mp3 # Music tracks
    ├── *.wav         # Sound effects
    ├── *.ttf         # Fonts
    └── scores.txt    # High score storage
```

## Requirements

- GNU G++ Compiler
- SFML (Simple and Fast Multimedia Library)

## Installation

**Install dependencies (Linux/Ubuntu):**

```bash
sudo apt-get install g++
sudo apt-get install libsfml-dev
```

## How to Compile & Run

Run these commands from the project directory:

```bash
# Step 1: Compile
g++ -c main.cpp

# Step 2: Link with SFML
g++ main.o -o sfml-app -lsfml-graphics -lsfml-audio -lsfml-window -lsfml-system

# Step 3: Run
./sfml-app
```

> **Important:** The `Data/` folder must be in the same directory as the compiled binary.

## Authors

- Amna Tahir — 24i-0770  
- Zayna Azam — 24i-0852
