#include <stdio.h>
#include <stdlib.h>
#include "spellingbee.h"

int main(int argc, char *argv) {

    // A char array with current game's letters should be created in this format. Delete this line when random letter generator is implemented.
    char letters[7] = {'A', 'B', 'C', 'D', 'E', 'F', 'G'};

    printBoard(letters);
    processArgs(argc, argv);
    
}

int processArgs(int argc, char *argv) {
    //Process command line args. Check if help flag is raised. 
}

void help() {

}