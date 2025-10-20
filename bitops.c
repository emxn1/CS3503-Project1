#include "bitops.h"

unsigned int SetBit(unsigned int value, int position){
    if(position < 0 || position >= 32) return value;
    return value | (1u << position);
}
unsigned int ClearBit(unsigned int value, int position){
    if(position < 0 || position >= 32) return value;
    return value & ~(1u << position);
}
unsigned int ToggleBit(unsigned int value, int position){
    if(position < 0 || position >= 32) return value;
    return value ^ (1u << position);
}
int GetBit(unsigned int value, int position){
    if(position < 0 || position >= 32) return 0;
    return (value >> position) & 1u;
}
int CountBits(unsigned int value){
    int c = 0;
    while(value){ c += value & 1u; value >>= 1; }
    return c;
}
unsigned int ShiftLeft(unsigned int value, int positions){
    if(positions <= 0) return value;
    return value << positions;
}
unsigned int ShiftRight(unsigned int value, int positions){
    if(positions <= 0) return value;
    return value >> positions;
}
void PrintBinary(unsigned int value){
    for(int i=31;i>=0;--i){
        putchar(((value>>i)&1u) ? '1':'0');
        if(i%4==0 && i!=0) putchar(' ');
    }
    putchar('\n');
}
void PrintHex(unsigned int value){
    printf("0x%08X\n", value);
}

// 64-bit helpers

int count_bits64(U64 v){
    int c = 0;
    while(v){ c += (int)(v & 1ULL); v >>= 1ULL; }
    return c;
}

void print_bitboard(U64 v){
    // Print as 8x8 grid (bit 63 top-left to bit 0 bottom-right)
    for(int r=7;r>=0;--r){
        printf("%d | ", r+1);
        for(int c=0;c<8;++c){
            int idx = r*8 + c;
            putchar(((v>>idx)&1ULL)?'1':'.');
            putchar(' ');
        }
        putchar('\n');
    }
    printf("    a b c d e f g h\n");
}
