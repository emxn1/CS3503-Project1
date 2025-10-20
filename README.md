# BitBoard Checkers (C)

A simple, playable checkers game implemented with **64‑bit bitboards**. Meets the CS 3503 Project 1 requirements:

- Core bit manipulation functions (`bitops.c/.h`) ✅
- Game state using 64‑bit integers ✅
- Game logic (moves, captures, kings, basic win detection) ✅
- Interactive text UI ✅
- Save/Load game ✅
- Makefile + clear build/run instructions ✅
- Sample output included in `sample_output.txt` ✅

> Bitboard concept and expectations derived from the provided project brief. See course PDF for details.

## Build

```bash
make
```

Requirements: `gcc` (or Clang) and a POSIX shell.

## Run

```bash
./bitcheckers
```

## Commands (in-game)

- `move <from> <to>` — Move a piece, e.g. `move b2 a3`
- `show` — Reprint the board
- `save <file>` — Save the current game to a text file (hex bitboards)
- `load <file>` — Load a game from a previously saved file
- `help` — Show commands
- `quit` — Exit the game

Coordinates are chess‑style: files `a`..`h`, ranks `1`..`8`. White starts on ranks 1‑3 and moves **up** (toward rank 8). Black moves **down**.

## Notes

- Regular men move diagonally forward one square; captures jump diagonally over one opponent piece into an empty square. Kings can move in both directions.
- Multiple jumps are **not** enforced automatically (not required for this assignment). You may perform them as separate moves.
- Captures are allowed but not forced.
- Win condition is triggered when the side to move has **no legal moves**.

## File Layout

```
BitBoardCheckers/
├── Makefile
├── README.md
├── sample_output.txt
└── src
    ├── bitops.h
    ├── bitops.c
    ├── board.h
    ├── board.c
    ├── game.h
    ├── game.c
    └── main.c
```

## Phase 1 Verification

`bitops.c` implements the suggested Phase‑1 API (`SetBit`, `ClearBit`, `ToggleBit`, `GetBit`, `CountBits`, shifts, and print helpers), plus 64‑bit helpers used by the game.

## Save File Format

A plain text file with hex bitboards, for example:

```
white=00000000000A0A0A
whiteK=0000000000000000
black=AA0A0A0A00000000
blackK=0000000000000000
turn=1
```

---

Good luck & have fun!
