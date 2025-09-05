# Tic-Tac-Toe with Minimax (WIP)

A simple command-line Tic-Tac-Toe game to practice C++ OOP and MVC design pattern.
Play as either X or O against an AI that uses the minimax algorithm.  
It’s a small project built with an MVC-style structure for practice and clarity.  

---
## Upcoming Changes
- Changing function parameters to pointers
- NxN board option
- Alpha beta pruning
- Punishing higher depth choice

## Features
- Human vs AI (choose X or O at the start).  
- AI uses minimax, so it plays optimally.  
- Undo/redo support with a move history stack.  
- Clean separation of responsibilities:
  - **Board** – game state and rules  
  - **Controller** – coordinates moves and AI  
  - **View** – input/output with the user  

---

## How to Build
```bash
g++ tictactoe.cpp -o tictactoe
```

## How to Run
```bash
./tictactoe
```

You’ll be asked if you want to play as X or O.  
Moves are entered as `row col` (zero-based indices).  

---

## Example Board
```
 X  O  ▢
 ▢  X  ▢
 ▢  O  ▢
```
