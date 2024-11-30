#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>                 // for sleep
#include <pthread.h>                // for the timer to be enabled
#include "spellingbee.h"

// Description: Thread for the timer
int COUNTDOWN_END = 0;
void *timerThread(void* arg) {
    int countdown = 20;
    while (countdown > 0) {
        printf("\rTime remaining: %d seconds", countdown);
        fflush(stdout);
        sleep(1);  // Sleep for 1 second
        countdown--;  // Decrease time
    }

    printf("\rTime's up!\n");
    COUNTDOWN_END = 1;  // Set flag to signal countdown completion
    return NULL;
}

// Description: User plays game with counter until game ends.
int playGame(char *letter_array) {
    pthread_t thread_id;
    pthread_create(&thread_id, NULL, timerThread, NULL);


    int attempts = 10;
    int numWords = 0;
    int score = 0;
    char **allGuesses = malloc(sizeof(char *));

    //while(attempts > 0) {  
    while(!COUNTDOWN_END && attempts > 0) {  
        printBoard(letter_array, &attempts, &score);
        char *word;
        word = getGuess();

        // checking if input is --help, --rules
        int flagResult = checkForFlags(word);
    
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
            attempts --;
        }
        sleep(1);
    }
    gameOver(&score);
    pthread_join(thread_id, NULL);  // Wait for the timer thread to finish
    return EXIT_SUCCESS;
}

// Description: checking if --help or --rules raised
int checkForFlags(char *word) {
    if (strcmp(word, "--help") == 0) {
        help();
        return 0;
    }
    else if(strcmp(word, "--rules") == 0) {
        printRules();
        return 0;
    }
    return 0;           // if no flags raised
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