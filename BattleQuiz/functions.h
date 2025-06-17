// Header guard to prevent double inclusion
#ifndef FUNCTIONS_H
#define FUNCTIONS_H

/*The required constants*/
#define MAX_NAME 20     // Maximum length for player names
#define MAX_QUESTION 50 // Maximum length for questions
#define MAX_OPTION 20   // Maximum length for answer options
#define MIN_ROUNDS 1    // Minimum number of rounds
#define MAX_ROUNDS 15   // Maximum number of rounds
#define NUM_OPTIONS 3   // Number of answer options (A, B, C)
// Structure to store a quiz question with 3 options
typedef struct
{
    char text[MAX_QUESTION];               // The question text
    char options[NUM_OPTIONS][MAX_OPTION]; // Array of 3 answer options
    char correct_answer;                   // Correct answer (A, B, or C)
} Question;

/*Declaring the involved functions*/
// Core game functions
void playQuizGame();                                                        // Main game controller
void runQuestionRound(const char *asker, const char *answerer, int *score); // Handles one Q&A

// Utility functions
void clearInputBuffer();                    // Clears stdin buffer
int getValidIntegerInput(int min, int max); // Gets and validates integer input
void displayMainMenu();                     // Shows the program menu

#endif