#include <stdio.h>
#include "functions.h"

// Clears the input buffer to prevent input problems
void clearInputBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ; // Read until newline
}

/*
  Gets and validates integer input within a range
  min - Minimum acceptable value
  max - Maximum acceptable value
  return Validated integer input
 */
int getValidIntegerInput(int min, int max)
{
    int input;
    while (1)
    {
        if (scanf("%d", &input) != 1)
        {
            clearInputBuffer();
            printf(" \033[0;31m Invalid input. Please enter a number between %d and %d: \033[0m", min, max);
            continue;
        }
        clearInputBuffer();

        if (input >= min && input <= max)
        {
            return input;
        }
        printf("Please enter a number between %d and %d: \n", min, max);
    }
}

// Displays the main program menu
void displayMainMenu()
{
    printf("\n\033[38;2;255;165;0m *** Quiz Battle Menu *** \033[0m\n");
    printf("1. Start 2-Player Quiz\n");
    printf("2. Exit\n");
    printf("Enter your choice (1-2): ");
}