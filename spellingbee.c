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
    //generate_letters(letter_array, 5); 
    
    //processArgs(argc, argv);
    homeScreen(letter_array);

    return 0;
    
}

// Description: User plays game with counter until game ends.
int playGame(char *letter_array) {
    // print the board
    int attempts = 10;
    int score = 0;
    char word[10];

    while(attempts > 0) {
        // printBoard(char *score, int &attempts);
        printf("\nCounter: %d\t", attempts);              // debug
        printf("Enter a word: \n\t\t>>");
        scanf("%s", word);
        if (strcmp(word, "--help") == 0) {
            help();
        }
        else if(strcmp(word, "--rules") == 0) {
            printRules();
        }
        else if(strcmp(word, "--end") == 0) {
            printf("You ended the game. goodbye \n");
            return EXIT_SUCCESS;
        }
        else if(strlen(word) == 0) {
            printf("You didn't type anything. Try again.\n");
        }
        else {                                                          // valid input
            while(strlen(word) == 0) {
                printf("you didn't type anything. Try again.\n\t\t");
                scanf("%s", word);
            }
            wordValidation(word, letter_array);

        }
        attempts --;
    }
    printf("you're done\n");
    return EXIT_SUCCESS;
}