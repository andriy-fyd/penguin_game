#include <stdio.h>
#include "board.h"     //Board generation and display
#include "placement.h" //Logic for Phase 2: penguin placement
#include "movement.h"  //Logic for Phase 3: penguin movement
#include "autonomous_mode.h" //Logic for Autonomous Mode

int main() {
    int rows, cols, penguins, choice;

    printf("========================================\n");
    printf("   WELCOME TO 'HEY, THAT'S MY FISH!'    \n");
    printf("========================================\n\n");

    // ####### MODE SELECTION #####################################

    do {
        printf("Select Game Mode:\n");
        printf("1. Interactive (2 Players)\n");
        printf("2. Autonomous (Computer vs Computer)\n");
        printf("Your choice: ");
        
        // Check if it's a number
        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input! Please enter a number (1 or 2).\n");
            clearInputBuffer();
            choice = 0; // Reset choice
            continue;
        }

        // Check if the number is valid (1 or 2)
        if (choice < 1 || choice > 2) {
            printf("\nError: Please choose 1 for Interactive or 2 for Autonomous.\n");
        }

    } while (choice < 1 || choice > 2); // Repeat until choice is 1 or 2

    // ########### SETUP PHASE ######################################

    printf("\n[PHASE 0: SETUP]\n");

    // STEP 1 : Get rows
    do {
        printf("Enter number of rows (4 to 15): ");

        //Check if the input is a valid number
        if (scanf("%d", &rows) != 1) {
            printf("Invalid input! Please enter a number.\n");
            clearInputBuffer(); // Clears the buffer for the next attempt
            rows = 0;
            continue;
        }
        // Check if the number is in the allowed range
        if (rows < 4 || rows > 15) {
            printf("Error: Size must be between 4 and 15.\n");
        }
    } while (rows < 4 || rows > 15);

    // STEP 2: Get columns
    do {
        printf("Enter number of columns (4 to 15): ");
        //Check if the input is a valid number
        if (scanf("%d", &cols) != 1) {
            printf("Invalid input! Please enter a number.\n");
            clearInputBuffer(); // Clears the buffer for the next attempt
            cols = 0;
            continue;
        }
        // Check if the number is in the allowed range
        if (cols < 4 || cols > 15) {
            printf("Error: Size must be between 4 and 15.\n");
        }
    } while (cols < 4 || cols > 15);

    // STEP 3: Get number of penguins per player
    do {
        printf("Enter number of penguins per player (1-3): ");
        
        // Check if the input is a valid number
        if (scanf("%d", &penguins) != 1) {
            printf("Invalid input! Please enter a number.\n");
            clearInputBuffer(); // Clears the buffer for the next attempt
            penguins = 0;  // Reset to ensure the loop repeats
            continue;
        }

        // Check if the number is in the allowed range
        if (penguins < 1 || penguins > 3) {
            printf("Error: You must have between 1 and 3 penguins per player.\n");
        }

    } while (penguins < 1 || penguins > 3);

    // ######## BOARD GENERATION PHASE ################################

    printf("\n[PHASE 1: GENERATION]\n");
    Tile board[rows][cols];
    int scoreP1 = 0, scoreP2 = 0;

    generateBoard(rows, cols, board);
    displayBoard(rows, cols, board, scoreP1, scoreP2);

    // ######### GAME EXECUTION ##########################################

    if (choice == 2) {
        // Run the self-playing mode
        printf("\n[AUTONOMOUS MODE STARTING]\n");
        runAutonomousMode(rows, cols, board, &scoreP1, &scoreP2, penguins);
    } else {
        // Run  interactive mode phases
        printf("\n[PHASE 2: PLACEMENT]\n");
        runPlacementPhase(rows, cols, board, &scoreP1, &scoreP2, penguins);

        printf("\n[PHASE 3: MOVEMENT]\n");
        runMovementPhase(rows, cols, board, &scoreP1, &scoreP2);
    }

    // #### RESULTS DISPLAY ##########################################
    printf("\n========================================\n");
    printf("              GAME OVER                 \n");
    printf("========================================\n");
    printf("FINAL SCORES:\n");
    printf("Player 1 (Red):   %d points\n", scoreP1);
    printf("Player 2 (Green): %d points\n", scoreP2);
    printf("----------------------------------------\n");

    if (scoreP1 > scoreP2) {
        printf("RESULT: PLAYER 1 (RED) IS THE WINNER!\n");
    } else if (scoreP2 > scoreP1) {
        printf("RESULT: PLAYER 2 (GREEN) IS THE WINNER!\n");
    } else {
        printf("RESULT: IT'S A DRAW!\n");
    }
    printf("========================================\n");

    return 0;
}