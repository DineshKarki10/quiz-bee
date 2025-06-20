#include <stdio.h>
#include "functions.h"

int main()
{
    // Declaring int userChoice
    int userChoice;
    // A greeting message
    printf("\n \033[1;94m Welcome to 1 VS 1 Quiz Battle! \033[0m\n");
    printf("\n \033[0;34m A fun two-player quiz game where you create and answer questions! \033[0m\n");

    // Main program loop
    while (1)
    {
        // Callling the main function
        displayMainMenu();

        // Get and validate menu choice
        userChoice = getValidIntegerInput(1, 2);

        switch (userChoice)
        {
        case 1:
            playQuizGame(); // Start the quiz game
            break;
        case 2:
            printf("\n \033[0;34m Thank you for playing 1 VS 1 Quiz Battle! Goodbye! \033[0m \n");
            return 0; // Exit program
        default:
            printf(" \033[0;31m Invalid selection. Please try again. \033[0m\n");
        }
    }

    return 0;
}