#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "spellingbee.h"

#define MAX_LEN 20


int main(int argc, char *argv[]) {

    srand(time(NULL)); // Seed the random number generator

    char letter_array[MAX_LEN]; // Array to hold the random letters
    generate_letters(letter_array);

    printf("Random word: %s\n", letter_array); // for testing
    
    homeScreen(letter_array);

    return 0;
    
}

