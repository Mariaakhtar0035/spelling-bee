#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "spellingbee.h"

#define MAX_LEN 20


int main(int argc, char *argv[]) {

    srand(time(NULL)); // Seed the random number generator

    char letter_array[MAX_LEN]; // Array to hold the random letters
    generate_letters(letter_array);

    printf("Random word: %s\n", letter_array); // for testing
    
    homeScreen(letter_array);

    return 0;
    
}

// Description: User plays game with counter until game ends.
int playGame(char *letter_array) {
    // print the board
    int attempts = 10;
    int score = 0;

    while(attempts > 0) {     
        printBoard(letter_array, &attempts, &score);
        char *word;
        word = getGuess();

        // checking if input is --help, --rules, or --end
        int flagResult = checkForFlags(word);
        if (flagResult == 1) {
            continue;
        }
        if (flagResult == 2) {         // end the game
            return EXIT_SUCCESS;
        }
        else{
            int valid = wordValidation(word, letter_array);
            if(valid == 0) {
                printf("not a valid guess\n");
            }
            else {
                score += valid * 5;
                printf("\t\tvalid guess %d\n", valid);
            }
            attempts --;
        }
    }
    gameOver(&score);
    return EXIT_SUCCESS;
}

int checkForFlags(char *word) {
    if (strcmp(word, "--help") == 0) {
        help();
        return 1;
    }
    else if(strcmp(word, "--rules") == 0) {
        printRules();
        return 1;
    }
    else if(strcmp(word, "--end") == 0) {
        printf("goodbye.\n");
        return 2;                                               // means to end the game completely
    }
    return 0;           // if no flags raised
}