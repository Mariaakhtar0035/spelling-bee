#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "outputs.h"

// Purpose: help flag if user wants to know how to play game
void help() {
    char input[10];
    
    while(strcmp(input, "q") != 0) {
        puts("This is help.");
        puts("[q] QUIT");

        scanf("%s", input);
    }
}

void printLogo() {
    FILE *title_file = fopen("./title.txt", "r");
    if (title_file == NULL) {
        puts("Error: Unable to open logo file.");
        return;
    }

    char line[1000];
    while (fgets(line, sizeof(line), title_file) != NULL) {
        printf("%s", line);
    }

    fclose(title_file);
}

/** printRules()
 *
 * Print the rules of the game. 
 */
void printRules() {
    char input[10];
    while (strcmp(input, "q") != 0) {
        puts("Game Rules:");
        puts("1. Rule 1");
        puts("2. Rule 2");
        puts("Type [q] to Quit");

        scanf("%s", input);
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

/** printBoard
 *
 * Prints the game board.
 * *letters - A character array containing the 7 letters to be printed on the board.
 */
void printBoard(char *letters) {
    printf("    __\n __/%c \\__\n/%c \\__/%c \\\n\\__/%c \\__/\n/%c \\__/%c \\\n\\__/%c \\__/\n   \\__/\n",
    letters[0], letters[1], letters[2], letters[3], letters[4], letters[5], letters[6]);
}