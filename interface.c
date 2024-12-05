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
    printf("\t\t\nNumber of Words: %d\t Total Score: %d\t Best: %d\n\n", *attempts, *score, getHighScore(LEADERBOARD_FILEPATH));
    printf("    __\n __/%c \\__\n/%c \\__/%c \\\n\\__/%c \\__/\n/%c \\__/%c \\\n\\__/%c \\__/\n   \\__/\n",
    letters[0], letters[1], letters[3], letters[2], letters[4], letters[5], letters[6]);
}

/** gameOver
 *
 * Prints the game over interface. 
 */
void gameOver(int *score) {
    printf("GAME OVER!");
    printf("\tFinal Score: %d\n", *score);

    // Check if this score makes the leaderboard.
    if (*score > getMinimumForLeaderboard(LEADERBOARD_FILEPATH)) {
        printf("NEW HIGH SCORE!!!\n");

        // Add this score and user initials to the leaderboard.
        printf("Enter your initials:\n>>");
        char *initials;
        initials = getInput();
        addHighScore(initials, *score, LEADERBOARD_FILEPATH);
    }
}

/* homeScreen
 * 
 * Call functions to display home screen output. Recieve and process user input.
 */
int homeScreen(char *letter_array) {
    printHome();
    
    char *input;
    input = getInput();

    // Process input
    if (strcmp(input, "1") == 0) {
        //Play Game
        playGame(letter_array);
        //homeScreen(letter_array);
    } 
    else if (strcmp(input, "2") == 0) {
        // High Scores
        highScores();
        homeScreen(letter_array);
    }
    else if (strcmp(input, "3") == 0 || strcmp(input, "--help") == 0) {
        // Read Rules
        printRules();    
        homeScreen(letter_array);    
    }
    else if (strcmp(input, "4") == 0) {
        // Quit
    }
    else {
        puts("Invalid input. Try again.");
        homeScreen(letter_array);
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
    printf("[3] HELP + RULES\n");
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
    char *word;

    while(strcmp(word, "q") != 0) {
        puts("Usage: ./spellingbee");
        puts("Play this word hunt game inspired by the New York Times' Spelling Bee!");
        puts("Try to make as many words as possible with the letters given!");
        puts("Can you find a word that uses all the letters provided?");

        printf("\n\nRULES: \n");
        puts(" - When the game begins, seven letters are displayed on the screen in the honeycomb-like grid..");
        puts(" - Try to make as many words as possible using ONLY the letters provided.");
        puts(" - To enter a word, type it in the dialog box and press enter.");
        puts(" - Words must be four letters in length or longer.");
        puts(" - It is okay to use any letter more than once. As long as the letter appears in the grid.");
        puts(" - All words MUST contain the letter in the center of the honeycomb.");
        puts(" - Score as many points as possible within the 60 second time limit.");

        printf("\n\nNAVIGATING THE INTERFACE: \n");
        puts("Select an option by entering a value within [ ] brackets.");
        puts("Example: [1] PLAY GAME - Press 1 > Enter to start the game.");
        puts("Example: [2] HIGH SCORES - Press 2 > Enter to view the top 5 scores on the leaderboard.");
        puts("Example: [3] HELP - Press 3 > Enter to view this help interface.");
        puts("Example: [4] QUIT - Press 4 > Enter to exit the game.");

        printf("\n\nEXAMPLE USAGE: \n");
        puts("./spellingbee \t - launches the game homescreen");

        printf("\n [q] QUIT\n>>");
        
        word = getInput();
    }
   
}

/** highScores
 *
 * Print the high scores. 
 */
void highScores() {
    char *input;
    
    while(strcmp(input, "q") != 0) {
        printLeaderboard(LEADERBOARD_FILEPATH);
        printf("\n [q] QUIT\n>>");
        input = getInput();        
    }
}

/** help()
 *
 * Print the help interface.
 */
void help() {
    char *word;
    while(strcmp(word, "q") != 0) {
        puts("Usage: spellingbee");
        puts("Play this word hunt game! Try to make as many words as possible with the letters given!");
        puts("Can you find a word that uses all the letters provided?");

        printf("\n\nNAVIGATING THE INTERFACE: \n");
        puts("Select an option by entering a value within [ ] brackets.");
        puts("Example: [1] PLAY GAME - Press 1 > Enter to start the game.");
        puts("[q] QUIT");

        printf("\n\nOPTIONS:");
        printf("\nOptions can be entered with the initial command ./spellingbee or in any dialog box during gameplay.");
        printf("\n\t--help - Display this text. Press q to exit.");
        printf("\n\t--rules - Display the rules of the game. Press q to exit.");
        printf("\n\t--end - Quit the game.");

        printf("\n\nEXAMPLE USAGE: \n");
        puts("./spellingbee \t - launches the game homescreen");

        printf("\n\n[q] QUIT\n>>");

        word = getInput();

    }
}