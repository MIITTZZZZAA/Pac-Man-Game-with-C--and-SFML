# Space-Pacman (Custom Game Inspired by Pac-Man)

This project is a custom 2D game inspired by the classic Pac-Man, built in C++ using the SFML multimedia framework. The game introduces various extensions to the original concept, such as dragons, portals, multiple game modes, and custom scoring systems.

---

## 🧠 Project Description

The game simulates a maze environment where the player controls a character (Pac-Man or Knight), collects food, avoids or survives enemy encounters (ghosts and dragons), and aims for the highest score. It incorporates animation, music, menus, collision logic, and state management.

---

## 🎮 Features

- Two selectable characters: `pac` (default) and `knight`
- Two game modes:
  - **Classic Mode**: collect all food pellets to win
  - **Time Mode**: survive as long as possible against enemies
- Ghost and dragon enemies with pathing logic
- Teleportation portals between map sections
- Menu navigation using keyboard arrows and Enter
- Background music and sound effects (collisions, pickups, etc.)
- Score saving and top score system using local text files
- Life and health management system
- Fully sprite-based rendering using SFML

---

## 🛠 Technologies Used

- **Language**: C++
- **Framework**: SFML 2.5.1
- **IDE**: Visual Studio 2019 / 2022
- **Media Assets**:
  - `.png` for textures (characters, background, enemies)
  - `.ogg` for audio
  - `.ttf` for fonts
- **I/O**: File handling (`Score_clasic.txt`, `Score_time.txt`) for high score tracking

---

## 📁 Project Structure

```
MareJoc/
├── Media/                 # All textures, sounds, fonts (e.g. pacman.png, music.ogg, arial.ttf)
├── Fonts/                 # Font files
├── Sunete/                # Sound files
├── Game.cpp               # Core game logic
├── Game.h                 # Class declarations and global objects
├── main.cpp               # Entry point
├── Score_clasic.txt       # Top scores for Classic Mode
├── Score_time.txt         # Top scores for Time Mode
├── MareJoc.vcxproj        # Visual Studio project config
└── README.md              # Project documentation
```

---

## 🚀 How to Build & Run

### 1. Prerequisites

- Visual Studio 2019 or 2022
- SFML 2.5.1 precompiled binaries (64-bit)

### 2. SFML Configuration in Visual Studio

- **Include directories**: `SFML/include`
- **Library directories**: `SFML/lib`
- **Linker > Input > Additional Dependencies**:

  ```
  sfml-graphics-d.lib
  sfml-window-d.lib
  sfml-system-d.lib
  sfml-audio-d.lib
  ```

- Copy the corresponding `.dll` files (from `SFML/bin`) into the same folder as the generated `.exe`.

### 3. Running the Game

- Make sure the working directory includes:

  - `Media/` with all textures
  - `Fonts/` with your font file
  - `Sunete/` with audio assets
  - The two score files if missing will be generated at runtime

- Then hit **Ctrl + F5** in Visual Studio to run without debugging.

---

## 🔁 Core Logic

### Enemy Pathing Logic

Enemies (ghosts and dragons) dynamically track the player's position and attempt to move toward it in real-time.

- At each update step, enemies compare their current coordinates to the player's.
- If the player is above/below or to the left/right, they choose a movement direction accordingly.
- If blocked by a wall or object, they change direction randomly or re-evaluate the next closest axis.
- This creates an illusion of “chasing” behavior without using heavy pathfinding algorithms like A\*.

As a result, the player must constantly adapt and use the portals or map layout to escape or outmaneuver enemies.

### Game Loop (in `run()`):

- Polls for events like movement or menu navigation
- Updates game entities (player, enemies)
- Handles collisions (with food, walls, enemies)
- Renders the full game frame-by-frame

### Enemy AI:

- Ghosts and dragons move with fixed patterns or random direction until collision, then change path

### Menu Logic:

- Up/Down arrows to navigate
- Enter to select: Classic, Time Mode, High Score, Exit

### Scoring:

- In Classic Mode: points per food collected
- In Time Mode: points per survival time & food
- Saved locally in `.txt` files and updated if player exceeds high score

---

## 📸 Screenshots

![MainMenu](./GitMedia/MainMenu.jpg)
![Gameplay1](./GitMedia/Gameplay1.jpg)
![Gameplay2](./GitMedia/Gameplay2.jpg)
