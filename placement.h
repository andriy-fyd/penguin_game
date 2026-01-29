#ifndef PLACEMENT_H
#define PLACEMENT_H

#include "board.h"

// Function to handle the penguin placement phase at the start of the game
void runPlacementPhase(int rows, int cols, Tile board[rows][cols], int *scoreP1, int *scoreP2, int penguinsPerPlayer);

#endif