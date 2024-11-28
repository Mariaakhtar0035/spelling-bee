#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "spellingbee.h"

/** main
 *
 */
int main(int argc, char *argv) {

    // Seed the random number generator 
    srand(time(NULL));

    // Array to hold random letters
    char *letter_array[5];

    generate_letters(letter_array, 5); 
    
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
