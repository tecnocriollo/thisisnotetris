# Tetris Clone in C++

A simple but complete Tetris clone implemented in C++ using SFML for graphics and input handling.

## Features

- All 7 standard Tetris pieces (I, O, T, S, Z, J, L)
- Piece rotation and movement
- Line clearing with scoring
- **Explosion particle effects** when lines are cleared
- **Flashy multi-line messages** for amazing combos:
  - 2 lines: "Double Kill!" (Yellow)
  - 3 lines: "Triple Kill!" (Magenta)  
  - 4 lines: "Killing Spree!!!" (Red)
- **Dark voice announcements** for multi-line clears (UT99 style)
- **Gunshot sound effects** when pieces lock in place
- **Headshot sound effects** when exactly one line is cleared
- Increasing speed levels
- Game over detection
- **Enhanced pause functionality** - shows game state with overlay
- **Quit confirmation system** - prevents accidental exits
- Next piece preview

## Controls

- **A/D** - Move piece left/right
- **S** - Soft drop (move piece down faster)
- **W** - Rotate piece
- **P** - Pause/unpause game
- **R** - Restart game
- **ESC** - Quit game (with confirmation)
  - **Y** - Confirm quit
  - **N** - Cancel quit

## Requirements

- C++17 compatible compiler (GCC 7+ or Clang 5+)
- SFML 2.5+ (Simple and Fast Multimedia Library)
- CMake 3.10+ (optional, for CMake build)
- espeak (for voice announcements - auto-generated on first run)
- Audio format support: WAV (native), OGG (recommended), MP3 (with fallback)

## Installation

### Ubuntu/Debian
```bash
sudo apt-get update
sudo apt-get install libsfml-dev cmake espeak
```

### Arch Linux
```bash
sudo pacman -S sfml cmake espeak
```

### Fedora
```bash
sudo dnf install SFML-devel cmake espeak
```

### macOS (with Homebrew)
```bash
brew install sfml cmake
```

## Building

### Option 1: Using Makefile (Recommended)
```bash
# Install dependencies first (see above)
make

# Run the game
./tetris
```

### Option 2: Using CMake
```bash
mkdir build
cd build
cmake ..
make

# Run the game
./tetris
```

### Quick Setup Script
```bash
# For Ubuntu/Debian users
make install-deps-ubuntu
make
./tetris
```

## Game Rules

- Pieces fall from the top of the screen
- Move and rotate pieces to create complete horizontal lines
- Complete lines disappear and you earn points
- Game speed increases every 10 lines cleared
- Game ends when pieces reach the top of the screen

## Scoring

- 1 line: 100 × level points
- 2 lines: 300 × level points  
- 3 lines: 500 × level points
- 4 lines (Tetris): 800 × level points

## Project Structure

```
mygame/
├── assets/           # Audio files  
│   ├── double_kill.wav
│   ├── triple_kill.wav
│   ├── killing_spree.wav
│   ├── gunshot.mp3    # Primary gunshot sound (MP3 format)
│   ├── gunshot.ogg    # Fallback gunshot sound (OGG format)
│   ├── gunshot.wav    # Original gunshot sound (WAV format)
│   ├── headshot.mp3   # Primary headshot sound (MP3 format)
│   ├── headshot.ogg   # Fallback headshot sound (OGG format)
│   └── explosion.wav  # Legacy explosion sound (unused)
├── include/          # Header files
│   ├── AudioManager.h
│   ├── Board.h
│   ├── Game.h
│   ├── GameRenderer.h
│   └── Tetromino.h
├── src/              # Source files
│   ├── AudioManager.cpp
│   ├── Board.cpp
│   ├── Game.cpp
│   ├── GameRenderer.cpp
│   ├── main.cpp
│   └── Tetromino.cpp
├── CMakeLists.txt    # CMake build configuration
├── Makefile          # Simple Makefile
└── README.md         # This file
```

## Troubleshooting

### Font Loading Issues
If you see warnings about font loading, the game will still work but text might not display correctly. The game tries to load fonts from common system locations:
- Linux: `/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf`
- macOS: `/System/Library/Fonts/Arial.ttf`
- Windows: `C:\\Windows\\Fonts\\arial.ttf`

### SFML Not Found
Make sure SFML is properly installed. On some systems, you might need to set the SFML_DIR environment variable.

## License

This project is open source and available under the MIT License.
