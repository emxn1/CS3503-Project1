#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "game.h"

static void help(){
    printf("Commands:\n");
    printf("  move <from> <to>   e.g., move b2 a3\n");
    printf("  save <file>        save game to file\n");
    printf("  load <file>        load game from file\n");
    printf("  show               show board\n");
    printf("  help               this help\n");
    printf("  quit               exit\n");
}

void game_loop(void){
    GameState g = initial_state();
    print_board(&g);
    help();

    char cmd[256];
    while(1){
        if(!has_any_move(&g, g.whiteToMove)){
            printf("No legal moves for %s. %s wins!\n",
                   g.whiteToMove? "White":"Black",
                   g.whiteToMove? "Black":"White");
            break;
        }
        printf("%s> ", g.whiteToMove? "White":"Black");
        if(!fgets(cmd, sizeof(cmd), stdin)) break;
        // trim
        size_t n=strlen(cmd); while(n>0 && (cmd[n-1]=='\n' || cmd[n-1]=='\r')) cmd[--n]='\0';
        if(strncmp(cmd, "quit", 4)==0) break;
        else if(strncmp(cmd, "help", 4)==0) help();
        else if(strncmp(cmd, "show", 4)==0) print_board(&g);
        else if(strncmp(cmd, "save ", 5)==0){
            const char* p = cmd+5;
            if(save_game(&g, p)) printf("Saved to %s\n", p);
            else printf("Save failed.\n");
        } else if(strncmp(cmd, "load ", 5)==0){
            const char* p = cmd+5;
            if(load_game(&g, p)) { printf("Loaded %s\n", p); print_board(&g); }
            else printf("Load failed.\n");
        } else if(strncmp(cmd, "move ", 5)==0){
            char a[8]={0}, b[8]={0};
            if(sscanf(cmd+5, "%7s %7s", a, b)==2){
                int from = coord_to_index(a);
                int to   = coord_to_index(b);
                if(make_move(&g, from, to)){
                    print_board(&g);
                } else {
                    printf("Illegal move.\n");
                }
            } else {
                printf("Usage: move e3 f4\n");
            }
        } else {
            printf("Unknown command. Type 'help'.\n");
        }
    }
}
