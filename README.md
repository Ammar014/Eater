# 🎮 Eater — Board Game in C

> **BSCS 1st Semester — Fundamentals of Programming (FOP) Project**
> Developed as part of the FOP course to apply core programming concepts learned in C language.

---

## 📖 About the Project

**Eater** is a two-player strategy board game implemented in the **C programming language**. This project was built during the **1st semester of BSCS** as a final project for the **Fundamentals of Programming (FOP)** course, where we learned the basics of programming using C — including arrays, loops, functions, dynamic memory allocation, and more.

The game is played on an **m×m grid** (where m > 2) between two players:
- 🔴 **Passer** — tries to connect the top edge to the bottom edge
- 🔵 **Eater** — tries to block the Passer and fill the board

---

## 🕹️ Game Rules

- The board is an **m×m grid**. Red is painted on the top and bottom edges, Blue on the left and right edges.
- Both players place their marker **simultaneously** each turn.
- If both players choose the **same cell**, the **Eater's marker wins** that cell and the Passer's is eliminated.
- If a cell is already occupied, that player's move is **wasted**.
- The **Passer** (`P`) can connect through cells moving: **down, left, right, down-left, down-right** (cannot move upward).
- **Passer wins** if a connected path of `P` markers exists from **row 1 to row m**.
- **Eater wins** if the **board is full** and no such path exists.

---

## 🗂️ Project Structure

```
eater/
│
├── eater.c       # Main source file — complete game logic
└── README.md     # Project documentation
```

---

## ⚙️ How to Compile & Run

### Requirements
- A C compiler (GCC recommended)
- Terminal / Command Prompt

### Compile
```bash
gcc -o eater eater.c
```

### Run
```bash
./eater        # Linux / macOS
eater.exe      # Windows
```

---

## 🖥️ Gameplay Example

```
=== EATER BOARD GAME ===
Enter board size m (m > 2): 5

       1  2  3  4  5
  RED-----------------
   1 |  .  .  .  .  .  |
   2 |  .  .  .  .  .  |
   3 |  .  .  .  .  .  |
   4 |  .  .  .  .  .  |
   5 |  .  .  .  .  .  |
  RED-----------------

--- Turn 1 ---
Passer, enter your move (row col): 1 3
Eater, enter your move (row col): 2 4
```

- Cells are entered as `row col` (e.g., `1 3` means Row 1, Column 3)
- `P` = Passer's marker, `E` = Eater's marker, `.` = empty cell

---

## 💡 Concepts Applied (FOP Course)

| Concept | Usage in Project |
|---|---|
| Arrays | 2D dynamic board grid |
| Pointers & Dynamic Memory | `malloc` / `calloc` / `free` for board |
| Functions | Modular design (print, validate, win-check) |
| Loops & Conditionals | Game loop, input validation, move resolution |
| Depth-First Search (DFS) | Passer win condition connectivity check |
| User Input / Output | `scanf` / `printf` for interactive gameplay |

---

## 👨‍💻 Author

**BSCS — 1st Semester Student**
Fundamentals of Programming (FOP)

---

## 📄 License

This project is open source and free to use for educational purposes.
