#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "spellingbee.h"

#define MAX_LEN 20


int main(int argc, char *argv[]) {

    srand(time(NULL)); // Seed the random number generator

    char letter_array[MAX_LEN]; // Array to hold the random letters
    generate_letters(letter_array);

    printf("Random word: %s\n", letter_array); // for testing
    
    //processArgs(argc, argv);
    homeScreen();

    return 0;
    
}

/** processArgs
 *
 * Process command line args. Check if --help flag is raised.
 */
int processArgs(int argc, char *argv) {

}
