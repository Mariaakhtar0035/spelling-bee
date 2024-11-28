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
    int attempts = 10;
    int numWords = 0;
    int score = 0;
    char **allGuesses = malloc(sizeof(char *));

    while(attempts > 0) {     
        printBoard(letter_array, &attempts, &score);
        char *word;
        word = getGuess();

        // checking if input is --help, --rules, or --end
        int flagResult = checkForFlags(word);
        if (flagResult == 1) {
            continue;
        }
        else if (flagResult == 2) {         // end the game
            return EXIT_SUCCESS;
        }
        else if (checkRepInput(word, numWords, allGuesses) == 1) {               // checking if repeated input
            printf("You already inputted this word. \n\n");
        }
        else{
            // adding the word to array
            addGuess(word, numWords, &allGuesses);
            numWords ++;

            int valid = wordValidation(word, letter_array);
            if(valid == 0) {
                printf("Not a valid guess :(\n\n");
            }
            else {
                score += valid * 5;
                printf("Good guess!\n\n");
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

void addGuess(char *word, int numWords, char ***arr) {
    // Reallocate memory for the array of guesses
    *arr = realloc(*arr, (numWords + 1) * sizeof(char *));
    if (*arr == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }


    // Allocate memory for the new word and copy it
    (*arr)[numWords] = malloc(strlen(word) + 1);
    if ((*arr)[numWords] == NULL) {
        fprintf(stderr, "Memory allocation failed for word.\n");
        exit(EXIT_FAILURE);
    }
    strcpy((*arr)[numWords], word);
}

int checkRepInput(char *word, int numWords, char **arr) {
    for(int i = 0; i < numWords; i ++) {
        if(strcmp(arr[i], word) == 0) {
            return 1;
        }
    }
    return 0;
}
