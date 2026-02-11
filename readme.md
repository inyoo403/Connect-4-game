# Connect 4

A Connect 4 game added as the fourth game option in the menu. You can play vs AI or vs another player locally.

## Files

- `classes/Connect4.h` — class declaration
- `classes/Connect4.cpp` — game logic and AI
- `Application.cpp` — menu with mode selection

## Board

The board is 7 columns and 6 rows. I used two `uint64_t` variables as bitboards to store where each player's pieces are. Each column uses 7 bits (6 rows + 1 extra sentinel bit so win detection doesn't accidentally wrap around columns). There's also a `_heights` array that keeps track of how many pieces are in each column so I know where the next piece should go.

## How Pieces Are Placed

When you click anywhere in a column, the game finds the lowest empty row in that column and puts a piece there. The piece starts at the top of the column and animates falling down to its final spot.

## Win Detection

To check for a winner, I use a bit shifting trick on the bitboards. It shifts the bits and ANDs them together for all four directions (vertical, horizontal, and both diagonals). If any bits are left after two rounds of shifting, that means there's four in a row. This is really fast since it's just a few bit operations.

## Draw Detection

If no one has won and every column is full, it's a draw.

## Game Modes

When you click "Start Connect-4", you get to pick between:

- **vs AI** — play against the computer (AI plays as yellow)
- **vs Player (2P)** — two players on the same computer

There's a "Back to Menu" button during the game and on the game over screen so you can go back anytime.

## AI

The AI uses minimax with alpha-beta pruning. It searches 8 moves deep.

Before doing the full search, it first checks if it can win immediately, and if not, checks if it needs to block the opponent from winning. This saves time for obvious moves.

Move ordering goes center columns first (`3, 2, 4, 1, 5, 0, 6`) because center moves are usually better in Connect 4, and checking them first makes alpha-beta pruning cut off more branches.

The evaluation function looks at every possible group of 4 cells on the board and scores them based on how many of the AI's pieces vs the opponent's pieces are in each group. It also gives a small bonus for having pieces in the center column.

## Memory Cleanup

`stopGame()` goes through every square on the grid and deletes any pieces on it. It also resets the bitboards and move history. The destructor deletes the grid itself.
