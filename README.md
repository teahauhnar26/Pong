# PONG — Retro Arcade Edition (C & Raylib)

A modular, retro-styled Pong game built from scratch in **C** using **Raylib**, featuring local 2-player multiplayer, procedural synth sound effects, customizable visual themes, and a procedurally rendered arcade UI.

<!-- Optional: Save a screenshot of your Main Menu as screenshot.png in the repo and uncomment the line below -->
<!-- ![Pong Main Menu](screenshot.png) -->

## Features

- **Game Modes:**
  - **Classic:** First to 10 points wins.
  - **Time Attack:** 2-minute timed match with **Sudden Death** tie-breakers.
- **1P & Local 2-Player:** Play solo against an AI opponent or challenge a friend on the same keyboard.
- **Visual Customization:** Built-in Customize menu with selectable procedural styles for paddles, balls, and court backgrounds.
- **Procedural Synth Audio:** Retro sound effects generated in code—no external audio files required.
- **Arcade Visual Polish:** Procedural retro "PONG" title logo, ball trails, impact sparks, victory confetti, and a custom Windows window/taskbar/executable icon.

## Controls

| Context | Action | Keys |
| :--- | :--- | :--- |
| **Menus** | Navigate | `W` / `S` or `↑` / `↓` |
| **Menus** | Toggle / Confirm | `←` / `→` / `Enter` |
| **1P Mode** | Move Paddle | `W` / `S` or `↑` / `↓` |
| **2P Mode** | Player 1 (Left) | `W` / `S` |
| **2P Mode** | Player 2 (Right) | `↑` / `↓` |
| **Global** | Mute / Unmute Audio | `M` |

## Project Architecture

The codebase is organized into 5 clean C modules with zero circular header dependencies:

```text
Pong/
├── main.c              # Entry point, window/audio init, and main game loop
├── game.h / game.c     # Game state, physics, AI, 2P input, scoring, timers, VFX
├── render.h / render.c # Fonts, shared UI, procedural logo, icon, and screen rendering
├── customization.h/.c  # Procedural ball, paddle, and background styles + Customize UI
├── audio.h / audio.c   # Procedural retro synth wave generation and SFX playback
├── pong.ico / icon.rc  # Windows application icon resource
└── .vscode/            # VS Code build and debug configuration
```

## Building from Source (Windows)

### Prerequisites
- **GCC (MinGW / w64devkit)**
- **Raylib** (headers and static library)

### Compile the Windows Icon Resource (One-Time)
```powershell
windres icon.rc -O coff -o icon.o
```

### Compile the Game
Update the `-I` (include) and `-L` (lib) paths to match your local Raylib installation:

```powershell
gcc -g -Wall -Wextra main.c audio.c game.c customization.c render.c icon.o -o main.exe -I"path/to/raylib/include" -L"path/to/raylib/lib" -lraylib -lopengl32 -lgdi32 -lwinmm
```

Run the game:
```powershell
.\main.exe
```

## Tech Stack
- **Language:** C
- **Graphics & Audio:** Raylib
- **Compiler:** GCC (`w64devkit`)