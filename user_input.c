#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "spellingbee.h"

/** getGuess
 * 
 * Get a guess from the user and return it as a char pointer
 */
char *getGuess() {
    printf("\nEnter a word: \n>>");
    char *guess = malloc(100 * sizeof(char));
    if (scanf("%s", guess) != 1) {
        printf("\ngoodbye :)\n");
        exit (EXIT_SUCCESS);
    }
    return guess; 
}

// Description: user input at the menu screen
char *getInput() {
    printf(">>");
    char *guess = malloc(100 * sizeof(char));
    if (scanf("%s", guess) != 1) {
        printf("\ngoodbye :)\n");
        exit (EXIT_SUCCESS);
    }
    return guess; 
}