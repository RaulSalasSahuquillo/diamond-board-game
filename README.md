# /usr/bin/diamond -> Diamond Board Game

> "Initializing game engine..."
> [OK] Board matrix loaded (13x7).
> [OK] Movement validation active.
> [OK] Ready to play.

🌐 **[Castellano](README_ES.md)**

A terminal-based board game written in C. The player must navigate a piece ('X') from the bottom of a diamond-shaped board to the top, moving diagonally or straight through valid cells.

Supports two game modes: **Player vs Player** and **Player vs AI**.

### /var/log/origin

This project originates from a problem in the **Jump Math** tests from Catalonia. I wanted to decipher the logic behind the game by programming a computer to compete against me, and thus analyze the winning strategies through code.

---

## /usr/bin/features

* **Diamond-Shaped Board:** A 13-row × 7-column grid where valid cells form a diamond pattern.
* **Three Movement Directions:** Left-diagonal (1), straight-up (2), and right-diagonal (3), with 1 or 2 squares per move.
* **Two Game Modes:** Play against another human or challenge a basic AI opponent.
* **Input Validation:** Boundary checking and cell validation prevent illegal moves.
* **Multilingual Source Code:** Available in English and Spanish — with translated variable names, comments, and UI text.

---

## /etc/architecture

The game flow operates as follows:

```mermaid
graph TD
    subgraph Game Loop
        Start([Start]) -->|Print Board| Board[Board Display]
        Board -->|Read Input| Input[Player Input: direction + amount]
        Input -->|Validate| Check{Valid Move?}
        Check -->|Yes| Move[Execute Move]
        Check -->|No| Error[Show Error]
        Error -->|Retry| Board
        Move -->|Check Win| Win{Reached Top?}
        Win -->|No| Board
        Win -->|Yes| End([Game Over])
    end

    subgraph AI Mode
        Move -->|AI Turn| AI[AI Calculates Move]
        AI -->|Execute| Board
    end
```

---

## /home/user/diamond-board-game/structure

```text
.
├── .gitignore               # Files excluded from version control
├── Makefile                 # Build automation and execution
├── README.md                # Documentation (English)
├── README_ES.md             # Documentation (Castellano)
├── CONTRIBUTING.md          # Contribution guide (English)
├── CONTRIBUTING_ES.md       # Contribution guide (Castellano)
└── src/
    ├── game_en.c            # Source code (English)
    └── game_es.c            # Source code (Castellano)
```

| File / Folder | Language | Description |
| :--- | :--- | :--- |
| `Makefile` | Make | Automation script to compile, run, and clean all versions. |
| `src/game_en.c` | C | English version — variables, comments, and UI in English. |
| `src/game_es.c` | C | Spanish version — variables, comments, and UI in Spanish. |
| `CONTRIBUTING.md` | Markdown | Contribution guide for developers (English). |
| `.gitignore` | Text | Ignores compiled binaries, object files, and IDE configurations. |

---

## /usr/bin/install

A Makefile is provided to automate compilation and execution.

### 1. Compile All Versions
```bash
make
```

> [!NOTE]
> The compiler optimizes binaries with the `-O2` flag and enables all warnings (`-Wall -Wextra`) to ensure code quality.

### 2. Compile a Single Version
```bash
make game_en    # English
make game_es    # Spanish
```

### 3. Run
```bash
make run-en     # Run English version
make run-es     # Run Spanish version
```

### 4. Clean
To remove all compiled binaries:
```bash
make clean
```

---

## /var/log/specs

### Board Layout
The board is a 13×7 matrix forming a diamond shape. Valid cells are marked with `O`, the start position with `S` (bottom), and the goal with `A` (top):

```
   A
  O O
 O O O
O O O O
 O O O
O O O O
 O O O
O O O O
 O O O
O O O O
 O O O
  O O
   S
```

### Movement System
The player inputs two values each turn:
1. **Direction**: `1` (left-diagonal ↖), `2` (straight ↑), `3` (right-diagonal ↗)
2. **Amount**: `1` or `2` squares

The internal movement calculation:

| Direction | Row Change | Column Change |
| :--- | :--- | :--- |
| 1 (Left) | `row - amount` | `col - amount` |
| 2 (Straight) | `row - (amount × 2)` | No change |
| 3 (Right) | `row - amount` | `col + amount` |

### Win Condition
The game ends when the piece `X` reaches position `board[0][3]` (the `A` cell at the top of the diamond).

---