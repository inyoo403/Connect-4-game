# Connect 4

A Connect 4 game with Negamax AI. You can play vs AI or vs another player locally.

## Files

- `classes/Connect4.h` — class declaration
- `classes/Connect4.cpp` — game logic and AI
- `Application.cpp` — menu with mode selection

## Board

The board is 7 columns and 6 rows. I used two `uint64_t` variables as bitboards to store where each player's pieces are. Each column uses 7 bits (6 rows + 1 guard bit so win detection doesn't wrap around columns). A `_heights` array tracks how many pieces are in each column so I know where the next piece goes.

## How Pieces Are Placed

When you click anywhere in a column, the game finds the lowest empty row and puts a piece there. The piece starts at the top of the column and animates falling down to its final spot.

## Win Detection

Uses a bit shifting trick on the bitboards. It shifts the bits and ANDs them together for all four directions (vertical, horizontal, both diagonals). If any bits remain after two rounds of shifting, there's four in a row. This runs in O(1) time.

## Draw Detection

If no one has won and every column is full, it's a draw.

## Game Modes

When you click "Start Connect-4", you pick between:

- **vs AI** — then choose which player the AI controls:
  - **AI as Player 1 (Red)** — AI goes first
  - **AI as Player 2 (Yellow)** — you go first
- **vs Player (2P)** — two players on the same computer

There's a "Reset Game" button on the game over screen and a "Back to Menu" button to return anytime.

## AI

The AI uses **Negamax with alpha-beta pruning**, searching 8 moves deep.

Negamax is a variant of minimax where every level maximizes, but the child's return value is negated: `score = -negamax(depth-1, -beta, -alpha, -color)`. This simplifies the code since you don't need separate maximizing and minimizing branches.

Before the full search, it checks for an immediate win, then checks if it needs to block the opponent. This saves time on obvious moves.

Move ordering goes center columns first (`3, 2, 4, 1, 5, 0, 6`) because center moves are usually better, and checking them first makes alpha-beta prune more branches.

The evaluation function scans every possible group of 4 cells and scores them based on piece counts. It also gives a small bonus for center column pieces.

When multiple moves have the same score, the AI randomly picks one. This prevents identical games when the same player goes first (important for best-of-3 tournament play).

## Memory Cleanup

`stopGame()` deletes all pieces on the grid and resets the bitboards and move history. The destructor deletes the grid itself.

## Build & Run

```
cmake --build build --config Release
.\build\Release\demo.exe
```
