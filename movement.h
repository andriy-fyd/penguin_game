#ifndef MOVEMENT_H
#define MOVEMENT_H

#include "board.h"

// Checks if the path between two points is clear of penguins and water
int isPathClear(int startRow, int startCol, int endRow, int endCol, int rows, int cols, Tile board[rows][cols]);

// Returns 1 if the game should continue, 0 if no moves are possible
int runMovementPhase(int rows, int cols, Tile board[rows][cols], int *scoreP1, int *scoreP2);

// Helper to check if a specific player has any moves left at all
int canPlayerMove(int rows, int cols, Tile board[rows][cols], int playerNum);

#endif