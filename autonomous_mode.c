#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include "autonomous_mode.h"
#include "board.h"
#include "movement.h"

void runAutonomousMode(int rows, int cols, Tile board[rows][cols], int *scoreP1, int *scoreP2, int penguins) {
    srand(time(NULL)); // Seed for random moves
    int currentPlayer = 1;

    // --- PHASE 1: AUTOMATED RANDOM PLACEMENT ---
    for (int p = 0; p < penguins * 2; p++) {
        int validTiles[rows * cols][2]; // List to store coordinates of legal tiles
        int count = 0;

        // Scan the board for tiles that have exactly 1 fish and no player
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (board[i][j].fish == 1 && board[i][j].player == 0) {
                    validTiles[count][0] = i; // Store row index
                    validTiles[count][1] = j; // Store col index
                    count++;
                }
            }
        }

        if (count > 0) {
            int pick = rand() % count; // Randomly choose one of the valid tiles
            int r = validTiles[pick][0];
            int c = validTiles[pick][1];

            board[r][c].player = currentPlayer;
            board[r][c].fish = 0; // Remove fish from tile once occupied

            if (currentPlayer == 1) (*scoreP1)++; else (*scoreP2)++; // Update score with +1 fish
            
            displayBoard(rows, cols, board, *scoreP1, *scoreP2);
            sleep(1); // Wait 1s so the user can follow the placements
        }
        currentPlayer = (currentPlayer == 1) ? 2 : 1; // Switch player
    }

    // --- PHASE 2: AUTOMATED RANDOM MOVEMENT ---
    currentPlayer = 1;
    // Continue as long as at least one player can still move
    while (canPlayerMove(rows, cols, board, 1) || canPlayerMove(rows, cols, board, 2)) {
        if (!canPlayerMove(rows, cols, board, currentPlayer)) {
            currentPlayer = (currentPlayer == 1) ? 2 : 1;
            continue;
        }

        // Structure to store a potential move
        typedef struct { 
            int startR; // Starting row
            int startC; // Starting column
            int endR; // Ending row
            int endC; // Ending column
            int fish; // Fish at destination
        } Move;

        Move possibleMoves[rows * cols * rows]; // Large enough buffer for possible moves
        int moveCount = 0;

        // Scan the entire board to find all penguins belonging to the computer
        for (int row = 0; row < rows; row++) {
            for (int col = 0; col < cols; col++) {
                
                // Check if the current tile contains a penguin owned by the AI
                if (board[row][col].player == currentPlayer) {
                    
                    // Define the 4 directions: Up, Down, Left, Right
                    int dirRowArray[] = {-1, 1, 0, 0};
                    int dirColArray[] = {0, 0, -1, 1};
                    
                    // Explore each of the 4 directions
                    for (int k = 0; k < 4; k++) {
                        int dirRow = dirRowArray[k];
                        int dirCol = dirColArray[k];
                        
                        // Calculate the first potential tile in this direction
                        int currRow = row + dirRow;
                        int currCol = col + dirCol;
                        
                        // Keep moving in the current direction as long as it's valid
                        // 1. Must stay inside board boundaries
                        // 2. Must not hit another penguin (player == 0)
                        // 3. Must not hit water (fish > 0)
                        while (currRow >= 0 && currRow < rows && currCol >= 0 && currCol < cols && 
                               board[currRow][currCol].player == 0 && board[currRow][currCol].fish > 0) {
                            
                            // Store this valid destination in our list of potential moves
                            possibleMoves[moveCount].startR = row;
                            possibleMoves[moveCount].startC = col;
                            possibleMoves[moveCount].endR   = currRow;
                            possibleMoves[moveCount].endC   = currCol;
                            possibleMoves[moveCount].fish   = board[currRow][currCol].fish;
                            moveCount++;
                            
                            // Continue moving further in the same direction
                            currRow += dirRow;
                            currCol += dirCol;
                        }
                    }
                }
            }
        }

        if (moveCount > 0) {
            int pick = rand() % moveCount; // Pick a move from the available list
            Move m = possibleMoves[pick];

            // Print the move in user-friendly coordinates (rows count up from bottom)
            printf("\nPlayer %d moves from (%d,%d) to (%d,%d)\n", 
                   currentPlayer, rows - m.startR, m.startC + 1, rows - m.endR, m.endC + 1);

            if (currentPlayer == 1) *scoreP1 += m.fish; else *scoreP2 += m.fish; // Update score
            
            board[m.endR][m.endC].player = currentPlayer; // Move penguin to new tile
            board[m.endR][m.endC].fish = 0; // No fish left on the new tile
            board[m.startR][m.startC].player = 0; // Starting tile becomes water
            board[m.startR][m.startC].fish = 0; // No fish on water

            displayBoard(rows, cols, board, *scoreP1, *scoreP2);   // Show updated board
            sleep(1); // Wait 1s so the user can follow the moves
        }
        currentPlayer = (currentPlayer == 1) ? 2 : 1; // Switch player
    }
}