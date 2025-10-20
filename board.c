#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "board.h"

const U64 FILE_A = 0x0101010101010101ULL;
const U64 FILE_H = 0x8080808080808080ULL;
const U64 RANK_1 = 0x00000000000000FFULL;
const U64 RANK_8 = 0xFF00000000000000ULL;
const U64 DARK_SQUARES =
    0xAA55AA55AA55AA55ULL; // pattern of dark squares for a1 dark

GameState initial_state(void){
    GameState g = {0};
    // Standard checkers: each side occupies 12 dark squares on first three ranks
    // We'll place white at ranks 1-3, black at ranks 6-8 (white moves "up" i.e., to higher ranks)
    U64 startWhite = 0;
    U64 startBlack = 0;
    for(int i=0;i<64;++i){
        int r = i/8;
        int c = i%8;
        int dark = ((r+c)%2)==0; // a1 dark given our DARK_SQUARES mask
        if(dark && r<=2) startWhite |= (1ULL<<i);
        if(dark && r>=5) startBlack |= (1ULL<<i);
    }
    g.white = startWhite;
    g.black = startBlack;
    g.whiteK = 0;
    g.blackK = 0;
    g.whiteToMove = 1;
    return g;
}

void index_to_coord(int idx, char out[3]){
    int file = idx % 8;
    int rank = idx / 8;
    out[0] = 'a' + file;
    out[1] = '1' + rank;
    out[2] = '\0';
}
int coord_to_index(const char* s){
    if(!s || strlen(s)<2) return -1;
    char f = tolower((unsigned char)s[0]);
    char r = s[1];
    if(f<'a' || f>'h') return -1;
    if(r<'1' || r>'8') return -1;
    int file = f - 'a';
    int rank = r - '1';
    return rank*8 + file;
}

static inline U64 all_occ(const GameState* g){
    return g->white | g->whiteK | g->black | g->blackK;
}

int is_occupied(const GameState* g, int idx){
    if(idx<0||idx>=64) return 0;
    return (all_occ(g) >> idx) & 1ULL;
}
int is_white_piece(const GameState* g, int idx){
    if(idx<0||idx>=64) return 0;
    return ((g->white|g->whiteK)>>idx)&1ULL;
}
int is_black_piece(const GameState* g, int idx){
    if(idx<0||idx>=64) return 0;
    return ((g->black|g->blackK)>>idx)&1ULL;
}
int is_king(const GameState* g, int idx){
    if(idx<0||idx>=64) return 0;
    return ((g->whiteK|g->blackK)>>idx)&1ULL;
}

static int on_dark(int idx){
    return ((DARK_SQUARES >> idx) & 1ULL) != 0;
}

// Helper to attempt a quiet (non-capture) move or capture move for a single piece.
static int try_move(GameState* g, int fromIdx, int toIdx){
    if(fromIdx<0||fromIdx>=64||toIdx<0||toIdx>=64) return 0;
    if(!on_dark(fromIdx) || !on_dark(toIdx)) return 0;
    if(!is_occupied(g, fromIdx)) return 0;
    if(is_occupied(g, toIdx)) return 0;

    int moverIsWhite = is_white_piece(g, fromIdx);
    if((g->whiteToMove && !moverIsWhite) || (!g->whiteToMove && moverIsWhite)) return 0;

    int king = is_king(g, fromIdx);
    int fromR = fromIdx/8, fromC = fromIdx%8;
    int toR = toIdx/8, toC = toIdx%8;

    int dr = toR - fromR;
    int dc = toC - fromC;
    if(dc==0) return 0;
    if(dr==0) return 0;
    if(dr>2 || dr<-2) return 0;
    if(dc>2 || dc<-2) return 0;
    if(!( (dr==1 || dr==-1 || dr==2 || dr==-2) && (dc==dr || dc==-dr || dc==1 || dc==-1 || dc==2 || dc==-2) )){
        // diagonal only (abs(dr)==abs(dc))
    }
    if(dr*dr != dc*dc) return 0; // ensure diagonal

    // Movement direction constraints for men
    if(!king){
        if(moverIsWhite && dr<=0) return 0; // white moves up (to higher ranks)
        if(!moverIsWhite && dr>=0) return 0; // black moves down (to lower ranks)
    }

    // Quiet move
    if((dr==1 || dr==-1) && (dc==1 || dc==-1)){
        // OK
    } else if((dr==2 || dr==-2) && (dc==2 || dc==-2)){
        // Capture: jumped square must contain opponent
        int midR = (fromR + toR)/2;
        int midC = (fromC + toC)/2;
        int midIdx = midR*8 + midC;
        if(moverIsWhite){
            if(!is_black_piece(g, midIdx)) return 0;
        } else {
            if(!is_white_piece(g, midIdx)) return 0;
        }
        // remove captured
        clear_bit64(&g->white, midIdx);
        clear_bit64(&g->whiteK, midIdx);
        clear_bit64(&g->black, midIdx);
        clear_bit64(&g->blackK, midIdx);
    } else {
        return 0;
    }

    // move piece
    if(moverIsWhite){
        if(((g->white>>fromIdx)&1ULL)){
            clear_bit64(&g->white, fromIdx);
            set_bit64(&g->white, toIdx);
        } else { // white king
            clear_bit64(&g->whiteK, fromIdx);
            set_bit64(&g->whiteK, toIdx);
        }
        // promotion
        if(toR==7 && !king){
            clear_bit64(&g->white, toIdx);
            set_bit64(&g->whiteK, toIdx);
        }
    } else {
        if(((g->black>>fromIdx)&1ULL)){
            clear_bit64(&g->black, fromIdx);
            set_bit64(&g->black, toIdx);
        } else {
            clear_bit64(&g->blackK, fromIdx);
            set_bit64(&g->blackK, toIdx);
        }
        if(toR==0 && !king){
            clear_bit64(&g->black, toIdx);
            set_bit64(&g->blackK, toIdx);
        }
    }
    // switch turn
    g->whiteToMove = !g->whiteToMove;
    return 1;
}

int make_move(GameState* g, int fromIdx, int toIdx){
    return try_move(g, fromIdx, toIdx);
}

int has_any_move(const GameState* gIn, int forWhite){
    // Very basic: scan all pieces and try 4 diagonal destinations +/-1 and +/-2 for captures.
    GameState g = *gIn;
    for(int i=0;i<64;++i){
        if(!is_occupied(&g, i)) continue;
        if(forWhite && !is_white_piece(&g, i)) continue;
        if(!forWhite && !is_black_piece(&g, i)) continue;
        int r=i/8, c=i%8;
        int dirs[4][2]={{1,1},{1,-1},{-1,1},{-1,-1}};
        for(int d=0; d<4; ++d){
            for(int step=1; step<=2; ++step){
                int rr=r+dirs[d][0]*step, cc=c+dirs[d][1]*step;
                if(rr<0||rr>7||cc<0||cc>7) continue;
                int to=rr*8+cc;
                GameState tmp=g;
                tmp.whiteToMove = forWhite ? 1 : 0;
                if(make_move(&tmp, i, to)) return 1;
            }
        }
    }
    return 0;
}

void print_board(const GameState* g){
    printf("\n    a b c d e f g h\n");
    printf("   -----------------\n");
    for(int r=7;r>=0;--r){
        printf("%d | ", r+1);
        for(int c=0;c<8;++c){
            int idx = r*8 + c;
            char ch='.';
            if(((g->white>>idx)&1ULL)) ch='w';
            if(((g->black>>idx)&1ULL)) ch='b';
            if(((g->whiteK>>idx)&1ULL)) ch='W';
            if(((g->blackK>>idx)&1ULL)) ch='B';
            printf("%c ", ch);
        }
        printf("| %d\n", r+1);
    }
    printf("   -----------------\n");
    printf("    a b c d e f g h\n");
    printf("Turn: %s\n", g->whiteToMove? "White (up)":"Black (down)");
}

int save_game(const GameState* g, const char* path){
    FILE* f = fopen(path, "w");
    if(!f) return 0;
    fprintf(f, "white=%016llX\n", (unsigned long long)g->white);
    fprintf(f, "whiteK=%016llX\n", (unsigned long long)g->whiteK);
    fprintf(f, "black=%016llX\n", (unsigned long long)g->black);
    fprintf(f, "blackK=%016llX\n", (unsigned long long)g->blackK);
    fprintf(f, "turn=%d\n", g->whiteToMove);
    fclose(f);
    return 1;
}
int load_game(GameState* g, const char* path){
    FILE* f = fopen(path, "r");
    if(!f) return 0;
    unsigned long long w,wk,b,bk; int turn;
    if(fscanf(f, "white=%llx\n", &w)!=1){ fclose(f); return 0; }
    if(fscanf(f, "whiteK=%llx\n", &wk)!=1){ fclose(f); return 0; }
    if(fscanf(f, "black=%llx\n", &b)!=1){ fclose(f); return 0; }
    if(fscanf(f, "blackK=%llx\n", &bk)!=1){ fclose(f); return 0; }
    if(fscanf(f, "turn=%d\n", &turn)!=1){ fclose(f); return 0; }
    fclose(f);
    g->white = (U64)w;
    g->whiteK = (U64)wk;
    g->black = (U64)b;
    g->blackK = (U64)bk;
    g->whiteToMove = turn;
    return 1;
}
