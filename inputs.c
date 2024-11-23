#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "outputs.h"


/*
Description: To handle user input from start to end. Also starting timer when game begins.
*/

// Purpose: If there is an error in user input, print this usage string
void usage() {
    printf("Usage: ./spellingbee\n");
}

// Purpose: the first command line arguments
int getInput(int argc, char *argv[]) {
    if (argc == 2 && argv[1] == "--help") {
        help();
    }
    else if (argc > 1 && argv[1] != "--help") {
        usage();
        return EXIT_FAILURE;
    }
}

/* homeScreen
 * 
 * Call functions to display home screen output. Recieve and process user input.
 */
void homeScreen() {
    printHome();
    printf(">> ");
    
    char input[10];
    scanf("%s", input);

    // Process input
    if (strcmp(input, "1") == 0) {              // play game + start timer

    } 
    else if (strcmp(input, "2") == 0) {       // high scores
    } 
    else if (strcmp(input, "3") == 0) {         // read rules
        printRules();        
    } 
    else if (strcmp(input, "4") == 0) {         // quit
        printf("good bye :)\n");
    } 
    else if (strcmp(input, "--help") == 0) {    // help
        help();        
    } 
    else {
        puts("Invalid input. Try again.");
    }
}