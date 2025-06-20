#include <stdio.h>
#include <string.h>
#include <ctype.h> // To convert into uppercase
#include "functions.h"
// The below headers are to hide correct answer from the answerer
//  Checking for windows OS to use window specified functions
#ifdef _WIN32
#include <windows.h>
#else                // For other OS
#include <termios.h> // To control terminal input, turning off input buffering to hide the correct answer
#include <unistd.h>  // Gives access to functions
#endif
#include <stdlib.h> // For system()

/* GAME LOGIC FUNCTIONS
Manages the entire quiz game flow
*/
void playQuizGame()
{
    // Declaring strings for player names
    char player1[MAX_NAME], player2[MAX_NAME];
    // Declaring int rounds for quiz rounds and respective scores are initialized 0
    int rounds, player1Score = 0, player2Score = 0;

    // Get player names
    printf("\nEnter Player 1 name: ");
    fgets(player1, MAX_NAME, stdin);
    player1[strcspn(player1, "\n")] = '\0'; // Remove newline

    printf("Enter Player 2 name: ");
    fgets(player2, MAX_NAME, stdin);
    player2[strcspn(player2, "\n")] = '\0'; // Remove newline

    // Get number of rounds with validation
    printf("\nHow many rounds do you want to play? (%d-%d): \n", MIN_ROUNDS, MAX_ROUNDS);
    rounds = getValidIntegerInput(MIN_ROUNDS, MAX_ROUNDS);

    printf("\n \033[0;33m === Starting Quiz: %s vs %s (%d rounds) === \033[0m\n",
           player1, player2, rounds);

    // Game loop - play specified number of rounds
    for (int currentRound = 1; currentRound <= rounds; currentRound++)
    {
        printf("\n \033[38;2;255;255;0m --- Round %d --- \033[0m \n", currentRound);

        // Player 1 asks, Player 2 answers
        runQuestionRound(player1, player2, &player2Score);

        // Player 2 asks, Player 1 answers
        runQuestionRound(player2, player1, &player1Score);
    }

    // Display final results
    printf("\n\033[38;2;255;165;0m*** FINAL SCORES *** \033[0m \n");
    printf("%s: %d points\n", player1, player1Score);
    printf("%s: %d points\n", player2, player2Score);

    // Determine and announce winner
    if (player1Score > player2Score)
    {
        printf("\n \033[1;92m Congratulations!!! %s !! \033[0m\n", player1);
    }
    else if (player2Score > player1Score)
    {
        printf("\n \033[1;92m Congratulations!!! %s !! \033[0m\n", player2);
    }
    else
    {
        printf("\n It's a tie! \n");
    }
}

/*
 Handles one complete question round (asking and answering)
 asker - Player asking the question
 answerer - Player answering the question
 score - Pointer to answerer's score to update if correct
 */
void runQuestionRound(const char *asker, const char *answerer, int *score)
{
    Question currentQuestion;

    // Get question from asker
    printf("\n%s, Enter your question:\n", asker);
    printf("Question: ");
    fgets(currentQuestion.text, MAX_QUESTION, stdin);
    currentQuestion.text[strcspn(currentQuestion.text, "\n")] = '\0'; // Remove newline

    // Get three options from asker
    char optionLabels[NUM_OPTIONS] = {'A', 'B', 'C'};
    for (int i = 0; i < NUM_OPTIONS; i++)
    {
        printf("Option %c: ", optionLabels[i]);
        fgets(currentQuestion.options[i], MAX_OPTION, stdin);
        currentQuestion.options[i][strcspn(currentQuestion.options[i], "\n")] = '\0'; // Remove newline
    }

    // Get correct answer with validation (hidden input)
    while (1)
    {
        printf("Correct answer (A/B/C): ");

// Hide the correct answer
#ifdef _WIN32
        // For windows
        HANDLE hStdin = GetStdHandle(STD_INPUT_HANDLE); // Get handle to standard input device (keyboard)
        DWORD mode;                                     // Variable to store current console mode settings
        // Get current console mode settings
        GetConsoleMode(hStdin, &mode);
        // Disable echo flag in console mode to hide typed characters
        // ~ENABLE_ECHO_INPUT inverts the flag bits, then AND operation clears that bit
        SetConsoleMode(hStdin, mode & (~ENABLE_ECHO_INPUT));
#else // For other OS
      // Create two terminal attribute structures:
      // oldt - to store original settings
      // newt - to store modified settings
        struct termios oldt, newt;
        // Get current terminal attributes (save original settings)
        tcgetattr(STDIN_FILENO, &oldt);
        // Copy settings to new structure
        newt = oldt;
        // Modify the local flags to disable echo (ECHO bit)
        // ~ECHO is a bitmask that when ANDed clears the echo flag
        newt.c_lflag &= ~ECHO;
        // Apply new terminal attributes immediately (TCSANOW)
        // This will hide all typed characters until we restore settings
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);
#endif
        // Get the correct answer input (space before %c skips any whitespace)
        scanf(" %c", &currentQuestion.correct_answer);
        // Clear any remaining characters in the input buffer
        // This prevents accidental input from affecting future operations
        clearInputBuffer();

#ifdef _WIN32
        // For Windows
        // Restore the original console input mode that we saved earlier
        // This makes typed characters visible again in the console
        SetConsoleMode(hStdin, mode);
#else // For other OS
      // Restore the original terminal attributes we saved in 'oldt'
      // TCSANOW applies the changes immediately
      // This re-enables character echoing in the terminal
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
#endif
        // Converting characters into uppercase and checking for correct inputs
        currentQuestion.correct_answer = toupper(currentQuestion.correct_answer);
        if (currentQuestion.correct_answer >= 'A' &&
            currentQuestion.correct_answer <= 'C')
        {
            break;
        }
        // For invalid entry and asking for re-entry
        printf("\033[0;31m Invalid input. Please enter A, B, or C. \033[0m\n");
    }

// Clear screen before showing question to answerer
#ifdef _WIN32
    // For windows
    system("cls");
#else
    // For other OS
    system("clear");
#endif

    // Present question to answerer
    printf("\n%s, Answer this question:\n", answerer);
    printf("Q: %s\n", currentQuestion.text); // Displaying the stored question
    for (int i = 0; i < NUM_OPTIONS; i++)    // Displaying the options
    {
        printf("%c. %s\n", optionLabels[i], currentQuestion.options[i]);
    }

    // Get and validate answer
    char playerAnswer;
    while (1)
    {
        printf("Your answer (A/B/C): "); // Asking to chose one option
        scanf(" %c", &playerAnswer);
        clearInputBuffer();
        // Converting characters into uppercase and checking for correct inputs
        playerAnswer = toupper(playerAnswer);
        if (playerAnswer >= 'A' && playerAnswer <= 'C')
        {
            break;
        }
        // For invalid entry and asking for re-entry
        printf("\033[0;31m Invalid input. Please enter A, B, or C. \033[0m\n");
    }

    // Check answer and update score
    if (playerAnswer == currentQuestion.correct_answer) // Correct answer
    {
        printf("\033[0;32m Correct! +1 point \033[0m\n");
        (*score)++; // update score
    }
    else // Wrong answer
    {
        printf("\033[0;31m Wrong! Correct answer was %c \033[0m\n", currentQuestion.correct_answer);
    }
}