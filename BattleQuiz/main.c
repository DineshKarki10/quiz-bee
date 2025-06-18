#include <stdio.h>
#include "functions.h"

int main() {
    // Declaring int userChoice
    int userChoice;
    // A greeting message
    printf("\n Welcome to 1 VS 1 Quiz Battle!\n");
    printf("\nA fun two-player quiz game where you create and answer questions!\n");
    
    // Main program loop
    while (1) {
        // Callling the main function
        displayMainMenu();
        
        // Get and validate menu choice
        userChoice = getValidIntegerInput(1, 2);
        
        switch (userChoice) {
            case 1:
                playQuizGame(); // Start the quiz game
                break;
            case 2:
                printf("\nThank you for playing 1 VS 1 Quiz Battle! Goodbye!\n");
                return 0; // Exit program
            default:
                printf("Invalid selection. Please try again.\n");
        }
    }
    
    return 0;
}