#ifndef BOARD_H
#define BOARD_H

/**
 * COLOR DEFINITIONS (ANSI Escape Sequences for Colors)
 * These macros represent strings that change terminal formatting.
 * When printed, they don't show up as text, they change the state of the terminal.
 * Format: \x1b[ + code + m
 * 48;5;X is for 256-color extended background
 */

#define RESET       "\x1b[0m"         // Reset to default terminal colors
#define BG_WATER    "\x1b[44m"         // Blue background for water
#define BG_ICE_1    "\x1b[48;5;229m"  // Light yellow (tiles with 1 fish)
#define BG_ICE_2    "\x1b[48;5;220m"  // Darker Yellow (tiles with 2 fish)
#define BG_ICE_3    "\x1b[48;5;208m"  // Orange (tiles with 3 fish)
#define BG_P1       "\x1b[41m"         // Red background for Player 1
#define BG_P2       "\x1b[42m"         // Green background for Player 2
#define BG_AXIS     "\x1b[48;5;240m"  // Grey background for coordinate axes
#define BLACK_TEXT  "\x1b[30m"         // Dark text for ice tiles
#define WHITE_TEXT  "\x1b[37m"         // Light text for the axes

// Structure to store tile information
typedef struct {
    int fish;   // Fish count: 0 (for water), 1, 2, or 3
    int player; // Occupation: 0 (none), 1 (P1), or 2 (P2)
} Tile;

// ---- Function prototypes -----

// Randomly fills the 2D array with 1, 2, or 3 fish
void generateBoard(int rows, int cols, Tile board[rows][cols]);

// Prints the current state of the board, scores, and coordinates to the terminal
void displayBoard(int rows, int cols, Tile board[rows][cols], int scoreP1, int scoreP2);

void clearInputBuffer();

#endif

