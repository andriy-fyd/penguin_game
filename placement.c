#include <stdio.h>
#include "placement.h"
#include "board.h"

void runPlacementPhase(int rows, int cols, Tile board[rows][cols], int *scoreP1, int *scoreP2, int penguinsPerPlayer) {
    int totalPlacements = penguinsPerPlayer * 2; // Total turns needed for both players
    int currentPlayer = 1;   // Player 1 always starts first
    int targetX, targetY;   // User input for coordinates

    for (int i = 0; i < totalPlacements; i++) {
        int validMove = 0; // Flag to keep asking the current player until they pick a good spot

        while (!validMove) {
            printf("\nPLAYER %d - Place your penguin (Row Col): ", currentPlayer);
            if (scanf("%d %d", &targetY, &targetX) != 2) {
                printf("Invalid input. Use numbers only.\n");
                clearInputBuffer();
                continue;
            }

            // Convert visual coordinates to array indices
            // For example, a 5x5 board, Row 1 is board[5-1], Row 5 is board[0]
            int arrayRow = rows - targetY;
            int arrayCol = targetX - 1;

            // 1. Limits Check
            if (targetY < 1 || targetY > rows || targetX < 1 || targetX > cols) {
                printf("Coordinates out of bounds!\n");
            }
            // 2. Occupied Check
            else if (board[arrayRow][arrayCol].player != 0) {
                printf("Tile already occupied by Player %d!\n", board[arrayRow][arrayCol].player);
            }
            // 3. Fish Count Check (must be exactly 1)
            else if (board[arrayRow][arrayCol].fish != 1) {
                printf("You can only place on a tile with exactly 1 fish!\n");
            }
            else {
                // Valid placement
                board[arrayRow][arrayCol].player = currentPlayer;
                board[arrayRow][arrayCol].fish = 0; // Penguin stands on the tile so no fish there anymore

                // Update score because placing a penguin collects that fish
                if (currentPlayer == 1) *scoreP1 += 1;
                else *scoreP2 += 1;

                validMove = 1;
                displayBoard(rows, cols, board, *scoreP1, *scoreP2);
            }
        }
        // Switch player: 1 becomes 2, 2 becomes 1
        currentPlayer = (currentPlayer == 1) ? 2 : 1;
    }
}