#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "spellingbee.h"

/** printBoard
 *
 * Prints the game board.
 * *letters - A character array containing the 7 letters to be printed on the board.
 */
void printBoard(char *letters, int *attempts, int *score) {
    printf("S P E L L I N G   B E E");
    printf("\t\tTries Remaining: %d\t Score: %d\n\n", *attempts, *score);
    printf("    __\n __/%c \\__\n/%c \\__/%c \\\n\\__/%c \\__/\n/%c \\__/%c \\\n\\__/%c \\__/\n   \\__/\n",
    letters[0], letters[1], letters[2], letters[3], letters[4], letters[5], letters[6]);
}

/** getGuess
 * 
 * Get a guess from the user and return it as a char pointer
 */
char *getGuess() {
    printf("Make a guess: \n>>");
    char *guess = malloc(100 * sizeof(char));
    scanf("%s", guess);
    return guess;
}

/** gameOver
 *
 * Prints the game over interface. 
 */
void gameOver(int *score) {
    printf("\n\tGAME OVER!\t\t");
    printf("Final Score: %d\n", *score);
}

/* homeScreen
 * 
 * Call functions to display home screen output. Recieve and process user input.
 */
int homeScreen(char *letter_array) {
    printHome();
    printf(">> ");
    
    char input[10];
    scanf("%s", input);

    // Process input
    if (strcmp(input, "1") == 0) {
        //Play Game
        playGame(letter_array);
    } 
    else if (strcmp(input, "2") == 0) {
        // High Scores
    }
    else if (strcmp(input, "3") == 0) {
        // Read Rules
        printRules();        
    }
    else if (strcmp(input, "4") == 0) {
        // Quit
    }
    else if (strcmp(input, "--help") == 0) {
        // Help
        help();        
    }
    else {
        puts("Invalid input. Try again.");
    }
}

/** printHome
 *
 * Print contents to be displayed on home screen. 
 */
void printHome() {
    printLogo();
    printf("\n[1] PLAY GAME\n");
    printf("[2] HIGH SCORES\n");
    printf("[3] READ RULES\n");
    printf("[4] QUIT\n");
}

/** printLogo
 * 
 * Read and print the ASCII art to be displayed on the home screen.
 * Art to be printed is stored in ./title.txt.
 */ 
void *printLogo() {
    FILE *title_file = fopen("./title.txt", "r");
    if (title_file == NULL) return NULL;

    char line[1000];
    while (fgets(line, sizeof(line), title_file) != NULL) {
        printf("%s", line);
    }
}

/** printRules()
 *
 * Print the rules of the game. 
 */
void printRules() {
    char input[10];
    
    while(strcmp(input, "q") != 0) {
        puts("These are the rules.");
        puts("[q] QUIT");

        scanf("%s", input);
    }
   
}

/** help()
 *
 * Print the help interface.
 */
void help() {
    char input[10];
    
    while(strcmp(input, "q") != 0) {
        puts("This is help.");
        puts("[q] QUIT");

        scanf("%s", input);
    }
}
