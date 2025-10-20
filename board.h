#ifndef BOARD_H
#define BOARD_H

#include "bitops.h"

// Only dark squares are used in checkers. We'll still use full 0..63 mapping.
// The board indexing is row-major with a1 = bit 0 (bottom-left from White perspective).

typedef struct {
    U64 white;     // white men (non-king)
    U64 whiteK;    // white kings
    U64 black;     // black men
    U64 blackK;    // black kings
    int whiteToMove; // 1 if white's turn, 0 if black's turn
} GameState;

// Masks for board edges to prevent wrap-around when shifting
extern const U64 FILE_A;
extern const U64 FILE_H;
extern const U64 RANK_1;
extern const U64 RANK_8;
extern const U64 DARK_SQUARES;

// Init and display
GameState initial_state(void);
void print_board(const GameState* g);

// Coord helpers
// Convert "e3" -> index, returns -1 if invalid
int coord_to_index(const char* s);
// index -> "e3" (buffer must hold 3+1 chars incl '\0')
void index_to_coord(int idx, char out[3]);

// Move and game logic
int is_occupied(const GameState* g, int idx);
int is_white_piece(const GameState* g, int idx);
int is_black_piece(const GameState* g, int idx);
int is_king(const GameState* g, int idx);

// Try a simple move "from->to". Returns 1 if move executed, 0 if illegal.
int make_move(GameState* g, int fromIdx, int toIdx);

// Generate if someone has any legal move (basic win detection)
int has_any_move(const GameState* g, int forWhite);

// Save/Load
int save_game(const GameState* g, const char* path);
int load_game(GameState* g, const char* path);

#endif
