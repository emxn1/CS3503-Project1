#ifndef BITOPS_H
#define BITOPS_H

#include <stdio.h>
#include <stdint.h>

// Use 64-bit bitboards for the 8x8 board
typedef uint64_t U64;

// Basic bit operations for 32-bit values (Phase 1 API)
unsigned int SetBit(unsigned int value, int position);
unsigned int ClearBit(unsigned int value, int position);
unsigned int ToggleBit(unsigned int value, int position);
int GetBit(unsigned int value, int position);
int CountBits(unsigned int value);
unsigned int ShiftLeft(unsigned int value, int positions);
unsigned int ShiftRight(unsigned int value, int positions);
void PrintBinary(unsigned int value);
void PrintHex(unsigned int value);

// 64-bit helpers used by the game
static inline int bit_index_ok(int p){ return (p>=0 && p<64); }
static inline int bit_is_set(U64 b, int p){ return bit_index_ok(p) ? ((b >> p) & 1ULL) : 0; }
static inline void set_bit64(U64 *b, int p){ if(bit_index_ok(p)) *b |= (1ULL << p); }
static inline void clear_bit64(U64 *b, int p){ if(bit_index_ok(p)) *b &= ~(1ULL << p); }

int count_bits64(U64 v);
void print_bitboard(U64 v);

#endif // BITOPS_H
