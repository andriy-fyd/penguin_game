#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "board.h"

// Initialize each tile of the board with random fish counts (1-3) and no penguins
void generateBoard(int rows, int cols, Tile board[rows][cols]) {
    srand(time(NULL)); // Seed the random generator
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            // (rand() % 3) gives 0, 1, or 2. We add 1 to get the 1-3 fish range
            board[i][j].fish = (rand() % 3) + 1; 
            board[i][j].player = 0; // Initialize as empty (no penguins)
        }
    }
}

// Renders the board with coordinate scales and scores
void displayBoard(int rows, int cols, Tile board[rows][cols], int scoreP1, int scoreP2) {

    // 1. Print the grid and the Vertical axis
    for (int i = 0; i < rows; i++) {
        // Vertical axis label (counts down from number of rows to 1)
        printf(BG_AXIS WHITE_TEXT " %2d " RESET " ", rows - i);

        for (int j = 0; j < cols; j++) {
            // Checking occupation first: If a player is there, show P1 or P2
            if (board[i][j].player == 1) {
                printf(BG_P1 BLACK_TEXT " P1" RESET);
            } else if (board[i][j].player == 2) {
                printf(BG_P2 BLACK_TEXT " P2" RESET);
            // If no player, check if it's water (fish == 0)
            } else if (board[i][j].fish == 0) {
                printf(BG_WATER "   " RESET); // Water (3 spaces width)
            // Otherwise, color the tile based on fish count (1=Light yellow, 2=Gold, 3=Orange)
            } else {
                if (board[i][j].fish == 1) printf(BG_ICE_1);
                else if (board[i][j].fish == 2) printf(BG_ICE_2);
                else printf(BG_ICE_3);
                
                printf(BLACK_TEXT " %d " RESET, board[i][j].fish);
            }
        }
        printf("\n");
    }

    // 2. Horizontal Axis
    // Offset by 5 spaces to align with the first column
    printf("     ");
    for (int j = 1; j <= cols; j++) {
        printf(BG_AXIS WHITE_TEXT "%2d " RESET, j);
    }
    printf("\n\n");

    // 3. Score summary windows
    printf(BG_P1 WHITE_TEXT " PLAYER 1: %03d " RESET "   ", scoreP1);
    printf(BG_P2 WHITE_TEXT " PLAYER 2: %03d " RESET "\n", scoreP2);
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF); //Clear input buffer if the input is wrong
}