# 🎮 Mini Game Project — Tic Tac Toe + Snake Game (C++)

A console-based **Mini Game Project** in **C++17** featuring two fully playable games — **Tic Tac Toe** and **Snake Game** — demonstrating core programming concepts: arrays, loops, conditionals, and functions.

---

## 🕹️ Games Included

### ❌ Game 1 — Tic Tac Toe
| Feature | Description |
|---------|-------------|
| Two Player Mode | Local 2-player with custom names |
| vs Computer | Easy (random) or Hard (AI with blocking logic) |
| Dynamic Board | Re-drawn after every move with colored X/O |
| Win Detection | Checks rows, columns, and diagonals |
| Draw Detection | Detects full board with no winner |
| Score Tracker | Session score: X wins / O wins / Draws |
| Replay Option | Play again without restarting the program |

### 🐍 Game 2 — Snake Game
| Feature | Description |
|---------|-------------|
| Console Board | 20×16 bordered grid rendered after every move |
| Snake Movement | W/A/S/D keys (or Arrow keys on Windows) |
| Food & Growth | Snake grows when eating `*` food |
| Collision Detection | Wall & self-collision → Game Over |
| Level System | Speed increases every 50 points |
| Score & High Score | Tracked across replays in the session |
| Replay Option | Restart without exiting |

### 🏆 Scoreboard
- Displays Tic Tac Toe session stats
- Shows Snake Game high score

---

## 🧠 C++ Concepts Demonstrated

| Concept | Where Used |
|---------|-----------|
| **2D Arrays** | Tic Tac Toe board `char board[3][3]` |
| **Vectors** | Snake body `vector<Point>` |
| **Loops** | Game loops, board rendering, win checks |
| **Conditionals** | Move validation, collision detection, AI logic |
| **Functions** | Modular: `drawBoard()`, `checkWin()`, `update()` etc. |
| **Enumerations** | Direction (`UP/DOWN/LEFT/RIGHT`) |
| **Namespaces** | `TicTacToe::` and `SnakeGame::` |
| **Structs** | `Point { int x, y }` |
| **Random** | `rand()` for food placement & easy AI |

---

## 🛠️ Build & Run

### Linux / macOS
```bash
g++ -std=c++17 -o games mini_game_project.cpp
./games
```

### Windows (MinGW)
```bash
g++ -std=c++17 -o games.exe mini_game_project.cpp
games.exe
```

### Windows (MSVC)
```bash
cl /EHsc /std:c++17 mini_game_project.cpp /Fe:games.exe
games.exe
```

---

## 🎮 Controls

### Tic Tac Toe
```
 1 | 2 | 3
---+---+---
 4 | 5 | 6
---+---+---
 7 | 8 | 9
```
Enter a number (1–9) to place your mark.

### Snake Game
| Key | Action |
|-----|--------|
| `W` or `↑` | Move Up |
| `S` or `↓` | Move Down |
| `A` or `←` | Move Left |
| `D` or `→` | Move Right |
| `Q` | Quit Game |

---

## 📸 Menu Preview

```
  ========================================
        M I N I  G A M E  P R O J E C T
  ========================================

  [1]  Tic Tac Toe
  [2]  Snake Game
  [3]  Scoreboard
  [0]  Exit
  ----------------------------------------
  Choice:
```

---

## 👩‍💻 Author

Feel free to ⭐ star, fork, and contribute!
