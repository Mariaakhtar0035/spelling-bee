#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>                 // for sleep
#include <pthread.h>                // for the timer to be enabled
#include "spellingbee.h"

// Description: Thread for the timer
int countdown = 60;

void *timerThread(void* arg) {
    while (countdown > 0) {
        sleep(1);  // Sleep for 1 second
        countdown--;  // Decrease time
    }
    return NULL;
}

// Description: User plays game with counter until game ends.
int playGame(char *letter_array) {
    countdown = 60;
    pthread_t timerThread_id;                                        // for the timer threa
    pthread_create(&timerThread_id, NULL, timerThread, NULL);

    int attempts = 1;
    int numWords = 0;
    int score = 0;
    char **allGuesses = malloc(sizeof(char *));

    while(countdown > 0) {  
        if (countdown > 10) {
            printf("\033[38;2;0;255;0m\nTime remaining: %d seconds\n\033[0m", countdown); // Print the time remaining

        }
        else {
            printf("\033[5;38;2;255;0;0m\n\rTime remaining: %d seconds\n\033[0m", countdown); // Print the time remaining
        }


        printBoard(letter_array, &attempts, &score);
        char *word = getGuess();
        if(word == NULL) {
            printf("The input is NULL. \n");
            return 0;
        }
        int flagResult = checkForFlags(word);
        if (flagResult == 0) { // If a flag was triggered, skip further processing
            free(word);
        }
        if (checkRepInput(word, numWords, allGuesses) == 1) {               // checking if repeated input
            printf("\033[38;2;255;165;0mYou already inputted this word.\033[0m \n\n");
        }
        else if (notStringInput(word) == 1) {
            printf("\033[38;2;255;165;0mIt seems there was a typo! Please check and try again.\033[0m \n\n");
        }
        else{
            // adding the word to array
            addGuess(word, numWords, &allGuesses);
            numWords ++;

            int valid = wordValidation(word, letter_array);
            if(valid == 0) {
                printf("\033[31mNot a valid guess :(\033[0m\n\n");
            }
            else {
                score += valid * 5;                         // note that valid returns the length of the word
                printf("\033[33mGood guess\n\n\033[0m");
            }
            attempts ++;
        }
        sleep(1);
    }
    pthread_join(timerThread_id, NULL);
    gameOver(&score);
    generate_letters(letter_array);
    return homeScreen(letter_array);
}

// Description: checking if --help or --rules raised
int checkForFlags(char *word) {
    if (word == NULL) {
        printf("Error: Received NULL word in checkForFlags\n");
        return 1;
    }
    if (word == "--help") {
        printf("Help flag detected.\n");
        help();
        return 0;
    }

    if (word == "--rules") {
        printf("Rules flag detected.\n");
        printRules();
        return 0;
    }

    return 1;
}

// Description: to iterate through the word to see if it is all chars (using ASCII)
int notStringInput(char word[]) {
    int notString = 0;                      // means it is a string
    for(int i = 0; word[i] != '\0'; i ++) {
        if (!((word[i] >= 'A' && word[i] <= 'Z') || (word[i] >= 'a' && word[i] <= 'z'))) {
            notString = 1;
        }
    }
    return notString;
}

// Description: adding guess to the word bank of all guesses if all checks passed
void addGuess(char *word, int numWords, char ***arr) {
     // Reallocate memory for the array of guesses
    *arr = realloc(*arr, (numWords + 1) * sizeof(char *));
    // if (*arr == NULL) {
    //     fprintf(stderr, "Memory allocation failed.\n");
    //     exit(EXIT_FAILURE);
    // }

    // Allocate memory for the new word and copy it
    (*arr)[numWords] = malloc(strlen(word) + 1);
    // if ((*arr)[numWords] == NULL) {
    //     fprintf(stderr, "Memory allocation failed for word.\n");
    //     free(*arr);
    //     exit(EXIT_FAILURE);
    // }
    strcpy((*arr)[numWords], word);
}

// Description: checking with the array with all the past words inputted to see if user repeated their answer
int checkRepInput(char *word, int numWords, char **arr) {
    for(int i = 0; i < numWords; i ++) {
        if(strcmp(arr[i], word) == 0) {
            return 1;
        }
    }
    return 0;
}