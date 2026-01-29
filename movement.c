#include <stdio.h>
#include <stdlib.h>
#include "movement.h"
#include "board.h"

// Checks if the path between two points is clear of penguins and water
int isPathClear(int startRow, int startCol, int endRow, int endCol, int rows, int cols, Tile board[rows][cols]) {
    
    // Determine direction: 1 (positive), -1 (negative) or 0 (stationary)
    int dirRow = (endRow > startRow) ? 1 : (endRow < startRow ? -1 : 0);
    int dirCol = (endCol > startCol) ? 1 : (endCol < startCol ? -1 : 0);

    // Only allow straight horizontal or vertical moves (no diagonals)
    // If both dirRow and dirCol are non zero, it means the move is diagonal
    if (dirRow != 0 && dirCol != 0) return 0; 

    // Start checking from the first tile AFTER the penguin's current position
    int currRow = startRow + dirRow;
    int currCol = startCol + dirCol;

    // Loop through every tile until we reach the destination
    while (currRow != endRow || currCol != endCol) {
        // If we find another penguin (player != 0) or a hole in the ice (fish == 0)
        // the path is considered blocked
        if (board[currRow][currCol].player != 0 || board[currRow][currCol].fish == 0) {
            return 0; // Obstacle found
        }
        
        // Move to the next tile in the direction of travel
        currRow += dirRow;
        currCol += dirCol;
    }
    
    return 1; // Path is valid and clear
}

int canPlayerMove(int rows, int cols, Tile board[rows][cols], int playerNum) {
    // Iterate through every tile on the board to find the player's penguins
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            
            // If the tile belongs to the current player
            if (board[row][col].player == playerNum) {
                
                // Define the 4 directions: Up, Down, Left, Right
                int dirRow[] = {-1, 1, 0, 0};
                int dirCol[] = {0, 0, -1, 1};
                
                // Check each of the 4 neighbors
                for (int k = 0; k < 4; k++) {
                    int nextRow = row + dirRow[k];
                    int nextCol = col + dirCol[k];
                    
                    // 1. Boundary check: Ensure the neighbor is actually on the board
                    if (nextRow >= 0 && nextRow < rows && nextCol >= 0 && nextCol < cols) {
                        
                        // 2. Tile validity check: is the neighbor empty (no player) and not water (fish > 0)?
                        if (board[nextRow][nextCol].player == 0 && board[nextRow][nextCol].fish > 0) {
                            return 1; // at least one legal move exists
                        }
                    }
                }
            }
        }
    }
    // if we checked all penguins and found no valid adjacent tiles, the player is stuck
    return 0;
}

int runMovementPhase(int rows, int cols, Tile board[rows][cols], int *scoreP1, int *scoreP2) {

    int currentPlayer = 1;
    
    // The game continues as long as at least one player can still make a move
    while (canPlayerMove(rows, cols, board, 1) || canPlayerMove(rows, cols, board, 2)) {
        
        // Skip the turn if the current player is stuck
        if (!canPlayerMove(rows, cols, board, currentPlayer)) {
            printf("\nPlayer %d has no moves! Skipping turn...\n", currentPlayer);
            currentPlayer = (currentPlayer == 1) ? 2 : 1;
            continue;
        }

        int startRow, startCol, endRow, endCol;
        printf("\nPLAYER %d - Move from (Row Col) to (Row Col): ", currentPlayer);
        
        // scanf check to ensure four integers are entered
        if (scanf("%d %d %d %d", &startRow, &startCol, &endRow, &endCol) != 4) {
            printf("Invalid input! Please enter four numbers.\n");
            clearInputBuffer();
            continue;
        }

        // --- COORDINATES TRANSLATION ---
        // Convert 1-based user input to 0-based C array index
        int startRowIdx = rows - startRow;
        int startColIdx = startCol - 1;
        int endRowIdx   = rows - endRow;
        int endColIdx   = endCol - 1;

        // --- VALIDATION CHECKS ---
        // 1. Boundary check: ensure coordinates exist on the board
        if (startRow < 1 || startRow > rows || startCol < 1 || startCol > cols || 
            endRow < 1   || endRow > rows   || endCol < 1   || endCol > cols) {
            printf("Invalid coordinates! Stay within the board.\n");
        } 
        // 2. Ownership check: ensure the player is moving their own penguin
        else if (board[startRowIdx][startColIdx].player != currentPlayer) {
            printf("That's not your penguin!\n");
        } 
        // 3. Destination check: must move to ice (not water or another penguin)
        else if (board[endRowIdx][endColIdx].player != 0 || board[endRowIdx][endColIdx].fish == 0) {
            printf("Destination occupied or water!\n");
        } 
        // 4. Path check: ensure move is a straight line and no obstacles exist
        else if (!isPathClear(startRowIdx, startColIdx, endRowIdx, endColIdx, rows, cols, board)) {
            printf("Path is blocked or not a straight line!\n");
        } 
        else {
            // --- EXECUTE VALID MOVE ---
            // Collect the fish from the destination tile
            int collectedFish = board[endRowIdx][endColIdx].fish;
            
            // Update the player's total score in main memory using pointers
            if (currentPlayer == 1) *scoreP1 += collectedFish;
            else *scoreP2 += collectedFish;

            // The penguin's starting tile is removed and becomes water
            board[startRowIdx][startColIdx].player = 0; 
            board[startRowIdx][startColIdx].fish = 0;
            
            // Move the penguin to the new tile and remove the fish there
            board[endRowIdx][endColIdx].player = currentPlayer;
            board[endRowIdx][endColIdx].fish = 0;

            // Display the updated board and switch to the next player
            displayBoard(rows, cols, board, *scoreP1, *scoreP2);
            currentPlayer = (currentPlayer == 1) ? 2 : 1;
        }
    }
    return 0; // The game concludes when no player can move
}