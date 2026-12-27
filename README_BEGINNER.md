# Chesscraft – Beginner-Friendly Version

This folder contains the complete source files for the Chesscraft Qt chess game.

## Files
- `main(2).cpp` – Creates the game window, chessboard, buttons, and handles mouse clicks.
- `chess_logic.cpp` – Sets up the board, checks piece movement, validates legal moves, detects check, stores move history, and handles undo.
- `chess_logic.h` – Contains constants, shared variables, and function declarations.
- `piece_graphics.cpp` – Draws the chess pieces and move indicators.
- `piece_graphics.h` – Contains graphics function declarations.

## What was simplified?
The computer opponent now chooses a random move from the list of legal moves. The previous version tried to prefer captures of valuable pieces. Random legal move selection is easier to explain in a viva.

## Features retained
- 8×8 chessboard
- White and black pieces
- Player vs Computer and Two Player modes
- Basic movement rules for all six chess pieces
- Legal move checking that prevents a player from leaving their own king in check
- Check indication
- Move history, undo, and New Game
- Automatic pawn promotion to queen

## Important limitations
- Castling and en passant are not implemented.
- Pawn promotion is automatic to a queen.
- The computer does not plan strategy; it chooses randomly from legal moves.
- The current game-status function treats a player with no legal moves as losing; it does not separately identify stalemate.
- The supplied files do not include a Qt project configuration file (`.pro` or `CMakeLists.txt`). Create a Qt Widgets project in Qt Creator and add these source/header files.

## Build note
Use a Qt Widgets project in Qt Creator. Add all five source/header files to the project, ensure the Qt Widgets module is enabled, then build and run.

## Viva preparation
Be ready to explain:
1. How the 8×8 board is stored in a two-dimensional character array.
2. Why uppercase letters represent White and lowercase letters represent Black.
3. How each piece's movement is checked.
4. Why a temporary copy of the board is tested before accepting a legal move.
5. How the computer chooses one move from the legal-move list.
