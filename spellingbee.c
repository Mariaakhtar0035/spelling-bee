#include <stdio.h>
#include <stdlib.h>
#include "spellingbee.h"

/** main
 *
 */
int main(int argc, char *argv) {

    // A char array with current game's letters should be created in this format. Delete this line when random letter generator is implemented.
    char letters[7] = {'A', 'B', 'C', 'D', 'E', 'F', 'G'};
    
    processArgs(argc, argv);
    homeScreen();
    
}

/** processArgs
 *
 * Process command line args. Check if --help flag is raised.
 */
int processArgs(int argc, char *argv) {

}
